//==========================================================================
// 공성전 (PVP 디버그) — 적의 성에 쳐들어간다
//
// 로비의 [PVP 디버그] 버튼으로 들어온다. 무대는 **상대의 성**(siegeHullStage,
// 기본 10성)이고 거울로 선다 - 포탑·대포가 오른쪽, 성주가 그 옆. 내 히어로는
// 왼쪽에서 올라탄다. 판은 **내 성의 칸**이다(올라탄 성이 아니라 내 적재함).
//
// 상대는 사람처럼 논다. 상대 턴이 오면 두 런을 통째로 맞바꾼다(swapSides:
// run↔foe, hero↔foeHero, stats↔foeStats). 그러면 릴·착지·끌기·합성·공격의
// 연출 코드가 손댈 것 없이 상대의 판으로 돌아간다. 상대의 손은 handX/handY 에
// 그린다 - 레버를 당기고, 블록을 집어 끌고 가 합치고, 공격 버튼을 누른다.
//
// 흐름
//   시작: 내 시작 뽑기(intro) → 상대 시작 뽑기(intro, 맞바꾼 상태) → 내 차례
//   내 차례: 평소 그대로. 내 공격은 run.enemyHp(상대 성 체력)를 깎는다.
//   상대 턴: 합성 후 룰렛·전투·포탑 중 하나를 선택하고 실행한다.
//           상대 공격은 (맞바꾼 상태의) run.enemyHp = 내 성 체력을 깎는다.
//   끝: 상대 성 0 = 승리. 내 성 0 = 패배 화면.
//
// 상대 정보는 세이브(encode 문자열)로 받을 수 있게 loadFoe() 를 둔다. 실제
// 상대 데이터가 없는 동안은 dressFoe() 가 성 번호로 표본(다이애나)을 만든다.
// 몬스터의 반격(beginEnemyTurn)은 쓰지 않는다. 세이브하지 않는다.
//==========================================================================
namespace Siege {
Run foe;
Stats foeStats;
OBJECT foeHero;
ITEM foeEquipment[GearCount][MaxLevel];
const ITEM* foeGear=&foeEquipment[0][0];
int castle=9;            //무대가 되는 상대의 성. 시작할 때 내 성과 같은 단계로 맞춘다
int refRows=0;           //성 크기를 못 박는 기준 줄 수(내 성의 판)
int region=-1;           //원경. 상대가 가는 지역(세이브에서 받는다). -1 이면 성 번호로
int foeCostumeLevels[GearCount]={};
//phase: 0 내 차례 · 1 상대 턴 · 2 승리 · 3 상대 시작 뽑기 · 4 내 시작 뽑기 대기
int phase=0;
bool swapped=false;      //true 면 run 이 상대의 런이다
int timer=0,turnNo=0,aiSpins=3,spinsDone=0;
bool actedThisTurn=false;   //이번 턴에 하단 버튼을 한 번 눌렀는가 (하트 하나 = 한 번)
long long foeDamage=0;
//차례 알림(drawBanner)의 시계
int bannerAge=1000;bool bannerMine=true;
enum { BannerIn=10, BannerOut=40, BannerEnd=52 };
void showTurn(bool mine){bannerMine=mine;bannerAge=0;}
//---- 영웅과 성 ----
//
//한 편의 체력은 하나의 값(영웅 몫 + 성 몫)이다. 영웅 몫이 먼저 깎이고, 다 깎이면 영웅이 쓰러진 뒤
//성이 맞는다. 성이 0 이면 진다. 쓰러진 영웅의 장비는 쉬고 동료와 포는 계속 친다(눈금 전투와 같다).
long long heroMax=1,castleMax=1;
long long sideHp(bool mine){return std::max(0LL,(long long)(mine?(swapped?run.enemyHp:run.lives):(swapped?run.lives:run.enemyHp)));}
long long heroHp(bool mine){return std::max(0LL,sideHp(mine)-castleMax);}
long long castleHp(bool mine){return std::min(castleMax,sideHp(mine));}
bool down(bool mine){return heroHp(mine)<=0;}
void markFallen(){run.resting=down(!swapped);foe.resting=down(swapped);}
void drawFallen(int x,int ground){
    const float s=DX/640.f;const int y=ground+(int)(4*s),n=(int)(8*s);
    mergeRect(x-n/2,y+(int)(42*s),n,(int)(40*s),0xB8C2CC);mergeRect(x-(int)(15*s),y+(int)(32*s),(int)(30*s),n,0xB8C2CC);
    label(u8"쓰러짐",x,y+(int)(66*s),.5f,0xFFC9BE);
}
//두 편의 성 칸. 아래 영웅 칸 바로 위에 좌우 대칭으로 선다.
void drawCastleGauges(const Layout& l){
    const float s=l.scale;const int top=l.arenaBottom+l.plateH+(int)(4*s),w=DX/2-(int)(32*s);
    portraitStat({(int)(24*s),top,w,l.plateH},3,castleHp(true),castleMax,false);
    portraitStat({DX/2+(int)(8*s),top,w,l.plateH},3,castleHp(false),castleMax,true);
}
enum Step{Idle,Pulling,Spinning,Dragging,Pressing,Attacking};
Step step=Idle;
ChoiceKind selectedAction=ChoiceSpin;
// Finish a vulnerable target first; otherwise mix growth with the stronger attack.
ChoiceKind chooseAction(long long attack,long long shell,long long hp,long long guard,bool canAttack,bool canSpin,unsigned roll){
    const long long cannonDamage=std::max(0LL,shell-guard/2);
    const long long attackDamage=canAttack?std::max(0LL,attack-guard):0;
    if(cannonDamage>=hp&&hp>0)return ChoiceCannon;
    if(attackDamage>=hp&&hp>0)return ChoiceAttack;
    if(canSpin&&roll<45)return ChoiceSpin;
    if(!canAttack)return ChoiceCannon;
    const bool cannonStronger=cannonDamage>=attackDamage;
    return roll%100<(cannonStronger?75u:25u)?ChoiceCannon:ChoiceAttack;
}
//끌기 연출
int dragFrom=-1,dragTx=0,dragTy=0,dragFrame=0;
float dragX0=0,dragY0=0,dragX1=0,dragY1=0;
//손
bool handVisible=false;float handX=0,handY=0;
float boardArrival=-1.f;
void beginBoardArrival(){if(boardArrival<0)boardArrival=MergeCastleTransition::CoverEnd;}
bool boardArriving(){return boardArrival>=0&&boardArrival<MergeCastleTransition::Duration;}
bool expanded=false;
Box panelBox={0,0,0,0};
bool busy(){return phase==1||phase==3||phase==4;}
bool blocked(){return phase!=0;}

//---- 두 런을 맞바꾼다 ----
void swapSides(){
    std::swap(run,foe);std::swap(hero,foeHero);std::swap(stats,foeStats);
    std::swap_ranges(costumeLevels,costumeLevels+GearCount,foeCostumeLevels);
    swapped=!swapped;
    gearTableOverride=swapped?foeGear:nullptr;
    hero.dirX=hero.dirF=swapped?LEFT:RIGHT;foeHero.dirX=foeHero.dirF=swapped?RIGHT:LEFT;
    updateHeroCostume(false);
    rememberReelSymbols();
    heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
    enemyHealthDisplay=MergeCombat::AnimatedValue();enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
    picked=finger=-1;
}
//---- 성주 다이애나 (표본) ----
//
//성 번호에 맞춰 장비를 만들어 입힌다. 총은 번호가 35까지라 성마다 3씩,
//나머지 부위는 8까지라 둘에 하나씩 오른다. 단은 성 번호의 두 배 + 10.
void dressFoe(){
    //몸은 cmf 가 고른다(requestHeroAction 과 같다). type 만 바꾸면 로빈 몸에 총을 든다.
    foeHero=hero;foeHero.type=foeHero.cmf=DIANA;
    if(cmfLoaded[DIANA]!=DIANA)CmfRead(DIANA,DIANA);
    static const int slots[GearCount]={EQUIP_WEAPON,EQUIP_ARMOR,EQUIP_BOOTS,EQUIP_HELM,EQUIP_GLOVE,EQUIP_PANTS};
    static const int types[GearCount]={ITEM_SWORD,ITEM_ARMOR,ITEM_GREAVES,ITEM_HELM,ITEM_GUNTLET,ITEM_KILT};
    const int lv=10+castle*2,grade=castle>=6?GRADE_RARE:GRADE_NORMAL;
    for(int g=0;g<GearCount;++g){
        const int type=types[g]+1;
        //총 번호는 성마다 2씩(10성 = 20번). 30번대 총은 그림이 사람보다 커서 표본으로 맞지 않다.
        const int detail=g==0?std::min(34,castle*2+2):std::min(7,castle/2+2);
        for(int l=0;l<MaxLevel;++l)
            MakeItem(&foeEquipment[g][l],type,lv,grade,MergeTrees::GearDetail(Sword+g,detail,l+1),0);
        //성주도 맨몸으로 시작해 판의 블록대로 입는다(updateHeroCostume). 수치는 끼고 있는 총 기준.
        std::memset(&foeHero.equip[slots[g]],0,sizeof(ITEM));foeHero.equip[slots[g]].type=EMPTY;foeHero.equipImg[slots[g]]=0;
    }
    //표본 상대의 수치는 나와 같다. 총 그림만 성 단계를 따른다.
    foeStats=stats;
    for(int g=0;g<GearCount;++g)foeCostumeLevels[g]=0;
}
void reset(){
    foe=Run();phase=0;swapped=false;timer=turnNo=spinsDone=0;foeDamage=0;step=Idle;actedThisTurn=false;
    dragFrom=-1;dragFrame=0;handVisible=expanded=false;boardArrival=-1.f;
}
//한 런의 방어막: 기본 방어 + 판 위 갑옷 블록 몫. 맞는 쪽이 턴 시작 때 치는 쪽의
//run.enemyGuard 로 건너간다(step 이 피해를 여기서 먼저 깎는다).
long long guardOf(const Run& r,const Stats& st){
    long long guard=r.baseArmor;
    for(const Block& b:r.board)if(DefensiveGear(b.family))guard+=r.armorOf(b,st);
    return guard;
}
void begin(){
    siegeActive=false;siegeHullStage=-1;
    MergeRouletteBegin(false);
    if(!active)return;
    run.field=FieldBattle::State();   //공성전은 성 대 성이다. 거리 눈금을 쓰지 않는다.
    reset();
    //상대 성은 내 성과 같은 단계다. 더 센 성이면 포 배율 차이로 첫 상대 턴에 판이 끝난다.
    castle=std::max(0,std::min(18,run.stage));
    siegeActive=true;siegeHullStage=castle;refRows=run.shape.height;
    //성문에서 나오는 연출은 공성전에 없다. 다 나온 것으로 두지 않으면 히어로가 숨고 입력이 계속 막힌다.
    resetCastleSorties(true);
    //표본 상대는 다른 지역을 가고 있다고 본다(성 번호에서 한 바퀴 뒤). 실데이터가 오면 그 값.
    region=(castle+5)%STAGEBG_REGION_CNT;
    dressFoe();
    //상대 판은 내 판과 같은 크기다(상대 성이 내 성과 같은 단계). 실제 상대 데이터가 오면 loadFoe().
    foe.roster=&roster;foe.rng=review?987654321u:((unsigned)MC_knlCurrentTimeStamp()*2654435761u)|1;
    foe.stage=castle;foe.setBattleShape(castle,ProgressionGridLevel());   //두 판의 칸 수와 모양이 같다
    refRows=std::max(run.shape.height,foe.shape.height);
    foe.start(pool,treeWeights);
    //리뷰: 상대의 첫 차례에 끌어 합치기가 반드시 나오게 같은 블록을 하나 더 놓는다.
    if(review&&!foe.board.empty()){foe.tray.push_back(foe.board.front());foe.autoPlace(0);}
    //양쪽 성 체력은 같다 - 시작 판의 공격(둘 중 센 쪽)에서 뽑아 공격이 여러 번 오간다.
    //히어로의 실제 체력을 쓰면 판 하나의 공격이 체력의 수십 배라 첫 턴에 끝난다.
    //기본 방어는 그 공격의 1/5. 판 위 갑옷 블록 몫은 guardOf 가 따로 더한다.
    //내 체력(run.lives)이 내 성, run.enemyHp 가 상대 성. 맞바꾸면 반대가 된다.
    //이기려면 상대의 성까지 무너뜨려야 하므로 체력은 영웅 몫(공격의 10배)에 성 몫을 더한 값이다.
    //성 몫은 눈금 전투의 성문처럼 방어 시설이 키운다.
    const long long hit=std::max(std::max(1LL,(long long)stats.weapon*Run::HeroGearPct/100),
        std::max((long long)run.preview(stats),(long long)foe.preview(foeStats)));
    const long long heroPart=hit*BalancePacing::SiegeHeroHitBudget,castlePart=heroPart*(100+CastleTeamBonus(2))/100;
    const long long pool=heroPart+castlePart,foeArmor=hit/BalancePacing::SiegeGuardDivisor;
    heroMax=heroPart;castleMax=castlePart;
    foeStats.heroHealth=pool;foeStats.heroArmor=foeArmor;
    stats.heroHealth=pool;stats.heroArmor=foeArmor;
    run.setVitals(pool,foeArmor);run.lives=run.maxLives;run.guard=run.guardMax;
    run.enemyHp=run.enemyMax=pool;run.enemyAttack=0;
    foe.setVitals(pool,foeArmor);foe.lives=pool;foe.enemyHp=foe.enemyMax=run.maxLives;foe.enemyAttack=0;
    run.enemyGuard=run.enemyGuardMax=guardOf(foe,foeStats);
    heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
    enemyHealthDisplay=MergeCombat::AnimatedValue();enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
    turnNo=1;phase=4;   //내 시작 뽑기가 끝나면 상대 것을 보여 준다
    message="";messageTime=0;bannerAge=1000;
}
//---- 상대의 손 ----
bool findMerge(int& from,int& tx,int& ty){
    for(int i=0;i<(int)run.board.size();++i)for(int j=0;j<(int)run.board.size();++j){
        if(i==j||!run.mergeable(run.board[j],run.board[i]))continue;
        Run trial=run;trial.roster=&roster;
        if(trial.place(false,i,run.board[j].x,run.board[j].y)){from=i;tx=run.board[j].x;ty=run.board[j].y;return true;}
    }
    return false;
}
void handTo(const Box& b){handVisible=true;handX=b.x+b.w*.5f;handY=b.y-b.h*.5f;}
//번개는 턴마다 가득 찬다. 한 판에 다섯 번만 누를 수 있으면 승부가 나기 전에 멈춘다.
void refillTurnEnergy(){run.battleEnergy=Run::BattleEnergyMax;heartDisplay=run.battleEnergy;refillPending=false;refillElapsed=-1.f;}
//---- 턴 넘기기 ----
//
//하트 하나가 행동 하나다. 돌리기든 공격이든 하단 버튼을 한 번 누르면 턴이
//넘어간다. 합성(끌기)은 공짜라 제 턴 안에서 얼마든지 한다.
void startFoeTurn(){
    foe.lives=run.enemyHp;   //상대 성 체력을 상대 런에도 맞춰 둔다
    const long long myGuard=guardOf(run,stats);
    swapSides();phase=1;step=Idle;actedThisTurn=false;timer=0;run.spins=std::max(1,run.spins);
    expanded=false;
    refillTurnEnergy();
    run.enemyGuard=run.enemyGuardMax=myGuard;   //이제 치는 쪽은 상대, 맞는 쪽은 나
    message="";messageTime=0;showTurn(false);
}
//상대 턴이 끝났다(공격했으면 damage, 돌렸으면 0). 내 성 체력은 (맞바꾼) run.enemyHp 에 있다.
void endFoeTurn(long long damage){
    foeDamage=damage;
    const long long myPool=run.enemyHp;
    swapSides();
    run.lives=myPool;phase=0;++turnNo;step=Idle;handVisible=false;timer=0;
    refillTurnEnergy();
    run.enemyGuard=run.enemyGuardMax=guardOf(foe,foeStats);   //상대가 제 턴에 갑옷을 바꿨을 수 있다
    heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
    if(run.lives<=0){run.lives=0;run.lost=true;}
    message="";messageTime=0;
    if(!run.lost)showTurn(true);
}
//내 돌리기 결과가 판에 다 앉았다(착지 비행 끝, 또는 트레이를 손으로 다 놓음) - 턴을 넘긴다.
void afterMySpin(){
    if(!siegeActive||swapped||phase!=0||!run.tray.empty()||run.lost)return;
    startFoeTurn();
}
//---- 공격이 끝났다(tick 의 finish 뒤). 누구 공격인지는 swapped 가 안다 ----
void afterAttack(bool killed){
    if(!swapped){
        foe.lives=run.enemyHp;
        if(killed){phase=2;timer=0;message="";messageTime=0;run.spins=0;run.tray.clear();PlayMusic(M_POWERUP);return;}
        startFoeTurn();
        return;
    }
    spinsDone=0;
    endFoeTurn(run.damageDone);
}
//---- 매 프레임. 틱을 막지 않는다(릴·착지·공격은 틱이 돌린다) ----
bool advance(float dt){
    if(boardArrival>=0)boardArrival=std::min(MergeCastleTransition::Duration,boardArrival+dt);
    if(swapped)beginBoardArrival();
    if(phase==1&&boardArriving())return true;
    ++timer;++bannerAge;markFallen();
    if(phase==4){if(!introActive()){swapSides();introElapsed=0.f;phase=3;showTurn(false);}return false;}
    if(phase==3){if(!introActive()){swapSides();phase=0;showTurn(true);}return false;}
    if(phase!=1)return false;
    const Layout l=layout();
    switch(step){
    case Idle:{
        if(spinFlying()||animation>0||run.attacking)return false;
        int from,tx,ty;
        //사람처럼: 먼저 합칠 수 있는 것을 다 합치고(공짜), 하단 버튼을 한 번 누르고, 턴을 넘긴다.
        if(findMerge(from,tx,ty)){
            dragFrom=from;dragTx=tx;dragTy=ty;dragFrame=0;
            const Box a=blockBox(run.board[from],l);
            dragX0=a.x+a.w*.5f;dragY0=a.y-a.h*.5f;
            Block target=run.board[from];target.x=tx;target.y=ty;
            const Box b=blockBox(target,l);
            dragX1=b.x+b.w*.5f;dragY1=b.y-b.h*.5f;
            step=Dragging;
        }
        else if(actedThisTurn){endFoeTurn(0);}
        else {
            selectedAction=chooseAction(run.preview(stats),cannonShell(),run.enemyHp,run.enemyGuard,
                !run.board.empty()&&run.boardResolved(),run.canSpin(),run.random(100));
            if(review&&turnNo==1&&run.canSpin())selectedAction=ChoiceSpin;   //리뷰: 상대의 첫 차례는 돌리기
            handTo(selectedAction==ChoiceSpin?l.spin:selectedAction==ChoiceCannon?l.cannon:l.attack);
            timer=0;step=selectedAction==ChoiceSpin?Pulling:Pressing;
        }
        return false;}
    case Pulling:
        if(timer>=18){
            run.spin();rememberReelSymbols();gearStartAngle=gearAngle;animation=REEL_SPIN_FRAMES;
            ++spinsDone;actedThisTurn=true;handVisible=false;step=Spinning;
        }
        return false;
    case Spinning:
        if(animation>0||spinFlying())return false;
        //자리가 없어 착지 못 한 결과는 상대도 어쩔 수 없다 - 버린다.
        if(!run.tray.empty()){run.tray.clear();}
        step=Idle;return false;
    case Dragging:{
        ++dragFrame;
        const float t=std::min(1.f,dragFrame/36.f),e=1.f-std::pow(1.f-t,3.f);
        pointerX=dragX0+(dragX1-dragX0)*e;pointerY=dragY0+(dragY1-dragY0)*e;
        handVisible=true;handX=pointerX;handY=pointerY;
        if(dragFrame<8){picked=-1;return false;}              //집기 전 잠깐
        picked=dragFrom;pickedTray=false;pickCellX=pickCellY=0;
        if(dragFrame>=44){
            picked=-1;
            if(run.place(false,dragFrom,dragTx,dragTy))observeDeckMerge();
            dragFrom=-1;handVisible=false;step=Idle;
        }
        return false;}
    case Pressing:
        if(timer>=18){
            handVisible=false;
            const bool fired=selectedAction==ChoiceCannon?run.fireCannon(stats,cannonShell()):run.attack(stats);
            if(fired){actedThisTurn=true;action=CombatAction();enemyTurn=EnemyTurn();animation=1;message="";messageTime=0;step=Attacking;}
            else endFoeTurn(0);
        }
        return false;
    case Attacking:
        return false;   //tick 이 공격을 돌리고 끝나면 afterAttack 을 부른다
    }
    return false;
}
//상대 판 터치: 작은 판을 누르면 펼치고, 펼친 상태에서는 아무 데나 누르면 닫는다.
bool tapPanel(float x,float y){
    if(topBoardPanel())return false;   //붙박이 판은 늘 보이니 펼칠 것이 없다
    if(expanded){expanded=false;return true;}
    if(panelBox.has(x,y)){expanded=true;boardArrival=MergeCastleTransition::CoverEnd;return true;}
    return false;
}
//---- 그리기 ----
//몬스터 자리의 사람. 평소엔 성주, 맞바꾼 동안엔 내 히어로가 여기 선다.
//
//치지 않는 편도 판의 동료가 제 영웅 뒤에 그대로 서 있다(차례에 따라 사라지지 않는다).
void drawGuardCrew(int ex,int ey,float z,int dir){
    const float s=DX/640.f;
    std::vector<int> crew;for(const auto& b:foe.board)if(b.family<Roles&&b.crew>=0&&b.crew<64)crew.push_back(b.crew);
    const int n=(int)crew.size(),behind=dir==RIGHT?-1:1;if(!n)return;
    const float gap=MergeCombat::DeckGap*s,room=(behind<0?ex-30*s:DX-30*s-ex)-gap;
    const float step=n>1?std::min(gap,std::max(0.f,room)/(n-1)):gap;
    for(int k=n-1;k>=0;--k){
        const int npc=crewData[crew[k]*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
        if(cmf<0||cmf>=MAXCMF)continue;
        if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
        const int x=ex+behind*(int)(gap+k*step),idle=crewIdleMotion(crew[k],ticks/6+k*3);
        drawDeckShadow(cmf,x,ey,z);
        DrawCmfDetail(cmf,idle>=0?idle:crewPos[npc*5],x,ey,dir,z,0,false);
    }
}
void drawFoe(const Layout& l,int ex,int ey){
    const float s=l.scale;
    const float z=siegeActorZoom();
    markFallen();
    //DrawPlayer 의 dirF 는 몸만 돌리고 무기 그림은 객체의 dirX/dirF 를 본다 - 둘 다 맞춘다.
    foeHero.dirX=foeHero.dirF=swapped?RIGHT:LEFT;
    //다이애나의 쉬는 동작은 16장이 매 틱 바뀌어 떨려 보인다. 반 속도로 돌린다.
    const int motion=heroNeutralMotion(foeHero,2),direction=swapped?RIGHT:LEFT;
    drawGuardCrew(ex,ey,z,direction);
    const bool defenderMine=swapped,fallen=down(defenderMine);
    if(!fallen){
        DrawPlayer(&foeHero,motion,ex,ey,direction,z,0,false,true);
        const auto body=heroTorsoPoint(foeHero,motion,ex,ey,direction,z);
        enemyBodyX=(int)body.x;enemyBodyY=(int)body.y;
    }else{
        drawFallen(ex,ey);
        //영웅이 쓰러진 뒤의 공격은 성을 친다. 내 성은 화면 밖이라 쓰러진 자리로 받는다.
        if(!defenderMine){const Box hull=portraitCastleBox(l);enemyBodyX=std::min(DX-(int)(60*s),hull.x+(int)(70*s));enemyBodyY=ey+(int)(110*s);}
        else{enemyBodyX=ex;enemyBodyY=ey+(int)(40*s);}
    }
    enemyBodyKnown=true;
    //머리와 피해 숫자 위. 발밑은 아래 수치 칸과 겹친다. 차례 알림이 지나가는 동안은 겹치므로 숨긴다.
    if(bannerAge>=BannerEnd)label(swapped?"내 히어로":"상대 성주",ex,ey+(int)(158*s),.46f,0xFFD0D0);
}
void drawBoardAt(const Run& r,int bx,int by,int cell){
    const ITEM* keep=gearTableOverride;
    gearTableOverride=swapped?nullptr:foeGear;   //foe 변수에 든 쪽의 장비 라인
    //상대의 판은 붉은 칸이다. 블록은 아군 판과 같은 카드(등급 테두리·그림·별)로 놓는다.
    const bool tint=enemyBoardTint;enemyBoardTint=!swapped;   //foe 변수에는 지금 치지 않는 쪽의 런이 있다
    if(!swapped)beginBoardArrival();
    const float clock=swapped?-1.f:boardArrival;const Layout l=layout();
    const int gap=std::max(1,cell/32);int count=0,ordinal=0;
    for(int row=0;row<r.shape.height;++row)for(int col=0;col<r.shape.width;++col)count+=r.shape.contains(col,row);
    for(int row=0;row<r.shape.height;++row)for(int col=0;col<r.shape.width;++col)if(r.shape.contains(col,row)){
        Box tile={bx+col*cell,by-row*cell,cell,cell};float angle=0;
        if(gridArrivalPose(tile,angle,l,ordinal++,count,clock))portraitTile(inset(tile,gap),angle);
    }
    enemyBoardTint=tint;
    for(const Block& b:r.board){
        const float age=clock<0||clock>=MergeCastleTransition::Duration?1.f:clock-gridCardLand(r,b);if(age<0)continue;
        drawBlock(b,gridCardPop({bx+b.x*cell,by-b.y*cell,Wide(b)*cell,Tall(b)*cell},age));
    }
    gearTableOverride=keep;
}
void drawFoeBoard(const Layout& l){
    const float s=l.scale;
    if(topBoardPanel()){
        //긴 화면: 위는 늘 상대의 판, 아래는 늘 내 판이다. 치는 쪽의 판은 본 그리기(l.board)가
        //그 자리에 그리고, 여기서는 위의 틀·이름과 쉬는 쪽의 판을 그린다.
        const int cell=l.cell;   //아래 판과 같은 칸 크기
        const int bw=cell*foe.shape.width,bh=cell*foe.shape.height;
        const int bx=(DX-bw)/2,top=topPanelTop();
        panelBox={bx-(int)(8*s),top+(int)(8*s),bw+(int)(16*s),bh+(int)(58*s)};
        SetAlpha(28);panel(panelBox,0x1E2433,0x61718C);SetAlpha(32);
        const Run& theirs=swapped?run:foe;const Stats& power=swapped?stats:foeStats;
        char text[96];std::snprintf(text,sizeof(text),"상대의 판 · 예상 피해 %lld",(long long)theirs.preview(power));
        boxLabel(text,bx+bw/2,top-bh-(int)(14*s),panelBox.w-(int)(16*s),0xFFE6C0);   //상대 차례의 판 테두리 아래
        if(!swapped){drawBoardAt(foe,bx,top,cell);return;}
        //상대 차례: 아래에는 내 판(foe 변수에 든 쪽)이 그대로 남는다.
        const int mine=PortraitGame::battle(DX,DY,foe.shape.height,foe.shape.width).boardBottom+bh;
        portraitSkin(0,{bx-(int)(8*s),mine+(int)(8*s),bw+(int)(16*s),bh+(int)(16*s)});
        drawBoardAt(foe,bx,mine,cell);
        return;
    }
    //낮은 화면: 아래 판과 같은 크기의 판은 설 자리가 없고, 줄여 놓으면 사람과 수치 칸을 가린다.
    //단추 하나만 두고 누르면 같은 크기로 펼친다. 상대 턴에는 아래 판이 상대의 것이라 단추가 없다
    //(내 판은 내 차례에 늘 아래에 보인다).
    if(swapped){panelBox={0,0,0,0};expanded=false;return;}
    panelBox={DX-(int)(184*s),DY-(int)(58*s),(int)(170*s),(int)(46*s)};
    UiButtonStyle style;style.fill=RaisedButton::Red;
    DrawUiButton(panelBox.x,panelBox.y,panelBox.w,panelBox.h,u8"\uC0C1\uB300 \uD310 \uBCF4\uAE30",0,false,true,style);
}
//펼친 판: 내 판 위에 같은 칸 크기로. 내 블록이 그려진 뒤에 불러야 덮인다(MergeRouletteDraw 끝).
void drawExpanded(const Layout& l){
    if(!expanded||topBoardPanel())return;
    const float s=l.scale;
    const int big=l.cell,gw=big*foe.shape.width,gh=big*foe.shape.height;
    const int gx=(DX-gw)/2,gy=std::max(l.board.y-(l.board.h-gh)/2,l.slot.y+(int)(60*s)+gh);
    SetAlpha(24);MemRect(0,DY,DX,DY,0x000000);SetAlpha(32);   //뒤를 어둡게 눌러 펼친 판만 보이게 한다
    const int pw=std::max(gw+(int)(20*s),(int)(440*s));
    panel({(DX-pw)/2,gy+(int)(44*s),pw,gh+(int)(94*s)},0x1E2433,0xFFC966);
    char text[96];std::snprintf(text,sizeof(text),"%s · %d칸 · 예상 피해 %lld",swapped?"내 판":"상대의 판",foe.shape.width*foe.shape.height,(long long)foe.preview(swapped?stats:foeStats));
    boxLabel(text,DX/2,gy-gh-(int)(10*s),pw-(int)(24*s),0xFFE6C0);
    drawBoardAt(foe,gx,gy,big);
    label("터치하면 닫힙니다",DX/2,gy+(int)(34*s),.46f,0xC9D3E8);
}
//---- 차례 알림 ----
//
//머리글과 상태 줄은 두지 않는다(전장이 좁아진다). 차례가 바뀔 때만 큰 글자가 빠르게 지나간다.
void drawBanner(const Layout& l){
    if(bannerAge>=BannerEnd||phase==2||run.lost)return;
    const float s=l.scale;
    //내 차례는 왼쪽에서 들어와 오른쪽으로, 상대 차례는 반대로 지나간다.
    float slide=0,alpha=1;
    if(bannerAge<BannerIn){const float t=1.f-bannerAge/(float)BannerIn;slide=-t*t;alpha=1.f-t;}
    else if(bannerAge>BannerOut){const float t=(bannerAge-BannerOut)/(float)(BannerEnd-BannerOut);slide=t*t;alpha=1.f-t;}
    const int x=DX/2+(int)(slide*DX*(bannerMine?1.f:-1.f)),y=std::min(DY-(int)(112*s),l.ground+(int)(230*s)),h=(int)(64*s),previous=m_lgrpAlpha;   //일시정지·판 보기 단추 아래
    SetAlpha((int)(22*alpha));mergeRect(0,y,DX,h,0x050B12);
    SetAlpha((int)(32*alpha));
    mergeRect(0,y,DX,std::max(2,(int)(3*s)),bannerMine?0x6FD28A:0xE8453C);
    mergeRect(0,y-h+std::max(2,(int)(3*s)),DX,std::max(2,(int)(3*s)),bannerMine?0x6FD28A:0xE8453C);
    label(bannerMine?"MY TURN":"ENEMY TURN",x,y-(int)(17*s),1.35f,bannerMine?0xFFF2B8:0xFFB4AC);
    SetAlpha(previous);
}
void drawHud(const Layout& l){drawFoeBoard(l);}
//---- 끝 ----
//
//이기거나 지면 공용 팝업 하나로 알리고 로비로 돌아간다. 마지막 타격이 보이도록 잠깐 뒤에 뜬다.
int resultFinger=-1;bool resultPressed=false;
bool resultShown(){return siegeActive&&(phase==2||run.lost)&&timer>=70;}
Box resultButton(){int x,top,w,h;UiDialogButtonRect(0,1,&x,&top,&w,&h);return {x,top,w,h};}
void drawResult(){
    if(!resultShown())return;
    static const char* labels[1]={u8"요새로"};static const int fills[1]={0x196345};
    char body[96];std::snprintf(body,sizeof(body),run.lost?"%d턴 만에 성에서 밀려났습니다.":u8"%d턴 만에 경쟁 요새를 함락시켰습니다.",turnNo);
    ResetRectPoint();
    DrawUiDialog(run.lost?"패배":u8"공성 약탈 성공!",body,"연습 상대 · 보상은 없습니다.",1,labels,nullptr,fills,nullptr);
}
//결과 창이 떠 있는 동안의 입력은 전부 여기서 받는다.
bool resultTouch(int touchPhase,int id,float x,float y){
    if(!siegeActive||!(phase==2||run.lost))return false;
    if(!resultShown())return true;
    if(touchPhase==0){resultFinger=id;resultPressed=resultButton().has(x,y);return true;}
    if(id==resultFinger&&(touchPhase==2||touchPhase==3)){
        const bool go=touchPhase==2&&resultPressed&&resultButton().has(x,y);
        resultFinger=-1;resultPressed=false;
        if(go){PlayMusic(M_BUTTON);leaveBattle(true);}
    }
    return true;
}
//상대의 손. 블록·릴 위에 올라와야 하므로 맨 끝에 그린다(drawExpanded 뒤).
void drawHand(const Layout& l){
    drawBanner(l);
    if(!handVisible)return;
    DrawHandAtTarget((int)handX,(int)handY,ticks/4,1.3f*l.scale);
}
}
