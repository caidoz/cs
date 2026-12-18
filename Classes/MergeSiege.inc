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
// 상대 데이터가 없는 동안은 dressFoe() 가 성 번호로 검사 대장의 표본을 만든다.
// 몬스터의 반격(beginEnemyTurn)은 쓰지 않는다. 세이브하지 않는다.
//==========================================================================
namespace Siege {
long long playerCannonDamage=1,foeCannonDamage=1;
bool defenderPartyVisible[3]={};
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
Block parkedReelSymbols[2][3];
bool parkedReelKnown[2]={false,false};
Box friendlyReelDrawn={0,0,0,0};
int timer=0,turnNo=0,aiSpins=3,spinsDone=0;
bool actedThisTurn=false;   //이번 턴에 하단 버튼을 한 번 눌렀는가 (하트 하나 = 한 번)
bool budgetDecided=false;
long long foeDamage=0;
//차례 알림(drawBanner)의 시계
int bannerAge=1000;bool bannerMine=true;
enum { BannerIn=10, BannerOut=40, BannerEnd=52 };
void showTurn(bool mine){bannerMine=mine;bannerAge=0;}
//---- 영웅과 성 ----
//
//한 편의 체력은 하나의 값(영웅 몫 + 성 몫)이다. 영웅 몫이 먼저 깎이고, 다 깎이면 영웅이 쓰러진 뒤
//성이 맞는다. 성이 0 이면 진다. 쓰러진 영웅의 장비는 쉬고 동료와 포는 계속 친다(눈금 전투와 같다).
long long heroMax=1,castleMax=1,foeHeroMax=1,foeCastleMax=1;
long long sideHp(bool mine){return std::max(0LL,(long long)(mine?(swapped?run.enemyHp:run.lives):(swapped?run.lives:run.enemyHp)));}
long long heroHp(bool mine){return std::max(0LL,sideHp(mine)-(mine?castleMax:foeCastleMax));}
long long castleHp(bool mine){return std::min(mine?castleMax:foeCastleMax,sideHp(mine));}
bool down(bool mine){return heroHp(mine)<=0;}
unsigned fallenHeroes[2]={0,0};
unsigned presentMask(bool mine){unsigned m=1;for(int h=1;h<3;++h)if(combatHeroAvailable(h,mine==swapped))m|=1u<<h;return m;}
unsigned livingMask(bool mine){return SiegeFormation::living(heroHp(mine),mine?heroMax:foeHeroMax,presentMask(mine))&~fallenHeroes[mine?0:1];}
int heroSeat(bool mine,int h){return SiegeFormation::seat(livingMask(mine),h);}
int livingCount(bool mine){return SiegeFormation::count(livingMask(mine));}
int multiplier(){return SiegeFormation::damageMultiplier(turnNo);}
void markFallen(){
 for(bool mine:{true,false})fallenHeroes[mine?0:1]|=presentMask(mine)&~SiegeFormation::living(heroHp(mine),mine?heroMax:foeHeroMax,presentMask(mine));
 run.livingHeroMask=livingMask(!swapped);foe.livingHeroMask=livingMask(swapped);
 run.resting=!run.livingHeroMask;foe.resting=!foe.livingHeroMask;
 run.siegeDamageMultiplier=foe.siegeDamageMultiplier=multiplier();
 if(!(run.livingHeroMask&1))run.guard=0;if(!(foe.livingHeroMask&1))foe.guard=0;
}
void drawFallen(int x,int ground){
    const float s=DX/640.f;const int y=ground+(int)(4*s),n=(int)(8*s);
    mergeRect(x-n/2,y+(int)(42*s),n,(int)(40*s),0xB8C2CC);mergeRect(x-(int)(15*s),y+(int)(32*s),(int)(30*s),n,0xB8C2CC);
    label(u8"쓰러짐",x,y+(int)(66*s),.5f,0xFFC9BE);
}
//두 편의 성 칸. 아래 영웅 칸 바로 위에 좌우 대칭으로 선다.
void drawCastleGauges(const Layout& l){
    const float s=l.scale;const int top=l.arenaBottom+l.plateH+(int)(4*s),w=DX/2-(int)(32*s);
    portraitStat({(int)(24*s),top,w,l.plateH},3,castleHp(true),castleMax,false);
    portraitStat({DX/2+(int)(8*s),top,w,l.plateH},3,castleHp(false),foeCastleMax,true);
}
enum Step{Idle,Reaching,Pulling,Spinning,Dragging,Pressing,Attacking};
Step step=Idle;
ChoiceKind selectedAction=ChoiceSpin;
SiegeOpponent::Mind mind;
float thinkRemaining=0;
int pressFrames=18,dragDuration=44,mergesThisTurn=0,mergeBudget=4;
bool dragTray=false,dragDiscard=false,dragRebuild=false;int rebuildDiscardsThisTurn=0;
void think(){thinkRemaining=mind.between(280,820)/1000.f;}
ChoiceKind chooseAction(){
    const long long incoming=SiegeOpponent::incomingDamage(foe,foeStats,(swapped?playerCannonDamage:foeCannonDamage)*multiplier(),run,stats);
    const auto decision=SiegeOpponent::decide(run,stats,cannonShell(),incoming,mind);
    if(review){char out[180];snprintf(out,sizeof(out),"OBS opponent decision turn=%d style=%d action=%d reason=%s",turnNo,(int)mind.style,(int)decision.action,decision.reason);reviewTrace(out);}
    return decision.action==SiegeOpponent::Grow?ChoiceSpin:decision.action==SiegeOpponent::Cannon?ChoiceCannon:ChoiceAttack;
}
//끌기 연출
int dragFrom=-1,dragTx=0,dragTy=0,dragFrame=0;
float dragX0=0,dragY0=0,dragX1=0,dragY1=0;
//손
bool handVisible=false;float handX=0,handY=0;
float reachFromX=0,reachFromY=0;
constexpr int ReachFrames=16;
SiegeTurnPresentation::State presentation;
bool endingTurn=false;long long pendingEndDamage=0;
SiegeTurnPresentation::Plan panelPlan(){
 if(AdaptiveUi::wideSiege()){
  const auto& shape=swapped?run.shape:foe.shape;
  const auto b=PortraitGame::battle(DX,DY,shape.height,shape.width);
  SiegeTurnPresentation::Plan p;p.actions={24.f,(float)b.actionTop,592.f,(float)b.actionHeight};
  p.reel={(DX-b.slotWidth)*.5f,(float)b.slotTop,(float)b.slotWidth,(float)b.slotHeight};
  p.board={(DX-shape.width*b.cell)*.5f,(float)b.boardTop,(float)(shape.width*b.cell),(float)(shape.height*b.cell)};p.bottom=p.board;p.compact=false;return p;
 }
 // Before the turn swap, this is the opponent's panel, whose paid capacity
 // can differ from the captain's. Never borrow the other side's geometry.
 const auto& shape=AdaptiveUi::enabled()&&!swapped?foe.shape:run.shape;
 const auto b=PortraitGame::battle(DX,DY,std::max(1,refRows),shape.width);
 const int arena=b.boardTop+(int)(54*b.scale);
 return SiegeTurnPresentation::plan(DX,DY,AdaptiveUi::uprightGrid()?shape.height:run.shape.width,AdaptiveUi::uprightGrid()?shape.width:std::max(1,refRows),b.cell,b.boardTop,arena,b.slotWidth,b.slotHeight);
}
float boardArrival=-1.f;
void beginBoardArrival(){if(boardArrival<0)boardArrival=MergeCastleTransition::Duration;}
bool boardArriving(){return boardArrival>=0&&boardArrival<MergeCastleTransition::Duration;}
bool expanded=false;
Box panelBox={0,0,0,0};
bool busy(){return phase==1||phase==3||phase==4;}
bool blocked(){return phase!=0;}

//---- 두 런을 맞바꾼다 ----
void swapSides(){
    const int outgoing=swapped?1:0;
    parkedReelKnown[outgoing]=hasReelSymbols;
    std::copy(reelSymbols,reelSymbols+3,parkedReelSymbols[outgoing]);
    std::swap(run,foe);std::swap(hero,foeHero);std::swap(stats,foeStats);
    std::swap_ranges(costumeLevels,costumeLevels+GearCount,foeCostumeLevels);
    swapped=!swapped;
    gearTableOverride=swapped?foeGear:nullptr;
    hero.dirX=hero.dirF=swapped?LEFT:RIGHT;foeHero.dirX=foeHero.dirF=swapped?RIGHT:LEFT;
    updateHeroCostume(false);
    const int incoming=swapped?1:0;
    if(parkedReelKnown[incoming]){std::copy(parkedReelSymbols[incoming],parkedReelSymbols[incoming]+3,reelSymbols);hasReelSymbols=true;}
    else if(SavedSiege::remote())hasReelSymbols=false;else rememberReelSymbols();
    heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
    enemyHealthDisplay=MergeCombat::AnimatedValue();enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
    picked=finger=-1;
}
//---- 성주 다이애나 (표본) ----
//
//성 번호에 맞춰 장비를 만들어 입힌다. 무기는 번호가 35까지라 성마다 2씩,
//나머지 부위는 8까지라 둘에 하나씩 오른다. 단은 성 번호의 두 배 + 10.
void dressFoe(){
    //양쪽 모두 검사 대장과 해금된 두 합류 히어로를 사용한다.
    foeHero=hero;foeHero.type=foeHero.cmf=ROBIN;
    if(cmfLoaded[ROBIN]!=ROBIN)CmfRead(ROBIN,ROBIN);
    static const int slots[GearCount]={EQUIP_WEAPON,EQUIP_ARMOR,EQUIP_BOOTS,EQUIP_HELM,EQUIP_GLOVE,EQUIP_PANTS};
    static const int types[GearCount]={ITEM_SWORD,ITEM_ARMOR,ITEM_GREAVES,ITEM_HELM,ITEM_GUNTLET,ITEM_KILT};
    const int lv=10+castle*2,grade=castle>=6?GRADE_RARE:GRADE_NORMAL;
    for(int g=0;g<GearCount;++g){
        const int type=types[g]+ROBIN;
        //표본 외형은 성 단계에 따라 오르고 실제 전력은 아래의 대칭 표본을 쓴다.
        const int detail=g==0?std::min(34,castle*2+2):std::min(7,castle/2+2);
        for(int l=0;l<MaxLevel;++l)
            MakeItem(&foeEquipment[g][l],type,lv,grade,MergeTrees::GearDetail(Sword+g,detail,l+1),0);
        //성주도 맨몸으로 시작해 판의 블록대로 입는다(updateHeroCostume).
        std::memset(&foeHero.equip[slots[g]],0,sizeof(ITEM));foeHero.equip[slots[g]].type=EMPTY;foeHero.equipImg[slots[g]]=0;
    }
    //표본 상대의 수치는 나와 같다. 장비 그림만 성 단계를 따른다.
    foeStats=stats;
    for(int g=0;g<GearCount;++g)foeCostumeLevels[g]=0;
}
void reset(){
    budgetDecided=false;fallenHeroes[0]=fallenHeroes[1]=0;
    parkedReelKnown[0]=parkedReelKnown[1]=false;friendlyReelDrawn={0,0,0,0};
    foe=Run();phase=0;swapped=false;timer=turnNo=spinsDone=0;foeDamage=0;step=Idle;actedThisTurn=false;
    dragFrom=-1;dragFrame=0;handVisible=expanded=false;boardArrival=-1.f;
    presentation.reset();endingTurn=false;pendingEndDamage=0;
    mind.begin(1);thinkRemaining=0;mergesThisTurn=0;dragTray=dragDiscard=false;
}
//한 런의 방어막: 기본 방어 + 판 위 갑옷 블록 몫. 맞는 쪽이 턴 시작 때 치는 쪽의
//run.enemyGuard 로 건너간다(step 이 피해를 여기서 먼저 깎는다).
long long guardOf(const Run& r,const Stats& st){
    // Fallen captains already stop their equipment attacks. Their worn/board
    // armor must also stop renewing a shield around the surviving castle.
    // Otherwise two fallen formations can block both cannons forever.
    return SiegeOpponent::equipmentGuard(r,st);
}
void begin(){
    SavedSiege::active=false;SavedSiege::reported=false;
    siegeActive=false;siegeHullStage=-1;
    SetPlayerHero(ROBIN); // Equipment inspection never selects the combat captain.
    {
        struct Preparing {Preparing(){siegePreparing=true;}~Preparing(){siegePreparing=false;}} preparing;
        MergeRouletteBegin(false);
    }
    if(!active)return;
    run.unlimitedActions=true;
    playerCannonDamage=foeCannonDamage=cannonShell(); // Freeze both practice profiles at entry.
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
    foe.unlimitedActions=true;
    if(!review){asyncFormation(run);asyncFormation(foe);run.tray.clear();foe.tray.clear();hasReelSymbols=false;}
    mind.begin(foe.rng^0x9E3779B9u);
    //리뷰: 상대의 첫 차례에 끌어 합치기가 반드시 나오게 같은 블록을 하나 더 놓는다.
    if(review&&!foe.board.empty()){foe.tray.push_back(foe.board.front());foe.autoPlace(0);}
    // The opponent's intro draws these exact opening cards. Seed its parked
    // reel before the first swap, rather than reconstructing anonymous role
    // symbols after the player's intro has already finished.
    parkedReelKnown[1]=review&&foe.board.size()>=3;
    if(parkedReelKnown[1])std::copy(foe.board.begin(),foe.board.begin()+3,parkedReelSymbols[1]);
    // Health comes from each account's own armor, castle and facilities.
    // No opponent power, opening draw, cannon quote or target hit count enters this calculation.
    const auto mine=SiegeVitals::profile(stats.heroHealth,stats.heroArmor,(int)robin.castle,CastleTeamBonus(2));
    const auto theirs=SiegeVitals::profile(foeStats.heroHealth,foeStats.heroArmor,castle,CastleTeamBonus(2));
    heroMax=mine.hero;castleMax=mine.castle;foeHeroMax=theirs.hero;foeCastleMax=theirs.castle;
    run.castleHealth=run.castleHealthMax=foe.castleHealth=foe.castleHealthMax=0;
    run.setVitals(mine.total(),mine.guard);run.lives=run.maxLives;run.guard=run.guardMax;
    foe.setVitals(theirs.total(),theirs.guard);foe.lives=foe.maxLives;
    run.enemyHp=run.enemyMax=theirs.total();run.enemyAttack=0;
    foe.enemyHp=foe.enemyMax=mine.total();foe.enemyAttack=0;
    run.enemyGuard=run.enemyGuardMax=guardOf(foe,foeStats);
    heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
    enemyHealthDisplay=MergeCombat::AnimatedValue();enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
    turnNo=1;phase=4;   //내 시작 뽑기가 끝나면 상대 것을 보여 준다
    message="";messageTime=0;bannerAge=1000;
}
//---- 상대의 손 ----
bool findMerge(int& from,int& tx,int& ty){
    int best=-1000000;bool found=false;
    for(int i=0;i<(int)run.board.size();++i)for(int j=0;j<(int)run.board.size();++j){
        if(i==j||!run.mergeable(run.board[j],run.board[i]))continue;
        // A covered target can pass mergedPreview while place() hits a
        // different topmost card. Quote the exact move the hand will execute.
        Run trial=run;
        if(!trial.place(false,i,run.board[j].x,run.board[j].y,false)||trial.mergeSeq==run.mergeSeq)continue;
        const auto& b=run.board[i];
        const bool defense=DefensiveGear(b.family);
        int score=b.level*12+(b.family==Sword?28:0)+(b.family<Roles?20:0);
        if(defense)score+=run.lives*3<run.maxLives?55:15;
        if(mind.style==SiegeOpponent::Builder)score+=b.level*4;
        if(score>best){best=score;from=i;tx=run.board[j].x;ty=run.board[j].y;found=true;}
    }
    return found;
}
void beginDrag(int from,bool tray,int tx,int ty,bool discard=false){
    dragRebuild=false;
    const auto l=layout();dragFrom=from;dragTray=tray;dragDiscard=discard;dragTx=tx;dragTy=ty;dragFrame=0;dragDuration=mind.between(32,52);
    const auto& b=tray?run.tray[from]:run.board[from];
    const Box a=tray?slotWindow(l.slot,std::min(2,from)):blockBox(b,l);
    Block target=b;target.x=tx;target.y=ty;const Box dest=discard?rouletteTrash(l):blockBox(target,l);
    dragX0=a.x+a.w*.5f;dragY0=a.y-a.h*.5f;dragX1=dest.x+dest.w*.5f;dragY1=dest.y-dest.h*.5f;
    timer=0;step=Dragging;
}
bool arrangePending(){
    if(!run.boardResolved()){int from,tx,ty;if(findMerge(from,tx,ty)){beginDrag(from,false,tx,ty);return true;}}
    for(int i=0;i<(int)run.board.size();++i)if(!run.fits(run.board[i],i)){
        for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){Block b=run.board[i];b.x=x;b.y=y;if(run.fits(b,i)){beginDrag(i,false,x,y);return true;}}
        beginDrag(i,false,0,0,true);return true;
    }
    if(!run.tray.empty()){
        for(int j=0;j<(int)run.board.size();++j){Run trial=run;if(trial.place(true,0,run.board[j].x,run.board[j].y,false)&&trial.mergeSeq!=run.mergeSeq){beginDrag(0,true,run.board[j].x,run.board[j].y);return true;}}
        for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){Block b=run.tray[0];b.x=x;b.y=y;if(run.fits(b)){beginDrag(0,true,x,y);return true;}}
        beginDrag(0,true,0,0,true);return true;
    }
    return false;
}
void handTo(const Box& b){handVisible=true;handX=b.x+b.w*.5f;handY=b.y-b.h*.5f;}
Box actionBox(int kind){
    const auto p=panelPlan();
    const auto row=swapped&&phase!=3?presentation.actions(p,DY):p.actions;
    const float gap=(int)(12*DX/640.f),w=(row.w-2*gap)/3;
    const int index=AdaptiveUi::wideSiege()?(kind==ChoiceCannon?2:kind==ChoiceAttack?1:0):(kind==ChoiceCannon?0:kind==ChoiceAttack?1:2);
    return {(int)std::lround(row.x+index*(w+gap)),(int)std::lround(row.y),(int)std::lround(w),(int)std::lround(row.h)};
}
void drawActions(){
    if(AdaptiveUi::wideSiege())return; // Each persistent side owns its bottom action row.
    const auto p=panelPlan();
    if(!swapped&&p.compact)return;
    if(swapped&&presentation.stage==SiegeTurnPresentation::Hidden&&phase!=3)return;
    const bool ready=swapped&&phase==1&&presentation.stage==SiegeTurnPresentation::Planning&&!actedThisTurn&&
        !run.attacking&&animation==0&&!spinFlying();
    for(int kind:{ChoiceCannon,ChoiceAttack,ChoiceSpin}){
        const bool legal=kind==ChoiceSpin?run.canSpin():run.boardResolved()&&(kind==ChoiceCannon||!run.board.empty());
        const bool pressed=ready&&handVisible&&kind==selectedAction&&(step==Pulling||step==Pressing)&&timer>=pressFrames/2;
        choice(actionBox(kind),kind,ready&&legal,pressed);
    }
}
// Each side owns five paid actions for the whole duel; presentation never refills them.
void syncTurnEnergy(){heartDisplay=run.battleEnergy;refillPending=false;refillElapsed=-1.f;}
bool settleBudget(){
    if(swapped)return false;
    const auto verdict=SiegeVitals::budget(run.lives,run.maxLives,run.enemyHp,run.enemyMax,run.battleEnergy,foe.battleEnergy);
    if(verdict==SiegeVitals::Ongoing)return false;
    budgetDecided=false;
    phase=2;timer=0;handVisible=false;run.lost=verdict==SiegeVitals::DefenderWin;
    return true;
}
//---- 턴 넘기기 ----
//
//하트 하나가 행동 하나다. 돌리기든 공격이든 하단 버튼을 한 번 누르면 턴이
//넘어간다. 합성(끌기)은 공짜라 제 턴 안에서 얼마든지 한다.
void startFoeTurn(){
    rebuildDiscardsThisTurn=0;dragRebuild=false;
    foe.lives=run.enemyHp;markFallen();   //상대 성 체력을 상대 런에도 맞춰 둔다
    if(!foe.hasBattleEnergy()){
        if(!settleBudget()){run.enemyGuard=run.enemyGuardMax=guardOf(foe,foeStats);syncTurnEnergy();showTurn(true);}
        return;
    }
    const long long myGuard=guardOf(run,stats);
    swapSides();phase=1;step=Idle;actedThisTurn=false;timer=0;
    handVisible=false;handX=handY=0;
    expanded=false;presentation.begin(panelPlan().compact);endingTurn=false;
    mergesThisTurn=0;mergeBudget=mind.between(2,5);think();
    syncTurnEnergy();
    run.enemyGuard=run.enemyGuardMax=myGuard;   //이제 치는 쪽은 상대, 맞는 쪽은 나
    message="";messageTime=0;showTurn(false);
}
//상대 턴이 끝났다(공격했으면 damage, 돌렸으면 0). 내 성 체력은 (맞바꾼) run.enemyHp 에 있다.
void endFoeTurn(long long damage){
    foeDamage=damage;
    const long long myPool=run.enemyHp;
    swapSides();
    run.lives=myPool;markFallen();phase=0;++turnNo;step=Idle;handVisible=false;timer=0;
    syncTurnEnergy();
    run.enemyGuard=run.enemyGuardMax=guardOf(foe,foeStats);   //상대가 제 턴에 갑옷을 바꿨을 수 있다
    heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
    if(run.lives<=0){run.lives=0;run.lost=true;}
    if(!run.lost&&settleBudget())return;
    message="";messageTime=0;
    if(!run.lost)showTurn(true);
}
//내 돌리기 결과가 판에 다 앉았다(착지 비행 끝, 또는 트레이를 손으로 다 놓음) - 턴을 넘긴다.
void afterMySpin(){
    if(!siegeActive||swapped||phase!=0||!run.tray.empty()||run.lost)return;
    startFoeTurn();
}
//---- 공격이 끝났다(tick 의 finish 뒤). 누구 공격인지는 swapped 가 안다 ----
void requestEndFoeTurn(long long damage){
    pendingEndDamage=damage;endingTurn=true;handVisible=false;presentation.leave();
    if(presentation.stage==SiegeTurnPresentation::Hidden){endingTurn=false;endFoeTurn(damage);}
}
void afterAttack(bool killed){
    if(!swapped){
        foe.lives=run.enemyHp;
        if(killed){phase=2;timer=0;message="";messageTime=0;run.spins=0;run.tray.clear();PlayMusic(M_POWERUP);return;}
        startFoeTurn();
        return;
    }
    spinsDone=0;
    requestEndFoeTurn(run.damageDone);
}
//---- 매 프레임. 틱을 막지 않는다(릴·착지·공격은 틱이 돌린다) ----
bool advance(float dt){
    presentation.advance(dt);
    if(endingTurn){
        if(presentation.stage==SiegeTurnPresentation::Hidden){endingTurn=false;endFoeTurn(pendingEndDamage);}
        return true;
    }
    if(phase==1&&(presentation.arriving()||presentation.stage==SiegeTurnPresentation::Clearing))return true;
    if(boardArrival>=0)boardArrival=std::min(MergeCastleTransition::Duration,boardArrival+dt);
    if(swapped)beginBoardArrival();
    if(phase==1&&boardArriving())return true;
    ++timer;++bannerAge;markFallen();
    if(phase==4){if(!introActive()){swapSides();introElapsed=0.f;phase=3;showTurn(false);}return false;}
    if(phase==3){if(!introActive()){swapSides();phase=0;showTurn(true);}return false;}
    if(phase==0&&!run.hasBattleEnergy()&&!run.attacking&&!spinFlying()&&!pendingPass){startFoeTurn();return true;}
    if(phase!=1)return false;
    const Layout l=layout();
    switch(step){
    case Idle:{
        if(spinFlying()||animation>0||run.attacking)return false;
        if(!run.hasBattleEnergy()&&!actedThisTurn){requestEndFoeTurn(0);return true;}
        thinkRemaining-=std::min(.1f,std::max(0.f,dt));if(thinkRemaining>0)return false;
        if(arrangePending())return false;
        int from,tx,ty;
        //처치 기회를 먼저 보고, 제한된 합성 판단 뒤 버튼 행동 한 번으로 턴을 넘긴다.
        const bool finish=SiegeOpponent::forecast(run,stats,cannonShell(),false).lethal||SiegeOpponent::forecast(run,stats,cannonShell(),true).lethal;
        if(!finish&&mergesThisTurn<mergeBudget&&findMerge(from,tx,ty)){
            beginDrag(from,false,tx,ty);++mergesThisTurn;
        }
        else if(actedThisTurn){requestEndFoeTurn(0);}
        else {
            const int replace=mind.consecutiveGrowth<2&&mind.growthActions<3?SiegeOpponent::makeRoomForGrowth(run,stats,cannonShell(),SiegeOpponent::incomingDamage(foe,foeStats,playerCannonDamage,run,stats)):-1;
            if(replace>=0){beginDrag(replace,false,0,0,true);dragRebuild=true;return false;}
            selectedAction=chooseAction();
            if(review&&getenv("CS_MERGE_SIEGE_REVIEW")&&!getenv("CS_FOE_PENDING_REVIEW")&&!getenv("CS_FOE_OVERLAP_MERGE_REVIEW")&&turnNo==1&&run.canSpin())selectedAction=ChoiceSpin;   //일반 장면 리뷰만 첫 돌리기를 고정한다
            if(handX==0&&handY==0){handX=l.board.x+l.board.w*.5f;handY=l.board.y-l.board.h*.35f;}
            reachFromX=handX;reachFromY=handY;handVisible=true;
            pressFrames=mind.between(12,26);timer=0;step=Reaching;
        }
        return false;}
    case Reaching:{
        const Box target=actionBox(selectedAction);
        const float t=std::min(1.f,timer/(float)ReachFrames),e=1-std::pow(1-t,3.f);
        handX=reachFromX+(target.x+target.w*.5f-reachFromX)*e;
        handY=reachFromY+(target.y-target.h*.5f-reachFromY)*e;
        if(timer>=ReachFrames){
            handTo(target);timer=0;step=selectedAction==ChoiceSpin?Pulling:Pressing;
            if(review){char out[160];snprintf(out,sizeof(out),"OBS opponent button reached action=%d target=%d,%d,%d,%d hand=%.1f,%.1f",(int)selectedAction,target.x,target.y,target.w,target.h,handX,handY);reviewTrace(out);}
        }
        return false;}
    case Pulling:
        handTo(actionBox(selectedAction));
        if(timer>=pressFrames){
            run.spin();rememberReelSymbols();gearStartAngle=gearAngle;animation=REEL_SPIN_FRAMES;
            mind.remember(SiegeOpponent::Grow);run.spendBattleEnergy();
            if(review){char out[128];snprintf(out,sizeof(out),"OBS opponent executed turn=%d action=grow energy=%d",turnNo,run.battleEnergy);reviewTrace(out);}
            ++spinsDone;actedThisTurn=true;handVisible=false;step=Spinning;
        }
        return false;
    case Spinning:
        if(animation>0||spinFlying())return false;
        //남은 결과는 다음 판단에서 실제 이동/합성/한 장 폐기로 처리한다.
        step=Idle;think();return false;
    case Dragging:{
        ++dragFrame;
        const float t=std::min(1.f,dragFrame/(dragDuration-8.f)),e=1.f-std::pow(1.f-t,3.f);
        pointerX=dragX0+(dragX1-dragX0)*e;pointerY=dragY0+(dragY1-dragY0)*e;
        handVisible=true;handX=pointerX;handY=pointerY;
        if(dragFrame<8){picked=-1;return false;}              //집기 전 잠깐
        picked=dragFrom;pickedTray=dragTray;pickCellX=pickCellY=0;
        if(dragFrame>=dragDuration){
            picked=-1;
            const int before=run.mergeSeq;
            if(dragDiscard){
                const auto& source=dragTray?run.tray:run.board;
                if(dragFrom>=0&&dragFrom<(int)source.size()){
                    const Block discarded=source[dragFrom];
                    if(run.discard(dragTray,dragFrom)){
                        if(dragRebuild)++rebuildDiscardsThisTurn;
                        beginDiscardFeedback(discarded,pointerX,pointerY);
                        if(review)reviewTrace("OBS opponent visibly discards one blocked card");
                    }
                }
            }
            else if(run.place(dragTray,dragFrom,dragTx,dragTy,false)&&run.mergeSeq!=before)observeDeckMerge();
            dragFrom=-1;handVisible=false;step=Idle;think();
        }
        return false;}
    case Pressing:
        if(presentation.stage==SiegeTurnPresentation::Planning)handTo(actionBox(selectedAction));
        if(timer>=pressFrames){
            handVisible=false;presentation.attack();
            if(!presentation.attackReady())return true;
            const bool fired=selectedAction==ChoiceCannon?run.fireCannon(stats,cannonShell()):run.attack(stats);
            if(fired){run.spendBattleEnergy();mind.remember(selectedAction==ChoiceCannon?SiegeOpponent::Cannon:SiegeOpponent::Attack);
                if(review){char out[128];snprintf(out,sizeof(out),"OBS opponent executed turn=%d action=%s energy=%d",turnNo,selectedAction==ChoiceCannon?"cannon":"attack",run.battleEnergy);reviewTrace(out);}
                actedThisTurn=true;action=CombatAction();enemyTurn=EnemyTurn();animation=1;message="";messageTime=0;step=Attacking;}
            else requestEndFoeTurn(0);
        }
        return false;
    case Attacking:
        return false;   //tick 이 공격을 돌리고 끝나면 afterAttack 을 부른다
    }
    return false;
}
//상대 판 터치: 작은 판을 누르면 펼치고, 펼친 상태에서는 아무 데나 누르면 닫는다.
bool tapPanel(float x,float y){(void)x;(void)y;return false;}

//---- 그리기 ----
//몬스터 자리의 사람. 평소엔 성주, 맞바꾼 동안엔 내 히어로가 여기 선다.
//
//치지 않는 편도 판의 동료가 제 영웅 뒤에 그대로 서 있다(차례에 따라 사라지지 않는다).
void drawGuardCrew(int ex,int ey,float z,int dir){
    const float s=DX/640.f;
    std::vector<int> crew;for(int i=0;i<(int)foe.board.size();++i){const auto& b=foe.board[i];if(b.family>=0&&b.family<Roles&&b.crew>=0&&b.crew<64)crew.push_back(i);}
    const int n=(int)crew.size();if(!n)return;
    for(int k=n-1;k>=0;--k){
        const auto& block=foe.board[crew[k]];
        const int npc=crewData[block.crew*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
        if(cmf<0||cmf>=MAXCMF)continue;
        if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
        const auto pos=MergeCombat::formationPosition(block.x,block.y,Wide(block),Tall(block),foe.shape.width,foe.shape.height,
            DX,ex,ey,s,dir==RIGHT?1:-1,livingCount(swapped)-1);
        const int x=(int)pos.x,y=(int)pos.y,idle=crewIdleMotion(block.crew,ticks+k*18);
        drawDeckShadow(cmf,x,y,z);
        DrawCmfDetail(cmf,idle>=0?idle:crewPos[npc*5],x,y,dir,z,0,false);
    }
}
void drawFoe(const Layout& l,int ex,int ey){
    const float s=l.scale;
    const float z=siegeActorZoom();
    markFallen();
    //DrawPlayer 의 dirF 는 몸만 돌리고 무기 그림은 객체의 dirX/dirF 를 본다 - 둘 다 맞춘다.
    foeHero.dirX=foeHero.dirF=swapped?RIGHT:LEFT;
    //다이애나의 쉬는 동작은 16장이 매 틱 바뀌어 떨려 보인다. 반 속도로 돌린다.
    const int motion=heroStatusMotion(foeHero,heroNeutralMotion(foeHero),false),direction=swapped?RIGHT:LEFT;
    drawGuardCrew(ex,ey,z,direction);
    const bool defenderMine=swapped;const unsigned alive=livingMask(defenderMine);const bool fallen=!(alive&1);
    std::fill(defenderPartyVisible,defenderPartyVisible+3,false);
    if(sideHp(defenderMine)>0){
        for(int h=2;h>=1;--h)if(alive&(1u<<h)){
            OBJECT member=foeHero;member.type=member.cmf=h;
            std::memcpy(member.equip,combatHeroEquipment(h,true),sizeof(member.equip));
            for(int e=0;e<TOTALEQUIP;++e)member.equipImg[e]=member.equip[e].type==EMPTY?0:member.equip[e].detail+1;
            if(cmfLoaded[h]!=h)CmfRead(h,h);
            const int x=ex+(direction==RIGHT?-1:1)*(int)(MergeCombat::HeroRearSpacing*heroSeat(defenderMine,h)*s);
            const int idle=GetHeroNeutralMotion(h,ticks);
            DrawPlayer(&member,idle>=0?idle:0,x,ey,direction,z,0,false,true);
            defenderPartyVisible[h]=true;
            if(h==SiegeFormation::front(alive)){
                const auto body=heroTorsoPoint(member,idle>=0?idle:0,x,ey,direction,z);
                enemyBodyX=(int)body.x;enemyBodyY=(int)body.y;
                enemyStatusHeadX=x;enemyStatusHeadY=ey+BattleStatusHeadOffset(member,idle>=0?idle:0,z);
            }
        }
    }
    drawDownedHero(foeHero,fallen,defenderMine?0:1,ex,ey,direction,z);
    if(!fallen){
        const int oldGray=grayScale;if(foeHero.debuf[SLOW]>0)grayScale=32;
        DrawPlayer(&foeHero,motion,ex,ey,direction,z,0,false,true);
        grayScale=oldGray;
        defenderPartyVisible[ROBIN]=true;
        const auto body=heroTorsoPoint(foeHero,motion,ex,ey,direction,z);
        enemyBodyX=(int)body.x;enemyBodyY=(int)body.y;
        enemyStatusHeadX=ex;enemyStatusHeadY=ey+BattleStatusHeadOffset(foeHero,motion,z);
    }else if(!alive){
        drawFallen(ex,ey);
        //영웅이 쓰러진 뒤의 공격은 성을 친다. 내 성은 화면 밖이라 쓰러진 자리로 받는다.
        if(!defenderMine){const Box hull=portraitCastleBox(l);enemyBodyX=std::min(DX-(int)(60*s),hull.x+(int)(70*s));enemyBodyY=ey+(int)(110*s);}
        else{const Box hull=portraitCastleBox(l);enemyBodyX=DX-std::min(DX-(int)(60*s),hull.x+(int)(70*s));enemyBodyY=ey+(int)(110*s);}
    }
    enemyBodyKnown=true;
    //머리와 피해 숫자 위. 발밑은 아래 수치 칸과 겹친다. 차례 알림이 지나가는 동안은 겹치므로 숨긴다.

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
        const auto pose=CombatGridProjection::display(AdaptiveUi::uprightGrid(),r.shape.width,col,row,1,1);
        Box tile={bx+pose.x*cell,by-pose.y*cell,cell,cell};float angle=0;
        if(gridArrivalPose(tile,angle,l,ordinal++,count,clock))portraitTile(inset(tile,gap),angle);
    }
    enemyBoardTint=tint;
    for(const Block& b:r.board){
        const float age=clock<0||clock>=MergeCastleTransition::Duration?1.f:clock-gridCardLand(r,b);if(age<0)continue;
        const auto pose=CombatGridProjection::display(AdaptiveUi::uprightGrid(),r.shape.width,b.x,b.y,Wide(b),Tall(b));
        drawBlock(b,gridCardPop({bx+pose.x*cell,by-pose.y*cell,pose.w*cell,pose.h*cell},age),false,&r);
    }
    gearTableOverride=keep;
}
void drawIdleSideReel(const Box& box,bool enemy){
    const bool wasEnemy=drawingEnemyReel,wasFriendly=drawingFriendlyReel;
    drawingEnemyReel=enemy;drawingFriendlyReel=!enemy;drawSlotFrame(box);
    const ITEM* keep=gearTableOverride;gearTableOverride=enemy?foeGear:nullptr;
    const int side=enemy?1:0;
    for(int i=0;i<3;++i){const Box window=slotWindow(box,i);SetSectionClip(window.x,window.y,window.w,window.h,false);
        if(SavedSiege::active&&!parkedReelKnown[side]){UnSectionClip(false);continue;}
        const Block b=parkedReelKnown[side]?parkedReelSymbols[side][i]:foe.tray.empty()?(i<(int)foe.board.size()?foe.board[i]:Block()):foe.tray[std::min(i,(int)foe.tray.size()-1)];
        if(b.family>=0)icon(b.family,window,1.f,true,b.level,b.crew,0,&b);UnSectionClip(false);
    }
    gearTableOverride=keep;slotRim(box);drawingEnemyReel=wasEnemy;drawingFriendlyReel=wasFriendly;
}
void drawFriendlyReel(){
    if(AdaptiveUi::wideSiege())return;
    if(!swapped)return;
    const auto own=PortraitGame::battle(DX,DY,foe.shape.height,foe.shape.width);
    const Box reel={(DX-own.slotWidth)/2,own.slotTop,own.slotWidth,own.slotHeight};
    drawIdleSideReel(reel,false);friendlyReelDrawn=reel;
}
void drawFoeBoard(const Layout& l){
    if(AdaptiveUi::wideSiege()){
        AdaptiveUi::SiegeSideScope side(!swapped);
        const auto own=PortraitGame::battle(DX,DY,foe.shape.height,foe.shape.width);
        const int bw=own.cell*foe.shape.width,bh=own.cell*foe.shape.height,bx=(DX-bw)/2;
        const Box reel={(DX-own.slotWidth)/2,own.slotTop,own.slotWidth,own.slotHeight};
        drawIdleSideReel(reel,!swapped);
        portraitSkin(0,{bx-8,own.boardTop+8,bw+16,bh+16});drawBoardAt(foe,bx,own.boardTop,own.cell);
        Box cannon=l.cannon,attack=l.attack,spin=l.spin;
        cannon.x=DX-cannon.x-cannon.w;attack.x=DX-attack.x-attack.w;spin.x=DX-spin.x-spin.w;
        choice(cannon,ChoiceCannon,false);choice(attack,ChoiceAttack,false);choice(spin,ChoiceSpin,false);
        const int keep=heartDisplay,spent=spentHeart;const float blink=heartBlink;
        heartDisplay=foe.battleEnergy;spentHeart=-1;heartBlink=0;drawPortraitEnergy(l);
        heartDisplay=keep;spentHeart=spent;heartBlink=blink;
        return;
    }
    friendlyReelDrawn={0,0,0,0};
    panelBox={0,0,0,0};expanded=false;
    const auto p=panelPlan();
    if(!swapped){
        if(p.compact)return;
        const Box reel={(int)p.reel.x,(int)p.reel.y,(int)p.reel.w,(int)p.reel.h};
        drawIdleSideReel(reel,true);
        portraitSkin(0,{(int)p.board.x-8,(int)p.board.y+8,(int)p.board.w+16,(int)p.board.h+16});
        drawBoardAt(foe,(int)p.board.x,(int)p.board.y,l.cell);return;
    }
    {
        const auto own=PortraitGame::battle(DX,DY,foe.shape.height,foe.shape.width);
        // Keep the player's stopped reel and formation in their own position.
        // The opponent board is drawn afterward and covers the friendly board
        // only while physically using that same lower position for combat.
        const int bw=l.cell*(AdaptiveUi::uprightGrid()?foe.shape.height:foe.shape.width),bh=l.cell*(AdaptiveUi::uprightGrid()?foe.shape.width:foe.shape.height),bx=(DX-bw)/2,top=own.boardTop;
        portraitSkin(0,{bx-8,top+8,bw+16,bh+16});drawBoardAt(foe,bx,top,l.cell);
    }
}
void drawExpanded(const Layout& l){(void)l;}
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
void drawHud(const Layout& l){
 drawFoeBoard(l);
 if(multiplier()>1){
  const float s=l.scale;char text[96];
  std::snprintf(text,sizeof(text),u8"%d\ud134 \u00b7 \ud53c\ud574 %d\ubc30",turnNo,multiplier());
  const int y=std::min(DY-(int)(150*s),l.ground+(int)(180*s));
  const bool pulse=(turnNo-1)%5==0&&bannerAge<BannerEnd;
  if(pulse){const int w=(int)((210+30*std::sin(bannerAge*.15f))*s);mergeRect(DX/2-w/2,y+24*s,w,44*s,0x722C22);}
  label(text,DX/2,y,1.f,pulse?0xFFF0B0:0xFFB287);
 }
}
void drawProfiles(const Layout& l){
    if(AdaptiveUi::wideSiege()){
        for(int side=0;side<2;++side){
            AdaptiveUi::SiegeSideScope pane(side!=0);
            const int top=DY-8;
            DrawRenewalPanel(24,top,592,44,side?0x351E25:0x172C37,side?0xB54D54:0x526875);
            DrawUserProfile(side?(SavedSiege::active?SavedSiege::picture:std::string()):SocialAuth::profilePicture,
                side?(SavedSiege::active?SavedSiege::name:std::string(u8"연습 상대")):robin.nickname,
                side?572:24,top,44,side?36:76,top,480,44,UiTextSizeZoom(PixelTextStyle::Small));
        }
        return;
    }
    const float s=l.scale;
    const int size=(int)(44*s),gap=(int)(8*s);
    for(int side=0;side<2;++side){
        const auto row=SiegeTurnPresentation::profile(DX,DY,side);
        const int x=(int)row.x,top=(int)row.y,w=(int)row.w;
        DrawRenewalPanel(x,top,w,size,0x172C37,0x526875);
        DrawUserProfile(side?(SavedSiege::active?SavedSiege::picture:std::string()):SocialAuth::profilePicture,
            side?(SavedSiege::active?SavedSiege::name:std::string(u8"\uc5f0\uc2b5 \uc0c1\ub300")):robin.nickname,
            x,top,size,x+size+gap,top,w-size-gap,size,UiTextSizeZoom(PixelTextStyle::Small));
    }
}
//---- 끝 ----
//
//이기거나 지면 공용 팝업 하나로 알리고 로비로 돌아간다. 마지막 타격이 보이도록 잠깐 뒤에 뜬다.
int resultFinger=-1;bool resultPressed=false;
bool resultShown(){return siegeActive&&(phase==2||run.lost)&&timer>=70;}
Box resultButton(int index=0){int x,top,w,h;UiDialogButtonRect(index,std::max(1,AsyncSiege::damageCardCount()),&x,&top,&w,&h);return {x,top,w,h};}
void drawResult(){
    if(!resultShown())return;
    if(SavedSiege::active&&!SavedSiege::reported){AsyncSiege::finish(run.lost?"loss":"win");SavedSiege::reported=true;}
      if(SavedSiege::active&&AsyncSiege::damageCardCount()>0){
       static const char* cards[3]={u8"카드 1",u8"카드 2",u8"카드 3"};
       DrawUiDialog(u8"상대 구조물 파손",u8"뒤집힌 카드 한 장을 골라 구조물을 파손합니다.",AsyncSiege::notice.c_str(),AsyncSiege::damageCardCount(),cards,nullptr,nullptr,nullptr);return;
      }
    static const char* labels[1]={u8"요새로"};static const int fills[1]={0x196345};
    char body[96];std::snprintf(body,sizeof(body),run.lost?"%d턴 만에 성에서 밀려났습니다.":u8"%d턴 만에 경쟁 요새를 함락시켰습니다.",turnNo);
    ResetRectPoint();
      DrawUiDialog(run.lost?"패배":u8"공성전 승리!",body,SavedSiege::active?(AsyncSiege::settlementPending()?u8"서버에서 전투 결과를 정산하고 있습니다.":AsyncSiege::notice.c_str()):u8"연습 상대 · 보상은 없습니다.",1,labels,nullptr,fills,nullptr);
}
//결과 창이 떠 있는 동안의 입력은 전부 여기서 받는다.
bool resultTouch(int touchPhase,int id,float x,float y){
    if(!siegeActive||!(phase==2||run.lost))return false;
    if(!resultShown())return true;
      if(SavedSiege::active&&(AsyncSiege::settlementPending()||AsyncSiege::busy))return true;
      if(SavedSiege::active&&AsyncSiege::damageCardCount()>0){
       static int card=-1;
       if(touchPhase==0){resultFinger=id;card=-1;for(int n=0;n<AsyncSiege::damageCardCount();++n)if(resultButton(n).has(x,y))card=n;}
       if(id==resultFinger&&(touchPhase==2||touchPhase==3)){const int chosen=card;card=resultFinger=-1;if(touchPhase==2&&chosen>=0&&resultButton(chosen).has(x,y))AsyncSiege::chooseDamage(chosen);}return true;
      }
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

// The gameplay, flight origins and drag planner all consume this same pose.
bool topBoardPanel(){return !Siege::panelPlan().compact;}
void siegeOpponentLayout(Layout& l){
 if(AdaptiveUi::wideSiege())return;
 const auto p=Siege::panelPlan();
 const auto reel=Siege::phase==3?p.reel:Siege::presentation.reel(p,DY);
 const auto board=Siege::phase==3?p.board:Siege::presentation.board(p,DY);
 l.slot={(int)std::lround(reel.x),(int)std::lround(reel.y),(int)reel.w,(int)reel.h};
 l.board={(int)std::lround(board.x),(int)std::lround(board.y),(int)board.w,(int)board.h};
 l.lever=originalSlotCogBox(l.slot,1);
}
