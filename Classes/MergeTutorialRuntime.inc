//---- 합성 전투판 튜토리얼 (docs/기획_튜토리얼_합성.md) ----
//
//Func_MergeRoulette.cpp 가 MergeRouletteTouch 바로 앞에서 포함한다. 상태기는 CastleTutorialModel.h,
//마스크·손·안내 카드·저장은 CastleTutorialRuntime.inc 다. 여기는 전투판이 아는 것만 둔다:
//  어디를 밝히고 무어라 말할지(focus·caption) · 무슨 터치를 막을지(earlyTouch·gate) ·
//  두 마리의 체력과 첫 룰렛 고정(fixture) · 로비 힌트 · 리뷰 운전.
namespace MergeTutorial {
using namespace CastleTutorial;
inline bool live(){return CastleTutorialLive()&&!defenseOn()&&!siegeActive&&gCastleTutorialStep>Welcome&&gCastleTutorialStep<Done;}
inline bool inBattle(){return live()&&active;}
inline int step(){return gCastleTutorialStep;}
inline bool opening(){return inBattle()&&(run.hasEncounterPlan()?run.campaignStage==0:run.stage==0)&&!run.field.active&&!(gCastleTutorialHints&HintCrewReward);}
inline bool recap(){return (gCastleTutorialHints&HintSebastianRecap)!=0;}
inline bool animating(){return combatHudEntry>=0||automaticMerge.active()||entering()||introActive()||startEventActive()||spinFlying()||deckArriving()||waveTransition.active()||refillPending||refillElapsed>=0.f||animation!=0||run.attacking;}
//판이 막혔다: 결과가 트레이에 남았거나 블록이 겹쳐 있다. 어느 단계든 먼저 풀게 한다.
inline bool stuck(){return inBattle()&&!run.lost&&!animating()&&(!run.tray.empty()||!run.boardResolved());}
inline bool settled(){return !animating()&&!pendingPass&&run.tray.empty()&&run.boardResolved();}
inline bool actionAt(float x,float y){const auto l=layout();return l.attack.has(x,y)||l.cannon.has(x,y)||l.spin.has(x,y)||l.lever.has(x,y);}
int explainedStep=-1;
inline bool actionsExplained(){const int lesson=Lesson(step())?Lesson(step()):100+step();if(CastleTutorialReadable())explainedStep=lesson;return GuidedStep(step())&&explainedStep==lesson;}
inline void put(int r[4],const Box& b){r[0]=b.x;r[1]=b.y;r[2]=b.w;r[3]=b.h;}
inline Box energyBox(const Layout& l){const float s=l.scale;return {l.heart.x-(int)(36*s),l.heart.y+(int)(6*s),l.heart.w+(int)(40*s),l.heart.h+(int)(12*s)};}
Box lastAllyPlate={0,0,0,0},lastWaveHeader={0,0,0,0};
bool dragFocus=false;
//---- 끌어서 합칠 두 블록 ----
//
//검을 먼저 찾는다(첫 룰렛이 검 한 자루를 짝으로 준다). 모델에 실제로 합쳐 보아 되는 짝만 준다.
inline bool mergePair(int* from,int* to){
    if(automaticMergesEnabled()||!run.tray.empty())return false;
    for(int pass=0;pass<2;++pass)
        for(int i=(int)run.board.size()-1;i>=0;--i)for(int j=0;j<(int)run.board.size();++j){
            if(i==j||(pass==0&&run.board[i].family!=Sword)||!run.mergeable(run.board[i],run.board[j]))continue;
            if(step()==CrewMerge&&run.board[i].family>=Roles)continue;
            Run trial=run;
            if(!trial.place(false,i,run.board[j].x,run.board[j].y,false)||trial.mergeSeq==run.mergeSeq)continue;
            if(from)*from=i;
            if(to)*to=j;
            return true;
        }
    return false;
}
//---- 어디를 밝힐지 ----
int revealedCrew();
int focus(int rects[2][4]){
    dragFocus=false;
    if(!live())return 0;
    if(!SupplyScene::open&&!GuidedStep(step()))return 0;
    if(SupplyScene::open){
        if(SupplyScene::entryArriving())return 0;
        Box from,to;if(SupplyScene::tutorialFocus(from,to)){put(rects[0],from);put(rects[1],to);dragFocus=true;return 2;}
        for(const auto& target:SupplyScene::targets)if(target.command==2){put(rects[0],target.box);return 1;}
        return 0;
    }
    const Layout l=layout();
    if(!active){
        if(drawHandle!=MD_LOBBY||popUpCnt>0||LoadoutOpen()||lobbyDepartureAge>=0||titleLobbyClock>=0||RewardPopup::open())return 0;
        if(resumePromptOpen){if(step()<=Depart&&!recap())return 0;put(rects[0],resumeChoiceBox(1));return 1;}
        if(step()!=Depart)return 0;
        put(rects[0],entryChoiceOpen?entryChoiceBox(1):lobbyStart(l));return 1;
    }
    if(RewardPopup::open()||quitPromptOpen||run.lost||animating())return 0;
    if(stuck()){
        put(rects[0],l.board);
        if(run.tray.empty())return 1;
        put(rects[1],l.slot);return 2;
    }
    if(pendingPass)return 0;
    switch(step()){
    // Focus only the action to press. The wide energy bar creates a circular
    // spotlight that also exposes the reel above it; energy has its own step.
    case Spin:put(rects[0],l.spin);return 1;
    case Counter:if(lastAllyPlate.w<=0)return 0;put(rects[0],lastAllyPlate);return 1;
    case Merge:{
        int a=-1,b=-1;if(picked>=0)return 0;
        if(!mergePair(&a,&b)){put(rects[0],l.spin);return 1;}
        put(rects[0],blockBox(run.board[a],l));put(rects[1],blockBox(run.board[b],l));dragFocus=true;return 2;}
    case Attack:put(rects[0],l.attack);return 1;
    case Energy:put(rects[0],energyBox(l));return 1;
    case Cannon:put(rects[0],l.cannon);return 1;
    case CrewSupply:put(rects[0],l.spin);return 1;
    case CrewMerge:{int a=-1,b=-1;if(picked>=0)return 0;if(!mergePair(&a,&b)){put(rects[0],l.spin);return 1;}put(rects[0],blockBox(run.board[a],l));put(rects[1],blockBox(run.board[b],l));dragFocus=true;return 2;}
    case CrewSkill:{
        if(picked>=0)return 0;
        const int crew=revealedCrew();
        for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family>=0&&run.board[i].family<Roles&&run.board[i].crew==crew){
            const auto plan=CrewStrategyTutorial::weaponPlacement(run,stats,i);
            if(plan.source>=0&&plan.ready){put(rects[0],l.attack);return 1;}
            put(rects[0],blockBox(run.board[i],l));
            if(plan.source<0)return 1;
            Block target=run.board[i];target.x=plan.x;target.y=plan.y;
            put(rects[1],blockBox(target,l));dragFocus=true;return 2;
        }
        return 0;}
    case Goal:return 0; // Learned controls remain free through the third enemy.
    default:return 0;
    }
}
//---- 무어라 말할지 ----
//
//한 줄은 20자 안. 한 단계에 두 줄까지.
struct Words {const char* title;const char* text;};
const Words LobbyStartWords={u8"보급품 준비",u8"「전투 시작」에서\n이번에 실을 보급품을 준비하세요."};
const Words EntryWords={u8"보급품 적재",u8"다음 화면에서 보급품을 고릅니다.\n준비 완료 후 출정합니다."};
const Words FreeEntryWords={u8"보급품 적재",u8"이번 연습은 입장 비용이 없습니다.\n전투에서는 행동마다 번개를 씁니다."};
const Words SupplyReadyWords={u8"편성 준비 완료",u8"기본 무기는 이미 실려 있습니다.\n「세팅 완료」를 눌러 출정하세요."};
const Words SupplyExtraWords={u8"보급품 편성",u8"보유한 보급품을 추가해도 됩니다.\n「세팅 완료」를 눌러 출정하세요."};
const Words SupplyGearWords={u8"장비 적재",u8"장갑을 위쪽 전투 덱으로\n끌어 올려놓으세요."};
const Words SupplyCrewWords={u8"동료 적재",u8"동료도 전투 덱의 빈칸으로\n끌어 올려놓으세요."};
const Words SupplyLoadedWords={u8"편성 준비 완료",u8"장비를 직접 실었습니다.\n「세팅 완료」를 눌러 출정하세요."};
const Words ResumeWords={u8"이어하기",u8"진행 중인 연습이 있습니다.\n「이어하기」를 눌러 계속하세요."};
const Words StuckWords={u8"정리",u8"블록을 빈칸으로 옮겨 주십시오."};
const Words NeedPairWords={u8"합성 준비",u8"같은 블록이 필요합니다.\n룰렛을 한 번 더 돌려 주십시오."};
const Words StepWords[Done]={
    {"",""},{"",""},
    {u8"보급 + 합성",u8"보급받은 같은 장비를 겹치면\n더 높은 성급으로 합성됩니다."},
    {u8"반격",u8"행동하면 몬스터가 반격합니다.\n방어막 다음에 체력이 닳습니다."},
    {u8"보급 + 합성",u8"보급받은 같은 장비를 겹치면\n더 높은 성급으로 합성됩니다."},
    {u8"공격",u8"공격을 누르면 몬스터를 공격합니다.\n전투 덱의 블록이 출격합니다."},
    {u8"번개 충전",u8"처치하면 번개가 5칸으로 충전됩니다.\n처치 못 하고 모두 쓰면 게임오버!"},
    {u8"포격",u8"대포를 누르면 성의 대포를 발사합니다.\n발사에는 번개 1칸이 듭니다."},
    {u8"다시 보급하기",u8"보급을 누르면 룰렛을 돌립니다.\n전투에서 쓸 장비와 동료를 받습니다."},
    {u8"동료 합성",u8"같은 역할과 성급끼리 겹치세요.\n합성하면 더 강한 동료가 됩니다."},
    {u8"히어로 스킬",u8"히어로의 스킬을 사용하게 해줍니다.\n연결된 무기가 공격할 때 발동합니다."},
    {u8"첫 고비를 넘겼어요",u8"몬스터를 물리쳤습니다.\n필요한 물자가 든 상자를 여세요."},
};
int revealedCrew(){
    const auto present=[](int crew){if(crew<0||crew>=gTotalCrew)return false;for(const auto& b:run.board)if(b.family>=0&&b.family<Roles&&b.crew==crew)return true;return false;};
    if(hasReelSymbols)for(const auto& b:reelSymbols)if(b.family>=0&&b.family<Roles&&present(b.crew))return b.crew;
    if(present(run.mergeResult.crew))return run.mergeResult.crew;
    for(const auto& b:run.board)if(b.family>=0&&b.family<Roles&&present(b.crew))return b.crew;
    return -1;
}
bool caption(const char** title,const char** text){
    if(!live())return false;
    if(!SupplyScene::open&&!GuidedStep(step()))return false;
    const Words* words=nullptr;
    if(SupplyScene::open)words=SupplyScene::tutorialStock?(SupplyScene::tutorialNext()==SupplyScene::TutorialGear?&SupplyGearWords:SupplyScene::tutorialNext()==SupplyScene::TutorialCrew?&SupplyCrewWords:&SupplyLoadedWords):SupplyScene::hasLoadableStock()?&SupplyExtraWords:&SupplyReadyWords;
    else if(!active){
        if(resumePromptOpen)words=&ResumeWords;
        else if(step()==Depart)words=!entryChoiceOpen?&LobbyStartWords:MergeExpedition::affordable(robin.heart)?&EntryWords:&FreeEntryWords;
    }else if(stuck())words=&StuckWords;
    else if(step()==Merge&&settled()&&!mergePair(nullptr,nullptr))words=&NeedPairWords;
    else if(step()==CrewMerge||step()==CrewSkill){
        if(!settled())return false;const int crew=revealedCrew();if(crew<0)return false;
        const char* name=textId[TEXT_MONSTERNAME_START+crewData[crew*CREWDATASIZE+CREWDATA_TYPE]];
        const unsigned char* last=(const unsigned char*)name;for(const unsigned char* p=last;*p;++p)if((*p&0xC0)!=0x80)last=p;
        const unsigned code=last[0]>=0xE0&&last[0]<=0xEF&&last[1]&&last[2]?((last[0]&15)<<12)|((last[1]&63)<<6)|(last[2]&63):0;
        const char* particle=code>=0xAC00&&code<=0xD7A3&&(code-0xAC00)%28?u8"이":u8"가";
        static char heading[256];std::snprintf(heading,sizeof(heading),u8"%s%s 나왔네요!",name,particle);
        const bool caller=stats.crew[crew].heroSkill;
        *title=heading;*text=step()==CrewMerge?
            (caller?u8"히어로의 스킬을 사용하게 해줍니다.\n같은 동료를 겹쳐 합성해 보세요.":u8"동료의 직접 공격으로 적을 때립니다.\n같은 동료를 겹쳐 합성해 보세요."):
            u8"동료를 무기 옆에 붙이고 공격해 보세요.\n연결선이 생기면 무기 공격에 스킬이 발동합니다.";return true;
    }
    else if(step()>Depart)words=&StepWords[step()];
    if(!words)return false;
    *title=words->title;*text=words->text;return true;
}
//---- 무슨 터치를 막을지 ----
//
//카메라 끌기보다 먼저 받는 것: 「건너뛰기」와 읽는 단계의 "누르면 계속".
int heldFinger=-1;bool heldSkip=false;
inline bool onSkip(float x,float y){int r[4]={};return CastleTutorialSkipBox(r)&&Box{r[0],r[1],r[2],r[3]}.has(x,y);}
bool earlyTouch(int phase,int id,float x,float y){
    if(heldFinger>=0&&id==heldFinger){
        if(phase==2||phase==3){
            if(phase==2&&heldSkip&&onSkip(x,y)){CastleTutorialCommand(TOUCH_FUNC_TUTORIAL_SKIP);PlayMusic(M_BUTTON);}
            heldFinger=-1;heldSkip=false;
        }
        return true;
    }
    if(phase!=0||!inBattle()||quitPromptOpen||RewardPopup::open()||run.lost||layout().exit.has(x,y))return false;
    if(Skippable(step(),recap())&&onSkip(x,y)){heldFinger=id;heldSkip=true;return true;}
    if(actionAt(x,y)&&actionsExplained())return false;
    if(Observing(step(),recap())&&!stuck()){
        heldFinger=id;heldSkip=false;
        if(!animating()&&CastleTutorialReadable()){PlayMusic(M_BUTTON);CastleTutorialEvent(Observed);}
        return true;
    }
    return false;
}
//조작 단계는 그 단계의 네모 안에서 시작한 터치만 통과한다. true 를 돌려주면 이 터치는 여기서 끝이다.
//나가기(exit)는 부르는 쪽이 먼저 처리해 두었다.
bool gate(int phase,float x,float y){
    if(phase!=0||!inBattle()||RewardPopup::open()||quitPromptOpen||run.lost)return false;   //이미 시작한 드래그는 그대로 간다
    const Layout l=layout();
    if(actionAt(x,y)&&actionsExplained())return false; // Ordinary combat eligibility still applies below the guide.
    if(step()!=Goal&&!CastleTutorialReadable())return true;
    if(stuck())return !l.board.has(x,y)&&!l.slot.has(x,y);
    switch(step()){
    case Spin:return !l.spin.has(x,y)&&!l.lever.has(x,y);
    case CrewSupply:return !l.spin.has(x,y)&&!l.lever.has(x,y);
    case CrewMerge:{int a=-1,b=-1;if(!mergePair(&a,&b))return true;return !blockBox(run.board[a],l).has(x,y)&&!blockBox(run.board[b],l).has(x,y);}
    case CrewSkill:return !l.attack.has(x,y)&&!l.board.has(x,y);
    case Merge:{
        int a=-1,b=-1;if(!mergePair(&a,&b))return !l.spin.has(x,y)&&!l.lever.has(x,y);
        return !blockBox(run.board[a],l).has(x,y)&&!blockBox(run.board[b],l).has(x,y);}
    case Attack:return !l.attack.has(x,y);
    case Cannon:return !l.cannon.has(x,y);
    default:return false;
    }
}
//배우는 동안에는 버리지 못한다. 판이 막혔을 때는 버려서 풀 수 있다.
inline bool trashLocked(){return inBattle()&&(step()<=Merge||step()==CrewMerge||step()==CrewSkill)&&!stuck();}
//---- 픽스처 ----
//
//첫 몬스터: 전투를 시작할 때 낮춰 두고, 공격 직전에 판의 예상 피해 × 70% 를 넘지 않게 한다(공격 한 번에 죽는다).
//첫 룰렛: 트레이 한 칸을 판의 검과 같은 것으로 바꿔 끌어 합칠 짝이 반드시 생긴다.
//둘째 몬스터: 체력 = 대포 한 발 × 80% (대포 한 번에 죽는다).
//어느 쪽도 실제 체력보다 크게 잡지 않는다.
inline void setEnemy(long long hp){run.enemyHp=run.enemyMax=hp;enemyHealthDisplay.set(hp);enemyHealthDisplay.advance(1);}
inline long long firstHealth(){return std::max(1LL,std::min(waveHp(run.stage,run.wave),run.preview(stats)*70/100));}
inline long long secondHealth(){return std::max(1LL,std::min(waveHp(run.stage,run.wave),cannonShell()*80/100));}
inline void capEnemy(long long cap){if(run.enemyHp>cap){run.enemyHp=cap;enemyHealthDisplay.set(cap);enemyHealthDisplay.advance(1);}}
void onStepEntered(){if(!recap()&&inBattle()&&step()==Spin&&run.wave==0&&!run.attacking)setEnemy(firstHealth());}
void beforeSpin(){
 const bool earlyNormal=active&&!siegeActive&&!defenseOn()&&!run.field.active&&run.stage==0&&run.wave<CompletionWave&&!CrewFeatureUnlocked();
 if(!opening()&&!earlyNormal)return;
 // A resumed early lesson may contain companions from the old reel setup.
 // Remove only sortie cards; permanent inventory and presets stay untouched.
 if(run.wave<CompletionWave){
  const auto crew=[](const Block& b){return b.family>=0&&b.family<Roles;};
  run.board.erase(std::remove_if(run.board.begin(),run.board.end(),crew),run.board.end());
  run.tray.erase(std::remove_if(run.tray.begin(),run.tray.end(),crew),run.tray.end());
 }
 for(int i=0;i<3;++i)if(run.families[i]<Roles)run.families[i]=i==0?Sword:i==1?Armor:Boots;
}
void beforeAttack(){if(inBattle()&&step()==Attack)capEnemy(firstHealth());}
void afterAttack(){
 // Only a newly queued, correctly linked teaching skill finishes the first boss.
 // Keep native order/contacts, paid journals and all already-running actions.
 if(opening()&&run.wave==CompletionWave&&(step()==CrewSkill||step()==Goal))
  TutorialBossSkill::commit(run,CREW_GRANDFA);
}   //Applied only after a real attack input.
void beforeCannon(){if(inBattle()&&step()==Cannon&&run.wave==1)capEnemy(secondHealth());}
void monsterSpawned(){
 if(!recap()&&inBattle()&&step()==Cannon&&run.wave==1)setEnemy(secondHealth());
 if(opening()&&run.wave==CompletionWave&&step()==Goal){
  bool caller=false;for(const auto* cards:{&run.board,&run.tray})for(const auto& b:*cards)caller|=b.family<Roles&&b.crew==CREW_GRANDFA;
  CastleTutorialLoadSaved(Version,caller?CrewSkill:CrewSupply,gCastleTutorialHints);save();
 }
}
void afterSpin(){
    if(opening())beforeSpin();
    bool hasCaller=false;for(const auto* cards:{&run.board,&run.tray})for(const auto& card:*cards)
        if(card.family>=0&&card.family<Roles&&card.crew==CREW_GRANDFA)hasCaller=true;
    if(opening()&&run.wave==CompletionWave&&(step()==Goal||step()==CrewSupply)&&!hasCaller&&!run.tray.empty()){
        Block ally;ally.family=MergeTrees::Role(CREW_GRANDFA);ally.crew=CREW_GRANDFA;ally.level=1;ally.x=ally.y=-1;
        run.tray[0]=ally;run.crewCooldown[CREW_GRANDFA]=0;return;
    }
    if(inBattle()&&!opening()&&step()==CrewSupply&&run.tray.size()>=2){
        // Battle-only teaching cards; no ownership grant or permanent drop-rate change.
        Block ally;ally.family=MergeTrees::Role(CREW_UNCLE);ally.crew=CREW_UNCLE;ally.level=1;ally.x=ally.y=-1;
        run.tray[0]=run.tray[1]=ally;return;
    }
    if(!inBattle()||(step()!=Spin&&step()!=Merge)||run.tray.empty())return;
    int pick=-1;
    for(int pass=0;pass<2&&pick<0;++pass)for(int k=0;k<(int)run.board.size();++k){
        const Block& b=run.board[k];
        if(!run.canGrow(b.family,b.level)||(pass==0&&(b.family!=Sword||b.level!=1)))continue;
        pick=k;break;
    }
    if(pick<0)return;
    Block t=run.board[pick];t.x=t.y=-1;t.rot=false;run.tray[0]=t;
}
void unlockFixture(){   //건너뛰기: 그 자리 몬스터 체력을 실제 값으로
    if(recap()||!active||siegeActive||defenseOn())return;
    const long long hp=waveHp(run.stage,run.wave);
    if(run.enemyMax!=hp){setEnemy(hp);save();}
}
//---- 로비 힌트: 처음 쓸 수 있게 된 순간 한 번 ----
//
//한 로비 체류에 하나. 8초 보이거나 아무 데나 누르면 걷힌다. 입력은 막지 않는다.
int visitHint=0;   //0 아직 없음 · -1 이번 체류에는 끝 · 그 밖은 보이는 중인 CastleTutorial::Hint
std::chrono::steady_clock::time_point hintSince;
bool hintInfo(int hint,const Layout& l,Box& target,const char*& text){
    const Box nav=lobbyBottomNav();
    if(hint==HintVault){target=CastleVault::box();text=u8"요새의 보급품을 챙겨 주세요";return CastleIncomeNow()>0;}
    if(hint==HintExpedition){target=lobbyModeBox(l,1);text=u8"「빠른 탐색」은 즉시 전리품을 얻어요";return MergeExpedition::affordable(robin.heart);}
    if(hint==HintEquip){
        target={nav.x+nav.w/5,nav.y,nav.w/5,nav.h};text=u8"창고의 장비를 끼면 강해져요";
        for(int i=0;i<GetMaxInven();++i){const ITEM& it=robin.inven[i];if(it.type==EMPTY||!IsEquipItemType(it.type)||it.lv<=0)continue;
            bool worn=false;for(int e=0;e<TOTALEQUIP&&!worn;++e)worn=ao[PLAYER].equip[e].type!=EMPTY&&ao[PLAYER].equip[e].id==it.id;
            if(!worn)return true;}
        return false;
    }
    if(hint==HintCastle){
        target={nav.x+nav.w*4/5,nav.y,nav.w/5,nav.h};text=u8"방을 강화하면 성이 강해져요";
        const int c=std::max(0,std::min((int)CastleMenuModel::VisualCount-1,(int)robin.castle));
        for(int r=0;r<CastleMenuModel::ActualRoomCount(c);++r){
            const int level=CastleMenuModel::ActualRoomLevel(robin.castleProgress,c,r);
            if(!CastleInteriorParts::Parts[CastleInteriorParts::Begin(c)+r].structure&&level<CastleMenuModel::MaxLevel&&robin.gold>=CastleMenuModel::ActualRoomCost(c,level))return true;
        }
    }
    return false;
}
void drawLobbyHints(const Layout& l){
    if(!getenv("CS_TUTORIAL_REVIEW")){visitHint=-1;return;}
    if(titleLobbyClock>=0||lobbyUiEntryClock>=0||lobbyDepartureAge>=0||touchDisable||RailStoryActive()||!CastleTutorialEnabled()||gCastleTutorialStep<Done||visitHint<0||popUpCnt>0||LoadoutOpen()||entryChoiceOpen||resumePromptOpen||RewardPopup::open()||LiveOpsUi::selected>=0)return;
    Box target={0,0,0,0};const char* text="";
    if(!visitHint){
        for(int hint:{HintVault,HintExpedition,HintEquip,HintCastle}){
            if(CastleTutorialHintSeen(hint)||!hintInfo(hint,l,target,text))continue;
            visitHint=hint;hintSince=std::chrono::steady_clock::now();CastleTutorialHintMark(hint);break;
        }
        if(!visitHint)return;
    }
    if(!hintInfo(visitHint,l,target,text)||std::chrono::duration<float>(std::chrono::steady_clock::now()-hintSince).count()>8.f){visitHint=-1;return;}
    const float s=l.scale;
    SetAlpha(32);
    const int w=(int)(400*s),h=(int)(52*s),x=std::max((int)(8*s),std::min(DX-w-(int)(8*s),target.x+target.w/2-w/2));
    const int top=target.y+h+(int)(12*s)>DY-(int)(60*s)?target.y-target.h-(int)(8*s):target.y+h+(int)(12*s);
    DrawUiPanel(x,top,w,h,0x163C46,0xE4C374);
    DrawUiTextBox(text,x+(int)(8*s),top,w-(int)(16*s),h,0xFFF0CD,1.f*s);
    if(TutorialPointer::ready(std::chrono::duration<float>(std::chrono::steady_clock::now()-hintSince).count(),!touchDisable))DrawHandAtTarget(target.x+target.w/2,target.y-target.h/2,robin.playtime/MOTIONDIV,1.6f);
}
inline void dismissHint(){if(visitHint>0)visitHint=-1;}
void beginBattle(){heldFinger=-1;heldSkip=false;visitHint=0;explainedStep=-1;
 // Repair only a legacy post-onboarding replay on a later paid expedition.
 // A genuine unfinished opening boss and all numerical paid state stay intact.
 const bool laterSortie=run.campaignStage>0||(!run.hasEncounterPlan()&&(run.stage>0||run.wave>CompletionWave));
 if(!siegeActive&&!defenseOn()&&laterSortie&&robin.railStory==RailStoryModel::Complete&&
    (gCastleTutorialHints&HintCrewReward)&&
    step()>=CrewSupply&&step()<Done)
  CastleTutorialLoadSaved(Version,Done,gCastleTutorialHints);
 if(!run.attacking)beforeSpin(); // Spawn-only health preparation must never replay on paid resume.
 // A completed guide stays complete. Missing legacy optional hints must not
 // re-enter CrewSupply/CrewSkill and force the first action of a later sortie.
}
//---- 리뷰 운전 (CS_TUTORIAL_REVIEW) ----
//
//사람처럼 누르고 끌어 단계를 지난다. 단계마다 "밝힌 화면을 찍고 → 잠시 뒤 그 조작" 한 번.
//stop 단계의 화면이 서면(그 조작은 하지 않고) true. Done 에 닿아도 true.
int reviewShot=-1,reviewActed=-1,reviewWait=0,reviewSeq=0,reviewBaseWave=0;
inline void tapBox(const Box& b){const float x=b.x+b.w*.5f,y=b.y-b.h*.5f;Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return;cocos2d::Touch touch;touch.setTouchInfo(777,x,DY-y);core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);}
inline void dragBox(const Box& a,const Box& b){
    const float x0=a.x+a.w*.5f,y0=a.y-a.h*.5f,x1=b.x+b.w*.5f,y1=b.y-b.h*.5f;
    Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return;
    cocos2d::Touch touch;touch.setTouchInfo(778,x0,DY-y0);core->onTouchBegan(&touch,nullptr);
    touch.setTouchInfo(778,(x0+x1)*.5f,DY-(y0+y1)*.5f);core->onTouchMoved(&touch,nullptr);
    touch.setTouchInfo(778,x1,DY-y1);core->onTouchEnded(&touch,nullptr);
}
// Exercise the same occupied-cell grab offset as the actual board input.
bool reviewPlace(bool tray,int index,int x,int y){
 const auto l=layout();const auto& item=tray?run.tray[index]:run.board[index];
 Box from=tray?slotWindow(l.slot,index):visibleCell(index,l);if(from.w<=0)return false;
 const int grabX=tray?0:(from.x-l.board.x)/l.cell-item.x,grabY=tray?0:(l.board.y-from.y)/l.cellH-item.y;
 dragBox(from,{l.board.x+(x+grabX)*l.cell,l.board.y-(y+grabY)*l.cellH,l.cell,l.cellH});return true;
}
//20자·카드 폭 검사. 모든 안내 글을 한 번에 본다.
bool captionsFit(){
    std::vector<const Words*> all={&LobbyStartWords,&EntryWords,&FreeEntryWords,&SupplyReadyWords,&SupplyExtraWords,&SupplyGearWords,&SupplyCrewWords,&SupplyLoadedWords,&ResumeWords,&StuckWords};
    for(int i=Spin;i<Done;++i)all.push_back(&StepWords[i]);
    const float s=DX/640.f;
    for(const Words* words:all){
        int glyphs=0,lines=1;
        for(const unsigned char* p=(const unsigned char*)words->text;*p;++p){
            if(*p=='\n'){glyphs=0;++lines;}
            else if((*p&0xC0)!=0x80&&++glyphs>20)return false;
        }
        if(lines>2||UiWrappedTextHeight(words->text,DX-(int)(176*s),s)>(int)std::ceil(lines*UiWrappedTextHeight(u8"가",DX,s)+1.f))return false;
    }
    return true;
}
bool reviewDrive(void (*trace)(const char*),void (*capture)(const char*),int stop){
    static bool bossArrivalCaptured=false,bossReadyCaptured=false,bossCapturePending=false;
    if(bossCapturePending)return false;
    if(tutorialTreeBoss()&&waveTransition.active()&&waveTransition.incomingVisible()&&!RewardPopup::open()&&!bossArrivalCaptured&&waveTransition.age>=MergeCombat::WaveTransition::EnterStart+18){
        bossArrivalCaptured=true;trace(combatEnemyIsBoss()&&run.groupCount==1&&combatEnemyNpc()==ENEMY_TREE_RED?"PASS third encounter introduces a single tree boss":"FAIL tutorial tree boss");
        if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")){bossCapturePending=true;cocos2d::utils::captureScreen([trace](bool ok,const std::string&){bossCapturePending=false;trace(ok?"PASS tree boss arrival capture":"FAIL tree boss arrival capture");},std::string(path)+"tutorial-third-boss-arrival.png");}return false;
    }
    if(tutorialTreeBoss()&&!animating()&&!RewardPopup::open()&&!bossReadyCaptured){bossReadyCaptured=true;if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")){bossCapturePending=true;cocos2d::utils::captureScreen([trace](bool ok,const std::string&){bossCapturePending=false;trace(ok?"PASS tree boss ready capture":"FAIL tree boss ready capture");},std::string(path)+"tutorial-third-boss-ready.png");}return false;}
    if(SupplyScene::open){
        if(reviewWait>0){--reviewWait;return false;}
        if(SupplyScene::entryArriving())return false;
        int rects[2][4]={};const int count=focus(rects);const char* title=nullptr;const char* text=nullptr;
        if(SupplyScene::tutorialNext()>=0){
            const int next=SupplyScene::tutorialNext();
            if(count!=2||!dragFocus||!caption(&title,&text)||!text||!*text){trace("FAIL manual supply drag focus");return false;}
            if(!CastleTutorialReadable())return false;
            const int shot=next==SupplyScene::TutorialGear?1001:1002;
            if(reviewShot!=shot){capture(next==SupplyScene::TutorialGear?"tutorial-supply-gear":"tutorial-supply-crew");reviewShot=shot;reviewWait=30;return false;}
            const int before=(int)SupplyScene::formation.board.size(),used=SupplyScene::used();
            const auto assets=QAAccountSnapshot();
            tapBox({rects[0][0],rects[0][1],rects[0][2],rects[0][3]});
            if((int)SupplyScene::formation.board.size()!=before){trace("FAIL tutorial supply tap autoloaded a card");return false;}
            dragBox({rects[0][0],rects[0][1],rects[0][2],rects[0][3]},{rects[1][0],rects[1][1],rects[1][2],rects[1][3]});
            const bool loaded=SupplyScene::tutorialLoaded(next)&&(int)SupplyScene::formation.board.size()==before+1&&SupplyScene::used()==used+1;
            trace(loaded?(next==SupplyScene::TutorialGear?"PASS preparation manually drags one gear card":"PASS preparation manually drags one companion card"):"FAIL manual supply drag placement");
            trace(QAAccountSnapshot()==assets?"PASS tutorial loaners preserve permanent inventory and equipment":"FAIL tutorial loaners changed permanent ownership");
            reviewWait=30;return false;
        }
        bool target=false;for(const auto& t:SupplyScene::targets)if(t.command==2)target=count==1&&rects[0][0]==t.box.x&&rects[0][1]==t.box.y&&rects[0][2]==t.box.w&&rects[0][3]==t.box.h;
        if(!target||!caption(&title,&text)||!text||!*text){trace("FAIL preparation tutorial is missing its actual confirm focus or caption");return false;}
        if(!CastleTutorialReadable())return false;
        if(reviewShot!=1000){
            trace("PASS preparation tutorial visibly focuses the actual confirm action with a readable caption");
            if(SupplyScene::tutorialStock)trace(text==SupplyLoadedWords.text?"PASS manual supply enables confirmation after gear drag":"FAIL loaded supply instruction");
            else if(!SupplyScene::hasLoadableStock())trace(text==SupplyReadyWords.text?"PASS starter-only preparation continues without dragging undiscovered cards":"FAIL starter-only preparation instruction");
        }
        if(reviewShot!=1000){capture("tutorial-supply-preparation");reviewShot=1000;reviewWait=30;return false;}
        tapBox({rects[0][0],rects[0][1],rects[0][2],rects[0][3]});
        trace(!SupplyScene::open?"PASS tutorial confirms supply through Core input":"FAIL tutorial supply confirmation");
        reviewWait=30;return false;
    }
    if(step()==Done){
        // The terminal chest may open the already-earned sortie summary.
        // Acknowledge it through the same Core pointer path before reporting
        // tutorial completion; it blocks the story's return-to-lobby gate.
        if(RewardPopup::open()){
            if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});
            if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});
            return false;
        }
        trace("PASS tutorial reaches done");return true;
    }
    if(reviewWait>0){--reviewWait;return false;}
    if((step()==Energy||(step()==CrewSupply&&run.wave==reviewBaseWave+2))&&RewardPopup::open()){
        const bool terminal=step()==CrewSupply;
        const int chestKey=step()*4+3;
        if(reviewActed!=chestKey){
            if(RewardPopup::ticks()<RewardPopup::ChestReadyFrame)return false;
            trace(run.wave==reviewBaseWave+(terminal?2:1)?terminal?"PASS cannon kill reaches its reward chest":"PASS first formation kill reaches its reward chest":"FAIL tutorial chest wave");
            {Run restored;trace(restored.decode(robin.mergeRouletteRun)&&!restored.pendingTutorial&&!restored.pendingRewards.empty()?"PASS tutorial reward journal retains exact continuation and rewards":"FAIL missing tutorial chest journal");}
            capture(terminal?"tutorial-cannon-kill-chest":"tutorial-first-kill-chest");reviewActed=chestKey;reviewWait=100;return false;
        }
        if(!RewardPopup::chestOpened){tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});trace(RewardPopup::chestOpened?"PASS tutorial chest opens on actual touch":"FAIL tutorial chest touch");return false;}
        if(RewardPopup::waitingForNext()){tapBox({DX/2-20,DY/2+20,40,40});return false;}
        if(!RewardPopup::ready())return false;
        if(reviewShot!=chestKey){capture(terminal?"tutorial-cannon-kill-rewards":"tutorial-first-kill-rewards");reviewShot=chestKey;reviewWait=100;return false;}
        tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});
        if(terminal)trace(step()==CrewSupply&&active&&!RewardPopup::open()?"PASS cannon reward continues to companion roulette without leaving battle":"FAIL cannon reward ended battle early");
        else trace(step()==Energy&&active&&!RewardPopup::open()?"PASS first chest confirmation continues to cannon lesson":"FAIL first chest ended tutorial early");
        return false;
    }
    if(step()==Goal){
        if(run.lost){trace("FAIL tutorial miniboss attempt lost through normal combat");return true;}
        if(!active){trace("FAIL tutorial returned before third enemy reward");return true;}
        int holes[2][4]={};if(focus(holes)!=0){trace("FAIL reward continuation is still masked");return true;}
        static bool finalChecked=false;
        if(run.pendingTutorial&&!finalChecked){
            finalChecked=true;Run restored;
            trace((run.hasEncounterPlan()?(run.wave==0&&run.pendingRegionClear&&run.stage==1):(run.wave==CompletionWave+1&&!run.pendingRegionClear&&run.stage==0))&&restored.decode(robin.mergeRouletteRun)&&restored.pendingTutorial?"PASS third enemy commits one boss reward and the authored stage receipt":"FAIL tutorial boss receipt");
            capture("tutorial-third-boss-chest");
        }
        TutorialStageReviewDrive();return false;
    }
    if(stuck()){
        // Restored roulette overflow is a placement task, not a completed lesson.
        for(int tray=1;tray>=0;--tray){const auto& items=tray?run.tray:run.board;
            for(int i=0;i<(int)items.size();++i){if(!tray&&run.fits(items[i],i))continue;
                for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){auto moved=items[i];moved.x=x;moved.y=y;
                    if(!run.fits(moved,tray?-1:i))continue;
                    if(reviewPlace(tray!=0,i,x,y)){trace("OBS tutorial resolves occupied cells through actual Core drag");reviewWait=20;return false;}
                }
            }
        }
        trace("FAIL tutorial overflow has no legal visible placement");return true;
    }
    int rects[2][4]={};const int n=focus(rects);
    if(!n)return false;
    if(active&&!CastleTutorialReadable())return false;
    auto box=[&](int i){return Box{rects[i][0],rects[i][1],rects[i][2],rects[i][3]};};
    const Layout l=layout();
    const bool prompt=!active&&resumePromptOpen;
    const int key=step()*4+(prompt?2:!active&&entryChoiceOpen?1:0);
    static const char* names[Done]={"welcome","depart","spin","counter","merge","attack","energy","cannon","crew-supply","crew-merge","crew-skill","goal"};
    if(reviewShot!=key){
        char name[64];std::snprintf(name,sizeof(name),"tutorial-%02d-%s",reviewSeq++,prompt?"resume":!active&&entryChoiceOpen?"entry":names[step()]);
        reviewShot=key;capture(name);reviewWait=100;return false;
    }
    if(stop==step()&&!prompt)return true;
    if(reviewActed==key)return false;
    auto check=[&](bool ok,const char* pass,const char* fail){trace(ok?pass:fail);return ok;};
    if(prompt){tapBox(box(0));reviewActed=key;reviewWait=20;return false;}
    switch(step()){
    case Depart:
        if(!entryChoiceOpen){
            tapBox({DX/2-4,DY/2+4,8,8});tapBox(lobbyPvp(l));
            const Box nav=lobbyBottomNav();tapBox({nav.x,nav.y,nav.w/5,nav.h});
            check(!active&&!entryChoiceOpen&&popUpCnt==0,"PASS depart ignores other lobby touches","FAIL depart gate");
        }else{
            tapBox(entryChoiceBox(3));   //전투 준비 창에는 원정 단추가 없다. 잠기는 것은 닫기다.
            check(entryChoiceOpen&&!RewardPopup::open(),"PASS depart keeps expedition and close locked","FAIL depart popup gate");
        }
        tapBox(box(0));break;
    case Spin:
        check(std::none_of(run.board.begin(),run.board.end(),[](const Block& b){return b.family<Roles;})&&std::none_of(run.tray.begin(),run.tray.end(),[](const Block& b){return b.family<Roles;}),"PASS first encounter contains no companions","FAIL early companion on first encounter");
        check(n==1&&box(0).x==l.spin.x&&box(0).y==l.spin.y&&box(0).w==l.spin.w&&box(0).h==l.spin.h,
              "PASS spin lesson focuses only the action button","FAIL spin focus includes unrelated targets");
        check(captionsFit(),"PASS captions stay within two short lines","FAIL caption length");
        {char line[200];std::snprintf(line,sizeof(line),"INFO first monster hp=%lld real=%lld preview=%lld cannon=%lld",run.enemyHp,waveHp(run.stage,run.wave),run.preview(stats),cannonShell());trace(line);}
        //시작 블록이 앉으며 히어로 차림·공격력이 바뀌므로 여기서는 "낮춰 두었다" 만 본다. 한 번에 죽는지는 공격 단계가 본다.
        if(!recap())check(run.enemyHp>0&&run.enemyHp<=waveHp(run.stage,run.wave)&&run.enemyHp==run.enemyMax,"PASS first monster health is set when the battle begins","FAIL first monster fixture");
        {const int beforeStep=step();const auto beforeRun=run.encode();
        tapBox({DX/2-4,DY/2+4,8,8});
        check(step()==beforeStep&&run.encode()==beforeRun,"PASS reading cannot replace the required spin","FAIL spin skipped by reading");}
        if(!check(!gate(0,l.attack.x+l.attack.w/2,l.attack.y-l.attack.h/2)&&!gate(0,l.cannon.x+l.cannon.w/2,l.cannon.y-l.cannon.h/2),"PASS explained supply lesson releases attack and cannon","FAIL supply lesson still forces a spin"))return true;
        tapBox(box(0));break;
    case Counter:{
        char line[160];std::snprintf(line,sizeof(line),"INFO counter guard=%lld/%lld lives=%lld/%lld energy=%d turn=%d",run.guard,run.guardMax,run.lives,run.maxLives,run.battleEnergy,run.monsterActionTurn);trace(line);
        check(run.lives>0&&run.battleEnergy==Run::BattleEnergyMax-1&&mergePair(nullptr,nullptr),"PASS first spin leaves a merge pair after the counter","FAIL first spin fixture");
        break;}   //읽는 단계는 시간으로 지나가는지 본다
    case Merge:{
        const unsigned before=run.mergeSeq;
        check(!gate(0,l.attack.x+l.attack.w/2,l.attack.y-l.attack.h/2),"PASS explained merge lesson releases attack","FAIL merge lesson still forces a merge");
        check(dragFocus&&n==2,"PASS merge step shows the drag route","FAIL merge focus");
        dragBox(box(0),box(1));
        if(!check(run.mergeSeq==before+1,"PASS dragging one block onto its twin merges them","FAIL drag merge"))return true;
        break;}
    case Attack:{
        // The tactical preview is capped by current target HP. Capture the
        // pre-input tutorial cap instead of quoting it again after lowering HP.
        const long long healthCap=firstHealth();
        tapBox(box(0));
        check(run.attacking&&step()==Attack&&run.enemyHp<=healthCap,"PASS attack waits for actual kill before advancing","FAIL attack advanced before kill");break;}
    case Energy:
        check(std::none_of(run.board.begin(),run.board.end(),[](const Block& b){return b.family<Roles;}),"PASS second encounter contains no companions","FAIL early companion on second encounter");
        if(!CastleTutorialReadable())return false;
        check(run.wave==reviewBaseWave+1&&run.battleEnergy==Run::BattleEnergyMax,"PASS one attack kills and refills the lightning","FAIL first kill");
        if(!recap())check(run.enemyHp==secondHealth(),"PASS second monster fits one cannon shell","FAIL cannon fixture");
        tapBox({DX/2-4,DY/2+4,8,8});
        check(!run.attacking&&step()==Cannon,"PASS a tap only advances the reading step","FAIL tap to continue");break;
    case Cannon:
        check(!gate(0,l.attack.x+l.attack.w/2,l.attack.y-l.attack.h/2)&&!gate(0,l.spin.x+l.spin.w/2,l.spin.y-l.spin.h/2),"PASS explained cannon lesson releases attack and supplies","FAIL cannon lesson still forces cannon");
        {const int energy=run.battleEnergy;
        tapBox(box(0));check(run.attacking&&step()==Cannon,"PASS cannon waits for actual kill before advancing","FAIL cannon advanced before kill");
        check(run.battleEnergy==energy-1,"PASS tutorial cannon spends exactly one battle energy","FAIL tutorial cannon energy charge");}break;
    case CrewSupply:
        {const char *title=nullptr,*text=nullptr;check(caption(&title,&text)&&!std::strstr(text,u8"동료")&&!std::strstr(text,u8"검사")&&std::strstr(text,u8"다시 보급"),"PASS supply invitation does not predict a companion drop","FAIL predictive companion supply caption");}
        {const bool initialCaller=opening();tapBox(box(0));check(animation>0&&step()==(initialCaller?CrewSkill:CrewMerge),"PASS companion teaching spin uses actual roulette and readies the authored next action","FAIL companion teaching spin");}break;
    case CrewMerge:{
        const unsigned before=run.mergeSeq;
        check(dragFocus&&n==2,"PASS companion merge shows the actual drag route","FAIL companion merge focus");
        dragBox(box(0),box(1));
        check(run.mergeSeq==before+1&&run.mergeResult.family<Roles&&step()==CrewSkill,"PASS actual companion merge creates the stronger ally","FAIL companion merge action");break;}
    case CrewSkill:{
        const int crew=revealedCrew();const bool caller=crew>=0&&stats.crew[crew].heroSkill;
        if(dragFocus&&n==2){
            const auto origin=box(0);bool actualActor=false;
            for(const auto& b:run.board)if(b.family>=0&&b.family<Roles&&b.crew==crew){const auto actual=blockBox(b,l);actualActor|=actual.x==origin.x&&actual.y==origin.y&&actual.w==origin.w&&actual.h==origin.h;}
            check(actualActor,"PASS skill drag begins on the actual revealed companion","FAIL skill drag begins away from companion");
            dragBox(box(0),box(1));reviewWait=20;return false;
        }
        for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family<Roles&&run.board[i].crew==crew&&!run.crewReady(run.board[i])){
            for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){Run trial=run;trial.board[i].x=x;trial.board[i].y=y;
                if(!trial.fits(trial.board[i],i)||!trial.crewReady(trial.board[i]))continue;
                if(reviewPlace(false,i,x,y)){trace("OBS tutorial places companion beside its matching weapon through Core drag");reviewWait=20;return false;}
            }
            trace("FAIL tutorial companion has no legal weapon adjacency");return true;
        }
        {const char *title=nullptr,*text=nullptr;const char* name=crew>=0?textId[TEXT_MONSTERNAME_START+crewData[crew*CREWDATASIZE+CREWDATA_TYPE]]:"";
        check(crew>=0&&caption(&title,&text)&&std::strstr(title,name)&&std::strstr(text,u8"무기 옆")&&std::strstr(text,u8"연결선"),"PASS arrived companion is named and its actual adjacency action is explained","FAIL companion reveal name or effect");}
        check(opening()?crew==CREW_GRANDFA&&caller&&stats.crew[crew].casterHero==ROBIN:crew==CREW_UNCLE&&!caller,"PASS tutorial companion uses the authored caller or direct attack role","FAIL companion action metadata");
        tapBox(l.attack);check(run.attacking&&step()==CrewSkill,"PASS companion skill lesson waits for actual resolved ally action","FAIL companion skill advanced before contact");
        {Run probe=run;const long long hp=run.enemyHp;probe.step();const bool queued=std::any_of(run.shots.begin(),run.shots.end(),[&](const auto& shot){return shot.block.family<Roles&&shot.block.crew==crew;});check(hp>0&&run.enemyHp==hp&&queued,"PASS native companion action preserves enemy HP before physical contact","FAIL tutorial changed enemy HP before contact");}
        break;}
    default:return false;
    }
    reviewActed=key;reviewWait=10;return false;
}
void reviewRestart(){reviewShot=reviewActed=-1;reviewWait=0;reviewBaseWave=run.wave;}
}
int MergeTutorialFocus(int rects[2][4]){return MergeTutorial::focus(rects);}
bool MergeTutorialDrag(){return MergeTutorial::dragFocus;}
bool MergeTutorialCaption(const char** title,const char** text){return MergeTutorial::caption(title,text);}
bool MergeTutorialPreparing(){return SupplyScene::open;}
bool MergeTutorialStuck(){return MergeTutorial::stuck();}
bool MergeTutorialActionsExplained(){return !SupplyScene::open&&MergeTutorial::inBattle()&&MergeTutorial::actionsExplained();}
int MergeTutorialFreeActionTop(){const auto l=layout();return !SupplyScene::open&&MergeTutorial::inBattle()?(int)(std::max(l.attack.y,std::max(l.cannon.y,l.spin.y))+8*l.scale):0;}
bool MergeTutorialMergeUnavailable(){
    using namespace MergeTutorial;
    return inBattle()&&!run.lost&&!quitPromptOpen&&picked<0&&settled()&&!mergePair(nullptr,nullptr);
}
//이어 할 판이 남아 있고 그 물음이 아직 끝나지 않았다.
bool MergeTutorialResumable(){
 if(SupplyScene::admitted)return true;
 if(!robin.mergeRouletteRun[0])return false;
 static std::string journal;static bool resumable=false;
 if(journal!=robin.mergeRouletteRun){journal=robin.mergeRouletteRun;Run saved;saved.roster=&roster;resumable=saved.decode(journal)&&!saved.lost&&!saved.choosing;}
 return resumable;
}
void MergeTutorialBeginBattle(){MergeTutorial::beginBattle();}
void MergeTutorialMonsterSpawned(){MergeTutorial::monsterSpawned();}
bool MergeTutorialLive(){return MergeTutorial::live();}
void MergeTutorialRememberAllyPlate(int x,int y,int w,int h){MergeTutorial::lastAllyPlate={x,y,w,h};}
void MergeTutorialRememberHeader(int x,int y,int w,int h){MergeTutorial::lastWaveHeader={x,y,w,h};}
void MergeTutorialDrawLobbyHints(){MergeTutorial::drawLobbyHints(layout());}
bool MergeTutorialReviewDrive(void (*trace)(const char*),void (*capture)(const char*),int stop){return MergeTutorial::reviewDrive(trace,capture,stop);}
int MergeTutorialReviewHint(){MergeTutorial::reviewRestart();return MergeTutorial::visitHint;}
void MergeTutorialReviewSkip(){int r[4]={};if(CastleTutorialSkipBox(r))MergeTutorial::tapBox({r[0],r[1],r[2],r[3]});}
bool MergeTutorialReviewMonsterReal(){return run.enemyMax==waveHp(run.stage,run.wave)&&run.enemyHp==run.enemyMax;}
void MergeTutorialUnlock(){MergeTutorial::unlockFixture();}
