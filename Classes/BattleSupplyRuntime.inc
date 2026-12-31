// Preparation owns no wallet transaction. Only confirmed cards cross into a run.
namespace SupplyScene {
bool open=false,ready=false,admitted=false;
float admittedStartEvent=-1;
int page=0,tab=0,selected=-1,pointer=-1,pressed=-1;
int warehouseHero=0;
void selectWarehouseHero(int h);
float downX=0,downY=0;
Run formation;
std::vector<int> sources; // -1: protected basic card, otherwise physical inventory slot.
std::vector<int> candidates;
std::vector<long long> identities;
std::string notice;
bool tutorialStock=false;
constexpr int TutorialGear=1000000,TutorialCrew=1000001;
int tutorialSource(int n){return n==TutorialGear?-2:n==TutorialCrew?-3:n;}
bool tutorialLoaded(int n){return std::find(sources.begin(),sources.end(),tutorialSource(n))!=sources.end();}
int tutorialNext(){
    // Teach the existing opening glove drag; companions still require their
    // earned boss receipt and are never supplied by this preparation lesson.
    return tutorialStock&&!tutorialLoaded(TutorialGear)?TutorialGear:-1;
}
bool tutorialBlock(int n,Block& b){
    if(!tutorialStock||(n!=TutorialGear&&n!=TutorialCrew))return false;
    b=Block();b.level=1;
    if(n==TutorialCrew&&(CastleTutorialLive()||!CrewFeatureUnlocked()))return false;
    if(n==TutorialGear){b.family=Gloves;formation.stampGeometry(b);}
    else {b.family=MergeTrees::Role(CREW_UNCLE);b.crew=CREW_UNCLE;}
    return true;
}
struct Target {int command;Box box;};
std::vector<Target> targets;
void resetView();
void checkpoint(bool initialReels=false){if(admitted){
 run.board=formation.board;run.tray=formation.tray;
 // Admission may have populated all three windows from a lone default weapon.
 // Only confirmed preparation refreshes that display; never reroll paid results.
 if(initialReels&&!run.spinPending&&run.spins==SpinLimit)run.captureReelDisplay(true);
 save();
}}
void defaults(Run& target,std::vector<Block>& weapons,std::vector<Block>& crew){
    for(int h=2;h>=0;--h)if(h==0||IsGetHero(h)){
        if(siegePreparing&&h>0)continue;
        Block b;b.family=Sword;b.weaponHero=h;
        if(!h)target.stampGeometry(b);
        else {ITEM item=blockGearItem(b);MergeBoardGearShape(&item,&b.visualW,&b.visualH,&b.cells);b.geometryExplicit=true;}
        weapons.push_back(b);
    }
    const int seats=CrewFeatureUnlocked()?CrewPreset::slots(CrewPresetCollectedCount()):0;
    for(int seat=0;seat<seats;++seat){
        const int c=CrewPreset::get(robin.progression[CrewPreset::StateIndex],seat);
        if(c<0||c>=64||!IsGetHero(MergeTrees::OwnerHero(c)))continue;
        bool owned=false;for(int n=0;n<GetMaxInven();++n){const auto& item=robin.inven[n];owned|=item.type==ITEM_CREW&&item.detail==c&&item.lv>0&&item.count>0;}
        if(!owned)continue;
        Block b;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);b.crew=c;crew.push_back(b);
    }
}
bool itemBlock(int n,Block& b,bool catalogue=false){
    if(tutorialBlock(n,b))return true;
    if(n<0||n>=GetMaxInven())return false;
    const ITEM& item=robin.inven[n];
    if(item.type==EMPTY||item.count<=0||item.lv<=0)return false;
    b=Block();
    if(item.type==ITEM_CREW){
        if(!CrewFeatureUnlocked()||item.detail>=64||(!catalogue&&!IsGetHero(MergeTrees::OwnerHero(item.detail))))return false;
        b.crew=item.detail;b.family=MergeTrees::Role(b.crew);b.level=MergeTrees::Star(b.crew);return true;
    }
    int g=-1;for(int k=0;k<GearCount;++k)for(int h=0;h<3;++h)if(item.type==ownedGearTypes[k]+h&&(catalogue||h==hero.type))g=k;
    if(g<0||item.id<=0)return false;
    b.family=Sword+g;b.level=std::max(1,std::min((int)MaxLevel,GetItemStar(item.type,item.detail,item.grade)));
    b.ownedId=item.id;b.ownedDetail=item.detail;b.ownedGrade=item.grade;
    b.ownedPower=std::max(0LL,std::min(100000000LL,GetEquipPower(const_cast<ITEM*>(&item),item.lv)));
    MergeBoardGearShape(&item,&b.ownedW,&b.ownedH,&b.cells);b.geometryExplicit=true;
    return b.ownedPower>0;
}
// Supply covers the entire sortie, including protected defaults and overflow.
// Inventory provenance controls removal/ownership, never whether a card costs supply.
int used(){return BattleSupply::total(formation.board)+BattleSupply::total(formation.tray);}
int chosen(int n){int count=0;for(int source:sources)count+=source==n;return count;}
bool basic(const ITEM& item){
    if(item.type==ITEM_CREW){
        for(const auto* list:{&formation.board,&formation.tray})for(const auto& b:*list)if(b.family<Roles&&b.crew==item.detail){
            if(list==&formation.tray)return true;
            const int index=(int)(&b-formation.board.data());if(index<(int)sources.size()&&sources[index]<0)return true;
        }
        return false;
    }
    for(int h=0;h<3;++h)if((h==0||IsGetHero(h))&&item.id>0&&robin.charData[h].equip[EQUIP_WEAPON].id==item.id)return true;
    return false;
}
bool available(int n){
    if(tutorialStock&&(n==TutorialGear||n==TutorialCrew))return !tutorialLoaded(n);
    Block b;if(!itemBlock(n,b))return false;
    const ITEM& item=robin.inven[n];
    return !basic(item)&&chosen(n)<(item.type==ITEM_CREW?(int)item.count:1);
}
bool hasLoadableStock(){
    if(tutorialNext()>=0)return true;
    for(int n:candidates){Block b;if(available(n)&&itemBlock(n,b)&&used()+BattleSupply::cost(b.level)<=BattleSupply::allowance(robin.lv))return true;}
    return false;
}
bool validate(){
    if(!ready&&!open)return false;
    if(tutorialNext()>=0)return false;
    if(formation.shape.width!=BattleShape(robin.castle,ProgressionGridLevel()).width||!formation.boardResolved()||sources.size()!=formation.board.size()||used()>BattleSupply::allowance(robin.lv))return false;
    for(int i=0;i<(int)sources.size();++i)if(sources[i]>=0){
        Block current;const int n=sources[i];if(!itemBlock(n,current))return false;
        const auto& prior=formation.board[i];
        if(current.family!=prior.family||current.ownedId!=prior.ownedId||current.crew!=prior.crew||current.level!=prior.level||current.ownedDetail!=prior.ownedDetail||current.ownedGrade!=prior.ownedGrade||current.ownedPower!=prior.ownedPower||current.ownedW!=prior.ownedW||current.ownedH!=prior.ownedH||current.cells!=prior.cells||chosen(n)>(current.family<Roles?(int)robin.inven[n].count:1))return false;
    }
    return true;
}
void begin(){
    SetPlayerHero(ROBIN);configure();
    tutorialStock=CastleTutorialLive()&&gCastleTutorialStep<=CastleTutorial::Depart&&!siegePreparing&&!robin.railStoryGear&&CrewPresetCollectedCount()==0;
    formation=Run();formation.roster=&roster;formation.stage=robin.castle;formation.campaignStage=!review?AdventureCampaign::clamp(robin.adventureCleared):-1;formation.setBattleShape(robin.castle,ProgressionGridLevel());formation.choosing=false;
    sources.clear();candidates.clear();identities.clear();targets.clear();
    std::vector<Block> weapons,crew;defaults(formation,weapons,crew);
    formation.tray=weapons;formation.tray.insert(formation.tray.end(),crew.begin(),crew.end());
    if(formation.packOpening(formation.tray))formation.tray.clear();
    else for(int i=0;i<(int)formation.tray.size();)if(!formation.autoPlace(i))++i;
    sources.assign(formation.board.size(),-1);
    for(int n=0;n<GetMaxInven();++n){Block b;if(!itemBlock(n,b,true))continue;
        const auto& item=robin.inven[n];int same=-1;
        for(int i=0;i<(int)candidates.size();++i){const auto& prior=robin.inven[candidates[i]];if(prior.type==item.type&&prior.detail==item.detail){same=i;break;}}
        if(same<0){candidates.push_back(n);identities.push_back(item.id);continue;}
        const auto& prior=robin.inven[candidates[same]];
        const bool better=item.type==ITEM_CREW?item.lv>prior.lv:
            item.cooldown>prior.cooldown||(item.cooldown==prior.cooldown&&GetEquipPower(const_cast<ITEM*>(&item),item.lv)>GetEquipPower(const_cast<ITEM*>(&prior),prior.lv));
        if(better){candidates[same]=n;identities[same]=item.id;}
    }
    tab=page=0;selected=pointer=pressed=-1;notice.clear();ready=false;open=true;resetView();
    entryChoiceOpen=false;entryChoiceFinger=entryChoicePressed=-1;ResetRectPoint();mustRefresh=true;
}
void reject(const char* text){notice=text;PlayMusic(M_ERROR);}
void rejectSupply(const Block& b){
    char text[128];
    snprintf(text,sizeof(text),u8"필요 보급력 %d · 남은 보급력 %d",BattleSupply::cost(b.level),std::max(0,BattleSupply::allowance(robin.lv)-used()));
    reject(text);
}
void add(int n){
    // Warehouse taps never choose a board seat. Placement belongs exclusively
    // to a deliberate drag released on a legal board cell, in every mode.
    notice=u8"전투 덱의 원하는 칸으로 끌어 놓으세요.";PlayMusic(M_BUTTON);
}

Layout boardLayout(){
    const Shape previous=run.shape;run.shape=formation.shape;Layout l=layout();run.shape=previous;
    const int cols=AdaptiveUi::uprightGrid()?formation.shape.height:formation.shape.width;
    const int rows=AdaptiveUi::uprightGrid()?formation.shape.width:formation.shape.height;
    l.board={(DX-cols*l.cell)/2,DY-(int)(176*l.scale),cols*l.cell,rows*l.cellH};return l;
}
Box cardBox(const Block& b,const Layout& l){
    const auto r=CombatGridProjection::display(AdaptiveUi::uprightGrid(),formation.shape.width,b.x,b.y,Wide(b),Tall(b));
    return {l.board.x+r.x*l.cell,l.board.y-r.y*l.cellH,r.w*l.cell,r.h*l.cellH};
}
void action(int command){
    if(command>=10&&command<=12){selectWarehouseHero(command-10);return;}
    if(command==1){checkpoint();open=ready=false;selected=-1;targets.clear();
        supplyDeparture=false;lobbyDepartureAge=-1;portraitCameraY=0;starterInteriorReveal=0;
        PlayMusic(M_CLOSEWINDOW);return;}
    if(supplyDeparture)return;
    if(command==2){
        if(!validate()){reject(u8"보유품과 보드 배치를 다시 확인해 주세요.");return;}
        ready=true;open=false;targets.clear();
        if(!MergeRouletteContinueNormalSortie()){open=true;ready=false;}
        return;
    }
    if(command==3||command==4){tab=command-3;page=0;notice.clear();return;}
    if(command==5){page=std::max(0,page-1);return;}
    if(command==6){++page;return;}
    if(command==7&&selected>=0&&selected<(int)formation.board.size()){
        Block b=formation.board[selected];
        for(int t=1;t<=3;++t){SetTurns(b,QuarterTurns(formation.board[selected])+t);if(formation.fits(b,selected)){formation.board[selected]=b;notice.clear();return;}}
        reject(u8"이 위치에서는 회전할 공간이 부족합니다.");return;
    }
    if(command==8&&selected>=0&&selected<(int)sources.size()){
        if(sources[selected]<0){reject(u8"기본 장비와 동료는 창고로 되돌릴 수 없습니다.");return;}
        formation.board.erase(formation.board.begin()+selected);sources.erase(sources.begin()+selected);selected=-1;notice.clear();return;
    }
    if(command>=100){const int at=command-100;if(at<(int)candidates.size()&&robin.inven[candidates[at]].id==identities[at])add(candidates[at]);else reject(u8"보유품이 변경되었습니다. 준비 화면을 다시 열어 주세요.");}
}
void ui(int command,const Box& box,const char* text,bool enabled=true,UiAction::Surface surface=UiAction::Secondary){
    UiAction::Button b;b.text=text;b.enabled=enabled;b.surface=surface;b.selected=(command==3&&tab==0)||(command==4&&tab==1);b.fill=command==2?RaisedButton::Green:RaisedButton::Blue;
    DrawUiActionButton(box.x,box.y,box.w,box.h,b);
    int x=box.x,y=box.y,w=box.w,h=box.h;UiAction::remapInput(x,y,w,h);
    if(enabled)targets.push_back({command,{x,y,w,h}});
}
#include "BattleSupplySceneUi.inc"
}
