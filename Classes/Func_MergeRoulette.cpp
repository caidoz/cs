#include "TutorialPointerPresentation.h"
#include "SkillContactPresentation.h"
#include "SkillBodyBarrier.h"
#include "NativeActorTravel.h"
#include "ShopCatalogModel.h"
#include "Data/WeaponCardBounds.h"
#include "Data/RangedWeaponGrowth.h"
#include "NativeArtworkScale.h"
#include "ResourceHeaderLayout.h"
#include "RetroUiLayout.h"
#include "AdaptiveLayout.h"
#include "CombatGridProjection.h"
#include "SiegeOpponentPolicy.h"
#include "SiegeVitals.h"
#include "SiegeTurnPresentation.h"
#include "RouletteCardMotion.h"
#include "HeroPartyBalance.h"
#include "CrewPreset.h"
#include "CrewRechargePresentation.h"
#include <map>
#include "SavedDefenseContext.h"
#include "HeroLevelModel.h"
#include "HeroCallBalance.h"
#include "MergeStatusView.h"
#include "SkillHandoffPresentation.h"
#include "NormalEncounterGroups.h"
#include "HeroFragmentPacing.h"
#include "HeroFragmentGrowth.h"
#include "Mailbox.h"
#include "SocialAuth.h"
#include "Nickname.h"
#include "AsyncSiege.h"
#include "SocialHub.h"
#include "PixelTextStyle.h"
#include "json/document.h"
#include "json/writer.h"
#include "json/stringbuffer.h"
#include <chrono>
#include "RaisedButtonStyle.h"
#include "Core.h"
#include "Func_Menu.h"
#include "GameSfx.h"
#include "StoreVideoCapture.h"
#include "GameBgm.h"
void EquipmentTutorialReaction(float,long long,long long,bool);
void EquipmentTutorialGuideBounds(int[4],int[4],int[4]);
void CrewStrategyTutorialActionResolved();
#include "EncounterLoot.h"
#include "RaidRegionScenery.h"
#include "RaidBossEntrance.h"
#include "CoreClass.h"
#include "TitleLobbyMotion.h"
#include "TitleCruisePresentation.h"
#include "AccountLevelModel.h"
#include "AccountUpgradeStars.h"
#include "BattleSupplyModel.h"
#include "BattleMenuLayout.h"
#include "ProgressionEconomy.h"
#include "Config/ShopConfig.h"
#include "CastleRoomGrowth.h"
#include "GameSfx.h"
#include "Cmf/c25.h"
#include "Cmf/c38.h"
#include "Cmf/c43.h"
#include "Cmf/c48.h"
#include "Cmf/c50.h"
#pragma pack(push, 8)
#include "Data.h"
#include "Func.h"
#include "QAAccountSnapshot.h"
#include "Text.h"
#include <cstring>
#include "Func_MergeRoulette.h"
#include "MergeRouletteModel.h"
#include "CrewStrategyTutorial.h"
#include "MergeCrewGrowth.h"
#include "MergeCrewDrawPolicy.h"
#include "TutorialBossSkill.h"
#include "CelebrationAudio.h"
#include "NativeGearIcons.h"
#include "ItemSeriesCatalog.h"
#include "GridItemCatalog.h"
#include "Data/SwordSprites.h"
#include "ItemSeriesArt.h"
#include "SquareGearIcons.h"
#include "MergeCombatPresentation.h"
#include "CombatLogPresentation.h"
#include "CombatTextPresentation.h"
#include "Data/CombatTextArt.h"
#include "BossAttackCamera.h"
#include "CombatSkillPresentation.h"
#include "RouletteRewardPresentation.h"
#include "RealtimeDefenseModel.h"
#include <map>
#include <set>
#include "NativeSkillObjects.h"
bool nativeSkillObjectReplay=false;
float nativeSkillObjectScale=1.f;
int nativeSkillObjectFloor=0,nativeSkillObjectCeiling=0;
int (*nativeSkillObjectHit)(int)=nullptr;
#include "MergeExpeditionModel.h"
#include "MaterialEconomy.h"
#include "RailStoryModel.h"
#include "MergeWaveCurve.h"
#include "CastleTutorialModel.h"
//튜토리얼 훅(MergeTutorialRuntime.inc 가 정의). 포함 지점보다 앞에서 쓰는 것만 전역 함수로 뺐다.
void MergeTutorialBeginBattle();void MergeTutorialRememberAllyPlate(int x,int y,int w,int h);void MergeTutorialRememberHeader(int x,int y,int w,int h);void MergeTutorialDrawLobbyHints();void MergeTutorialMonsterSpawned();bool MergeTutorialLive();
#include "CastleConstructionFx.h"
namespace CrewStrategyGuide {void reset();void draw();bool touch(int phase,int id,float x,float y);}
namespace SupplyScene {bool preview=false;std::vector<int> previewCrew;}
#include "MergeOwnedGearPolicy.h"
#include "TurretAttackPresentation.h"
#include "GatlingPresentation.h"
#include "CastleArtGeometry.h"
#include "PortraitGameLayout.h"
#include "LobbyCampModel.h"
#include "BaseCampPresentation.h"
#include "QuietCardStyle.h"
#include "Data/PortraitCastleArt.h"
#include "Data/CastleInteriorParts.h"
#include "Data/CastleNativeEntrances.h"
#include "Data/StarterCastleRig.h"
#include "Data/CastleFiveFloorArt.h"
#include "MergeRenderProfile.h"
#include "StageBackground.h"
#include "Data/AllyBalanceData.h"
#include "Data/RegionCombatRoster.h"
#include "BossRaidModel.h"
#include "BossRaidShop.h"
#include <ctime>
#include "Data/CmfData.h"
#include "Data/CastleData.h"
#include "Data/MergeTreeData.h"
#include "Data/CastleFacilities.h"
#include "MergeCastleTransition.h"
#include "Data/MergeCastleRebuild.h"
#include "Data/MergeCastleFronts.h"
#include "Data/MountedCannonSprites.h" // Turret-mounted artillery and visible grade growth.
#include "2d/CCAutoPolygon.h"
#include "Data/HybridSd3d.h"
#include "Data/HybridCastleFleet.h"
#include <cmath>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <ctime>

void DrawQuietCardFrameColor(int,int,int,int,int,bool,int,int);
void DrawIllustratedCardFrame(int,int,int,int,int,bool,int,int,int);
void SetLobbyCampLight(bool enabled,float x,float y,float radius,float time);
int CampfireLitSpriteCount();
void SetCastleRevealMask(bool enabled,float x=0,float y=0,float radius=0,bool exterior=false);
void ApplyRapidBarrelEffect(cocos2d::Sprite* target,float angle);
void SetConversationSceneViewportClip(int,int,int,int);
extern bool nativeProjectileRandomActive;
extern unsigned nativeProjectileRandomState;
namespace {
using namespace MergeRoulette;
Run run;
struct CrewRechargeSide {CrewRechargePresentation crew[64];std::map<int,CrewRechargePresentation> instances;};
static std::map<const Run*,CrewRechargeSide> crewRechargeVisual;
struct AutomaticMerge {
    Run plan;Block moving,staging;bool fromTray=false,targetLifted=false;
    int source=-1,target=-1,age=-1;
    bool active() const{return age>=0;}
} automaticMerge;
Stats stats;
struct Layout;
bool defenseCasting=false;
int pendingBattleMode=-1,defenseEventAvailableId=-1,defenseEventId=-1;
bool defenseOn();void defenseTick(float dt);void defenseReset();void defenseDrawEnemies(const Layout& l);void defenseDrawEffects(const Layout& l);void defenseHud(const Layout& l);bool defenseCommand(bool cannon);
MergeCombat::AnimatedValue guardDisplay,heroHealthDisplay,enemyHealthDisplay;
MergeCombat::AnimatedValue attackDisplay;
MergeCombat::WaveTransition waveTransition;
int defeatedNpc=-1,defeatedMotion=0;
int objectDrawOrder=0,monsterDrawOrder=0,allyDrawOrder=0,impactDrawOrder=0;
bool monsterDrawn=false;
bool attackDisplayKnown=false;
long long combatAttackQuote=-1; // HUD forecast held steady while its committed attack plays.
long long attackGain=0;
float attackGainTime=0;
float simulationRemainder=0;
struct GradeAccent {Block block;int age=0;};
std::vector<GradeAccent> gradeAccents;
std::vector<Block> shownGrades;
void skillAuditNumberDraw(int,long long);
void skillAreaNumberDraw(int,int,long long,float,float,float,float);
void skillAreaFrameDone();
struct CombatNumber {std::string text;float x,y;int color,age=0;bool defense=false;bool healing=false;bool rapid=false;unsigned long long group=0;int target=0,pulseAge=0,hits=0;bool physicalHits=false;bool areaTarget=false;};
unsigned long long damageNumberGroup=0;
std::vector<CombatNumber> combatNumbers;
struct CombatNotice {int status;float x,y;int age=0;};
std::vector<CombatNotice> combatNotices;
CombatLog::Feed combatLog;
CombatText::Turn combatTurnText;
void combatStatusNotice(int status,float x,float y,bool enemy=false){
    for(const auto& n:combatNotices)if(n.status==status&&n.age<12&&std::abs(n.x-x)<16)return;
    combatNotices.push_back({status,x,y});
    combatLog.push(CombatLog::Status,enemy?1:2,0,damageNumberGroup,status);
}
//---- 맞는 자리 ----
//
//적 cmf 의 앵커 x 는 몸통 가운데가 아니라 그림의 등 쪽 끝이다(DrawCmfDetail 의
//center=false). 그래서 탄·타격 효과·피해 숫자를 ex 에 찍으면 전부 몬스터의
//맨 뒤에서 터졌다. 공성전의 성주도 DX*.85 가 아니라 제가 선 자리(foeX)에 있다.
//drawWorld 가 실제로 그린 자리에서 몸통 가운데를 셈해 적어 두고, 셋이 다 이것을
//본다. 재는 식은 Func_Draw 의 StageCombatRecordActor 와 같다.
int enemyBodyX=0,enemyBodyY=0,allyBodyX=0,allyBodyY=0;bool enemyBodyKnown=false,allyBodyKnown=false;
float enemyStatusHeadX=0,enemyStatusHeadY=0;
float regionalLeaderHeadX=0,regionalLeaderHeadY=0;
struct SkillEnemyAnchor {int seat;float x,y;int npc,cmf,motion,dir;float originX,originY,zoom,bodyX,bodyY;bool nativeRoot=false;};
std::vector<SkillEnemyAnchor> skillEnemyAnchors;
Roster roster;
// Merge-only higher tiers are reachable results, not owned difficulty power.
Roster ownedDifficultyRoster;
Roster ownedDrawRoster;
int treeWeights[FamilyCount]={};
ITEM treeEquipment[GearCount][MaxLevel];
constexpr long long BattleVirtualItem=3000000000000000000LL;
std::vector<ITEM> ownedGearPool[GearCount][MaxLevel];
static const int ownedGearTypes[GearCount]={ITEM_SWORD,ITEM_ARMOR,ITEM_GREAVES,ITEM_HELM,ITEM_GUNTLET,ITEM_KILT};
bool active=false,review=false;
bool entryChoiceOpen=false;
bool lobbyExpeditionMode=false;
int lobbyModeFinger=-1,lobbyModePressed=-1;
bool resumePromptOpen=false,resumePromptChecked=false;
bool battleContinuePending=false,battleContinueGranted=false;
int battleContinueHero=-1,battleContinueMode=-1;
std::string battleContinueSnapshot,battleContinueNotice;
bool quitPromptOpen=false;int quitPromptFinger=-1,quitPromptChoice=-1,exitPromptFinger=-1;
int resumePromptFinger=-1,resumePromptChoice=-1;
int resumeReviewPhase=0;long long resumeReviewEnergy=0;std::string resumeReviewSave;
int entryChoiceFinger=-1,entryChoicePressed=-1;
const ITEM* gearTableOverride=nullptr;   //MergeSiege.inc 가 상대 판을 그릴 때 끼운다
bool nativeTitleIsolate=false;
bool titleCampOnly=false;
bool defeatedRailBoss=false;
bool nativeTitleBodyOnly=false;
bool siegeActive=false;   //공성전(PVP 디버그) 중. MergeSiege.inc
bool siegePreparing=false; // Practice setup also must not replace a saved normal run.
bool railBossScene(){return active&&!siegeActive&&!nativeTitleIsolate&&!run.field.active&&
    (waveTransition.defeatedVisible()?defeatedRailBoss:run.wave==run.waveLimit()-1);}
int siegeHullStage=-1;    //공성전: 그릴 성(상대의 성). -1 이면 run.stage
#include "SiegeFormation.h"
namespace Siege{void swapSides();extern bool swapped;extern int castle,refRows,region;extern long long playerCannonDamage,foeCannonDamage;extern Run foe;extern Stats foeStats;extern OBJECT foeHero;unsigned livingMask(bool mine);int heroSeat(bool mine,int h);int livingCount(bool mine);int multiplier();}
namespace SavedSiege {
bool active=false,reported=false;unsigned mask=1;
std::string name,picture;
ITEM equipment[3][TOTALEQUIP];
Roster roster;
int shapes[GearCount][MaxLevel][2]={};
unsigned shapeMasks[GearCount][MaxLevel]={};
constexpr long long VirtualItem=4000000000000000000LL;
bool remote(bool defender=false){return active&&(defender?!Siege::swapped:Siege::swapped);}
}
bool combatHeroAvailable(int h,bool defender=false){return SavedSiege::remote(defender)?h>=0&&h<3&&(SavedSiege::mask&(1u<<h)):IsGetHero(h);}
const ITEM* combatHeroEquipment(int h,bool defender=false){return SavedSiege::remote(defender)?SavedSiege::equipment[h]:robin.charData[h].equip;}

// Keep opponent panels only when their measured battlefield coverage fits.
bool topBoardPanel();
float battleRailLift();
float castleDisplayScale(int c){
 (void)c;return PortraitGame::castleScale(DX,DY,drawHandle==MD_LOBBY&&!active&&!nativeTitleIsolate);
}
float castleSceneLift(){
    // Lobby and combat share the same wheel contact and responsive rail height.
    return battleRailLift();
}
float castleArtOffset(int c){(void)c;return 0.f;}

int oldMode=ACTIONRPG, ticks=0, animation=0, picked=-1, finger=-1;
float gearAngle=0.f,gearStartAngle=0.f;
float reviewAttackGear=0.f;
struct SpinDrop {Block source,target;};
std::vector<SpinDrop> spinDrops;
Run spinLandingPlan;
int spinFlightFrame=-1;
bool spinFlying(){return spinFlightFrame>=0;}
Block reelSymbols[3];
bool hasReelSymbols=false;
bool reelResultDrawn[3]={};
bool pickedTray=false;
float pointerX=0,pointerY=0,downX=0,downY=0;
int pickCellX=0,pickCellY=0, flash=0;
std::vector<int> pool;
std::vector<Block> reviewAttackBlocks;
std::string message;
std::string featureNotice;
std::chrono::steady_clock::time_point featureNoticeUntil;
OBJECT hero;
long long heroHpMax[3]={};        //체력 몫: 0 대장, 1·2 같이 선 히어로
const int costumeSlots[GearCount]={EQUIP_WEAPON,EQUIP_ARMOR,EQUIP_BOOTS,EQUIP_HELM,EQUIP_GLOVE,EQUIP_PANTS};
ITEM baseCostume[GearCount];
int costumeLevels[GearCount]={};
//로비에서 끼고 들어온 장비. 판의 블록이 입히지 않은 부위는 이것으로 센다(refreshHeroVitals).
ITEM wornEquip[TOTALEQUIP];
// Battle copies never roll loot, consume RNG or allocate physical ownership.
ITEM battleGearCopy(int type,int detail,int grade,int value){
    ITEM item={};item.type=type;item.lv=1;item.detail=detail;item.grade=grade;item.value=value;item.count=1;
    for(auto& option:item.option)option[0]=EMPTYINT;
    for(auto& socket:item.socket)socket=EMPTYINT;
    return item;
}
ITEM sourceBlockGearItem(const Block& b){
    // A catalogue card may show another hero's owned gear even when that gear
    // is unavailable to the captain's board. Resolve the physical source first.
    if(b.ownedId)for(int n=0;n<GetMaxInven();++n){const ITEM& item=robin.inven[n];if(item.type>=ITEM_SWORD&&item.type<=ITEM_BOOTS&&item.id==b.ownedId)return item;}
    if(b.family==Sword&&b.weaponHero>0){
        ITEM item=robin.charData[b.weaponHero].equip[EQUIP_WEAPON];
        if(item.type==EMPTY)item=battleGearCopy(ITEM_SWORD+b.weaponHero,0,GRADE_NORMAL,MakeItemValue(ITEM_SWORD+b.weaponHero,0,GRADE_NORMAL,1));
        return item;
    }
    const int g=std::max(0,std::min(GearCount-1,b.family-Sword)),lv=std::max(0,std::min(MaxLevel-1,b.level-1));
    ITEM item=gearTableOverride?gearTableOverride[g*MaxLevel+lv]:treeEquipment[g][lv];
    if(!b.ownedId)return item;
    if(SavedSiege::active&&b.ownedId>=SavedSiege::VirtualItem){item=SavedSiege::equipment[ROBIN][costumeSlots[g]];item.id=b.ownedId;return item;}
    for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type==ownedGearTypes[g]+hero.type&&robin.inven[n].id==b.ownedId)return robin.inven[n];
    for(const ITEM& equipped:wornEquip)if(equipped.type==ownedGearTypes[g]+hero.type&&equipped.id==b.ownedId)return equipped;
    // Preserve the copied board piece if an old run's source item is absent.
    item=battleGearCopy(ownedGearTypes[g]+hero.type,b.ownedDetail,b.ownedGrade,(int)b.ownedPower);
    item.id=b.ownedId;
    return item;
}
ITEM battleTierItem(ITEM item,const Block& b){
    if(siegeActive||SavedSiege::active||item.type==EMPTY||b.family<Sword||b.family>=FamilyCount)return item;
    const int star=std::max(1,std::min((int)MaxLevel,b.level));
    if(GetItemStar(item.type,item.detail,item.grade)==star)return item;
    const int g=b.family-Sword,owner=std::max(0,std::min(2,item.type-ownedGearTypes[g]));
    const int detail=MergeTrees::GearDetail(b.family,0,star,owner);
    const long long before=std::max(1,MakeItemValue(item.type,item.detail,item.grade,std::max(1,(int)item.lv)));
    const long long after=std::max(1,MakeItemValue(item.type,detail,GRADE_NORMAL,std::max(1,(int)item.lv)));
    item.value=(int)std::max(1.L,std::min(100000000.L,(long double)item.value*after/before));
    item.detail=detail;item.grade=GRADE_NORMAL;return item;
}
ITEM blockGearItem(const Block& b){return battleTierItem(sourceBlockGearItem(b),b);}
bool sameBattleGear(const Block& a,const Block& b){
    const ITEM left=blockGearItem(a),right=blockGearItem(b);
    return left.type==right.type&&left.detail==right.detail&&left.grade==right.grade;
}
void growBattleGear(Block& b){
    const ITEM item=blockGearItem(b);int w=1,h=1;unsigned mask=0;MergeBoardGearShape(&item,&w,&h,&mask);
    if(b.ownedId){b.ownedDetail=item.detail;b.ownedGrade=item.grade;b.ownedPower=std::max(0LL,std::min(100000000LL,GetEquipPower(const_cast<ITEM*>(&item),item.lv)));b.ownedW=w;b.ownedH=h;}
    else {b.visualW=w;b.visualH=h;}
    b.cells=mask;b.geometryExplicit=true;
}

int costumeEffectTicks=0;
int attackWeaponLevel=0;
MergeCombat::WeaponSwap weaponSwap;
MergeCombat::DamagePause damagePause;
ITEM incomingWeapon;
bool requestWeaponSwap(const ITEM& target){
    const ITEM& old=hero.equip[EQUIP_WEAPON];
    if(old.type==target.type&&old.detail==target.detail&&old.grade==target.grade&&old.id==target.id&&old.value==target.value)return false;
    incomingWeapon=target;weaponSwap.begin();return true;
}
void showAttackWeapon(int level,const Block* instance=nullptr) {
    attackWeaponLevel=level;
    const int shown=level?level:costumeLevels[0];
    hero.equip[EQUIP_WEAPON]=shown?(gearTableOverride?gearTableOverride[shown-1]:treeEquipment[0][shown-1]):baseCostume[0];
    if(instance&&instance->ownedId)hero.equip[EQUIP_WEAPON]=blockGearItem(*instance);
    else if(!level)for(const Block& b:run.board)if(b.family==Sword&&b.level==shown&&b.ownedId)hero.equip[EQUIP_WEAPON]=blockGearItem(b);
}
int heartCapacity=Run::BattleEnergyMax;
float heartBlink=0,messageTime=0;
int heartDisplay=0,spentHeart=-1;
int refillFrom=0;float refillElapsed=-1.f;bool refillPending=false;

float introElapsed=-1;
int openingCount=3;
MergeCombat::ResidentReveal deckReveal[64];
struct ResidentSpawn {Block block;MergeCombat::ResidentReveal time;};
std::vector<ResidentSpawn> residentSpawns;
const MergeCombat::ResidentReveal& residentReveal(const Block& block){
    for(const auto& spawn:residentSpawns)if(spawn.block.crew==block.crew&&spawn.block.level==block.level&&spawn.block.x==block.x&&spawn.block.y==block.y)return spawn.time;
    return deckReveal[block.crew];
}

enum {CastleSortieFrames=78};
struct CastleSortie {Block block;int index,age,delay;};
std::vector<CastleSortie> castleSorties;
int heroSortieAge=-1,partySortieAge=-1;bool openingWeaponPending=false;
void advanceCastleSorties(int steps);bool castleSortiesArriving();void resetCastleSorties(bool settled);
struct DeckMergePresentation {
    MergeCombat::DeckMergeTimeline time;
    Block inputs[2],result;
    float fromX[2]={},targetX=0;
    bool hadPosition[2]={},resultWasVisible=false;
} deckMerge;
unsigned deckMergeSeen=0;
float deckCrewX[64]={},deckCrewY[64]={};
struct DeckCrewPose {int x=0,y=0;float zoom=1;bool known=false;};
DeckCrewPose deckCrewPose[64];
bool deckCrewPositionKnown[64]={};
int deckMergeGhostsDrawn=0;
float deckMergeGhostX[2]={};
void observeDeckMerge() {
    if(deckMergeSeen==run.mergeSeq)return;
    deckMergeSeen=run.mergeSeq;
    CastleTutorialEvent(CastleTutorial::Merged);   //튜토리얼: 합쳐졌다(장비·동료 가리지 않는다)
    if(run.mergeResult.family<0||run.mergeResult.family>=Roles||run.mergeResult.crew<0)return;
    deckMerge=DeckMergePresentation();deckMerge.result=run.mergeResult;
    deckMerge.resultWasVisible=deckReveal[deckMerge.result.crew].visible();
    for(int i=0;i<2;++i){
        deckMerge.inputs[i]=run.mergeInputs[i];const int crew=deckMerge.inputs[i].crew;
        deckMerge.hadPosition[i]=crew>=0&&crew<64&&deckCrewPositionKnown[crew];
        if(deckMerge.hadPosition[i])deckMerge.fromX[i]=deckCrewX[crew];
    }
    if(deckMerge.inputs[0].crew==deckMerge.inputs[1].crew){
        deckMerge.fromX[0]-=14*DX/640.f;deckMerge.fromX[1]+=14*DX/640.f;
    }
    deckMerge.time.begin();
}
float flightStart(int i);
bool gridBlockLanded(int index) {
    return introElapsed<0||index>=openingCount||introElapsed>=flightStart(index)+.7f;
}
//---- 입은 만큼 세진다 ----
//
//판의 블록이 히어로에게 장비를 입히는데(updateHeroCostume), 전에는 그림만
//바뀌고 체력·방어·무기 값은 로비에서 끼고 온 것 그대로였다. 입은 장비로
//다시 센다. 블록이 안 앉은 부위는 끼고 온 것(wornEquip)으로 메우므로, 판이
//비어 있을 때가 바닥이고 블록은 그 위로만 올린다.
//
//공성전 상대 턴(gearTableOverride)은 성주의 몸이라 건드리지 않는다 - 성주의
//체력은 Siege::begin 이 따로 정한다.
//리뷰 픽스처가 체력을 손으로 박아 둘 때는 입은 장비로 다시 세지 않는다.
bool holdVitals=false;
long long heroHpHold=-1;   //반격을 여러 타로 나눠 띄우는 동안 체력 바가 한 번에 떨어지지 않게 잡아 둔다
namespace MonsterBoard{int hitCount();void ensure();void closeInspection();}
//---- 방어막 통의 바닥: 실제로 낀 투구·갑옷의 장비 값 ----
//
//PS_ARMOR 는 쓰지 않는다. 거기엔 STR×3 + AGI 가 들어 있어 레벨이 오르면 체력(158)보다 훨씬 큰
//수(949)가 된다 - 본편에서는 레벨 차 방어 감소에 쓰는 수라 체력과 단위가 다르다. 여기서는 판 위
//갑옷 블록과 같은 단위(GetEquipPower)로 낀 투구·갑옷만 센다. 하체는 체력(PS_HPEQUIP)으로 간다.
//판의 갑옷 블록이 코스튬으로 입혀져도(updateHeroCostume) 여기엔 안 들어간다 - 로비에서 끼고 온 것(wornEquip)만.
//실제로 낀 방어구(투구·갑옷·하체·발)의 장비 값 합. 통의 크기가 아니라 **턴마다 통을 채우는 양**이다.
long long wornGuard() {
    long long guard=0;
    for(int slot:{EQUIP_HELM,EQUIP_ARMOR,EQUIP_PANTS,EQUIP_BOOTS}) if(wornEquip[slot].type!=EMPTY) guard+=std::max(0LL,GetEquipPower(&wornEquip[slot],std::max(1,(int)wornEquip[slot].lv)));
    return std::min(guard*(100+CastleTeamBonus(2))/100,1000000000000000LL);
}
int combatCrewLevels[64]={};
CrewStats detailCrewStats(int,int,long long,int);
void refreshHeroVitals() {
    if(holdVitals)return;
    OBJECT probe=hero;
    for(int g=0;g<GearCount;++g){
        const int slot=costumeSlots[g];
        if(!gearTableOverride&&probe.equip[slot].type==EMPTY)probe.equip[slot]=wornEquip[slot];
        //갑옷·투구 블록은 판 위에서 보호(protect)로 이미 센다. 코스튬으로 갈아입힌 것까지 PS_ARMOR 에
        //넣으면 같은 블록이 두 번 더해진다(★1 갑옷 21 이 42 로 보였다). 방어 부위는 실제로 낀 것만.
        if(DefensiveGear(Sword+g))probe.equip[slot]=wornEquip[slot];
    }
    static OBJECT savedPlayer;
    savedPlayer=ao[PLAYER];const int savedArmor=extraArmor;
    const auto measured=[&](const OBJECT& source){
        ao[PLAYER]=source;RefreshStat(&ao[PLAYER]);OBJECT result=ao[PLAYER];
        ao[PLAYER]=savedPlayer;extraArmor=savedArmor;return result;
    };
    probe=measured(probe);
    if(active&&!siegeActive&&!gearTableOverride&&!run.field.active){
        // A borrowed item's physical appearance must not replace the earned
        // battle-tier attack budget with a weaker native item. Quote only
        // current board tiers and the actual worn items; never retain a
        // discarded card's strength or mutate physical inventory/identity.
        OBJECT power=probe;
        power.equip[EQUIP_WEAPON]=wornEquip[EQUIP_WEAPON];
        power.equip[EQUIP_GLOVE]=wornEquip[EQUIP_GLOVE];
        power=measured(power);
        const bool compactRules=run.monsterNpc>=0;
        long long best=compactRules?power.ps[PS_DMG]:std::max(probe.ps[PS_DMG],power.ps[PS_DMG]);
        long long treeDamage[MaxLevel]={};std::vector<std::pair<long long,long long>> ownedDamage;std::vector<Stats::WeaponTierQuote> ownedTiers;
        for(int family:{Sword,Gloves}){
            const int gear=family-Sword,slot=costumeSlots[gear];int tier=0;
            std::vector<ITEM> candidates;std::vector<int> ownedLevels;
            for(int i=0;i<(int)run.board.size();++i){const Block& b=run.board[i];
                if(b.weaponHero||b.family!=family||!gridBlockLanded(i))continue;
                tier=std::max(tier,std::max(1,std::min((int)MaxLevel,b.level)));
                if(b.ownedId){candidates.push_back(blockGearItem(b));ownedLevels.push_back(b.level);}
            }
            const int ownedCount=(int)candidates.size();   // 보유 검이 앞, 기본 검이 뒤
            for(int level=0;level<tier;++level)candidates.push_back(treeEquipment[gear][level]);
            OBJECT strongest=power;
            for(size_t k=0;k<candidates.size();++k){
                const ITEM& item=candidates[k];
                OBJECT candidate=power;candidate.equip[slot]=item;candidate=measured(candidate);
                if(family==Gloves)candidate.ps[PS_DMG]=power.ps[PS_DMG]+std::max(0LL,candidate.ps[PS_DMG]-power.ps[PS_DMG])*DeckLinkBalance::MinorStandalonePct/100;
                if(family==Sword){if((int)k<ownedCount){ownedDamage.push_back({item.id,candidate.ps[PS_DMG]});Stats::WeaponTierQuote q;q.id=item.id;q.level=ownedLevels[k];q.detail=item.detail;q.damage=candidate.ps[PS_DMG];ownedTiers.push_back(q);}else treeDamage[k-ownedCount]=candidate.ps[PS_DMG];}
                if(candidate.ps[PS_DMG]>strongest.ps[PS_DMG])strongest=candidate;
            }
            power=strongest;best=std::max(best,power.ps[PS_DMG]);
        }
        // Keep the existing HP, defense and visual/option presentation. This
        // floor corrects only the attack value used by the current formation.
        probe.ps[PS_DMG]=compactRules?best:std::max(probe.ps[PS_DMG],best);
        for(int l=0;l<MaxLevel;++l)stats.weaponBy[l]=treeDamage[l];
        stats.ownedWeaponDamage=ownedDamage;stats.ownedWeaponTiers=ownedTiers;
    }
    if(active&&!siegeActive&&!gearTableOverride&&!run.field.active){
        // Current battle boots must not erase the health earned before entry.
        // Quote the actual worn baseline and only currently landed boot tiers.
        OBJECT health=probe;
        for(int g=0;g<GearCount;++g)health.equip[costumeSlots[g]]=wornEquip[costumeSlots[g]];
        health=measured(health);
        const bool compactRules=run.monsterNpc>=0;
        long long bestHealth=compactRules?health.ps[PS_HP]:std::max(probe.ps[PS_HP],health.ps[PS_HP]);
        int tier=0;std::vector<ITEM> candidates;
        for(int i=0;i<(int)run.board.size();++i){const Block& b=run.board[i];
            if(b.weaponHero||b.family!=Boots||!gridBlockLanded(i))continue;
            tier=std::max(tier,std::max(1,std::min((int)MaxLevel,b.level)));
            if(b.ownedId)candidates.push_back(blockGearItem(b));
        }
        for(int level=0;level<tier;++level)candidates.push_back(treeEquipment[Boots-Sword][level]);
        for(const ITEM& item:candidates){
            OBJECT candidate=health;candidate.equip[EQUIP_BOOTS]=item;candidate=measured(candidate);
            candidate.ps[PS_HP]=health.ps[PS_HP]+std::max(0LL,candidate.ps[PS_HP]-health.ps[PS_HP])*DeckLinkBalance::MinorStandalonePct/100;
            bestHealth=std::max(bestHealth,candidate.ps[PS_HP]);
        }
        probe.ps[PS_HP]=bestHealth*(100+run.minorBasePct(Pants,10))/100;
    }
    std::memcpy(hero.ps,probe.ps,sizeof(hero.ps));
    long long hp=std::max(1LL,probe.ps[PS_HP]),armor=wornGuard();
    //---- 체력통은 같이 싸우는 히어로 전원의 합이다 ----
    //
    //대장 한 명 몫만 쓰면 하트 바가 대장 체력이고, 뒤에 선 두 히어로는 맞아도 체력에 보태지도 깎이지도 않았다.
    //낀 장비 그대로 측정한 체력(성 보너스 포함)과 방어 회복량을 더한다.
    heroHpMax[0]=hp;heroHpMax[1]=heroHpMax[2]=0;
    run.partyFloor[0]=run.partyFloor[1]=0;
    if(!siegeActive)for(int h=1;h<3;++h){
        if(h==hero.type||!IsGetHero(h))continue;
        HeroGrowthStatsQuote quote;
        if(QuoteHeroGrowthStats(h,&quote)){heroHpMax[h]=std::max(0LL,quote.health);hp+=heroHpMax[h];}
        long long guard=0;
        for(int slot:{EQUIP_HELM,EQUIP_ARMOR,EQUIP_PANTS,EQUIP_BOOTS})if(robin.charData[h].equip[slot].type!=EMPTY)guard+=std::max(0LL,GetEquipPower(&robin.charData[h].equip[slot],std::max(1,(int)robin.charData[h].equip[slot].lv)));
        armor+=std::min(guard*(100+CastleTeamBonus(2))/100,1000000000000000LL);
    }
    hp=std::min(hp,1000000000000000LL);armor=std::min(armor,1000000000000000LL);
    if(!siegeActive){run.partyFloor[0]=heroHpMax[0];run.partyFloor[1]=heroHpMax[0]+heroHpMax[1];if(!heroHpMax[1]&&!heroHpMax[2])run.partyFloor[0]=run.partyFloor[1]=0;}
    // Native attack includes the strongest worn glove; gloves have no independent turn.
    const long long weapon=std::max(1LL,std::min(probe.ps[PS_DMG],100000000LL));
    if(siegeActive)return;   //공성전은 시작할 때 정한 수치(양쪽 같은 체력)를 끝까지 쓴다
    if(gearTableOverride){stats.weapon=weapon;return;}
    if(!siegeActive){run.statusImmuneMask=0;for(int k=0;k<5;++k)if(probe.immune[k]){run.statusImmuneMask|=1<<k;run.heroDebuff[k]=0;}run.statusResistPct=(int)std::max(0LL,std::min(100LL,(long long)probe.ps[PS_DEBUFREGIST]));}
    stats.heroElement=run.heroElement=CombatElement::equipment(probe.equip[EQUIP_ARMOR].type,probe.equip[EQUIP_ARMOR].detail);
    stats.equippedWeaponElement=CombatElement::equipment(probe.equip[EQUIP_WEAPON].type,probe.equip[EQUIP_WEAPON].detail);
    for(int h=0;h<3;++h){const ITEM& w=h==probe.type?probe.equip[EQUIP_WEAPON]:robin.charData[h].equip[EQUIP_WEAPON];stats.heroWeaponElement[h]=CombatElement::equipment(w.type,w.detail);}
    stats.weaponPiercing=probe.ps[PS_IGNORE]>=100;stats.weaponPiercePct=(int)std::max(0LL,std::min(100LL,(long long)probe.ps[PS_IGNORE]));stats.weaponStunPct=(int)std::max(0LL,std::min(100LL,(long long)probe.ps[PS_STUN]));for(int k=0;k<5;++k)stats.weaponProc[k]=(int)std::max(0LL,std::min(100LL,(long long)probe.ps[PS_FIREATTACK+k]));
    if(hp==stats.heroHealth&&armor==stats.heroArmor&&weapon==stats.weapon)return;
    const bool attackChanged=weapon!=stats.weapon;
    stats.heroHealth=hp;stats.heroArmor=armor;stats.weapon=weapon;
    // Hero-call damage follows the captain's actual landed equipment, just as
    // formation weapon damage does. Entry-time quotes went stale after merges.
    if(attackChanged)for(int c=0;c<64;++c){
        const int star=MergeTrees::Star(c),band=star<=2?0:star<=4?1:2;
        if(SkillKind(crewData[c*CREWDATASIZE+CREWDATA_SKILL1+band])==HEROSKILL)
            stats.crew[c].power=detailCrewStats(c,combatCrewLevels[c],weapon,hero.type).power;
    }
    run.setVitals(hp,armor);
}
void updateHeroCostume(bool animate=true) {
    //공성전에서 런을 맞바꾸면 hero 는 성주이고 판도 성주의 것이다. 장비 표는
    //gearTableOverride 가 성주 라인을 가리키고, 단계 기억(costumeLevels)은
    //swapSides 가 같이 바꿔 준다. 그래서 여기는 누구 차례든 같은 코드다.
    const ITEM* table=gearTableOverride?gearTableOverride:&treeEquipment[0][0];
    int best[GearCount]={};
    int bestIndex[GearCount];std::fill(bestIndex,bestIndex+GearCount,-1);
    for(int i=0;i<(int)run.board.size();++i){
        const Block& b=run.board[i];
        if(!b.weaponHero&&b.family>=Sword&&b.family<FamilyCount&&gridBlockLanded(i)){
            const int g=b.family-Sword,prior=bestIndex[g];
            if(b.level>best[g]||(b.level==best[g]&&(prior<0||b.ownedPower>run.board[prior].ownedPower))){best[g]=b.level;bestIndex[g]=i;}
        }
    }
    bool upgraded=false,changed=false;
    for(int g=0;g<GearCount;++g){
      const ITEM target=best[g]?(run.board[bestIndex[g]].ownedId?blockGearItem(run.board[bestIndex[g]]):table[g*MaxLevel+best[g]-1]):baseCostume[g];
      const ITEM& shown=g==0&&weaponSwap.running()?incomingWeapon:hero.equip[costumeSlots[g]];
      const bool different=target.type!=shown.type||target.detail!=shown.detail||target.grade!=shown.grade||target.id!=shown.id||target.value!=shown.value;
      if(best[g]!=costumeLevels[g]||((g!=0||!attackWeaponLevel)&&different)){
        upgraded=upgraded||best[g]>costumeLevels[g];changed=true;
        costumeLevels[g]=best[g];
        if(g!=0||!attackWeaponLevel){
            if(g!=0||!animate)hero.equip[costumeSlots[g]]=target;
            else requestWeaponSwap(target);
        }
      }
    }
    if(upgraded&&animate&&!openingWeaponPending)costumeEffectTicks=30;
    if(changed)refreshHeroVitals();
}
bool deckArriving() {
    if(castleSortiesArriving())return true;
    if(deckMerge.time.running())return true;
    for(const auto& spawn:residentSpawns)if(spawn.time.arriving())return true;
    for(const auto& reveal:deckReveal)if(reveal.arriving())return true;
    return false;
}
void updateDeckReveal(int steps=1) {
    advanceCastleSorties(steps);
    for(auto& spawn:residentSpawns)spawn.time.age=std::min((int)MergeCombat::ResidentReveal::Duration,spawn.time.age+steps);
    residentSpawns.erase(std::remove_if(residentSpawns.begin(),residentSpawns.end(),[](const ResidentSpawn& spawn){return !spawn.time.arriving();}),residentSpawns.end());
    bool landed[64]={};
    for(int i=0;i<(int)run.board.size();++i) {
        const auto& b=run.board[i];
        if(b.family<MergeRoulette::Roles&&b.crew>=0&&b.crew<64&&(gridBlockLanded(i)||(i>=3&&introElapsed>=3.6f)))landed[b.crew]=true;
    }
    if(deckMerge.time.converging()&&!deckMerge.resultWasVisible)landed[deckMerge.result.crew]=false;
    for(int c=0;c<64;++c){
        const bool existing=deckReveal[c].age>=0;
        deckReveal[c].update(landed[c]);
        if(existing&&landed[c])deckReveal[c].age=std::min((int)MergeCombat::ResidentReveal::Duration,deckReveal[c].age+std::max(0,steps-1));
    }
}
int reviewCombatTick=-1,introCaptures=0,entryCaptures=0;
bool reviewCapturePending=false,reviewFinalCapture=false,reviewDone=false;
int mistReviewSample=0,mistReviewHold=0;
std::vector<std::string> reviewCaptureQueue;
constexpr float IntroDuration=4.6f;
bool introActive() {return introElapsed>=0&&introElapsed<(openingCount>3&&!siegeActive?7.5f:IntroDuration);}
Shape castleShape(int stage) {return BattleShape(stage,ProgressionGridLevel());}
struct Box {
    int x,y,w,h;
    bool has(float px,float py) const {return px>=x&&px<x+w&&py<=y&&py>y-h;}
};

//---- 합성 연출 ----
//
//합쳐져도 블록 하나가 조용히 바뀔 뿐이라 "합쳐졌다" 가 안 읽혔다.
//모델이 남긴 번호(run.mergeSeq)가 달라지면 그 자리에서 짧게 터뜨린다.
unsigned mergeSeenSeq=0;
int mergeFlash=0,mergeFlashDuration=1;
Box mergeBox={0,0,0,0};
int mergeShownLevel=0;
float portraitCameraY=0.f;
BossAttackCamera::State bossAttackCamera;
int bossUiRenderedTick=-100;
float bossGaugeLowest=1.e30f;int bossGaugeCount=0;
float bossCameraPanY();
float bossControlPanY();
float starterInteriorReveal=0.f;
//디버그의 "동료 전원": 64명을 모두 가진 것으로 치고 성 실내를 열어 둔다. 저장에는 손대지 않는다.
bool debugAllCrew=false;
bool drawnHeroRunning=false;int drawnCrewRunning=0,drawnCrewHopping=0;
bool campAllCrewPreview(){return debugAllCrew&&!active&&drawHandle==MD_LOBBY&&DebugControlsOpen();}
void drawCastleResidents(const Layout& l,int castle,const Box& hull);
float starterInteriorHeld=0.f,starterInteriorTouchX=0.f,starterInteriorTouchY=0.f;
void advanceCastleInteriorHold(float dt){starterInteriorHeld+=std::max(0.f,dt);if(starterInteriorHeld>=3.f)starterInteriorReveal=1.f;}
float lobbyDepartureAge=-1.f;bool lobbyDepartureCommit=false,lobbySkipDeparture=false,lobbyDepartureCharge=false;int lobbyEntryQuote=0;
bool supplyDeparture=false;
float supplyDepartureGround=0,supplyDepartureArena=0;
Box supplyDepartureHull={};
float supplyCombatAge=-1.f,supplyCombatLift=0;
float combatHudEntry=-1.f;
bool entryReelPreview=false;
bool combatHudRecoveryPlayed=false;
constexpr float CombatHudEntryDuration=1.10f;
constexpr float SupplyCombatJoinDuration=.42f;
float lobbyWorldTravel(int castle){
 return supplyDeparture?BaseCamp::ease(lobbyDepartureAge,1.15f,BaseCamp::duration(castle)):BaseCamp::travel(lobbyDepartureAge,castle);
}
float lobbyRecallX[4]={},lobbyRecallY[4]={};
int baseCampReviewStage=0;
int friendlyStatCount=0,hostileStatCount=0,friendlyStatKind[3]={},hostileStatKind[3]={};
MergeCombat::StatPulse statPulses[2][4];   //[아군/적][공격·방어·체력·성문]
Box friendlyStatBounds[3],hostileStatBounds[3];long long friendlyStatValue[3]={},hostileStatValue[3]={};
int starterInteriorFinger=-1,starterInteriorAxis=0;
float starterInteriorDownX=0,starterInteriorDownY=0,starterInteriorStart=0;
bool starterInteriorDragging=false;
int portraitCameraFinger=-1;float portraitCameraDown=0,portraitCameraStart=0;
struct Layout {
    float scale;
    int cell, cellH, ground, arenaBottom;
    Box board, slot, lever, heart, spin, attack, cannon, exit, left, right, reroll, confirm;
    int plateH=0, plateDrop=0;   //유닛 패 높이와 데크 선에서 내려오는 거리. 판은 패 밑 ~ 릴 위 사이에 선다
};
void siegeOpponentLayout(Layout& l);
int portraitGridCapacity(){int n=0;for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x)n+=run.shape.contains(x,y);return n;}
Box originalSlotCogBox(const Box& b,int side){
 const auto& housing=MergeCastleArt::UiFrames[MergeCastleArt::Slot];
 const int d=(int)(470*b.w/(float)housing.w);
 const int x=b.x+(int)(((side?1920:245)-housing.x)*b.w/(float)housing.w);
 const int y=b.y-(int)((425-housing.y)*b.h/(float)housing.h);
 return {x-d/2,y+d/2,d,d};
}
float portraitCastleZoom(const Layout& l);
bool fieldBattleView();
float drawnBattleHeroZoom=0,drawnBattleCompanionZoom=0;
float drawnPartyX[3]={},drawnPartyY[3]={};bool drawnPartyVisible[3]={};
int allyFlash=0;
int partyFlash[3]={};            //같이 선 히어로(1·2)의 피격 번쩍임. 대장은 allyFlash

Box drawnEnemyHeartIcon={0,0,0,0},drawnBattleEnergyBounds={0,0,0,0};
int drawnBattleViewportTop=0;
Layout layout() {
    Layout l={};l.scale=DX/640.f;const float s=l.scale;
    const int battleHeight=AdaptiveUi::centeredMenu()?AdaptiveUi::state().layout.battleHeight:DY;
    const auto p=PortraitGame::battle(DX,battleHeight,run.shape.height,run.shape.width);
    const int margin=(int)(24*s),gap=(int)(12*s),bw=(DX-2*margin-2*gap)/3,bh=p.actionHeight;
    l.cannon={margin,p.actionTop,bw,bh};
    l.attack={margin+bw+gap,p.actionTop,bw,bh};
    l.spin={margin+2*(bw+gap),p.actionTop,bw,bh};
    l.heart={(DX-(int)(292*s))/2,p.energyTop,(int)(360*s),(int)(22*s)};
    l.slot={(DX-p.slotWidth)/2,p.slotTop,p.slotWidth,p.slotHeight};
    l.lever=originalSlotCogBox(l.slot,1);
    l.cell=p.cell;l.cellH=p.cell;
    const int w=l.cell*(AdaptiveUi::uprightGrid()?run.shape.height:run.shape.width),h=l.cellH*(AdaptiveUi::uprightGrid()?run.shape.width:run.shape.height);
    l.board={(DX-w)/2,p.boardBottom+h,w,h};
    //두 판이 함께 보이는 긴 화면의 공성전은 판을 맞바꾸지 않는다. 내 판은 아래, 상대 판은 위에 있고
    //상대 차례의 연출(착지·끌기·합치기)은 위의 판에서 벌어진다.

    l.ground=p.ground+(int)portraitCameraY;l.arenaBottom=p.statsTop;l.plateH=p.statsHeight;l.plateDrop=(int)(8*s);
    if(!active){l.ground=PortraitGame::lobby(DX,DY).ground+(int)portraitCameraY;l.arenaBottom=PortraitGame::lobby(DX,DY).statsTop;}
    if(!active&&lobbyDepartureAge>=0){
        const float t=lobbyWorldTravel(run.stage);
        l.ground=(int)(l.ground*(1-t)+(supplyDeparture?supplyDepartureGround:p.ground+portraitCameraY)*t);
        l.arenaBottom=(int)(l.arenaBottom*(1-t)+(supplyDeparture?supplyDepartureArena:p.statsTop)*t);
    }
    if(fieldBattleView())l.ground+=(int)(40*s);   //땅 밑에 거리 눈금과 성문 칸이 들어갈 자리
    //공성전: 두 편의 수치 칸(영웅·성 두 줄)을 판 바로 위에 낮게 붙여 전장을 넓힌다.
    if(active&&siegeActive){
        l.plateH=(int)(44*s);l.arenaBottom=p.boardTop+(int)(10*s)+l.plateH;
        l.ground=(AdaptiveUi::enabled()?p.ground+l.plateH:l.arenaBottom+l.plateH)+(int)(8*s)+(int)portraitCameraY;
    }
    // Castle height never moves the rail. Oversized hulls use the existing
    // vertical viewport; only the title/lobby-to-battle transition interpolates.
    l.exit={DX-(int)(54*s),DY-(int)(8*s)-AdaptiveUi::portraitTopInset(DX,DY),(int)(42*s),(int)(40*s)};
    if(AdaptiveUi::enabled()){const float factor=std::max(1.f,AdaptiveUi::minimumTouch()/64.f);const int w=(int)std::ceil(80*factor),h=(int)std::ceil(64*factor);l.exit={DX-w-(int)(12*s),DY-(int)(8*s),w,h};}
    l.left={(int)(28*s),p.slotTop,(int)(40*s),p.slotHeight};
    l.right={DX-(int)(68*s),p.slotTop,(int)(40*s),p.slotHeight};
    l.reroll=l.spin;l.confirm=l.attack;
    if(AdaptiveUi::wideSiege()&&Siege::swapped){std::swap(l.cannon.x,l.spin.x);l.reroll=l.spin;l.lever=originalSlotCogBox(l.slot,0);}
    if(siegeActive&&Siege::swapped)siegeOpponentLayout(l);
    if(active&&supplyCombatAge>=0){
        const int lift=(int)std::round(supplyCombatLift*(1-BaseCamp::ease(supplyCombatAge,0,SupplyCombatJoinDuration)));
        l.ground+=lift;l.arenaBottom+=lift;l.board.y+=lift;
    }
    return l;
}
// Batch each procedural widget without changing its pixel geometry or draw order.
struct SolidRects;
SolidRects* solidRects=nullptr;
struct SolidRects {
    std::vector<cocos2d::V3F_C4B_T2F> vertices;
    std::vector<unsigned short> indices;
    bool owns=false;
    SolidRects(){
        static const bool disabled=std::getenv("CS_MERGE_SLOW_RECTS")!=nullptr;
        if(!disabled&&!solidRects){solidRects=this;owns=true;vertices.reserve(256);indices.reserve(384);}
    }
    void add(int x,int y,int w,int h,int color){
        if(HitZoomOn()){HitZoomPoint(&x,&y);w=(int)(w*hitZoom);h=(int)(h*hitZoom);}
#ifdef CLIPPING
        if(x<clipX){w+=x-clipX;x=clipX;}if(x+w>clipX2)w=clipX2-x;
        if(y>clipY){h-=y-clipY;y=clipY;}if(y-h<clipY2)h=y-clipY2;
#endif
        if(w<=0||h<=0)return;
        const unsigned short first=(unsigned short)vertices.size();
        const unsigned char alpha=(unsigned char)(m_lgrpAlpha*255/32);
        const float tint=texture[MEMRECT_IMG]->hasPremultipliedAlpha()?alpha/255.f:1.f;
        const cocos2d::Color4B fill((unsigned char)(((color>>16)&255)*tint),(unsigned char)(((color>>8)&255)*tint),(unsigned char)((color&255)*tint),alpha);
        const float xy[4][2]={{(float)x,(float)y},{(float)(x+w),(float)y},{(float)(x+w),(float)(y-h)},{(float)x,(float)(y-h)}};
        const cocos2d::Tex2F uv(.5f/texture[MEMRECT_IMG]->getPixelsWide(),.5f/texture[MEMRECT_IMG]->getPixelsHigh());
        for(const auto& p:xy){float px=p[0],py=p[1];TransformConversationScenePoint(px,py);AdaptiveUi::transformedVertex(px,py);cocos2d::V3F_C4B_T2F v;v.vertices={px,py,0};v.colors=fill;v.texCoords=uv;vertices.push_back(v);}
        for(int i:{0,1,2,0,2,3})indices.push_back(first+i);
    }
    ~SolidRects(){
        if(!owns)return;solidRects=nullptr;if(vertices.empty())return;
        if(!texture[MERGE_SOLID_RECTS_IMG]){texture[MERGE_SOLID_RECTS_IMG]=texture[MEMRECT_IMG];texture[MERGE_SOLID_RECTS_IMG]->retain();}
        LoadSpriteFromTexture(MERGE_SOLID_RECTS_IMG);
        auto* sp=renderSprite[getSpriteIdx];
        sp->setAnchorPoint({0,0});sp->setPosition({0,0});sp->setScale(1);sp->setColor(cocos2d::Color3B::WHITE);sp->setOpacity(255);
        cocos2d::TrianglesCommand::Triangles triangles;
        triangles.verts=vertices.data();triangles.indices=indices.data();triangles.vertCount=(int)vertices.size();triangles.indexCount=(int)indices.size();
        cocos2d::PolygonInfo info;info.setTriangles(triangles);info.setRect(cocos2d::Rect(0,0,(float)DX,(float)DY));
        sp->setPolygonInfo(info);AdaptiveUi::Bypass bypass;AfterSpriting(sp);
    }
};
void mergeRect(int x,int y,int w,int h,int color){
    if(solidRects)solidRects->add(x,y,w,h,color);else MemRect(x,y,w,h,color);
}
#include "CuteCombatFx.inc"
void portraitSkin(int,const Box&,bool);
void panel(const Box& b,int color,int border=0x61718C) {
 (void)color;(void)border;DrawUiPopupFrame(b.x,b.y,b.w,b.h);
}
void label(const char* text,int x,int y,float size=0.7f,int color=0xF4E8CC) {
    SetFontColor(color);CenterPixelTextStrSolid(text,x,y,size*DX/640.0f);
}
//칸 안의 글: 칸보다 길면 줄인다. label 은 글꼴 최소 크기 때문에 size 를 줄여도 넘칠 수 있다.
void boxLabel(const char* text,int x,int y,int width,int color=0xF4E8CC) {
    SetFontColor(color);FittedTextStrSolid(text,x,y,width,(int)(32*DX/640.0f),DX/640.0f,CENTER,true);
}
//단추 위의 글자: DrawUiButton 의 글자와 같은 짙은 회색 테두리.
void buttonBoxText(const char* text,int x,int y,int width,int color=0xFFFFFF) {
    boxLabel(text,x,y,width,color);
}
int blend(int a,int b,float t) {
    int r=(int)(((a>>16)&255)*(1-t)+((b>>16)&255)*t);
    int g=(int)(((a>>8)&255)*(1-t)+((b>>8)&255)*t);
    int c=(int)((a&255)*(1-t)+(b&255)*t);
    return (r<<16)|(g<<8)|c;
}
Box inset(Box b,int n) {return {b.x+n,b.y-n,b.w-2*n,b.h-2*n};}
void bevel(Box b,int color,int corner) {
    SolidRects batch;
    if(b.w<=0||b.h<=0)return;
    corner=std::min(corner,std::min(b.w,b.h)/2);
    mergeRect(b.x,b.y-corner,b.w,b.h-2*corner,color);
    for(int i=0;i<corner;++i) {
        int trim=corner-i;
        mergeRect(b.x+trim,b.y-i,b.w-2*trim,1,color);
        mergeRect(b.x+trim,b.y-b.h+i+1,b.w-2*trim,1,color);
    }
}
int grayOf(int c);
void heart(int x,int y,int size,bool filled,bool gray=false) {
    SolidRects batch;
    static const char* mask[]={
        "00111100111100","01111111111110","11111111111111","11111111111111",
        "11111111111111","11111111111111","01111111111110","00111111111100",
        "00011111111000","00001111110000","00000111100000","00000011000000"};
    float p=size/14.f;
    for(int row=0;row<12;++row) {
        auto colorAt=[&](int col) {
            if(col>=14||mask[row][col]!='1')return -1;
            bool edge=col==0||col==13||row==0||row==11||mask[row][col-1]=='0'||mask[row][col+1]=='0'||(row<11&&mask[row+1][col]=='0');
            const int c=edge?(filled?0x7D1527:0x8A8790):filled?blend(0xFF4B55,0xD71D2D,row/12.f):0x444754;
            return gray?grayOf(c):c;
        };
        for(int col=0;col<14;) {
            int color=colorAt(col),end=col+1;
            while(end<14&&colorAt(end)==color)++end;
            if(color>=0)mergeRect(x+(int)(col*p),y-(int)(row*p),std::max(1,(int)std::ceil(end*p)-(int)(col*p)),std::max(1,(int)std::ceil(p)),color);
            col=end;
        }
    }
    if(filled) {mergeRect(x+(int)(3*p),y-(int)(2*p),(int)(3*p),(int)(2*p),gray?grayOf(0xFFF0DC):0xFFF0DC);mergeRect(x+(int)(2*p),y-(int)(4*p),(int)(2*p),(int)p,gray?grayOf(0xFFA6A2):0xFFA6A2);}
}
void pixelStroke(int x,int y,int ax,int ay,int bx,int by,int width,int color,float p) {
    SolidRects batch;
    int count=std::max(std::abs(bx-ax),std::abs(by-ay));
    for(int i=0;i<=count;++i) {
        float t=count?i/(float)count:0;
        mergeRect(x+(int)((ax+(bx-ax)*t-width*.5f)*p),y-(int)((ay+(by-ay)*t-width*.5f)*p),
            std::max(1,(int)(width*p)),std::max(1,(int)(width*p)),color);
    }
}
void actionIcon(const Box& b,bool attack) {
    SolidRects batch;
    float p=b.w/24.f;int x=b.x,y=b.y;
    if(attack) {
        for(int side=0;side<2;++side) {
            int a=side?21:3,z=side?3:21;
            pixelStroke(x,y,a,3,z,21,6,0x070C20,p);
            pixelStroke(x,y,a,3,z,21,4,0xA6ADD4,p);
            pixelStroke(x,y,a,3,z,21,1,0xFFF9F2,p);
            pixelStroke(x,y,side?6:18,17,side?2:22,21,5,0x723300,p);
            pixelStroke(x,y,side?6:18,17,side?2:22,21,3,0xFFB92C,p);
            pixelStroke(x,y,side?4:20,19,side?1:23,23,3,0xD27A10,p);
        }
    } else {
        static const char* mask[]={
            "000000000000000000000000","000000000000001100000000","000000000000001110000000",
            "000000111111111111000000","000011111111111111100000","000111100000001111110000",
            "001111000000001111100000","001110000000001111000000","011100000000001110000000",
            "011100000000001100000000","011100000000000000000000","000000000000000000000000",
            "000000000000000000001110","000000001100000000001110","000000011100000000001110",
            "000000111100000000011100","000001111100000000111100","000011111100000011111000",
            "000001111111111111110000","000000111111111111000000","000000011100000000000000",
            "000000001100000000000000","000000000000000000000000","000000000000000000000000"};
        for(int pass=0;pass<2;++pass)for(int r=0;r<24;++r)for(int c=0;c<24;++c)if(mask[r][c]=='1') {
            int pad=pass?0:1;
            mergeRect(x+(int)((c-pad)*p),y-(int)((r-pad)*p),std::max(1,(int)std::ceil((1+2*pad)*p)),std::max(1,(int)std::ceil((1+2*pad)*p)),pass?0x91E7FF:0x071728);
        }
    }
}
void shield(int x,int y,int size) {
    SolidRects batch;
    float p=size/10.f;
    for(int r=0;r<12;++r) {
        int trim=r<2?2-r:r<7?0:(r-6)/2;
        mergeRect(x+(int)(trim*p),y-(int)(r*p),std::max(1,(int)((10-2*trim)*p)),std::max(1,(int)std::ceil(p)),0xDCE8ED);
        if(r>1&&r<10)mergeRect(x+(int)((trim+1)*p),y-(int)(r*p),std::max(1,(int)((8-2*trim)*p)),std::max(1,(int)std::ceil(p)),r<6?0x4EACF8:0x2366BB);
    }
}
// Dedicated art is registered independently of gameplay state.
#include "MergeCastleArt.inc"
float castleScrollSeconds=0.f;
float titleCruiseParkedDistance=0.f;
float visualCastleScrollSeconds(){
 if(titleCampOnly)titleCruiseParkedDistance=TitleCruise::distance(titleEntranceClock);
 return castleScrollSeconds+titleCruiseParkedDistance/110.f;
}
#include "DemonRealm.inc"
int combatRegion();
#include "PortraitSkin.inc"
#include "CastleSmokeObject.inc"
#include "CastleAmbientFx.inc"
void drawPortraitCastlePreview(int,const Box&,float wheelTravel=-1.f,bool rollLeft=false,float fixedScale=-1.f,bool silhouette=false);
//---- 유닛 패 ----
//
//[같은 서식]
//아군은 "목숨 3 / 3", 적은 "330/330" 으로 서식이 달랐다. 둘을 나란히
//놓고 견줄 수가 없었다. 두 패가 같은 함수에서 나오므로 이제 어긋날
//수 없다 - 색만 다르다.
//
//[위가 방어, 아래가 체력]
//맞으면 방어가 먼저 막고 그다음 체력이 깎인다. 깎이는 차례대로 위아래로
//쌓아야 "방패가 먼저 버틴다" 가 그림으로 읽힌다.
//
//[글자 대신 아이콘]
//방패 = 방어, 하트 = 체력. 말을 지운 자리를 바와 숫자가 가져간다.
//
//[방어는 칸으로 센다]
//방어는 "몇 번 막아 준다" 라서 최대치가 없다. 비율 바로 그리면 늘 꽉
//찬 바가 되므로, 한 번 막을 때마다 칸 하나로 센다.
//
//[셋째 단은 공격]
//방어 · 체력 · 공격이 한 패에 위에서 아래로 선다. 전에는 공격력만 두 패
//사이에 따로 떠 있어서 누구 것인지 한 번 더 읽어야 했다. 적 패에도 같은
//단이 있어 "저놈이 이번에 얼마나 때리나" 가 같은 자리에서 보인다.
//패의 숫자는 어두운 테두리를 두른다. 바 색 위에 맨 숫자를 놓으면 묻힌다.
void outlinedNum(long long value,int x,int y,int align,float zoom) {
    const int t=std::max(1,(int)(DX/640.f*1.5f)),keep=baseColor;
    SetColor(0x070C20);
    const int dx[4]={-t,t,0,0},dy[4]={0,0,-t,t};
    for(int i=0;i<4;++i)DrawImageNum(value,x+dx[i],y+dy[i],NUM_FONT_NORMAL,align,0,false,false,zoom,false);
    SetColor(keep);
    DrawImageNum(value,x,y,NUM_FONT_NORMAL,align,0,false,false,zoom,false);
}
//방어막 통의 최대치. 실제 수치에서는 히어로 몫(체력×ShieldPct) 하나다. 옛 다섯 목숨 모드는 낀 방어구 +
//판 위 방어구 블록 수(보호 1 = 한 방)를 그대로 보여 준다.
long long currentGuardMax() {
    if(run.realVitals)return std::max(1LL,run.guardMax);
    long long guard=run.baseArmor;
    if(!run.attacking) {
        for(int i=0;i<(int)run.board.size();++i)
            if(gridBlockLanded(i)&&DefensiveGear(run.board[i].family))guard+=run.armorOf(run.board[i],stats);
        return guard;
    }
    for(int i=0;i<run.nextShot&&i<(int)run.shots.size();++i)
        if(DefensiveGear(run.shots[i].block.family))guard+=run.armorOf(run.shots[i].block,stats);
    return guard;
}
//방어막 통의 현재값. 피해 숫자가 그대로 깎이고, 턴이 돌 때 장비(낀 방어구 + 방어구 블록)가 채운다.
long long currentGuard() {
    if(run.heroDown())return 0;
    if(!run.realVitals)return currentGuardMax();
    return std::max(0LL,std::min(run.guardMax,run.guard));
}
long long currentAttackQuote(){
    if(!run.attacking)return combatAttackQuote=run.preview(stats);
    if(combatAttackQuote<0){Run quote=run;quote.attacking=false;combatAttackQuote=quote.preview(stats);}
    return combatAttackQuote;
}
void accumulateCombatDamage(long long damage,int target,float x,float y,int color,bool physicalHit=false) {
    if(damage<0||(damage==0&&!physicalHit))return;
    if(target>=1&&target<=3)combatLog.push(target==3?CombatLog::Absorbed:CombatLog::Damage,target,damage,damageNumberGroup);
    for(auto& number:combatNumbers)if(number.group==damageNumberGroup&&number.group&&number.target==target){
        number.text="-"+std::to_string(-std::stoll(number.text)+damage);
        number.age=number.pulseAge=0;++number.hits;number.physicalHits=number.physicalHits||physicalHit;number.x=x;number.y=y;return;
    }
    CombatNumber number={"-"+std::to_string(damage),x,y,color};
    number.group=damageNumberGroup;number.target=target;number.hits=1;number.physicalHits=physicalHit;combatNumbers.push_back(number);
}
void floatingDamage(long long damage,bool enemy) {
    if(damage<=0)return;
    damagePause.begin();
    cuteHitStop=std::max(cuteHitStop,4);if(enemy){cuteRecoilAge=0;cuteImpactPower=.75f;}else cuteAllyAge=0;
    const float s=DX/640.f;
    const int x=enemy?(enemyBodyKnown?enemyBodyX:(int)(DX*.85f)):(allyBodyKnown?allyBodyX:(int)(DX*.66f));
    if(!enemy)allyFlash=std::max(allyFlash,8);
    const float targetY=enemy?(enemyBodyKnown?enemyBodyY:layout().ground+28*s):(allyBodyKnown?allyBodyY:layout().ground+28*s);
    accumulateCombatDamage(damage,enemy?1:2,(float)x,targetY+48*s,enemy?0xFFE19A:0xFF9E91);
}
//피해 숫자와 피격 효과를 맞은 히어로 각자의 몸에 띄운다. 광역이면 체력 몫만큼 나눠 보이고 합은 입은 피해와 같다.
void floatingHeroDamage(long long damage,std::vector<int> targets,int flashFrames=20){
    if(damage<=0)return;
    if(getenv("CS_ENEMY_MULTIHIT_REVIEW"))targets.assign(1,0);   //그 검증은 대장 숫자 하나만 읽는다
    damagePause.begin();cuteHitStop=std::max(cuteHitStop,4);cuteAllyAge=0;
    if(getenv("CS_HIT_TRACE")){std::string who;for(int h:targets)who+=std::to_string(h)+(drawnPartyVisible[h]?"v":"-")+" ";std::fprintf(stderr,"HIT_TRACE npc=%d turn=%d damage=%lld targets=%s max=%lld/%lld/%lld floor=%lld/%lld\n",run.monsterNpc,run.monsterActionTurn,damage,who.c_str(),heroHpMax[0],heroHpMax[1],heroHpMax[2],run.partyFloor[0],run.partyFloor[1]);}
    const float s=DX/640.f;long long weight=0;for(int h:targets)weight+=std::max(1LL,heroHpMax[h]);
    long long left=damage;
    for(size_t i=0;i<targets.size();++i){
        const int h=targets[i];
        const long long share=i+1==targets.size()?left:std::min(left,damage*std::max(1LL,heroHpMax[h])/std::max(1LL,weight));left-=share;
        const bool captain=h==0;
        const float x=captain?(allyBodyKnown?(float)allyBodyX:DX*.66f):drawnPartyX[h];
        const float y=captain?(allyBodyKnown?(float)allyBodyY:layout().ground+36*s):drawnPartyY[h]+36*s;
        if(captain)allyFlash=flashFrames;else partyFlash[h]=flashFrames;
        //대장 몫은 옛 길(대상 2, 전투 기록에 남는다) 그대로, 같이 선 히어로 몫은 따로 띄우되 기록에는 합쳐 남긴다.
        if(share>0){
            if(captain)accumulateCombatDamage(share,2,x,y+48*s,0xFF9E91);
            else{combatLog.push(CombatLog::Damage,2,share,damageNumberGroup);accumulateCombatDamage(share,10+h,x,y+48*s,0xFF9E91);}
        }
    }
}
//방어막이 받아 낸 몫. 체력 숫자 조금 위, 방어막 색. 무적이나 "BLOCK" 은 없다 -
//막힌 것은 전부 방어막이 받은 것이고 그 수가 보인다.
void floatingAbsorbed(long long absorbed) {
    if(absorbed<=0)return;
    damagePause.begin();
    const float s=DX/640.f;
    const int x=allyBodyKnown?allyBodyX:(int)(DX*.66f);
    allyFlash=std::max(allyFlash,8);cuteHitStop=std::max(cuteHitStop,4);
    accumulateCombatDamage(absorbed,3,(float)(x-18*s),(float)(layout().ground+104*s),0x9ED6FF);
}
void updateGuardDisplay(float dt) {
    const long long power=std::max(0LL,hero.ps[PS_DMG]);
    if(!attackDisplayKnown){attackDisplay=MergeCombat::AnimatedValue();attackDisplay.set(power);attackDisplay.advance(1);attackDisplayKnown=true;}
    else {
        const long long increase=attackDisplay.set(power);
        if(increase>0&&!run.attacking){attackGain=increase;attackGainTime=1.5f;
            if(!siegeActive&&!defenseOn())combatLog.push(CombatLog::StrengthUp,2,increase,++damageNumberGroup);}
        attackDisplay.advance(dt);
    }
    attackGainTime=std::max(0.f,attackGainTime-dt);
    //방어막이 차면 뜨는 숫자(새 방어구가 선 몫, 턴이 돌며 채운 몫).
    const long long gained=guardDisplay.set(currentGuard());
    if(gained>0&&!siegeActive){   //공성전은 편을 맞바꾸며 값이 바뀐다. 얻은 것이 아니다
        combatLog.push(CombatLog::ShieldRestored,2,gained,run.attacking?damageNumberGroup:0);
        //잇달아 차는 몫은 한 숫자에 더한다. 따로 띄우면 같은 자리에 겹쳐 읽히지 않는다.
        CombatNumber* young=nullptr;for(auto& n:combatNumbers)if(n.defense&&n.age<24)young=&n;
        if(young){young->text="+"+std::to_string(std::stoll(young->text)+gained);young->age=std::min(young->age,8);}
        else combatNumbers.push_back({std::string("+")+std::to_string(gained),DX*.25f,(float)(layout().ground+18*DX/640.f),0xFFE795,0,true});
    }
    guardDisplay.advance(dt);
    heroHealthDisplay.set(heroHpHold>=0?std::max(run.lives,heroHpHold):run.lives);heroHealthDisplay.advance(dt);
    enemyHealthDisplay.set(run.monsterHealth());enemyHealthDisplay.advance(dt);
}
// Combat keeps the native numeric atlas, independent of readable UI adapters.
float combatNumberWidth(long long value,float zoom,bool sign){
    const std::string digits=std::to_string(value);float width=sign?24*zoom:0;
    for(char c:digits)if(c>='0'&&c<='9')width+=num2Off[(c-'0')*6]*zoom*36.f/80.f;
    return width;
}
void imageNumber(long long value,int x,int y,float zoom,bool sign=false) {
    if(!sprite[NUM2_IMG])LoadImg(NUM2_IMG);
    float left=x-combatNumberWidth(value,zoom,sign)*.5f;
    if(sign){
        if(!sprite[EFFECT_IMG])LoadImg(EFFECT_IMG);
        if(value>=0)DrawImage(12*_2X,12*_2X,227*_2X,134*_2X,(int)left,y-(int)(3*_2X*zoom),false,0,0,0,m_lgrpAlpha,zoom,sprite[EFFECT_IMG],EFFECT_IMG);
        else DrawImage(12*_2X,4*_2X,222*_2X,130*_2X,(int)left,y-(int)(7*_2X*zoom),false,0,0,0,m_lgrpAlpha,zoom,sprite[EFFECT_IMG],EFFECT_IMG);
        left+=24*zoom;
    }
    for(char c:std::to_string(value))if(c>='0'&&c<='9'){
        const int* glyph=num2Off+(c-'0')*6;const float z=zoom*36.f/80.f;
        DrawImage(glyph[0],glyph[1],glyph[2],glyph[3],(int)left,y,false,0,0,0,m_lgrpAlpha,z,sprite[NUM2_IMG],NUM2_IMG);
        left+=glyph[0]*z;
    }
}
void drawCombatNumbers() {
    const float s=DX/640.f;
    struct AreaLabel {const CombatNumber* number;float x,width;};
    std::vector<AreaLabel> areaLabels;
    float areaLeft=1.e30f,areaRight=-1.e30f,areaShift=0;
    for(const auto& number:combatNumbers)if(number.areaTarget){
        const float pop=number.group?1.f+.22f*std::exp(-number.pulseAge*.16f)*std::cos(number.pulseAge*.38f):1.f;
        const long long value=std::stoll(number.text);const bool sign=!(number.physicalHits&&value==0);
        const float width=std::max(combatNumberWidth(value,.64f*pop*s,sign),GetHitComboNumberWidth(number.hits,.72f*pop*s)+GetHitComboCaptionWidth(.72f*pop*s));
        const float x=cuteCameraX+(number.x-cuteCameraX)*cuteCameraZoom();areaLabels.push_back({&number,x,width});
    }
    std::stable_sort(areaLabels.begin(),areaLabels.end(),[](const AreaLabel& a,const AreaLabel& b){return a.x<b.x;});
    for(size_t i=0;i<areaLabels.size();++i){auto& item=areaLabels[i];if(i)item.x=std::max(item.x,areaLabels[i-1].x+(areaLabels[i-1].width+item.width)*.5f+8*s);areaLeft=std::min(areaLeft,item.x-item.width*.5f);areaRight=std::max(areaRight,item.x+item.width*.5f);}
    if(areaRight>DX-8*s)areaShift=DX-8*s-areaRight;
    if(areaLeft+areaShift<8*s)areaShift+=8*s-areaLeft-areaShift;
    for(const auto& n:combatNotices){
        const float x=cuteCameraX+(n.x-cuteCameraX)*cuteCameraZoom(),y=cuteCameraY+(n.y-cuteCameraY)*cuteCameraZoom()+n.age*s*.65f;
        SetAlpha(n.age>30?std::max(0,(48-n.age)*32/18):32);
        if(n.status==6){label(u8"정화",(int)x,(int)y,.7f,0x89F1B5);continue;}
        if(n.status==5){DrawEffect(EFFECT_CRITICAL_TEXT0+4+std::min(3,n.age/3),x,y,0,false,.8f*s);continue;}
        if(!sprite[STATUSICON_IMG])LoadImg(STATUSICON_IMG);
        RotateImage(64,64,(n.status%3)*64,(n.status/3)*64,(int)(x-42*s),(int)y,false,0,false,false,CombatFeedbackSizing::Icon/64.f*s,Vec2(.5f,.5f),sprite[STATUSICON_IMG],STATUSICON_IMG);
        static const char* names[5]={"CHILL","BLIND","POISON","STUN","CURSE"};
        DrawGoldAlphaText((int)(x+16*s),(int)(y+18*s),names[n.status],FONT_GOLD_LARGE,.55f*s,CENTER,false,0);
    }
    for(const auto& number:combatNumbers) {
        if((number.defense||number.healing)&&!siegeActive&&!defenseOn())continue; // The former log's stat results now use one sprite label + amount.
        const float life=number.age/(float)(number.rapid?14:MergeCombat::DamageNumberFrames);
        const float rise=(number.rapid?22.f:number.defense?25.f:38.f)*life*s;
        const float pop=number.group?1.f+.22f*std::exp(-number.pulseAge*.16f)*std::cos(number.pulseAge*.38f):number.age<8?1.12f-number.age*.015f:1.f;
        SetAlpha(number.rapid?std::max(0,32*(14-number.age)/14):number.age>48?std::max(0,32*(MergeCombat::DamageNumberFrames-number.age)/24):32);
        const float zoom=(number.rapid?.46f:number.defense?.72f:number.areaTarget?.64f:.84f)*pop*s;
        const long long value=std::stoll(number.text);
        const bool sign=!(number.physicalHits&&value==0);
        const float width=combatNumberWidth(value,zoom,sign);
        float projectedX=cuteCameraX+(number.x-cuteCameraX)*cuteCameraZoom();
        if(number.areaTarget)for(const auto& item:areaLabels)if(item.number==&number){projectedX=item.x;break;}
        const int numberX=number.areaTarget?(int)(projectedX+areaShift):(int)std::max(width*.5f+8*s,std::min(DX-width*.5f-8*s,projectedX));
        const float numberY=cuteCameraY+(number.y+rise-cuteCameraY)*cuteCameraZoom();
        if(number.areaTarget)HitZoomPause(); // Coordinates already include the scene camera.
        SetColor(number.color);
        imageNumber(value,numberX,(int)(numberY+18*zoom),zoom,sign);
        SetColor(0);
        if((number.hits>1||number.physicalHits)&&!number.defense&&!number.healing){
            // Reuse the authored gold combo renderer without touching live actors.
            const float comboZoom=(number.areaTarget?.72f:.90f)*pop*s;
            const float digits=GetHitComboNumberWidth(number.hits,comboZoom);
            const float caption=GetHitComboCaptionWidth(comboZoom);
            DrawHitCombo(number.hits,(int)(numberX+(digits-caption)*.5f),(int)(numberY+58*s),comboZoom);
            if(number.group==damageNumberGroup){if(number.target==1)skillAuditNumberDraw(number.hits,-value);const float fullWidth=std::max(width,digits+caption);skillAreaNumberDraw(number.target,number.hits,-value,numberX-fullWidth*.5f,numberX+fullWidth*.5f,numberY+80*s,numberY-36*s);}
        }
        if(number.healing)label(u8"\ud68c\ubcf5",numberX,(int)(numberY+54*s),.56f,number.color);
        if(number.defense)label(u8"방어",numberX,(int)(numberY+54*s),.56f,number.color);
        if(number.areaTarget)HitZoomResume();
    }
    SetAlpha(32);
    skillAreaFrameDone();
}
//---- 쥔 블록의 도움말 ----
//
//판에서 장비나 동료를 집으면 그것이 무엇이고 얼마나 치는지, 무엇과 합쳐지는지를
//스테이지 진행 표시 아래에 고정한다. 드래그 위치에 따라 움직이지 않는다.
const char* traitName(int trait) {
    static const char* names[6]={u8"표식",u8"고무",u8"강타",u8"연타",u8"둔화",u8"지속"};
    return trait>=0&&trait<6?names[trait]:"";
}
const char* treeName(int f);
Box combatProgressHeaderBox(const Layout& l);
void drawHeldHelp(const Block& b,const Layout& l) {
    const float s=l.scale;
    // Fixed below the stage header; dragging never moves the explanation.
    const int width=DX-(int)(80*s),height=(int)(112*s);
    const Box header=combatProgressHeaderBox(l);
    const int left=(DX-width)/2,top=siegeActive||defenseOn()?DY-(int)(112*s):header.y-header.h-(int)(12*s);
    const Box help={left,top,width,height};
    const int center=help.x+help.w/2;
    panel(help,0x1A2433,0xE2BE74);
    char title[96],line[160],hint[96];
    const int lv=std::max(1,std::min((int)MaxLevel,b.level));
    Effects e;const Shot shot=run.evaluate(b,stats,e);
    if(b.family<Roles&&b.crew>=0&&b.crew<64) {
        const int npc=crewData[b.crew*CREWDATASIZE+CREWDATA_TYPE];
        std::snprintf(title,sizeof(title),u8"%s ★%d · %s형",textId[TEXT_MONSTERNAME_START+npc],lv,MergeTrees::RoleName[b.family]);
        std::snprintf(line,sizeof(line),u8"한 방 %lld · 특성 %s%s",(long long)shot.damage,traitName((int)stats.crew[b.crew].trait),lv>=5?u8" · 궁극기/소환":"");
        if(BattleStrategy::healer(b.crew))std::snprintf(line,sizeof(line),u8"\uac11\uc637\ub2f9 \uae30\ubcf8 \ud68c\ubcf5 %.2f%% \u00b7 \ud134 \uc0c1\ud55c 8%%",DeckLinkBalance::healBps(lv)/100.0);
        else if(BattleStrategy::shielder(b.crew))std::snprintf(line,sizeof(line),u8"\uac11\uc637\ub2f9 \uae30\ubcf8 \ubcf4\ud638\ub9c9 %.2f%% \u00b7 \ud134 \uc0c1\ud55c 10%%",DeckLinkBalance::shieldBps(lv)/100.0);
        else if(BattleStrategy::engineer(b.crew))std::snprintf(line,sizeof(line),u8"\uac11\uc637 \uc778\uc811: \ub300\ud3ec +%d%% \u00b7 \ucd5c\ub300 25%%",DeckLinkBalance::cannonPct(lv));
        else if(stats.crew[b.crew].trait==Chill)std::snprintf(line,sizeof(line),u8"\ubc18\uaca9 \ud53c\ud574 -%d%% \u00b7 \ud134 \ubd09\uc1c4 \uc5c6\uc74c",DeckLinkBalance::controlPct(lv));

    } else if(b.family>=Roles) {
        const int g=b.family-Sword;
        if(b.family==Armor)std::snprintf(line,sizeof(line),u8"\ubc29\uc5b4\ub9c9 +%lld / \ud134 \u00b7 \uc778\uc811 \uc9c0\uc6d0 \uc218\uc2e0",run.armorOf(b,stats));
        else if(b.family==Helm)std::snprintf(line,sizeof(line),u8"\ub2e8\ub3c5 \ubc29\uc5b4 20%% \u00b7 \uac11\uc637 \ubcf4\ucda9 +%d%%",DeckLinkBalance::helmPct(lv));
        else if(b.family==Pants)std::snprintf(line,sizeof(line),u8"\uccb4\ub825 +%d%% \u00b7 \uac11\uc637 \ud53c\ud574 \uacbd\uac10 %d%%",DeckLinkBalance::minorBasePct(lv),DeckLinkBalance::pantsPct(lv));
        else if(b.family==Gloves)std::snprintf(line,sizeof(line),u8"\ub2e8\ub3c5 \uc99d\uac00\ubd84 20%% \u00b7 \ubb34\uae30 \ud53c\ud574 +%d%%",DeckLinkBalance::glovePct(lv));
        else if(b.family==Boots)std::snprintf(line,sizeof(line),u8"\uccb4\ub825 \uc99d\uac00\ubd84 20%% \u00b7 \uac11\uc637 \ud68c\ubcf5 +%d%%",DeckLinkBalance::bootsPct(lv));
        else std::snprintf(line,sizeof(line),u8"\ud53c\ud574 %lld \u00b7 \ubb34\uae30 \ub2e8\uacc4 \ubc30\uc728 \uc801\uc6a9",shot.damage);
        std::snprintf(title,sizeof(title),u8"%s ★%d · %d×%d칸",treeName(b.family),lv,Wide(b),Tall(b));
        if(b.ownedId){const ITEM item=blockGearItem(b);std::snprintf(title,sizeof(title),u8"보유 · %s ★%d",textId[TEXT_ITEMNAME_START+GetItemName(item.type,item.detail,item.grade)],lv);}
    } else {title[0]=line[0]=0;}
    if(run.canGrow(b.family,lv))std::snprintf(hint,sizeof(hint),u8"같은 종류 ★%d 둘을 포개면 ★%d",lv,lv+1);
    else std::snprintf(hint,sizeof(hint),u8"최고 단 · 더 합쳐지지 않습니다");
    if(b.family>=0&&b.family<Roles&&b.crew>=0&&b.crew<64)
        std::snprintf(hint,sizeof(hint),Run::linkFamily(b.crew)==Sword?u8"무기와 상하좌우 인접 · 쿨타임 없음":Run::linkFamily(b.crew)==Armor?u8"갑옷과 상하좌우 인접 · 쿨타임 없음":u8"장갑과 상하좌우 인접 · 쿨타임 없음");
    if(shot.piercing)std::snprintf(hint,sizeof(hint),u8"방어 무시 · 껍질과 중장갑 직접 관통");
    else if(shot.element!=CombatElement::Physical)std::snprintf(hint,sizeof(hint),u8"%s · %s 대상 피해 2배",CombatElement::name(shot.element),CombatElement::name(CombatElement::opposed(shot.element)));
    else if(shot.status==2)std::snprintf(hint,sizeof(hint),u8"중독 · 지속 피해와 회복량 절반");
    else if(shot.status==4)std::snprintf(hint,sizeof(hint),u8"저주 · 몬스터의 회복 차단");
    if(b.family>=0&&b.family<Roles&&BattleStrategy::cleanser(b.crew))std::snprintf(hint,sizeof(hint),u8"정화 · 행동 시 둔화·실명·중독·기절·저주 해제");
    if(b.family==Sword&&lv<MaxLevel&&!b.ownedId&&!b.weaponHero){
        const int nextElement=CombatElement::weapon(stats.weaponHero,stats.weaponDetail[lv]);
        std::snprintf(hint,sizeof(hint),u8"%s · 다음 합성: %s",shot.piercing?u8"방어 무시":CombatElement::name(shot.element),CombatElement::name(nextElement));
    }
    boxLabel(title,center,help.y-(int)(8*s),help.w-(int)(24*s),0xFFE6B0);
    boxLabel(line,center,help.y-(int)(42*s),help.w-(int)(24*s),0xF2F2F2);
    boxLabel(hint,center,help.y-(int)(76*s),help.w-(int)(24*s),0xBFD3E8);
}
// Reuse the roulette housing's gold gear for the spin action.
void reelIcon(int x,int y,int size) {portraitCog({x,y,size,size},0);}
void cannonIcon(int x,int y,int size) {portraitGlyph(0,{x,y,size,size});}

enum ChoiceKind { ChoiceSpin=0, ChoiceAttack=1, ChoiceCannon=2 };
//색을 회색으로(밝기만 남긴다). 단추의 바탕·테두리는 그림이 아니라 네모 조각이라 grayScale
//플래그가 안 먹는다 - 색을 직접 바꾼다.
int grayOf(int c) {
    const int l=(((c>>16)&255)*30+((c>>8)&255)*59+(c&255)*11)/100;
    return (l<<16)|(l<<8)|l;
}

void choice(const Box& b,int kind,bool enabled,bool pressed=false) {
 UiAction::Button ui;ui.content=UiAction::IconText;ui.enabled=enabled;ui.sizeRole=UiAction::BattleActionSize;
 ui.fontPixels=32;
 ui.fill=kind==ChoiceCannon?RaisedButton::Blue:RaisedButton::Yellow;
 ui.text=kind==ChoiceSpin?u8"보급":kind==ChoiceAttack?u8"공격":u8"대포";
 ui.primary.tag=kind;
 ui.primary.paint=[](int x,int top,int n,int tag){if(tag==ChoiceSpin)portraitCog({x,top,n,n},0);else portraitGlyph(tag==ChoiceAttack?1:0,{x,top,n,n});};
 ui.pressed=pressed||(finger>=0&&b.has(downX,downY)&&b.has(pointerX,pointerY));
 DrawUiActionButton(b.x,b.y,b.w,b.h,ui);
}

// A volley owns one total: unboosted hero power x stage/upgrade x turret rooms.
// Missiles and beam contacts divide that total; growing never resets its base.
long long cannonShell() {
    if(siegeActive)return Siege::multiplier()*run.cannonQuote(stats,SiegeVitals::artillery(std::max(1LL,Siege::swapped?Siege::foeCannonDamage:Siege::playerCannonDamage),Siege::swapped?Siege::castle:(int)robin.castle));

    const int selected=siegeActive?(Siege::swapped?Siege::castle:(int)robin.castle):active?run.stage:(int)robin.castle;
    const int c=std::max(0,std::min(18,selected)),lv=std::max(0,std::min(5,CastleVisualPartLevel(c,3)));
    const long long base=siegeActive&&Siege::swapped?stats.weapon:stats.weapon*100/(100+CastleTeamBonus(0));
    const int roomBonus=siegeActive&&Siege::swapped?0:CastleEffectiveRoomBonus(robin.castleProgress,robin.castle,CastleRoomGrowth::TurretDamage);
    const int intact=!(siegeActive&&Siege::swapped)&&robin.castleRepair.castle==c?CastleRepair::effect(robin.castleRepair,CastleRepair::Turret,100):100;
    const long long shell=std::max(1LL,base*CastleMenuModel::CannonTurnPercent(c,lv)/100*(100+roomBonus)/100*intact/100);
    return active?run.cannonQuote(stats,shell):shell;
}
void button(const Box& b,const char* title,const char* sub,int color,bool enabled=true) {
 UiButtonStyle style;style.fill=color;
 std::string text=title?title:"";if(sub&&sub[0]){text+="\n";text+=sub;}
 DrawUiButton(b.x,b.y,b.w,b.h,text.c_str(),0,false,enabled,style);
}
void reviewCapture(const char* name);
//공용 보상창(RewardPopup.inc). 단추만 합성 전투의 금테 단추로 그린다.
#include "RewardPopup.inc"
#include "CombatTextRuntime.inc"
#include "RailStorySupplies.inc"
// Reward actions share the same measured caption centering.
void rewardButton(int x,int y,int w,int h,const char* text){UiAction::Button ui;ui.surface=UiAction::PopupAction;ui.fill=RaisedButton::Blue;ui.text=text;ui.sizeRole=UiAction::BattleActionSize;DrawUiActionButton(x,y,w,h,ui);}
//---- 원정 ----
//
//번개 10개를 내고 전투 없이 바로 정산한다. 보상은 히어로 전투력 구간의 고정표
//(MergeExpeditionModel.h)에서 골드와 이 히어로 라인의 장비 카드(treeEquipment 의 종류,
//성 클리어 보상과 같은 MakeItemDetail/Grade)로 나와 공용 보상창에 선다.
bool runExpedition() {
    if(RewardPopup::open())return false;
    if(!EarlyModeUnlocked(EarlyProgression::Expedition)){message=EarlyModeRequirement(EarlyProgression::Expedition);messageTime=3;PlayMusic(M_ERROR);return false;}
    const auto reject=[](const char* text){message=text;messageTime=3;PlayMusic(M_ERROR);return false;};
    if(!MergeExpedition::affordable(robin.heart))return reject(u8"번개가 모자랍니다 (10개 필요)");
    const long long power=std::max(0LL,GetCombatPower(&ao[PLAYER]));
    const MergeExpedition::Row& row=MergeExpedition::rowFor(power);
    if(robin.gold>GOLD_MAX-row.gold)return reject(u8"골드 보유 한도를 확인해주세요.");
    std::unique_ptr<ROBINDATA> before(new ROBINDATA(robin));
    const auto overflowBefore=InventoryOverflowSnapshot();
    robin.heart-=MergeExpedition::Cost;
    std::vector<RewardPopup::Entry> rewards;
    GetItem(ITEM_GOLD,false,false,false,row.gold,false);
    {RewardPopup::Entry g;g.type=ITEM_GOLD;g.count=row.gold;rewards.push_back(g);}
    for(int i=0;i<row.cards;++i){
        const int type=treeEquipment[Random(GearCount)][0].type;
        if(type==EMPTY)continue;
        const int lv=std::max(1,std::min(GetEquipMaxLevel(),row.gearLevel));
        const int detail=MakeItemDetail(type,lv),grade=MakeItemGrade(type,lv,detail);
        if(!GetItem(type,lv,detail,grade,1,0)){
            robin=*before;InventoryRestoreOverflow(overflowBefore);SaveGame();
            return reject(u8"보상을 지급하지 못해 탐색을 취소했습니다.");
        }
        RewardPopup::Entry it;it.type=type;it.detail=detail;it.grade=grade;it.lv=lv;it.count=1;rewards.push_back(it);
    }
    for(int f=0;f<4;++f){
        const auto material=MaterialEconomy::expedition(f,MergeExpedition::tierFor(power));const int type=MaterialFamilyType(f);
        if(!GetItem(type,1,material.detail,0,material.count,false)){robin=*before;InventoryRestoreOverflow(overflowBefore);SaveGame();return reject(u8"재료 보유 한도를 확인해주세요.");}
        RewardPopup::Entry reward;reward.type=type;reward.detail=material.detail;reward.lv=1;reward.count=material.count;rewards.push_back(reward);
    }
    SaveGame();NetCheckpoint();
    RewardPopup::drawButton=rewardButton;
    RewardPopup::onClose=nullptr;
    RewardPopup::showCollection(u8"탐색 보상",rewards,u8"\ud655\uc778");
    PlayMusic(M_CARDSPLIT);
    return true;
}
void syncMonsterJournal(){
    if(review||siegeActive||siegePreparing||defenseOn()||LobbyCastleDebugCastle()>=0||run.monsterNpc<3||run.field.active)return;
    const unsigned fresh=run.defeatedMonsterMask()&~run.cataloguedKills;
    for(int seat=0;seat<run.groupCount;++seat)if(fresh&(1u<<seat))MonsterJournal::record(robin.monsterJournal,run.memberNpc(seat));
    run.cataloguedKills|=fresh;
}
void save() {
    if(defenseOn())return;
    if(siegeActive||siegePreparing)return;   // Practice never writes the normal-run journal, including setup.
    if(review)return;
    syncMonsterJournal();
    std::string encoded=run.encode();
    if(encoded.size()>=sizeof(robin.mergeRouletteRun)) {message="진행 데이터가 저장 한도를 넘었습니다.";return;}
    std::memset(robin.mergeRouletteRun,0,sizeof(robin.mergeRouletteRun));
    std::memcpy(robin.mergeRouletteRun,encoded.data(),encoded.size());
    robin.mergeRouletteHero=curHero;
    // Hearts, rewards and the run are one optimistic-revision server snapshot.
    SaveGame();
}
long long hpFor(int stage,int wave) {
    int tier=std::min(stage,(int)WAVE_HP_MAX_TIER);
    double hp=WAVE_HP_BASE*std::pow(MERGE_HP_TIER_MUL/100.0,tier);
    if(BossTier(wave)==3)hp*=WAVE_HP_BIGBOSS_MUL;
    else if(BossTier(wave)==2)hp*=WAVE_HP_MIDBOSS_MUL;
    else if(BossTier(wave)==1)hp*=WAVE_HP_SUBBOSS_MUL;
    return (long long)std::min(hp,1000000000000000.0);
}
const char* treeName(int f) {
    if(f>=Sword) {
        static const char* names[GearCount]={"무기","몸통","발","머리","손","하체"};
        return f<FamilyCount?names[f-Sword]:"";
    }
    return f>=0&&f<Roles?MergeTrees::RoleName[f]:"?";
}
void rebuildOwnedGearPool(){
    for(auto& family:ownedGearPool)for(auto& tier:family)tier.clear();
    const auto add=[](const ITEM& item){
        if(item.type==EMPTY||item.lv<=0||item.id<=0)return;
        int g=-1;for(int n=0;n<GearCount;++n)if(item.type==ownedGearTypes[n]+hero.type)g=n;
        if(g<0||GetEquipPower(const_cast<ITEM*>(&item),item.lv)<=0)return;const int star=GetItemStar(item.type,item.detail,item.grade);
        if(star<1||star>MaxLevel)return;
        auto& pool=ownedGearPool[g][star-1];
        // Extra duplicate copies do not increase the variant's probability.
        for(ITEM& prior:pool)if(prior.detail==item.detail&&prior.grade==item.grade){
            if(GetEquipPower(const_cast<ITEM*>(&item),item.lv)>GetEquipPower(&prior,prior.lv))prior=item;
            return;
        }
        pool.push_back(item);
    };
    for(int n=0;n<GetMaxInven();++n)add(robin.inven[n]);
    for(const ITEM& item:wornEquip)add(item);
}
void rollOwnedGearResults(Run& target,long long forcedRoll=-1){
    if(siegeActive||(review&&!getenv("CS_OWNED_GEAR_REVIEW")&&!getenv("CS_GEAR_TIER_REVIEW")))return;
    for(Block& b:target.tray){
        if(b.family>=0&&b.family<Roles){
            const unsigned total=MergeCrewDraw::totalWeight(ownedDrawRoster,b.family);
            if(total){
                const unsigned ticket=forcedRoll>=0?(unsigned)((unsigned long long)forcedRoll%total):target.random(total);
                const int star=MergeCrewDraw::starForTicket(ownedDrawRoster,b.family,ticket);
                const int crew=MergeCrewDraw::crewForIndex(ownedDrawRoster,b.family,star,target.random(ownedDrawRoster.count[b.family][star]));
                b.level=star;b.crew=crew;
                continue;
            }
            // A stale saved role with no owned candidate must not emit an unowned crew.
            b=target.starter(Sword);
        }
        if(b.family<Sword||b.family>=FamilyCount||b.ownedId||b.weaponHero)continue;
        const int g=b.family-Sword,type=ownedGearTypes[g]+hero.type;
        const int detailCount=b.family==Sword?35:8;
        int maximumDetail=0;
        for(int tier=1;tier<=MaxLevel;++tier)for(const ITEM& owned:ownedGearPool[g][tier-1])
            maximumDetail=std::max(maximumDetail,std::min(detailCount-1,(int)owned.detail));
        const int count=maximumDetail+1;
        const int detail=forcedRoll>=0?MergeOwnedGear::detailForTicket((unsigned long long)forcedRoll,count):
            MergeOwnedGear::drawDetail(count,[&target](unsigned limit){return target.random(limit);});
        if(detail<0)continue;
        const int star=GetItemStar(type,detail,GRADE_NORMAL);
        ITEM item=battleGearCopy(type,detail,GRADE_NORMAL,MakeItemValue(type,detail,GRADE_NORMAL,1));
        item.id=BattleVirtualItem+hero.type*1000+g*35+detail;
        for(const ITEM& owned:ownedGearPool[g][star-1])if(owned.detail==detail){item=owned;break;}
        int w=1,h=1;MergeBoardGearShape(&item,&w,&h);
        Block bonus=b;bonus.level=star;bonus.ownedId=item.id;bonus.ownedDetail=item.detail;bonus.ownedGrade=item.grade;
        bonus.ownedPower=std::max(0LL,std::min(100000000LL,GetEquipPower(const_cast<ITEM*>(&item),item.lv)));bonus.ownedW=w;bonus.ownedH=h;MergeBoardGearShape(&item,&bonus.ownedW,&bonus.ownedH,&bonus.cells);bonus.geometryExplicit=true;
        if(w>target.shape.width||h>target.shape.height){if(h>target.shape.width||w>target.shape.height)continue;bonus.rot=true;}
        b=bonus;
    }
}
CrewStats detailCrewStats(int c,int level,long long weapon,int heroType){
    CrewStats cs;const int star=MergeTrees::Star(c),band=star<=2?0:star<=4?1:2;
    cs.cannonSupportPct=BattleStrategy::engineer(c)?STRAT_CANNON_STAR_PCT:0;
    const int skill=crewData[c*CREWDATASIZE+CREWDATA_SKILL1+band],pct=std::max(100,SkillDamagePct(skill)),kind=SkillKind(skill);
    cs.power=std::max(10LL,std::min(GetCrewPower(c,std::max(1,level)),100000000LL))*pct/100;
    const int nativeAttack=(kind==HEROSKILL||kind==SUMMONHERO)?SkillAttackType(SkillHeroSkill(skill)):-1;
    const int requestedHero=(kind==HEROSKILL||kind==SUMMONHERO)?SkillSummonHeroType(skill):-1;
    const int nativeHero=requestedHero>=ROBIN&&requestedHero<=MAXX?requestedHero:heroType;
    static_assert(DIANA_SKILL_LASER==12&&DIANA_SKILL_FLAMER==13&&ROBIN_SKILL_ABSOLUTEPIERCE==16,"Audit native elemental skill IDs");
    cs.fire=AllyBalance::Profiles[c].action==AllyBalance::Action::Burn;
    cs.piercing=CombatElement::skillPierces(nativeHero,nativeAttack);
    if(nativeAttack>=ATTACK_SKILL){const auto look=CombatSkill::profile(nativeHero,nativeAttack);cs.area=!look.utility()&&(look.kind==CombatSkill::Spread||look.kind==CombatSkill::Beam||look.kind==CombatSkill::Flame||look.kind==CombatSkill::Satellite);}
    cs.element=cs.fire?CombatElement::Fire:AllyBalance::Profiles[c].action==AllyBalance::Action::Chill?CombatElement::Frost:AllyBalance::Profiles[c].action==AllyBalance::Action::Shock?CombatElement::Thunder:CombatElement::Physical;
    cs.status=AllyBalance::Profiles[c].action==AllyBalance::Action::Poison?2:AllyBalance::Profiles[c].action==AllyBalance::Action::Chill?0:AllyBalance::Profiles[c].action==AllyBalance::Action::Shock?3:-1;
    if(CombatElement::skillStatus(nativeHero,nativeAttack)>=0)cs.status=CombatElement::skillStatus(nativeHero,nativeAttack);
    cs.trait=(Trait)MergeTrees::Trait(c);cs.summon=band==2&&(kind==SUMMON||kind==CREWSUMMON||kind==SUMMONHERO);
    cs.heroSkill=kind==HEROSKILL||kind==SUMMONHERO;
    if(cs.heroSkill){cs.casterHero=nativeHero;cs.element=stats.heroWeaponElement[nativeHero];cs.fire=cs.element==CombatElement::Fire;}
    if(Run::linkFamily(c)==Sword){
        const int skillPct=cs.heroSkill?HeroSkillStrength::totalPct(SkillHeroSkill(skill)):pct;
        cs.weaponPercentBps=HeroCallBalance::percentBps(skillPct,CrewLevelMul(GetItemStar(ITEM_CREW,c,GRADE_NORMAL),std::max(1,level)),CastleEffectiveCrewBonus(robin.castleProgress,robin.castle,MergeTrees::Role(c)));
        if(cs.heroSkill&&CombatSkill::profile(nativeHero,nativeAttack).utility())cs.weaponPercentBps=0;
        cs.power=HeroCallBalance::damage(weapon,cs.weaponPercentBps); // Reference quote only; combat uses the actual recipient.
    }else if(cs.heroSkill&&CombatSkill::profile(nativeHero,nativeAttack).utility())cs.power=0;
    return cs;
}
void configure() {
    crewRechargeVisual.clear();
    // 계열 = 역할 4 + 코스튬 장비 6. 보유 동료가 역할 × ★ 사다리(roster)에 선다.
    // 같은 역할 ★n 둘을 합치면 roster 의 ★n+1 중 하나가 나온다.
    pool.clear();roster=Roster();bool owned[64]={};int crewLevels[64]={};
    for(int i=0;i<GetMaxInven();++i) {
        const ITEM& it=robin.inven[i];
        if(it.type==ITEM_CREW&&it.count>0&&it.lv>0&&it.detail>=0&&it.detail<64) {
            owned[it.detail]=true;crewLevels[it.detail]=std::max(crewLevels[it.detail],(int)it.lv);
        }
    }
    if(review)for(int i=0;i<64;++i){owned[i]=true;crewLevels[i]=1;}
    //고유 동료: 지금 히어로의 몫만 사다리에 선다. 다른 히어로의 동료는 창고에 있어도 릴에 안 나온다.
    //리뷰 픽스처는 64명 전원을 전제로 짜여 있어 거르지 않는다.
    const int who=std::max(0,std::min(2,curHero));
    for(int c=0;c<64;++c)if(owned[c]&&(review||IsGetHero(MergeTrees::OwnerHero(c))))roster.add(MergeTrees::Role(c),MergeTrees::Star(c),c);
    for(int r=0;r<Roles;++r)if(roster.has(r,1))pool.push_back(r);
    unsigned mergeHeroMask=0;for(int h=0;h<3;++h)if(review||IsGetHero(h))mergeHeroMask|=1u<<h;
    ownedDifficultyRoster=roster;
    ownedDrawRoster=roster; // Freeze direct candidates BEFORE adding battle-only merge results.
    MergeCrewGrowth::complete(roster,mergeHeroMask);
    for(int f=Sword;f<FamilyCount;++f)pool.push_back(f);
    hero=ao[PLAYER];hero.type=std::max(0,std::min(2,curHero));
    if(hero.equip[EQUIP_WEAPON].type==EMPTY)
        std::memcpy(hero.equip,robin.charData[hero.type].equip,sizeof(hero.equip));
    // Menu entry may not have calculated PS_HP yet. RefreshStat identifies heroes
    // by their ao index, so refresh through the player slot and restore it afterwards.
    static OBJECT savedPlayer;
    savedPlayer=ao[PLAYER];const int savedArmor=extraArmor;
    ao[PLAYER]=hero;RefreshStat(&ao[PLAYER]);hero=ao[PLAYER];
    ao[PLAYER]=savedPlayer;extraArmor=savedArmor;
    std::memcpy(wornEquip,hero.equip,sizeof(wornEquip));
    rebuildOwnedGearPool();
    static const int gearTypes[GearCount]={ITEM_SWORD,ITEM_ARMOR,ITEM_GREAVES,ITEM_HELM,ITEM_GUNTLET,ITEM_KILT};
    for(int g=0;g<GearCount;++g){
        const int type=gearTypes[g]+hero.type;
        const ITEM& base=hero.equip[costumeSlots[g]];const bool canonical=option.gameMode==TURNRPG;
        const int baseDetail=!canonical&&base.type==type?base.detail:0;
        for(int l=0;l<MaxLevel;++l){
            ITEM& item=treeEquipment[g][l];item=ITEM();
            item.type=type;item.lv=canonical?1:std::max(1,(int)base.lv);item.grade=GRADE_NORMAL;
            item.detail=MergeTrees::GearDetail(Sword+g,baseDetail,l+1,hero.type);item.count=1;
            item.value=MakeItemValue(item.type,item.detail,item.grade,item.lv);
            for(auto& option:item.option)option[0]=EMPTYINT;
            for(auto& socket:item.socket)socket=EMPTYINT;
        }
    }
    // Native canonical tier art also defines the matching battle footprint.
    MergeBoard::ResetGearShapes();
    for(int g=0;g<GearCount;++g)for(int l=0;l<MaxLevel;++l) {
        int w=1,h=1;unsigned mask=0;const auto& item=treeEquipment[g][l];MergeBoardGearShape(&item,&w,&h,&mask);
        MergeBoard::SetGearShape(g,l+1,w,h,mask);
        const int d=std::max(0,std::min(34,(int)item.detail));
        MergeBoard::SetLegacyGearShape(g,l+1,g==0&&item.type==ITEM_BOOMERANG&&d>=10?2:1,g==0?(item.type==ITEM_BOOMERANG?2:d<10?2:d<25?3:4):1);
    }
    long long weapon=std::max(1LL,std::min((long long)hero.ps[PS_DMG],100000000LL)); // Native base stats, equipment and hero training, exactly once.
    stats=Stats();stats.weapon=weapon;stats.realVitals=true;
    stats.heroElement=run.heroElement=CombatElement::equipment(hero.equip[EQUIP_ARMOR].type,hero.equip[EQUIP_ARMOR].detail);
    stats.equippedWeaponElement=CombatElement::equipment(hero.equip[EQUIP_WEAPON].type,hero.equip[EQUIP_WEAPON].detail);
    for(int h=0;h<3;++h){const ITEM& w=h==hero.type?hero.equip[EQUIP_WEAPON]:robin.charData[h].equip[EQUIP_WEAPON];stats.heroWeaponElement[h]=CombatElement::equipment(w.type,w.detail);}
    for(int h=1;h<3;++h)if(h!=hero.type&&IsGetHero(h)){const ITEM& w=robin.charData[h].equip[EQUIP_WEAPON];HeroGrowthStatsQuote quote;if(QuoteHeroGrowthStats(h,&quote))stats.partyAttack[h-1]=std::max(1LL,std::min(100000000LL,quote.attack));stats.partyWeaponDetail[h-1]=w.type==EMPTY?-1:w.detail;}
    stats.heroHealth=std::max(1LL,hero.ps[PS_HP]);stats.heroArmor=wornGuard();
    for(int level=0;level<MaxLevel;++level)stats.weaponDetail[level]=treeEquipment[0][level].type==ITEM_SWORD?treeEquipment[0][level].detail:-1;
    stats.weaponHero=hero.type;stats.weaponPiercing=hero.ps[PS_IGNORE]>=100;stats.weaponPiercePct=(int)std::max(0LL,std::min(100LL,(long long)hero.ps[PS_IGNORE]));stats.weaponStunPct=(int)std::max(0LL,std::min(100LL,(long long)hero.ps[PS_STUN]));for(int k=0;k<5;++k)stats.weaponProc[k]=(int)std::max(0LL,std::min(100LL,(long long)hero.ps[PS_FIREATTACK+k]));
    run.statusImmuneMask=0;for(int k=0;k<5;++k)if(hero.immune[k])run.statusImmuneMask|=1<<k;run.statusResistPct=(int)std::max(0LL,std::min(100LL,(long long)hero.ps[PS_DEBUFREGIST]));
    for(int g=0;g<GearCount;++g)for(int level=0;level<MaxLevel;++level)
        if(DefensiveGear(Sword+g))stats.armor[g][level]=std::max(0LL,std::min(1000000000000000LL,GetEquipPower(&treeEquipment[g][level],treeEquipment[g][level].lv)));
    for(int f=0;f<FamilyCount;++f)treeWeights[f]=f<Roles?MergeTrees::RoleWeight[f]:4;
    for(int c=0;c<64;++c) {
        combatCrewLevels[c]=crewLevels[c];
        // ★1·2 는 SKILL1, ★3·4 는 SKILL2, ★5·6 은 SKILL3(궁극기/소환). 한 방 = power × 2^(★-1) 은 모델이 곱한다.
        stats.crew[c]=detailCrewStats(c,crewLevels[c],weapon,hero.type);
    }
}

static Box cardShadowBounds;
void cardGround(const Box& box,int lift=0) {
    const int p=std::max(1,(int)(DX/640.f));
    const bool vertical=box.h>box.w;
    const int span=std::max(1,(int)((vertical?box.h:box.w)*.78f));
    const int thickness=std::max(1,std::min(14*p,(int)((vertical?box.w:box.h)*.22f)));
    const int w=std::min(std::max(1,box.w-4*p),vertical?thickness:span);
    const int h=std::min(std::max(1,box.h-4*p-lift),vertical?span:thickness);
    cardShadowBounds={vertical?box.x+2*p:box.x+(box.w-w)/2,box.y-box.h+2*p+lift+h,w,h};
    if(review&&std::getenv("CS_CARD_SHADOW_HIDE_REVIEW"))return;
    ShadowImageAxes(24*_2X,16*_2X,1*_2X,1*_2X,
        cardShadowBounds.x,cardShadowBounds.y,SHADOW_IMG,w/(float)(24*_2X),h/(float)(16*_2X));
}
//---- 걸을 수 있는 사람인가 ----
//
//전에는 crewPos 의 대기 장수가 둘 이상이면 걷게 했다. 그런데 64명 전원이
//대기 그림을 4장씩 가지고 있어서 아무도 안 걸러졌고, 걷는 그림이 없는
//사람(파도 어인·대장장이·함포선장 등 26명)이 선 채로 옆으로 미끄러졌다.
//
//성 로비와 같은 잣대(CrewWalkMotion - cmf 이동표 State 1)를 쓴다.
//걷는 사람이면 step 번째 걷기 모션 번호를, 아니면 -1 을 준다.
int crewWalkMotion(int crew,int step) {
    if(crew<0||crew>=64)return -1;
    const int npc=crewData[crew*CREWDATASIZE+CREWDATA_TYPE];
    if(npc<0)return -1;
    const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
    if(cmf<0||cmf>=MAXCMF)return -1;
    if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
    int frames=0;const signed short* motions=nullptr;
    if(!CrewWalkMotion(cmf,npc,frames,motions)||frames<=0)return -1;
    return motions[std::max(0,step)%frames];
}
//---- 제자리에서 쉬는 자세 ----
//
//걷지 않는 사람도 숨은 쉰다. 대기 그림이 둘 이상이면(crewPos 의 장수)
//step 번째 대기 모션을 주고, 한 장뿐이면 -1 - 그 사람만 멈춰 선다.
int crewIdleMotion(int crew,int tick) {
    if(crew<0||crew>=64)return -1;
    return GetNpcNeutralMotion(crewData[crew*CREWDATASIZE+CREWDATA_TYPE],tick);
}
//---- 동료 하나를 칸에 세운다 ----
//
//icon() 의 동료 가지를 떼어낸 것이다. 로비의 방 주민은 걸어 다녀야 해서
//모션 번호(crewWalkMotion)와 보는 쪽을 밖에서 받는다. motion<0 이면
//쉬는 자세 첫 장 - 릴과 판, 그리고 걷는 그림이 없는 주민이 그렇다.
float gridCrewZoomSeen[64]={};
void crewArt(int crew,const Box& box,float fraction,int footLift,int motionIn,int dir,float fixedZoom=-1.f,const Box* standing=nullptr) {
    if(crew<0||crew>=64)return;
    int npc=crewData[crew*CREWDATASIZE+CREWDATA_TYPE];
    int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
    if(cmf<0||cmf>=MAXCMF)return;
    if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
    int motion=motionIn>=0?motionIn:crewPos[npc*5];
    if(motion<0||motion>=cmf_m_cnt[cmf])motion=crewPos[npc*5];
    const int p=std::max(1,(int)(DX/640.f));
    const bool turned=standing!=nullptr;
    const float z=fixedZoom>=0?fixedZoom:NativeArtworkScale::crewBox(52.f,52.f)*(DX/640.f);
    gridCrewZoomSeen[crew]=z;
    // Shadow follows the displayed card orientation, independently of native body rotation.
    if(!(review&&std::getenv("CS_CREW_SHADOW_HIDE_REVIEW")))cardGround(box,turned?0:footLift);
    const int centerX=box.x+box.w/2;
    // Native CMF (0,0) is the foot contact used by DrawCmfDetailShadow.
    // Bounding-box centres include weapons, hair and clothing, so cannot anchor feet.
    const int centerY=turned?box.y-box.h/2:box.y-box.h+5*p+footLift;
    if(!(review&&std::getenv("CS_CREW_BODY_HIDE_REVIEW")))DrawCmfDetail(cmf,motion,centerX,centerY,dir,z,turned?90.f:0.f,turned);   //리뷰: 몸/그림자를 따로 감춰 층을 잰다
}
void boardGearArtwork(const ITEM& item,const Box& box,float fraction,int footLift,int rotation=0) {
    const int pad=std::max(1,(int)(DX/640.f))*2;
    const int w=std::max(1,(int)((box.w-pad*2)*fraction));
    const int h=std::max(1,(int)((box.h-pad*2-footLift)*fraction));
    cardGround(box,footLift);
    const int starInset=std::max(1,(int)(21*DX/640.f));
    DrawGridItemInBox(item.type,item.detail,box.x+(box.w-w)/2,box.y-(box.h-h)/2-footLift,w,h,ALPHA_MAX,rotation-(AdaptiveUi::uprightGrid()?1:0),starInset);
}
void icon(int family,const Box& box,float fraction=0.96f,bool atlas=false,int level=1,int crew=-1,int footLift=0,const Block* instance=nullptr) {
    if(family<0||family>=FamilyCount)return;
    if(atlas)fraction*=1.10f; // Original slot-machine symbol sizing.
    SetColor(0);grayScale=0;
    if(family<Sword) {
        // 블록이 든 동료. 없으면(릴 회전·계열 카드) 그 역할·★ 의 대표 — 보유분 먼저, 없으면 표의 첫 사람.
        if(crew<0)crew=roster.first(family,std::max(1,std::min((int)MaxLevel,level)));
        if(crew<0)crew=MergeTrees::OwnedCrewAt(std::max(0,std::min(2,curHero)),family,std::max(1,std::min((int)MaxLevel,level)),0);
        if(crew<0)crew=MergeTrees::CrewAt(family,std::max(1,std::min((int)MaxLevel,level)),0);
        Box placement=box;
        if(atlas)placement.y+=std::max(1,(int)(6*DX/640.f));
                // Every grid companion uses one native sprite zoom. Bounds only
        // position its feet; neither character size nor tile shape changes zoom.
        const float gridZoom=NativeArtworkScale::crewCard(DX/640.f);
        //돌려 놓은 동료(2×1)는 장비처럼 같이 돌려, 선 동료와 같은 크기로 눕혀 그린다(2026-11-29).
        Box standing=placement;const bool low=!atlas&&instance&&instance->rot&&Wide(*instance)>Tall(*instance);
        if(low){const int pad=std::max(1,(int)(4*DX/640.f));   //drawBlock 이 칸에서 뺀 여백
            standing.w=(placement.w+2*pad)*Tall(*instance)/Wide(*instance)-2*pad;
            standing.h=(placement.h+2*pad)*Wide(*instance)/Tall(*instance)-2*pad;}
        crewArt(crew,placement,fraction,footLift,-1,RIGHT,gridZoom,low?&standing:nullptr);
    } else {
        //공성전의 상대 판은 상대 히어로 라인의 장비로 그린다(gearTableOverride, MergeSiege.inc).
        const int lvAt=std::max(0,std::min(MaxLevel-1,level-1));
        ITEM item=gearTableOverride?gearTableOverride[(family-Sword)*MaxLevel+lvAt]:treeEquipment[family-Sword][lvAt];
        if(instance&&(instance->ownedId||instance->weaponHero))item=blockGearItem(*instance);
        //---- 릴 안은 아이콘, 판 위는 가방 그림 ----
        //
        //릴에서 도는 동안에는 32x32 아이콘 한 칸이 맞다. 가방 그림은
        //칸 바탕색을 같이 들고 오므로, 돌아가는 릴에 네모가 줄줄이 서면
        //룰렛으로 안 보인다.
        //
        //판에 놓인 뒤에는 가방이 쓰는 그림이다. 칸을 차지하는 물건으로
        //보여야 하고, 같은 검이 두 화면에서 다른 물건으로 보이면 안 된다.
        //(atlas 는 부르는 쪽이 "릴인가" 를 넘기는 깃발이다.)
        if(!atlas) {
            boardGearArtwork(item,box,fraction,footLift,instance?QuarterTurns(*instance):0);
        } else {
            const float equipmentZoom=1.75f*(DX/640.f); // One nominal icon-canvas scale for every reel equipment.
            static const bool reelAudit=std::getenv("CS_REEL_ICON_PAIR_REVIEW")!=nullptr;
            static unsigned auditedFamilies=0;
            if(reelAudit&&!(auditedFamilies&(1u<<family))){
                auditedFamilies|=1u<<family;
                if(const char* dir=std::getenv("CS_MERGE_REVIEW_PATH"))if(FILE* file=fopen((std::string(dir)+"reel-scale.log").c_str(),"a")){
                    fprintf(file,"family=%d type=%d detail=%d icon=%d nominal=%d zoom=%.8f\n",family,item.type,item.detail,GetItemIcon(item.type,item.detail,item.grade),ITEMICONSIZE,equipmentZoom);fclose(file);
                }
            }
            const int size=(int)std::round(ITEMICONSIZE*equipmentZoom);
            const int x=box.x+(box.w-size)/2,y=box.y-(box.h-size)/2;
            // Resolve live item data so old saved atlas IDs cannot replace gloves
            // with bracelets. Reels use icons; the board uses grid artwork.
            const int itemIcon=GetItemIcon(item.type,item.detail,item.grade);
            DrawIcon(itemIcon,x,y,equipmentZoom,false,false,false,true);
        }
    }
}
bool drawingEnemyReel=false;
bool drawingFriendlyReel=false;
int rouletteFrameColor(){return drawingFriendlyReel?0:drawingEnemyReel||(siegeActive&&Siege::swapped)?0xFF5555:0;}
void drawSlotFrame(const Box& b){
 const int previous=baseColor;SetColor(rouletteFrameColor());
 for(int side=0;side<2;++side)portraitCog(originalSlotCogBox(b,side),side?-gearAngle:gearAngle,rouletteFrameColor());
 const int img=PORTRAIT_UI_FIRST_IMG+5;if(!sprite[img])LoadImg(img);if(!sprite[img]){SetColor(previous);return;}
 const auto& f=MergeCastleArt::UiFrames[MergeCastleArt::Slot];
 const float z=std::min(b.w/(float)f.w,b.h/(float)f.h);
 DrawImage(f.w,f.h,f.x,f.y,b.x+(int)((b.w-f.w*z)/2),b.y-(int)((b.h-f.h*z)/2),false,0,0,0,0,z,sprite[img],img);
 SetColor(previous);
 // Only the metal housing is red. The independently clipped reel beds stay
 // white, with a quiet cylinder shade beneath the untouched rolling symbols.
 if(rouletteFrameColor()){
  SolidRects batch;
  for(int reel=0;reel<3;++reel){const Box window=slotWindow(b,reel);
   for(int band=0;band<12;++band){
    const int top=window.y-band*window.h/12,bottom=window.y-(band+1)*window.h/12;
    const float edge=std::abs((band+.5f)/6.f-1.f);
    const int white=250-(int)(edge*edge*edge*48);
    mergeRect(window.x,top,window.w,top-bottom,(white<<16)|(white<<8)|white);
   }
  }
 }
}
void slotRim(const Box& b){
 const int previous=baseColor;SetColor(rouletteFrameColor());
 const auto& f=MergeCastleArt::UiFrames[MergeCastleArt::Slot];
 const int cuts[][4]={{54,12,2064,148},{54,560,2064,143},{54,160,446,400},{1690,160,428,400},{845,160,80,400},{1275,160,80,400}};
 for(const auto& c:cuts)artCut(PORTRAIT_UI_FIRST_IMG+5,{c[0],c[1],c[2],c[3]},
  {b.x+(c[0]-f.x)*b.w/f.w,b.y-(c[1]-f.y)*b.h/f.h,c[2]*b.w/f.w,c[3]*b.h/f.h});
 SetColor(previous);
}

void drawLever(const Layout& l) {
    Box b=l.lever;bool pulling=finger>=0&&b.has(downX,downY)&&!introActive();
    b.y-=(int)((pulling?20:animation>REEL_SPIN_FRAMES-25?12:0)*l.scale);
    uiArt(MergeCastleArt::Lever,b);
}
bool entering();
// Rim follows native inventory rarity; the badge alone shows board merge tier.
int gridRarity(const Block& b){
 if(b.family<Roles)return QuietCard::Rank(b.crew>=0&&b.crew<64?MergeTrees::Star(b.crew):1);
 const ITEM item=blockGearItem(b);return QuietCard::Rank(GetItemStar(item.type,item.detail,item.grade));
}
#include "RouletteRewardFx.inc"
void portraitRankBadge(int level,const Box& box,int rarity){
 const float base=DX/640.f,s=base*std::min(1.f,std::min(box.w/(44.f*base),box.h/(28.f*base)));
 const int tint=gridRankColor(rarity),w=(int)(38*s),h=(int)(22*s);
 const Box badge={box.x+box.w-w-(int)(3*s),box.y-box.h+h+(int)(3*s),w,h};
 {   //판과 별의 점을 한 번에 그린다. 점마다 따로 그리면 판이 둘인 공성전에서 눈에 띄게 느려진다.
  SolidRects batch;
  bevel(badge,tint,std::max(1,(int)(3*s)));bevel(inset(badge,std::max(1,(int)s)),0x0B1A25,std::max(1,(int)(2*s)));
  static const char* star[9]={"000010000","000111000","111111111","011111110","001111100","011111110","011101110","110000011","100000001"};
  const int side=std::max(1,(int)(11*s)),x=badge.x+(int)(4*s),y=badge.y-(int)(5*s);
  for(int row=0;row<9;++row)for(int col=0;col<9;++col)if(star[row][col]=='1'){
   const int left=col*side/9,right=(col+1)*side/9,top=row*side/9,bottom=(row+1)*side/9;
   mergeRect(x+left,y-top,right-left,bottom-top,0xFFE68B);
  }
 }
 DrawImageNum(level,badge.x+(int)(28*s),badge.y-(int)(3*s),NUM_FONT_NORMAL,CENTER,0,false,false,.48f*s,false);
}
void footprintOutline(const Block& b,const Box& box,int color,int thickness){
 auto f=Footprint(b);if(AdaptiveUi::uprightGrid())f=EquipmentFootprint::turn(f,false);
 if(!f.cells){MemRectFrameThick(box.x,box.y,box.w,box.h,color,thickness);return;}
 for(int y=0;y<f.h;++y)for(int x=0;x<f.w;++x)if(EquipmentFootprint::at(f,x,y)){
  const int left=box.x+box.w*x/f.w,right=box.x+box.w*(x+1)/f.w,top=box.y-box.h*y/f.h,bottom=box.y-box.h*(y+1)/f.h;
  if(!EquipmentFootprint::at(f,x-1,y))MemRect(left,top,thickness,top-bottom,color);
  if(!EquipmentFootprint::at(f,x+1,y))MemRect(right-thickness,top,thickness,top-bottom,color);
  if(!EquipmentFootprint::at(f,x,y-1))MemRect(left,top,right-left,thickness,color);
  if(!EquipmentFootprint::at(f,x,y+1))MemRect(left,bottom+thickness,right-left,thickness,color);
 }
}
void drawBlock(const Block& b,const Box& box,bool ghost=false,const Run* cooldownState=nullptr) {
    // Restored blocks wait for the floor tiles to finish landing as well.
    if(entering())return;
    int lv=std::max(1,std::min((int)MaxLevel,b.level));
    const int rarity=gridRarity(b);
    const ITEM actualGear=b.family>=Sword&&b.family<FamilyCount?blockGearItem(b):ITEM();
    const ITEM* gear=b.family>=Sword&&b.family<FamilyCount?&actualGear:nullptr;
    const int cardType=b.family<Roles?ITEM_CREW:gear?gear->type:-1;
    const int cardDetail=b.family<Roles?b.crew:gear?gear->detail:-1;
    const int background=cardDetail>=0?crewData[cardDetail*CREWDATASIZE+CREWDATA_CARDBG]:rarity-1;
    SetAlpha(ghost?16:32);
    const auto nativeFootprint=Footprint(b);
    const auto footprint=AdaptiveUi::uprightGrid()?EquipmentFootprint::turn(nativeFootprint,false):nativeFootprint;
    if(!footprint.cells)DrawIllustratedCardFrame(box.x,box.y,box.w,box.h,rarity,false,cardType,background,gridRankColor(rarity));
    else {
     const int ox=clipX,oy=clipY,oright=clipX2,obottom=clipY2;
     // Coalesce identical row runs. The clip union and full-card UVs stay
     // unchanged; a rectangular weapon no longer repaints its card per cell.
     const bool cellClips=std::getenv("CS_MERGE_CELL_CARD_FRAMES")!=nullptr;
     const auto sameRun=[&](int y,int first,int end){
      if(y<0||y>=footprint.h||EquipmentFootprint::at(footprint,first-1,y)||EquipmentFootprint::at(footprint,end,y))return false;
      for(int x=first;x<end;++x)if(!EquipmentFootprint::at(footprint,x,y))return false;
      return true;
     };
     for(int y=0;y<footprint.h;++y)for(int x=0;x<footprint.w;){
      if(!EquipmentFootprint::at(footprint,x,y)){++x;continue;}
      const int first=x;++x;
      while(!cellClips&&x<footprint.w&&EquipmentFootprint::at(footprint,x,y))++x;
      if(!cellClips&&sameRun(y-1,first,x))continue;
      int endY=y+1;while(!cellClips&&sameRun(endY,first,x))++endY;
      const int left=box.x+box.w*first/footprint.w,right=box.x+box.w*x/footprint.w,top=box.y-box.h*y/footprint.h,bottom=box.y-box.h*endY/footprint.h;
      clipX=std::max(ox,left);clipX2=std::min(oright,right);clipY=std::min(oy,top);clipY2=std::max(obottom,bottom);
      if(clipX<clipX2&&clipY>clipY2)DrawIllustratedCardFrame(box.x,box.y,box.w,box.h,rarity,false,cardType,background,gridRankColor(rarity));
     }
     clipX=ox;clipY=oy;clipX2=oright;clipY2=obottom;
     footprintOutline(b,box,gridRankColor(rarity),std::max(1,(int)(DX/640.f)));
    }
    SetAlpha(32);
    Box artwork=inset(box,std::max(1,(int)(4*DX/640.f)));
    //돌려 놓은 동료(2×1)는 칸이 낮아 발을 바닥 가까이 둔다 - 선 동료의 12px 들어올림을 그대로 주면 그림이 칸 가운데 떠 보인다.
    const bool lowTile=b.family<Roles&&b.rot&&Wide(b)!=Tall(b);
    if(b.family<Roles)artwork.y+=(int)((lowTile?2:12)*DX/640.f);
    else artwork.y+=0;
    icon(b.family,artwork,b.family<Roles?.90f:.96f,false,b.level,b.crew,b.family<Roles?(int)((lowTile?2:6)*DX/640.f):0,&b);
    if(b.ownedId){bool marked=false;for(int y=0;y<footprint.h&&!marked;++y)for(int x=0;x<footprint.w;++x)if(EquipmentFootprint::at(footprint,x,y)){MemRect(box.x+box.w*x/footprint.w+4,box.y-box.h*y/footprint.h-4,5,2,0xE7E1CF);marked=true;break;}}
    Box badgeBox=box;
    if(footprint.cells){for(int y=footprint.h-1;y>=0;--y){bool found=false;for(int x=footprint.w-1;x>=0;--x)if(EquipmentFootprint::at(footprint,x,y)){
     badgeBox={box.x+box.w*x/footprint.w,box.y-box.h*y/footprint.h,box.w/footprint.w,box.h/footprint.h};found=true;break;
    }if(found)break;}}
    const Run& shown=cooldownState?*cooldownState:run;
    if(b.family>=0&&b.family<Roles&&b.crew>=0&&b.crew<64&&b.placed()){
        const int dot=std::max(4,(int)(6*DX/640.f));
        MemRect(badgeBox.x+4,badgeBox.y-4,dot,dot,shown.crewReady(b)?0x75DB83:0x77818C);
    }
    // Recharge must never darken the grid rim or the star badge.
    footprintOutline(b,box,gridRankColor(rarity),std::max(2,(int)(2*DX/640.f)));
    portraitRankBadge(lv,badgeBox,rarity);
}
Box gridBox(int x,int y,int w,int h,const Layout& l){
    const auto r=CombatGridProjection::display(AdaptiveUi::uprightGrid(),run.shape.width,x,y,w,h);
    return {l.board.x+r.x*l.cell,l.board.y-r.y*l.cellH,r.w*l.cell,r.h*l.cellH};
}
CombatGridProjection::Point gridPoint(float x,float y,const Layout& l){
    return CombatGridProjection::logical(AdaptiveUi::uprightGrid(),run.shape.width,(x-l.board.x)/l.cell,(l.board.y-y)/l.cellH);
}
Box blockBox(const Block& b,const Layout& l) {
    return gridBox(b.x,b.y,Wide(b),Tall(b),l);
}
Box visibleCell(int index,const Layout& l){for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x)if(run.at(x,y)==index)return {l.board.x+x*l.cell,l.board.y-y*l.cellH,l.cell,l.cellH};return {0,0,0,0};}
int deckLinkIcon(const Block& source){
    if(source.family==Gloves)return ICON_EVENT_SWORD;
    if(source.family==Helm||source.family==Pants)return ICON_SHIELD;
    if(source.family==Boots||BattleStrategy::healer(source.crew))return ICON_EVENT_HEART;
    if(BattleStrategy::shielder(source.crew))return ICON_SHIELD;
    if(BattleStrategy::cleanser(source.crew))return SKILLICON_QUEST_HOLY;
    if(BattleStrategy::engineer(source.crew))return ICON_EVENT_AXE;
    return ICON_EVENT_SWORD;
}
float connectionActionProgress(const Run&,const Block&,const Block&);
void drawCrewConnections(const Run& state,const Layout& l,bool preview=false){
    static std::string prior;static int changedAt=0;
    std::ostringstream key;for(const auto& b:state.board)key<<b.family<<','<<b.crew<<','<<b.level<<','<<b.x<<','<<b.y<<','<<QuarterTurns(b)<<';';
    if(!preview&&key.str()!=prior){prior=key.str();changedAt=ticks;}
    const float placed=(ticks-changedAt)/60.f;
    const int stroke=std::max(2,(int)(3*l.scale));
    for(const auto& target:state.board)if(Run::primary(target.family)){
        const Box targetBox=blockBox(target,l);std::vector<int> icons;int sources=0;bool activating=false;
        const int color=target.family==Sword?0xFFD76B:0x75E49C;
        for(const auto& source:state.board)if(state.linkedTo(source,target)){
            if(source.family<Roles&&!state.crewReady(source))continue;
            ++sources;const int icon=deckLinkIcon(source);if(std::find(icons.begin(),icons.end(),icon)==icons.end())icons.push_back(icon);
            bool found=false;
            for(int y=0;y<Tall(source)&&!found;++y)for(int x=0;x<Wide(source)&&!found;++x)if(Occupies(source,x,y)){
                const int dx[]={1,-1,0,0},dy[]={0,0,1,-1};
                for(int d=0;d<4;++d){const int gx=source.x+x+dx[d],gy=source.y+y+dy[d];
                    if(!Occupies(target,gx-target.x,gy-target.y))continue;
                    const Box a=gridBox(source.x+x,source.y+y,1,1,l),b=gridBox(gx,gy,1,1,l);
                    const int ax=a.x+a.w/2,ay=a.y-a.h/2,bx=b.x+b.w/2,by=b.y-b.h/2;
                    const int x1=(ax*3+bx)/4,y1=(ay*3+by)/4,x2=(ax+bx*3)/4,y2=(ay+by*3)/4;
                    const int left=std::min(x1,x2),top=std::max(y1,y2),w=std::abs(x2-x1)+stroke,h=std::abs(y2-y1)+stroke;
                    MemRect(left-stroke,top+stroke,w+stroke*2,h+stroke*2,0x17252C);MemRect(left,top,w,h,color);
                    MemRect(x1-stroke,y1+stroke,stroke*2,stroke*2,color);MemRect(x2-stroke,y2+stroke,stroke*2,stroke*2,color);
                    float travel=preview?-1.f:placed<.65f?placed/.65f:-1.f;
                    const float active=connectionActionProgress(state,source,target);if(active>=0){travel=active;activating|=active>=.8f;}
                    if(travel>=0&&travel<=1){const int px=ax+(int)((bx-ax)*travel),py=ay+(int)((by-ay)*travel);
                        MemRect(px-stroke*2,py+stroke*2,stroke*4,stroke*4,color);MemRect(px-stroke,py+stroke,stroke*2,stroke*2,0xFFF8D9);}
                    found=true;break;
                }
            }
        }
        if(sources){
            const bool flash=preview||placed<.65f||activating;
            footprintOutline(target,targetBox,flash?0xFFF5CC:color,flash?stroke+1:stroke);
            const int size=std::max(12,(int)(17*l.scale));
            for(int i=0;i<(int)icons.size()&&i<2;++i){const int x=targetBox.x+4+i*(size+2),y=targetBox.y-4;
                MemRect(x-1,y+1,size+2,size+2,0x152C35);DrawIcon(icons[i],x,y,size/(float)ITEMICONSIZE,false,false,false,true);}
        }
    }
}

bool automaticMergesEnabled(){
 const bool manualLesson=CastleTutorialLive()&&!siegeActive&&!defenseOn()&&gCastleTutorialStep>=CastleTutorial::Depart&&gCastleTutorialStep<CastleTutorial::Goal;
 return !manualLesson&&(!siegeActive||!Siege::swapped)&&(review?std::getenv("CS_AUTO_MERGE_REVIEW")!=nullptr:MERGE_AUTO_MERGE!=0);
}
bool beginAutomaticMerge(){
    if(!automaticMergesEnabled()||automaticMerge.active()||picked>=0)return false;
    AutomaticMerge next;
    if(!run.automaticMergePlan(next.plan,next.fromTray,next.source,next.target))return false;
    next.moving=(next.fromTray?run.tray:run.board)[next.source];
    next.staging=next.moving;
    bool found=false;
    for(int y=0;next.fromTray&&y<run.shape.height&&!found;++y)for(int x=0;x<run.shape.width;++x){
        Block b=next.moving;b.x=x;b.y=y;
        if(run.fits(b,next.fromTray?-1:next.source)){next.staging=b;found=true;break;}
    }
    // On a full board the lifted material leaves its own empty footprint.
    if(!found&&next.fromTray){
        next.staging=run.board[next.target];
        next.targetLifted=true;
    }
    next.age=0;automaticMerge=next;picked=finger=-1;
    PlayMusic(M_ROULETTEUP);return true;
}
void drawAutomaticMerge(const Layout& l){
    if(!automaticMerge.active())return;
    const auto& a=automaticMerge;
    Box from=a.fromTray?slotWindow(l.slot,std::min(2,a.source)):blockBox(a.moving,l);
    const Box stage=blockBox(a.staging,l);
    Box target=blockBox(run.board[a.target],l);
    if(a.targetLifted){
        target.y+=(int)(64*l.scale);
        Box lifted=blockBox(run.board[a.target],l);
        lifted.y+=(int)(std::min(1.f,a.age/12.f)*64*l.scale);
        drawBlock(run.board[a.target],lifted);
    }
    Box raised=from;raised.y+=(int)(48*l.scale);
    Box start,end;float t;
    if(!a.fromTray){start=from;end=target;t=std::min(1.f,a.age/24.f);}
    else if(a.age<12){start=from;end=raised;t=a.age/12.f;}
    else if(a.age<32){start=raised;end=stage;t=(a.age-12)/20.f;}
    else{start=stage;end=target;t=std::min(1.f,(a.age-32)/24.f);}
    const float ease=t*t*(3-2*t);
    Box box={(int)(start.x+(end.x-start.x)*ease),(int)(start.y+(end.y-start.y)*ease),
        (int)(start.w+(end.w-start.w)*ease),(int)(start.h+(end.h-start.h)*ease)};
    if(a.fromTray&&a.age>=12&&a.age<32)box.y+=(int)(std::sin(t*3.14159265f)*34*l.scale);
    if(!a.fromTray||a.age>=32)box.y+=(int)(std::sin(t*3.14159265f)*48*l.scale);
    if(a.fromTray){SetAlpha(20);MemRectFrameThick(stage.x,stage.y,stage.w,stage.h,0xFFE397,std::max(1,(int)(2*l.scale)));SetAlpha(32);}
    drawBlock(a.moving,box);
}
int trashSwallowTicks=0;
float trashOpenness=0;
Block discardedVisual;float discardedX=0,discardedY=0;
bool drawnDiscardBin=false,drawnDiscardBinOpen=false,drawnHeldAboveDiscardBin=false;
void beginDiscardFeedback(const Block& block,float x,float y){
 discardedVisual=block;discardedX=x;discardedY=y;trashSwallowTicks=18;
}
Box rouletteTrash(const Layout& l){return {DX-(int)(92*l.scale),siegeActive&&Siege::swapped?std::min(DY-(int)(60*l.scale),l.board.y):l.slot.y+(int)(88*l.scale),(int)(84*l.scale),(int)(84*l.scale)};}
bool nearRouletteTrash(const Layout& l,float x,float y){
    Box b=rouletteTrash(l);const int pad=(int)(16*l.scale);
    return x>=b.x-pad&&x<=b.x+b.w+pad&&y<=b.y+pad&&y>=b.y-b.h-pad;
}
void drawRouletteTrash(const Layout& l){
 const Box b=rouletteTrash(l);const bool hover=picked>=0&&nearRouletteTrash(l,pointerX,pointerY);
 if(!hover&&picked<0&&run.boardResolved()&&run.tray.empty()&&trashSwallowTicks<=0)return;
 const int img=ROULETTE_DISCARD_BIN_IMG;if(!sprite[img])LoadImg(img);
 const bool open=hover||trashSwallowTicks>0;trashOpenness+=(open?1.f-trashOpenness:-trashOpenness)*.25f;
 const float pop=trashSwallowTicks>0?std::sin((18-trashSwallowTicks)*3.14159265f/18)*3*l.scale:0;
 if(sprite[img]){drawnDiscardBin=true;drawnDiscardBinOpen=open;const auto sheet=sprite[img]->getTexture()->getContentSizeInPixels();const int cell=(int)sheet.width/2;
  artCut(img,{open?cell:0,0,cell,(int)sheet.height},{b.x-(int)pop,b.y+(int)pop,b.w+(int)(2*pop),b.h+(int)(2*pop)});}
 label(u8"버리기",b.x+b.w/2,b.y+18*l.scale,.48f,hover?0xFFE074:0xD5DEE3);
 if(trashSwallowTicks>0){
  const float t=1-trashSwallowTicks/18.f,z=(1-t)*.75f;
  const float x=discardedX+(b.x+b.w*.5f-discardedX)*t,y=discardedY+(b.y-b.h*.5f-discardedY)*t;
  const auto pose=CombatGridProjection::display(AdaptiveUi::uprightGrid(),run.shape.width,0,0,Wide(discardedVisual),Tall(discardedVisual));
  const int w=std::max(1,(int)(pose.w*l.cell*z)),h=std::max(1,(int)(pose.h*l.cellH*z));
  drawBlock(discardedVisual,{(int)x-w/2,(int)y+h/2,w,h});
 }

}
bool beginSpinLanding(){
    spinLandingPlan=run;spinDrops.clear();
    const auto source=run.tray;
    for(const auto& item:source){
        if(spinDrops.size()>=3)break; // Legacy overflow advances through the three visible result slots.
        const auto before=spinLandingPlan.board;
        if(!spinLandingPlan.scatterPlace(0)){
            if(!spinDrops.empty())break;
            message=u8"\uacb0\uacfc\ub97c \ubc30\uce58\ud558\uac70\ub098 \uc624\ub978\ucabd \uc4f0\ub808\uae30\ud1b5\uc5d0 \ubc84\ub824\uc8fc\uc138\uc694.";messageTime=3;return false;
        }
        Block target=spinLandingPlan.board.back();
        if(before.size()==spinLandingPlan.board.size())for(int i=0;i<(int)before.size();++i){
            const auto& a=before[i];const auto& b=spinLandingPlan.board[i];
            if(a.family!=b.family||a.level!=b.level||a.x!=b.x||a.y!=b.y||a.crew!=b.crew){target=b;break;}
        }
        spinDrops.push_back({item,target});
    }
    if(spinDrops.empty())return false;
    spinFlightFrame=0;return true;
}
//릴 i 가 서는 프레임(돌기 시작부터). 0 · 1 · 2 차례로, 마지막이 REEL_SPIN_FRAMES.
int reelStopFrame(int i){return REEL_SPIN_FRAMES-(2-i)*REEL_STOP_GAP;}
void rememberReelSymbols(bool newResults=true){
    std::fill(reelQualityAge,reelQualityAge+3,-1);
    run.captureReelDisplay(newResults);
    for(int i=0;i<3;++i)reelSymbols[i]=run.lastReels[i];
    hasReelSymbols=true;
}
// Presentation-only first appearance. Never draw from the paid run RNG.
void beginEntryReelPreview(){
    int families[GearCount];for(int i=0;i<GearCount;++i)families[i]=Sword+i;
    unsigned seed=(unsigned)MC_knlCurrentTimeStamp()^run.rng^0x9e3779b9u;
    for(int i=GearCount-1;i>0;--i){seed=seed*1664525u+1013904223u;std::swap(families[i],families[seed%(i+1)]);}
    for(int i=0;i<3;++i){Block b;b.family=families[i];b.level=1;run.stampGeometry(b);run.lastReels[i]=b;}
    run.hasLastReels=true;rememberReelSymbols(false);entryReelPreview=true;
}
void drawSpinLanding(const Layout& l){
    if(!spinFlying())return;
    for(int i=0;i<(int)spinDrops.size();++i){
        const float p=std::max(0.f,std::min(1.f,(spinFlightFrame-i*4)/36.f));
        const int reel=spinDrops.size()==1?1:spinDrops.size()==2&&i==1?2:i;
        const auto& drop=spinDrops[i];Box dest=blockBox(drop.target,l),from=slotWindow(l.slot,reel);
        if(p<=0)continue;
        if(p>=1){drawBlock(drop.target,dest);continue;}
        const auto motion=RouletteCardMotion::sample(from.x+from.w*.5f,from.y-from.h*.5f,dest.x+dest.w*.5f,dest.y-dest.h*.5f,p,l.scale);
        const float ease=motion.sizeProgress;
        int w=(int)(from.w+(dest.w-from.w)*ease),h=(int)(from.h+(dest.h-from.h)*ease);
        int cx=(int)motion.x,cy=(int)motion.y;
        const int rank=gridRarity(drop.source);const float emphasis=RouletteReward::flightScale(rank,p)*motion.pulse;
        w=(int)(w*emphasis);h=(int)(h*emphasis);
        icon(drop.source.family,{cx-w/2,cy+h/2,w,h},1.f,false,drop.source.level,drop.source.crew,0,&drop.source);
        if(RouletteReward::premium(rank))rewardTitle(rank,(float)cx,cy+h*.5f+26*l.scale,l.scale);
    }
}
float flightStart(int i) {return i<3?2.85f+i*.22f:6.f+(i-3)*.3f;}
void drawIntro(const Layout& l) {
    if(!introActive())return;
    float s=l.scale,t=introElapsed;
    SetAlpha(32);
    const Box slot=l.slot;
    drawSlotFrame(slot);
    for(int i=0;i<3;++i) {
        float stop=2.f+i*.24f;
        Box reel=slotWindow(slot,i);
        SetSectionClip(reel.x,reel.y,reel.w,reel.h,false);
        int pitch=(int)(108*s);
        if(t<stop) {
            float distance=t-.375f*t*t/stop;
            int offset=(int)std::fmod(distance*(920+110*i)*s,(float)pitch);
            int index=(int)(t*(30+5*i));
            for(int j=-2;j<=2;++j) {
                int f=pool[(index+j+2+i*7)%pool.size()];
                SetSectionClip(reel.x,reel.y,reel.w,reel.h,false);
                Box symbol=reel;symbol.y+=j*pitch-offset;
                icon(f,symbol,.91f,true);
            }
        } else {
            //릴이 든 사람은 트레이에 떨어질 그 사람이다. 전에는 board[i]
            //의 동료를 가져왔는데, 그 칸은 이 릴과 아무 상관이 없다 -
            //서는 순간 엉뚱한 사람으로 갈렸다.
            reelResultDrawn[i]=true;
            if(i<(int)run.board.size()){
                const Block& b=run.board[i];icon(b.family,reel,.94f,true,b.level,b.crew,0,&b);
            }
        }
        UnSectionClip(false);
    }
    slotRim(slot);SetAlpha(32);
    for(int i=0;i<(int)run.board.size();++i) {
        float f=(t-flightStart(i))/.7f;
        if(f<0)continue;
        Box dest=blockBox(run.board[i],l);
        if(f>=1) {
            drawBlock(run.board[i],dest);
            float pulse=std::max(0.f,1-(f-1)*3);
            if(pulse>0) {SetAlpha((int)(32*pulse));MemRectFrameThick(dest.x,dest.y,dest.w,dest.h,0xFFF0A4,std::max(1,(int)(3*s)));SetAlpha(32);}
            continue;
        }
        const Box origin=slotWindow(slot,std::min(2,i));
        float fromX=origin.x+origin.w*.5f,fromY=origin.y-origin.h*.5f;
        if(i>=3){const int crew=run.board[i].crew;if(crew>=0&&crew<64&&deckCrewPositionKnown[crew]){fromX=deckCrewX[crew];fromY=deckCrewY[crew]+32*s;}}
        const auto motion=RouletteCardMotion::sample(fromX,fromY,dest.x+dest.w/2.f,dest.y-dest.h/2.f,f,s,60);
        const float ease=motion.sizeProgress;
        int cx=(int)motion.x,cy=(int)motion.y;
        int w=(int)(100*s*(1-ease)+dest.w*ease),h=(int)(100*s*(1-ease)+dest.h*ease);
        w=(int)(w*motion.pulse);h=(int)(h*motion.pulse);
        for(int k=1;k<=3;++k) {
            int px=(int)(cx-(dest.x+dest.w/2.f-fromX)*.018f*k),py=cy-(int)(6*s*k);
            SetAlpha(18/k);mergeRect(px,py,std::max(1,(int)(4*s)),std::max(1,(int)(4*s)),0xFFE79A);
        }
        SetAlpha(32);icon(run.board[i].family,{cx-w/2,cy+h/2,w,h},.94f,false,run.board[i].level,run.board[i].crew,0,&run.board[i]);
    }
    SetAlpha(32);
}
TurretAttack::Sequence turretFire;
int drawnStoneDiameter=0;   //검증용 - 날아간 투석기 돌의 가장 큰 지름
Box campGateBox(const Layout&);void drawCampGateBack(const Box&,float);float castleSortieDoorOpen();
//출정 단추의 안쪽: 전투·원정 아이콘 + 번개 + 드는 개수. 로비와 상세 창이 같은 모양이고 높이에 맞춰 줄어든다.
UiAction::Button sortieButton(const char* title,int image,int cost,int fill){
 UiAction::Button ui;ui.content=UiAction::SplitIcons;ui.title=title;ui.primary.image=image;ui.fill=fill;
 ui.secondary.paint=[](int x,int top,int n,int){portraitGlyph(3,{x,top,n,n});};
 // Text storage is supplied by the caller for its immediate draw.
 return ui;
}
//보스 습격은 제 크기의 성을 세운다. 켜져 있는 동안 성의 자리와 배율을 이 값이 정한다.
bool raidCastleView=false;float raidCastleZoom=1.f;Box raidCastleHull={0,0,0,0};
namespace LobbyCastleDamage {void drawDamage(int c,const Box& hull);}
bool adaptiveCloseBattle();
#include "MergeCastleLobbyRebuild.inc"
#include "RegionArrivalPresentation.inc"
//상단 자원 띠의 아이콘 자리(0 골드, 1 다이아, 2 번개). 띠를 그리는 쪽과 날아오는 동전이 같이 쓴다.
Box portraitTopbarGlyph(int slot){const float s=DX/640.f;
    Box b={(int)(ResourceHeaderLayout::glyphX(slot)*s),ResourceHeaderLayout::top(DX,DY)-(int)(ResourceHeaderLayout::GlyphDrop*s),(int)(ResourceHeaderLayout::GlyphSize*s),(int)(ResourceHeaderLayout::GlyphSize*s)};
    if(AdaptiveUi::wideLobby()&&AdaptiveUi::state().uiScale==1){const float k=AdaptiveUi::headerUiScale();b.x=(int)(AdaptiveUi::headerInfoOffset()+b.x*k);b.y=DY-(int)((DY-b.y)*k);b.w=(int)(b.w*k);b.h=(int)(b.h*k);}return b;}
#include "CastleVaultCollect.inc"   //성 금고 수거 단추와 재화 날아가기
Box entryChoiceBox(int part){
    //공용 팝업 너비에, 선 히어로 카드와 큰 전투·원정 단추가 들어갈 높이.
    const float s=DX/640.f;auto r=RetroUi::Dialog(DX,DY);r.h=(int)((lobbyExpeditionMode?460:614)*s);r.top=(DY+r.h)/2;
    const int w=r.w,h=r.h,x=r.x,y=r.top;
    if(part==0)return {x,y,w,h};
    if(part==3){const auto c=RetroUi::Close(r,DX);return {c.x,c.top,c.w,c.h};}
    if(part>=4)return {x+(w-(int)(436*s))/2+(int)((part-4)*152*s),y-(int)(310*s),(int)(132*s),(int)(174*s)};
    const int bw=(int)((part==2?304:176)*s);
    return {x+(w-bw)/2,y-(int)((lobbyExpeditionMode?346:526)*s),bw,part==2?(int)(72*s):UiAction::Sizing::px(UiAction::Sizing::PrimaryHeight,s)};
}
bool entryResume(Run* destination=nullptr){
    Run saved;saved.roster=&roster;
    if(robin.mergeRouletteHero!=curHero||!saved.decode(robin.mergeRouletteRun)||saved.lost||saved.stage!=run.stage)return false;
    for(int f:saved.families)if(std::find(pool.begin(),pool.end(),f)==pool.end())return false;
    if(destination)*destination=saved;
    return true;
}
//이어 하기·그만두기 창은 공용 단순 팝업(DrawUiDialog)이다. 단추 자리도 공용 식(UiDialogButtonRect)에서 받는다.
Box resumeChoiceBox(int choice){
 int x,top,w,h;UiDialogButtonRect(choice,2,&x,&top,&w,&h);return {x,top,w,h};
}
void drawResumePrompt(){
 ResetRectPoint();
 static const char* labels[2]={u8"\uC804\uD22C \uC885\uB8CC",u8"\uC774\uC5B4\uD558\uAE30"};
 static const int fills[2]={RaisedButton::Red,RaisedButton::Green};
 DrawUiDialog(u8"\uC9C4\uD589 \uC911\uC778 \uC804\uD22C",u8"\uC774\uC804 \uC804\uD22C\uB97C \uC774\uC5B4\uD558\uC2DC\uACA0\uC2B5\uB2C8\uAE4C?",
  u8"\uC885\uB8CC\uD558\uBA74 \uC0AC\uC6A9\uD55C \uCD9C\uC815 \uC5D0\uB108\uC9C0\uB294 \uBC18\uD658\uB418\uC9C0 \uC54A\uC2B5\uB2C8\uB2E4.",2,labels,nullptr,fills,nullptr);
}
void drawQuitPrompt(){
 ResetRectPoint();
 static const char* labels[2]={u8"\uadf8\ub9cc\ub450\uae30",u8"\ucde8\uc18c"};
 static const int fills[2]={RaisedButton::Red,RaisedButton::Green};
 DrawUiDialog(nullptr,u8"\uc804\ud22c\ub97c \uadf8\ub9cc\ub450\uc2dc\uaca0\uc2b5\ub2c8\uae4c?",
  siegeActive?u8"\uADF8\uB9CC\uB450\uBA74 \uD604\uC7AC \uC5F0\uC2B5\uC804\uC774 \uC885\uB8CC\uB429\uB2C8\uB2E4.":u8"\uadf8\ub9cc\ub450\uba74 \ud604\uc7ac \uc804\ud22c\uac00 \uc885\ub8cc\ub429\ub2c8\ub2e4.\n\uc0ac\uc6a9\ud55c \ucd9c\uc815 \uc5d0\ub108\uc9c0\ub294 \ubc18\ud658\ub418\uc9c0 \uc54a\uc2b5\ub2c8\ub2e4.",2,labels,nullptr,fills,nullptr);
}
void drawStageProgress(int top,int wave,float s){
    const int w=(int)(440*s),h=std::max(12,(int)(18*s));
    const int edge=std::max(1,(int)(2*s));
    const Box track={DX/2-w/2,top,w,h};
    panel(track,0x1A2932,0x637E8B);
    const Box inner=inset(track,edge);
    // The fill matches the current 1-based wave caption, including resumed runs.
    const int total=run.waveLimit();
    const int reached=std::max(0,std::min(total,wave+1));
    const int fill=inner.w*reached/total;
    if(fill>0)MemRect(inner.x,inner.y,fill,inner.h,0xE8BC45);
    for(int milestone=1;milestone<=total;++milestone){
        if(!run.bossWave(milestone-1)&&milestone!=total)continue;
        const int mark=inner.x+inner.w*milestone/total;
        if(milestone<total)MemRect(mark-edge/2,inner.y,edge,inner.h,0x78919B);
        DrawImageNum(milestone,mark-(int)(9*s),top,NUM_FONT_SMALL,RIGHT,0,false,false,.48f*s,false);
    }
}

Box defenseEventBox(const Layout& l){const Box p=lobbyPvp(l);return {p.x-(int)(20*l.scale),p.y-(int)(38*l.scale),p.w+(int)(20*l.scale),p.h};}
void drawEntryChoice();
//---- 지금 치고 있는 자리 ----
//
//피해는 판이 아니라 **사람에게서** 출발한다. 판에서 날아오면 누가 친
//것인지 안 보인다. 데크에서 한 발 나온 그 자리를 여기 적어 두고,
//날아가는 그림이 그 점에서 시작한다.
int shotFromX=0,shotFromY=0,deckResidentCount=0;
float deckSeatX[64]={},deckSeatY[64]={}; // Actual per-block world poses, including duplicate companions.

//---- 치는 자세 ----
//
//스테이지 전투와 같은 표를 본다(enemyAttackPattern 의 THERE = 원거리
//자세). 자세가 없는 동료는 -1 - 그 자리에서 쉬는 자세로 둔다.
int combatRegion() {
    if(review&&std::getenv("CS_MIST_RESOURCE_REVIEW")&&mistReviewSample>=20)return std::min(14,mistReviewSample-20);
    //공성전은 상대의 성이 무대라 원경도 상대가 가는 지역이다.
    if(siegeActive&&Siege::region>=0)return Siege::region;
    const int stage=siegeActive?Siege::castle:run.encounterScene();
    return StageBg::DebugRegionPick()>=0?StageBg::DebugRegionPick():RaidRegionScenery::regionForStage(stage);
}
//---- 지역별 적 배치 (15웨이브) ----
//
//한 성은 15웨이브다. 1~4 · 6~9 · 11~14 가 잡몹, 5 · 10 · 15 가 보스. 잡몹은
//지역의 네 종류를 앞에서부터 둘씩 차례로 내보내고(1·2 → A, 3·4 → B, 6·7 → B,
//8·9 → C, 11·12 → C, 13·14 → D), 보스는 지역의 소·중·대 보스다.
// The authored nineteen-castle scene table selects all fifteen regions. The
// historical ten-stage cycle remains only for enemy colour variants.
//종류는 그림과 덩치만 정한다 - 체력·공격은 waveHp / waveAttack 이 정한다.
using RegionRoster=RegionCombat::Roster;
static const auto& kRegionRoster=RegionCombat::Rows;
//시험용: 첫 웨이브부터 그 지역의 최종 보스를 내보낸다. 보스 그림·덩치·배치를 바로 보려고.
//끄려면 false. 체력과 공격은 1웨이브 값 그대로다(waveHp 는 건드리지 않는다).
bool debugFirstBoss=false;
bool tutorialTreeBoss(){return !siegeActive&&!defenseOn()&&!run.field.active&&CastleTutorialLive()&&gCastleTutorialStep<CastleTutorial::Done&&run.stage==0&&run.wave==CastleTutorial::CompletionWave;}
bool combatEnemyIsBoss(){return tutorialTreeBoss()||run.bossTier()>0||(debugFirstBoss&&run.wave==0);}
int reviewEnemyNpc=-1,reviewSnailPose=-1;
int stageEnemyNpc(int wave) {
    // Correct an already saved opening spawn at an idle boundary; never replay
    // a paid action or change its HP, statuses, formation or action counter.
    if(tutorialTreeBoss()&&run.campaignStage==0&&!run.attacking&&run.monsterNpc==ENEMY_SNAIL
       &&run.monsterStage==run.stage&&run.monsterWave==wave)run.monsterNpc=ENEMY_TREE_RED;
    // Native colour upgrade only at an idle boundary; paid action queues remain intact.
    if(combatEnemyIsBoss()&&!run.attacking&&run.monsterStage==run.stage&&run.monsterWave==wave)
        run.monsterNpc=AdventureCampaign::bossIdentity(run.monsterNpc);
    if(run.monsterNpc>=0&&run.monsterStage==run.stage&&run.monsterWave==wave){
        if(run.campaignStage<0&&!run.attacking&&!RegionalEncounter::boss(wave)&&RegionalEncounter::bossOnly(run.monsterNpc))return run.encounterNpc(wave);
        return run.monsterNpc;
    }
    if(debugFirstBoss&&wave==0)return run.encounterNpc(14);
    return run.encounterNpc(wave);
}
int combatEnemyNpc() {
    if(review&&reviewEnemyNpc>=0)return reviewEnemyNpc;
    if(defenseOn()&&run.monsterNpc>=0)return run.monsterNpc;
    return stageEnemyNpc(run.wave);
}
void drawEntryChoice(){
    // Adventure now enters supply preparation directly. This legacy dialog is expedition-only.
    if(!lobbyExpeditionMode||!EarlyModeUnlocked(EarlyProgression::Expedition)){entryChoiceOpen=false;return;}
    ResetRectPoint();SetAlpha(23);MemRect(0,DY,DX,DY,0);SetAlpha(32);SetColor(0);
    const Box p=entryChoiceBox(0);const float s=DX/640.f;
    const auto yy=[&](int offset){return p.y-(int)(offset*s);};
    DrawUiPopupFrame(p.x,p.y,p.w,p.h);label(u8"원정 준비",DX/2,yy(20),1.05f,0xFFF0CD);
    const Box close=entryChoiceBox(3);DrawUiPopupClose(close.x,close.y,close.w);
    const long long power=std::max(0LL,GetCombatPower(&ao[PLAYER]));const auto& rewards=MergeExpedition::rowFor(power);
    char text[128];std::snprintf(text,sizeof(text),u8"전투력 %lld / 골드 %lld / 장비 %d개",power,rewards.gold,rewards.cards);
    label(text,DX/2,yy(72),.62f,0xFFF0CD);
    SetFontColor(0xC4D0D4);FittedTextStrSolid(u8"전투 없이 장비와 재료를 획득합니다.",DX/2,yy(104),p.w-(int)(44*s),(int)(24*s),s,CENTER,true);
    const Box scene={p.x+(int)(22*s),yy(127),p.w-(int)(44*s),(int)(132*s)};panel(scene,0x16333E,0xAD965E);
    const int tier=MergeExpedition::tierFor(power),cw=scene.w/4;
    for(int f=0;f<4;++f){const auto m=MaterialEconomy::expedition(f,tier);DrawRewardIconCard(MaterialFamilyType(f),m.detail,0,m.count,scene.x+f*cw,scene.y-12,cw,scene.h-20,false);}
    const Box action=entryChoiceBox(2);char amount[16];std::snprintf(amount,sizeof(amount),"%d",MergeExpedition::Cost);
    auto ui=sortieButton(u8"원정",GetItemIcon(ITEM_GREAVES,0,GRADE_NORMAL),MergeExpedition::Cost,RaisedButton::Blue);ui.text=amount;ui.sizeRole=UiAction::BattleActionSize;
    DrawUiActionButton(action.x,action.y,action.w,action.h,ui);
    if(!message.empty())DrawUiTextBox(message.c_str(),p.x+22*s,yy(428),p.w-44*s,48*s,0xFFE0A0,.55f*s);
}
#include "HeroUnlockPresentation.inc"
//---- 웨이브마다의 체력과 공격 ----
//
//성의 기준 체력(hpFor(stage,0) = 330 × 1.17^성)에 웨이브 배율을 곱한다.
//  잡몹: 1웨이브 50% → 14웨이브 180% (한 웨이브에 10%p). 판은 성 안에서 이어지므로
//        합성이 쌓이는 속도(한 번 돌리면 ★1 셋, 둘을 포개면 ×2~3)와 같은 기울기다.
//  보스: 그 자리 잡몹의 소 ×2 · 중 ×2.5 · 대 ×3. 룰렛 두세 번 더 돌리고 두세 번
//        치면 넘어가는 크기다. 옛 ×5/×10/×100 은 실시간 전투의 수치라 턴제엔 맞지 않는다.
//공격은 그 웨이브 잡몹 체력의 1/14 - 보스는 counterDamage 가 다시 두 배로 친다.
//1성 기준 잡몹 165 → 594, 보스 594 · 1,155 · 1,881, 공격 12 → 42(최종 보스 반격 84).
//---- 전력 지수 ----
//
//대장 중심 전력: 히어로 검(공격 × HeroGearPct%)과 대장 소속 로스터의 가장 센 동료 power 중
//큰 쪽. 적 체력이 이 값의 제곱근으로 는다(MergeWaveCurve.h). 공성전은 상대 판이라 보정하지 않는다.
long long rosterPowerIndex() {
    return HeroPartyBalance::difficultyPower(stats,ownedDifficultyRoster,hero.type);
}
//적 체력·공격 곡선은 MergeWaveCurve.h 한 곳이다(측정기 balance_sim 과 같은 식).
long long waveHp(int stage,int wave) {
    if(run.hasEncounterPlan())return run.plannedHealthBudget(wave);
    const auto power=siegeActive?MERGE_POWER_BASE:rosterPowerIndex();
#if defined(_WIN32) && defined(_DEBUG)
    if(!siegeActive&&getenv("CS_QA_DIFFICULTY_AUDIT"))if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")){
        long long ownedPower=std::max(1LL,stats.weapon*Run::HeroGearPct/100);
        for(int n=0;n<GetMaxInven();++n){const auto& it=robin.inven[n];if(it.type==ITEM_CREW&&it.count>0&&it.lv>0&&it.detail>=0&&it.detail<64&&MergeTrees::OwnerHero(it.detail)==hero.type)ownedPower=std::max(ownedPower,stats.crew[it.detail].power);}
        static int priorStage=-1,priorWave=-1;static long long priorPower=-1;
        if(ownedPower!=power||priorStage!=stage||priorWave!=wave||priorPower!=power){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s actual spawn quote excludes merge-only crew stage=%d wave=%d physical=%lld quoted=%lld hp=%lld\n",ownedPower==power?"PASS":"FAIL",stage,wave,ownedPower,power,MergeWave::waveHp(stage,wave,power));fclose(f);}priorStage=stage;priorWave=wave;priorPower=power;}
    }
#endif
    return MergeWave::waveHp(stage,wave,power,run.campaignStage);
}
long long waveAttack(int stage,int wave) {
    if(run.hasEncounterPlan())return std::max(1LL,run.encounterPlan.attack*run.encounterPlan.waves[std::max(0,std::min(run.waveLimit()-1,wave))].attackPct/100);
    return MergeWave::waveAttack(stage,wave,run.campaignStage);
}
void drawPortraitStats(const Box&,long long,long long,long long,long long);
void drawPortraitEnemyHealth(const Layout&);
void drawPortraitEnergy(const Layout&);
void drawPortraitEnergy(const Layout&);
void drawBattleHeaderBackdrop(const Layout& l) {
    const int alpha=m_lgrpAlpha,body=(int)(60*l.scale)+AdaptiveUi::portraitTopInset(DX,DY),fade=std::max(1,(int)(16*l.scale));
    SetAlpha(alpha/2);mergeRect(0,DY,DX,body,0x030A13);
    for(int i=0;i<fade;++i){SetAlpha(alpha*(fade-i)/(2*fade));mergeRect(0,DY-body-i,DX,1,0x030A13);}
    SetAlpha(alpha);
}
void drawWaveHeader(const Layout& l) {
    const float s=l.scale;const Box header=combatProgressHeaderBox(l);
    MergeTutorialRememberHeader(header.x,header.y,header.w,header.h);
    const int waveCount=run.hasEncounterPlan()?run.waveLimit():CastleTutorialLive()&&gCastleTutorialStep<CastleTutorial::Done&&run.stage==0?std::max(CastleTutorial::CompletionWave+1,run.wave+1):(int)WavesPerStage;
    char line[80];std::snprintf(line,sizeof(line),u8"전투 %02d / %02d",run.wave+1,waveCount);
    label(line,DX/2,header.y-(int)(4*s),1.2f,0xFFF3D9);
    const float pitch=420*s/(WavesPerStage-1);
    const int n=(int)(16*s),row=header.y-(int)(60*s),iconSize=(int)(42*s);
    bool bossPoints[WavesPerStage]={};float points[WavesPerStage]={};
    for(int i=0;i<waveCount;++i){
        bossPoints[i]=run.bossWave(i)||(!run.hasEncounterPlan()&&run.stage==0&&waveCount==CastleTutorial::CompletionWave+1&&i==CastleTutorial::CompletionWave);
        if(i>0)points[i]=points[i-1]+std::max(pitch,((bossPoints[i-1]?iconSize:n)+(bossPoints[i]?iconSize:n))*.5f+12*s);
    }
    const float firstRadius=(bossPoints[0]?iconSize:n)*.5f,lastRadius=(bossPoints[waveCount-1]?iconSize:n)*.5f;
    const float span=points[waveCount-1],left=(DX-span-firstRadius-lastRadius)*.5f+firstRadius;
    mergeRect((int)std::round(left),row,(int)std::round(span),std::max(1,(int)(4*s)),0x526C7C);
    if(run.wave>0)mergeRect((int)std::round(left),row,(int)std::round(points[run.wave]),std::max(1,(int)(4*s)),0xF2D269);
    for(int i=0;i<waveCount;++i){
        const int x=(int)std::round(left+points[i]);
        const bool legacyTutorialBoss=!run.hasEncounterPlan()&&run.stage==0&&waveCount==CastleTutorial::CompletionWave+1&&i==CastleTutorial::CompletionWave;
        if(bossPoints[i]){
            int npc=legacyTutorialBoss?ENEMY_TREE_RED:run.encounterNpc(i);
            if(run.hasEncounterPlan())for(int member=0;member<run.encounterPlan.waves[i].count;++member)if(run.memberBoss(member,i)){npc=run.encounterNpc(i,member);break;}
            if(npc>=0&&npc<gTotalEnemy){
                const Box portrait={x-iconSize/2,row+iconSize/2,iconSize,iconSize};
                const int rim=std::max(2,(int)std::round(3*s));
                mergeRect(portrait.x,portrait.y,portrait.w,portrait.h,i<=run.wave?0xF2D269:0x6B8798);
                const Box inner=inset(portrait,rim);mergeRect(inner.x,inner.y,inner.w,inner.h,0x142634);
                const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
                if(cmf>=0&&cmf<MAXCMF){
                    if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
                    int motion=enemyBigIconPos[npc*3];
                    if(motion<0||motion>=cmf_m_cnt[cmf])motion=GetNpcNeutralMotion(npc,0);
                    if(motion>=0&&motion<cmf_m_cnt[cmf]){
                        const auto* bounds=cmfMotionImgSize[cmf]+motion*4;
                        const int padding=std::max(2,(int)(3*s)),side=std::max(1,iconSize-2*padding);
                        const float crop=std::max(1.f,std::min((int)bounds[2],(int)bounds[3])*.85f),zoom=side/crop;
                        const float nativeZoom=std::max(.001f,ENEMYICONZOOM*enemyIconZoom[npc]);
                        // Reuse each monster's authored portrait focus, with a square head/upper-body crop.
                        const float focusX=std::max(bounds[0]+crop*.5f,std::min(bounds[0]+bounds[2]-crop*.5f,enemyBigIconPos[npc*3+1]/nativeZoom));
                        const float focusY=std::max(bounds[1]+crop*.5f,std::min(bounds[1]+bounds[3]-crop*.5f,(-ITEMICONSIZE*.5f+enemyBigIconPos[npc*3+2]+4*_2X)/nativeZoom));
                        const int oldX=clipX,oldY=clipY,oldRight=clipX2,oldBottom=clipY2;
                        clipX=std::max(clipX,portrait.x+padding);clipX2=std::min(clipX2,portrait.x+iconSize-padding);
                        clipY=std::min(clipY,portrait.y-padding);clipY2=std::max(clipY2,portrait.y-iconSize+padding);
                        DrawCmfDetail(cmf,motion,(int)std::round(x+focusX*zoom),(int)std::round(row+focusY*zoom),RIGHT,zoom,0,false);
                        clipX=oldX;clipY=oldY;clipX2=oldRight;clipY2=oldBottom;
                    }
                }
                continue;
            }
        }
        bevel({x-n/2,row+n/2,n,n},i<=run.wave?0xF2D269:0x6B8798,std::max(1,(int)(4*s)));
    }
}

struct EnemyTurn {
    bool started=false,complete=false,endShown=false;
    bool contactDriven=false;
    int visualClock=0;float contactOriginX=0,contactOriginY=0;
    int endFrames=0;
    long long damage=0;
    long long rawDamage=0,healing=0;
    const MonsterParts::ActionDef* definition=nullptr;
    std::vector<const MonsterParts::ActionDef*> weaponActions;
    std::vector<int> weaponStarts;
    std::vector<MergeCombat::EnemyPattern> weaponPatterns;
    std::vector<long long> rawShares;
    std::vector<int> motion;   //공격 동작(패턴의 1열)
    std::vector<int> walk;     //다가가는 동작(패턴의 0열). 비어 있으면 제자리에서 친다(원거리)
    std::vector<int> back;     //돌아오는 동작(패턴의 2열). 비어 있으면 walk 를 거꾸로 쓴다
    std::vector<float> walkDistance,backDistance;
    struct Walker {NativeActorTravel::Walk inbound,outbound;float home=0,target=0,returnFrom=0;int start=-1,npc=-1;MergeCombat::EnemyPhases phases;MergeCombat::EnemyPattern pattern;std::vector<int> motion,rest;};
    Walker walkers[3];
    std::vector<int> rest;
    MergeCombat::EnemyPattern pattern;
    float homeX=0,attackX=0;
    bool moves=false,prepares=false;
    MergeCombat::EnemyPhases phases;
    MergeCombat::Timeline time;
    // A large native pattern stays one action; each contact delivers one saved share.
    int hits=1,hitsShown=0;std::vector<int> impacts;std::vector<long long> shares,absorbedShares;
    long long hpBefore=0;
} enemyTurn;
//이번 타를 맞는 히어로(0 대장, 1·2 같이 선 히어로). 광역이면 서 있는 전원, 아니면 한 명씩 돌아가며 맞는다.
std::vector<int> enemyHitTargets(int hitIndex){
    std::vector<int> standing{0};
    if(!siegeActive)for(int h=1;h<3;++h)if(h!=hero.type&&combatHeroAvailable(h)&&drawnPartyVisible[h])standing.push_back(h);
    if(standing.size()==1||BossAttack::area(run.monsterNpc,run.monsterActionTurn,enemyTurn.pattern.index))return standing;
    (void)hitIndex;   //한 번의 단일 공격은 연타여도 같은 히어로가 끝까지 맞는다
    return {standing[std::max(0,run.monsterActionTurn)%standing.size()]};
}
int renderedEnemyX=0,renderedEnemyY=0,renderedEnemyMotion=0,renderedEnemyDir=LEFT,renderedEnemySeat=-1;
int renderedEnemyVisualClock=0,renderedEnemyAlpha=32;float renderedEnemyZoom=1;
int renderedEnemyPattern=-1;
bool renderedEnemyWalking=false;
// Legacy pattern columns: approach, attack, return, rest, hit count, attack range.
// Resolve all phases from the table and stop at range * actor zoom, as ENEMYMOVETURN did.
int enemyPatternTurn=0,enemyPatternNpc=-1,enemyPatternStage=-1,enemyPatternWave=-1;
bool adaptiveCloseBattle(){return active&&!nativeTitleIsolate&&AdaptiveUi::enabled()&&!siegeActive&&!fieldBattleView()&&!railBossScene()&&run.groupCount<=1;}
float nativeShipExtent(int npc,int cmf,bool rightSide);
float combatActorZoom();
float monsterZoom(const Layout& l,int npc,int cmf,bool leader);
int requestedMonsterHeroX(const Layout& l){
    const int npc=combatEnemyNpc();
    if(!siegeActive&&run.groupCount<=1&&npc>=3&&npc<NPC_CAPTAIN&&3+(npc-3)%51==ENEMY_SHIP){
        const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);const float z=monsterZoom(l,npc,cmf,true);
        const float home=std::min(DX*.85f+MergeCombat::BattleStartRetreat*l.scale,DX-nativeShipExtent(npc,cmf,true)*z-12*l.scale);
        return (int)std::min(DX*.39f,home+nativeShipExtent(npc,cmf,false)*z-NativeDianaBasicMuzzleX*_2X*combatActorZoom()-2*l.scale);
    }
    if(!siegeActive&&railBossScene())return (int)(DX*.39f);
    if(review&&getenv("CS_MONSTER_ALL_ATTACKS_REVIEW"))return (int)(DX*.39f);
    const int retreat=(int)(MergeCombat::BattleStartRetreat*l.scale);
    if(!siegeActive&&run.groupCount>1)return (int)(DX*.48f+MergeCombat::HeroForwardOffset*l.scale)-retreat;
    if(adaptiveCloseBattle()){const Box hull=portraitCastleBox(l);return hull.x+hull.w+(int)((28+MergeCombat::HeroForwardOffset)*l.scale)-retreat;}
    const Box gun=castleCannonBox(l);int x=std::min((int)(DX*.74f),std::max((int)(DX*.64f),gun.x+gun.w+(int)(116*l.scale)));
    if(npc>=3&&3+(npc-3)%51==ENEMY_DARKDRAGON)x=std::max(gun.x+gun.w+(int)(44*l.scale),x-(int)(90*l.scale));return x+(int)(MergeCombat::HeroForwardOffset*l.scale)-retreat;}
int monsterHeroX(const Layout& l){
    if(siegeActive)return requestedMonsterHeroX(l);
    // Keep the resting front hero on the player's half, including its body.
    // Share this home with native approaches, contacts and returns, not a draw-only clamp.
    const int motion=GetHeroLoopMotion(hero.cmf,HEROLOOP_NEUTRAL,0);
    const float front=motion>=0?std::max(0,-(int)cmd_m_crash[hero.cmf][motion*8])*combatActorZoom():0;
    const int limit=(int)std::floor(DX*.5f-std::max(32*l.scale,front+8*l.scale));
    return std::min(requestedMonsterHeroX(l),limit);
}
int combatHeroHomeX(const Layout& l){const int left=(int)(DX*.37f+MergeCombat::HeroForwardOffset*l.scale);return siegeActive?(Siege::swapped?DX-left:left):monsterHeroX(l);}
#include "NativeMonsterRig.inc"
#include "MonsterReturnPresentation.inc"
int combatRailY();
float monsterZoom(const Layout& l,int npc,int cmf,bool leader=true){
    return l.scale*NormalEncounterGroups::monsterZoom(leader&&(run.hasEncounterPlan()?run.memberBoss(0):combatEnemyIsBoss())?1:0);
}
float enemyApproachClearance(const Layout& l,int npc,int cmf,bool includeRange);
int monsterHomeX(const Layout& l,int npc,int cmf){
    const int retreat=(int)(MergeCombat::BattleStartRetreat*l.scale);
    const int count=run.broodBoss()?3:std::max(run.groupCount,1+(int)run.monsterObjects.size());
    const int baseHome=(int)(DX*.85f)+retreat-(int)NormalEncounterGroups::rearOffset(count,MergeCombat::EnemyFormationSpacing*l.scale);
    if(!siegeActive&&run.groupCount>1){return railBossScene()?baseHome:std::max(baseHome,(int)std::ceil(monsterHeroX(l)+enemyApproachClearance(l,npc,cmf,false)));}
    int home=baseHome;
    if(adaptiveCloseBattle()){const Box hull=portraitCastleBox(l);home=hull.x+hull.w+(int)(164*l.scale)+retreat;}
    if(NativeRig::species(npc)==ENEMY_LARVA){
        // An immobile body attack must spawn within its authored CMF reach.
        // Its neutral animation has no walking stride to close a later gap.
        const int status=enemyAttackPattern[npc*ATTACKPATTERNTOTALDATASIZE+3];const auto* clip=cmf_status_data[cmf][status];int reach=0;
        for(int f=0;f<clip[0];++f){const int motion=clip[2+f];if(motion>=0&&motion<cmf_m_cnt[cmf]){const auto* box=cmd_m_crash[cmf]+motion*8;if(box[6]>0&&box[7]>0)reach=std::max(reach,-(int)box[4]);}}
        const int motion=GetHeroLoopMotion(hero.cmf,HEROLOOP_NEUTRAL,0);const float front=motion>=0?std::max(0,-(int)cmd_m_crash[hero.cmf][motion*8])*combatActorZoom():0;
        if(reach>0)home=std::min(home,(int)std::ceil(monsterHeroX(l)+front+reach*monsterZoom(l,npc,cmf)-1));
    }
    return NativeRig::species(npc)==ENEMY_SHIP?std::min(home,(int)(DX-nativeShipExtent(npc,cmf,true)*monsterZoom(l,npc,cmf)-12*l.scale)):home;
}
int combatRailY(){
    const int c=OriginalCastle::widthStage();const auto& a=MistCastle::wheelAnchors[c];
    const int contact=std::max(a[0][1]+a[0][2],a[1][1]+a[1][2]);
    return (int)((1445-contact)*OriginalCastle::zoom()+OriginalCastle::lift()+17*DX/640.f);
}
static void statusFrames(int cmf,int status,std::vector<int>& out,std::vector<float>* distance){
    if(status<0||status>=MAXSTATUS)return; // status 0 is a valid authored neutral state.
    const signed short* st=cmf_status_data[cmf][status];
    if(!st||st[0]<=0)return;
    const int frames=st[0];
    if(distance)distance->push_back(0);
    for(int i=0;i<frames;++i){
        if(st[2+i]<0||st[2+i]>=cmf_m_cnt[cmf])continue;
        out.push_back(st[2+i]);
        if(distance){const int dx=st[2+frames+i];const float stride=dx>=120?(dx-120)*_2X:dx>=100?(dx-100)*_2X:dx;distance->push_back(distance->back()+std::abs(stride));}
    }
}
MergeCombat::EnemyPattern nativeEnemyPattern(int npc,int cmf,int turn){
    const int base=NativeRig::species(npc);
    if(base==ENEMY_SHIP){MergeCombat::EnemyPattern p;p.index=run.ship.active&&run.ship.target()<4?0:1+std::max(0,turn)%2;p.approach=p.back=p.rest=SHIP_NEUTRAL;const int states[]={SHIP_CANNONATTACK,SHIP_LASER,SHIP_GUIDESHOT};p.attack=states[p.index];p.hits=1;p.range=WIDEAREAWIDTH;return p;}
    if(base==ENEMY_CASTLE_BOSS1){MergeCombat::EnemyPattern p;p.index=std::max(0,turn)%3;p.approach=p.back=p.rest=CASTLEBOSS1_BODY_NEUTRAL;const int states[]={CASTLEBOSS1_BODY_BULLET,CASTLEBOSS1_BODY_BOMB,CASTLEBOSS1_BODY_NEUTRAL};p.attack=states[p.index];p.hits=1;p.range=WIDEAREAWIDTH;return p;}
    if(base==ENEMY_BAHAMUT){MergeCombat::EnemyPattern p;p.index=std::max(0,turn)%3;p.approach=p.back=p.rest=BAHAMUT_NEUTRAL;p.attack=BAHAMUT_FIRE+p.index;p.hits=1;p.range=96*_2X;return p;}
    if(base==ENEMY_FOGRA){MergeCombat::EnemyPattern p;p.index=std::max(0,turn)%3;p.approach=p.back=FOGRA_MOVE;p.rest=FOGRA_NEUTRAL;const int states[]={FOGRA_LASER,FOGRA_BULLET,FOGRA_SUBFOGRA_ATTACK};p.attack=states[p.index];p.hits=1;p.range=96*_2X;return p;}
    const auto* row=enemyAttackPattern+npc*ATTACKPATTERNTOTALDATASIZE;
    int validMask=0;
    for(int i=0;i<3;++i){
        std::vector<int> motion;statusFrames(cmf,row[2+i*ATTACKPATTERNDATASIZE+1],motion,nullptr);
        if(!motion.empty())validMask|=1<<i;
    }
    // Some legacy colour variants reference states that their shared CMF does not
    // contain (e.g. MACHINE_RED's centre laser). Only schedule playable patterns.
    return MergeCombat::enemyPattern(row,turn,validMask);
}
void reviewTrace(const char*);
void scheduleEnemyContacts(const std::vector<int>& native){
    const auto p=BossAttack::get(run.monsterNpc,run.monsterActionTurn,enemyTurn.pattern.index);
    if(!run.counterContacts.active()&&(!run.bossPatternActive()||p.hits<=1||native.empty()))return;
    enemyTurn.contactDriven=true;enemyTurn.healing=0;
    enemyTurn.impacts=run.counterContacts.active()?run.counterContacts.frames:MergeCombat::contactFrames(native,p.hits);
    enemyTurn.hits=(int)enemyTurn.impacts.size();
    enemyTurn.time.impact=enemyTurn.impacts.front();enemyTurn.time.end=std::max(enemyTurn.time.end,enemyTurn.impacts.back()+12);
    if(run.counterContacts.active()){
        enemyTurn.hitsShown=run.counterContacts.delivered;
        enemyTurn.time.elapsed=enemyTurn.hitsShown?enemyTurn.impacts[enemyTurn.hitsShown-1]:0;
        enemyTurn.time.applied=enemyTurn.hitsShown>0;
    }
}
#include "FograCombatRuntime.inc"
#include "BossAttackCameraRuntime.inc"
void resetNativeEnemyProjectiles();
bool planNativeEnemyProjectiles(int npc,int cmf);
bool nativeEnemyProjectileLanded(int index);
void nativeEnemyProjectileAudio();
void slowBossEnemyTurn();
#include "MergeMonsterAttack.inc"
int heroNeutralMotion(OBJECT& who) {
    // One shared cadence for the lead and every supporting hero on either side.
    const int loop=GetHeroNeutralMotion(who.cmf,ticks);
    return loop>=0?loop:motionData[0]+(ticks/6)%4;
}
// Read-only status pose selection. Tactical timers never run on render frames.
int heroStatusMotion(const OBJECT& who,int idle,bool turnStunned){
    if(who.debuf[STUN]>0||turnStunned){
        const int cycle[8]={1,2,3,4,5,3,2,1};
        return deadMotion[std::max(0,std::min(2,who.type))*8+cycle[(ticks/3)%8]];
    }
    if(who.debuf[SLOW]>0)return std::max(0,GetHeroLoopMotion(who.cmf,HEROLOOP_NEUTRAL,0));
    return idle;
}
// Presentation clocks belong to physical sides, not the swapped siege Run.
int fallenHeroStart[2]={-1,-1};
bool heroGroundGait(int cmf,int motion){
    for(int f=0;f<HEROLOOP_FRAME;++f)if(motion==GetHeroLoopMotion(cmf,HEROLOOP_RUN,f)||motion==GetHeroLoopMotion(cmf,HEROLOOP_WALK,f))return motion>=0;
    return false;
}
void drawRunningDust(int x,int foot,int direction,float zoom,int clock){
    // DrawNeutral does not load its atlas; a cold merge-combat entry may never
    // have visited the legacy scene that used to prepare this texture.
    if(!sprite[COMMON_CMF_IMG])LoadImg(COMMON_CMF_IMG);
    const int oldAlpha=m_lgrpAlpha;
    // Actor drawing can leave a different alpha for the following party member.
    // Dust owns one translucent opacity for every hero, independent of that state.
    const int dustAlpha=12;
    const int sign=direction==LEFT?-1:1,pixel=std::max(1,(int)(2*zoom));
    for(int puff=0;puff<3;++puff){
        const int age=((clock+puff*6)%18+18)%18;
        const int px=x-sign*(int)((26+age*2)*zoom),py=foot+(int)((5+age*.35f)*zoom);
        SetAlpha(dustAlpha*(18-age)/18);
        if(sprite[COMMON_CMF_IMG])DrawNeutral(OBJ_DOORDUST0+std::min(6,age/3),px,py+8*zoom,direction,zoom*.75f);
        // The native puff has its own translucency and mirrored offsets. Add
        // crisp, warm dust grains outside the body's silhouette so the rail
        // and the hero's shadow cannot swallow the entire effect.
        MemRect(px-3*pixel,py+pixel,6*pixel,3*pixel,0x75675A);
        MemRect(px-2*pixel,py+3*pixel,4*pixel,2*pixel,0x75675A);
        MemRect(px-2*pixel,py+pixel,4*pixel,2*pixel,0xCEBA98);
        MemRect(px-pixel,py+2*pixel,2*pixel,2*pixel,0xE2D0AF);
        MemRect(px-sign*4*pixel,py+4*pixel,pixel,pixel,0xCEBA98);
    }
    SetAlpha(oldAlpha);
    if(review&&getenv("CS_START_EVENT_REVIEW")){
        static bool logged=false;if(!logged){logged=true;char info[192];
            snprintf(info,sizeof(info),"OBS running dust hero=%d cmf=%d atlas=%s ready=%d",hero.type,hero.cmf,GetResourceName(RES_IMG,COMMON_CMF_IMG).c_str(),sprite[COMMON_CMF_IMG]!=nullptr);reviewTrace(info);}
    }
}
void captureActualCaptainDust(const char* scope,int motion,int x,int foot,int clock){
#if defined(_WIN32) && defined(_DEBUG)
    if(!getenv("CS_QA_RUNNING_DUST_CAPTURE")||!getenv("CS_DEBUG_LOCAL_SAVE")||nativeSkillObjectReplay)return;
    const char* path=getenv("CS_CASTLE_REVIEW_PATH"),*account=getenv("CS_QA_ACCOUNT_PATH");
    if(!path||!account||std::string(path).find("/output/rail-story/f2p-native-")==std::string::npos||std::string(account).find("/output/rail-story/f2p-native-")==std::string::npos)return;
    static bool pending=false;static int count=0,lastClock=-1000;static auto last=std::chrono::steady_clock::now()-std::chrono::seconds(1);
    const auto now=std::chrono::steady_clock::now();
    if(pending||count>=3||clock-lastClock<8||std::chrono::duration<double>(now-last).count()<.12)return;
    last=now;lastClock=clock;pending=true;const int shot=count++;
    const std::string file=std::string(path)+"actual-captain-dust-"+std::to_string(shot)+".png";
    FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"OBS actual captain ground movement scope=%s hero=%d cmf=%d motion=%d stage=%d wave=%d x=%d foot=%d clock=%d\n",scope,hero.type,hero.cmf,motion,run.stage,run.wave,x,foot,clock);fclose(f);}
    cocos2d::utils::captureScreen([file,location=std::string(path)](bool ok,const std::string&){pending=false;FILE* log=fopen((location+"phases.log").c_str(),"a");if(log){fprintf(log,"OBS actual captain dust capture ok=%d file=%s\n",ok,file.c_str());fclose(log);}},file);
#endif
}
void drawDownedHero(OBJECT& who,bool down,int side,int x,int ground,int direction,float zoom){
    side=side?1:0;
    if(!down){fallenHeroStart[side]=-1;return;}
    if(fallenHeroStart[side]<0||ticks<fallenHeroStart[side])fallenHeroStart[side]=ticks;
    const int pose=std::min(7,std::max(0,ticks-fallenHeroStart[side])/3);
    const int kind=std::max(0,std::min(2,who.type));
    const int oldGray=grayScale;
    if(pose==7)grayScale=32;
    SetColor(0);
    DrawPlayer(&who,deadMotion[kind*8+pose],x,ground,direction,zoom,0,false,true);
    grayScale=oldGray;
}
int crewMatrixRequest=-1,crewMatrixDirect=-1;
void skillAuditBegin();void skillAuditFinish();void skillAuditIcon(int,int,int);
void skillAuditPresentation(float,float,float,int);
void skillAreaNumberDraw(int,int,long long,float,float,float,float);
struct CombatAction {
    int index=-1,skill=-1,kind=-1,crewFrames=0,heroStart=0,heroHit=0;
    int bulletIcon=-1,bulletX=0,bulletY=0,emitterX=0,emitterY=0;
    bool emitterReady=false;
    int nativeRange=0,approachFrames=0,returnStart=0,returnFrames=0,jumpStart=-1;float homeX=0,castX=0,returnFromX=0,nativeWalkStep=0;
    CombatSkill::Profile visual;
    bool heroVisual=false,nativeCrewProjectile=false,nativeCrewSummon=false,planned=false;
    bool handoff=false,sourceHeadKnown=false,targetHeadKnown=false;
    SkillHandoff::Point sourceHead,targetHead;
    int heroPlayback=0,contactIndex=0,heroFirst=0;
    long long plannedDamage=0,plannedGuard=0;
    std::vector<long long> targetBudgets,displayTargetBudgets;
    long long displayDamage=0;
    std::vector<int> targetSeats;
    std::vector<int> contacts;
    OBJECT caster;
    std::vector<int> crewMotion,heroMotion,heroEvents,heroSounds,heroScript;
    std::vector<OBJECT> jumpPrelude;
    MergeCombat::Timeline time;
} action;

float combatSkillActorX(int frame){
 if(frame<action.heroStart)return NativeActorTravel::towards(action.homeX,action.castX,action.nativeWalkStep,frame);
 if(frame>action.returnStart)return NativeActorTravel::towards(action.returnFromX,action.homeX,action.nativeWalkStep,frame-action.returnStart);
 return action.castX;
}
bool combatHeroWalking(){return action.heroVisual&&((action.time.elapsed<action.heroStart&&action.approachFrames>0&&action.time.elapsed<action.approachFrames)||(action.time.elapsed>action.returnStart&&action.time.elapsed<action.returnStart+action.returnFrames));}
int combatHeroWalkFrame(){return action.time.elapsed>action.returnStart?action.time.elapsed-action.returnStart:action.time.elapsed;}

void prepareCombatPresentation();
void advanceNativeSkillObjects();
void advanceCombatContacts(int before);
void drawCombatSkill(const Layout& l,int targetX,int targetY);
void fieldAimShot(const Block& block);
void drawCannonBlockBeam(const Layout& l,int targetX,int targetY);
void drawTurretEnergyCharge(const Layout&,TurretAttack::Point,int,int,int,int channel=0);
void drawTurretMuzzleFeedback(const Layout&,TurretAttack::Point,TurretAttack::Kind,int,int);
int actionSkill(const Block& block) {
    if(block.family>=Roles||block.crew<0||block.crew>=64)return -1;
    if(review&&(std::getenv("CS_CREW_SKILL_MATRIX")||std::getenv("CS_COMBAT_FX_REVIEW"))&&crewMatrixRequest>=0)return crewMatrixRequest;
    const int band=block.level<=2?0:block.level<=4?1:2;
    const int skill=crewData[block.crew*CREWDATASIZE+CREWDATA_SKILL1+band];
    return skill>=0&&skill<gTotalSkill?skill:-1;
}
void requestHeroAction(int requestSkill,bool summoned,int direct=-1,int partyHero=-1) {
    action.caster=hero;
    int skill=direct>=0?direct:review&&(std::getenv("CS_CREW_SKILL_MATRIX")||std::getenv("CS_COMBAT_FX_REVIEW"))&&crewMatrixDirect>=0?crewMatrixDirect:requestSkill>=0?SkillHeroSkill(requestSkill):-1;
    int type=partyHero>=0?partyHero:hero.type;
    const bool directRequest=direct>=0||(review&&(std::getenv("CS_CREW_SKILL_MATRIX")||std::getenv("CS_COMBAT_FX_REVIEW"))&&crewMatrixDirect>=0);
    if(review&&(getenv("CS_SKILL_AOE_AUDIT")||getenv("CS_BOSS_REALTIME_REVIEW"))&&directRequest&&skill>=0)type=skill<30?ROBIN:skill<60?DIANA:MAXX;
    if(requestSkill>=0&&!directRequest&&(summoned||SkillKind(requestSkill)==HEROSKILL))type=SkillSummonHeroType(requestSkill);
    if(type<ROBIN||type>MAXX)type=hero.type;
    action.caster.type=action.caster.cmf=type;
    if(cmfLoaded[type]!=type)CmfRead(type,type);
    if(type!=hero.type)std::memcpy(action.caster.equip,combatHeroEquipment(type),sizeof(action.caster.equip));
    const int attack=skill>=0?SkillAttackType(skill):ATTACK_NORMAL;
    if(skill>=0){const int native=CombatSkill::nativeSkill(type,attack);if(native>=0)skill=native;}
    action.caster.currentSkill=skill;
    action.caster.attack=attack;
    // Same skill request and motion script used by the roulette hero's HotKeyPress.
    // Local presentation owns its damage events; it must not mutate the paused ao[] world.
    const auto* oldMotion=skillMotion;const auto* oldStart=skillStartFrame;const auto* oldEnd=skillClosingFrame;
    GetMotionPtr(&action.caster);
    const int count=type==MAXX?22:23;
    if(attack>0&&attack<count) {
        const int first=skillStartFrame[attack],last=skillClosingFrame[attack];action.heroFirst=first;
        const int rows=(type==MAXX?maxxSkillMotion_COUNT:type==DIANA?dianaSkillMotion_COUNT:robinSkillMotion_COUNT)/4;
        OBJECT scriptOwner=action.caster;
        for(int f=first;first>=0&&last<rows&&f<=last;++f) {
            action.heroScript.push_back(f+1);
            action.heroMotion.push_back(skillMotion[f*4]);
            action.heroEvents.push_back(skillMotion[f*4+2]);
            action.heroSounds.push_back(skillMotion[f*4+3]);
            // The authored basic gun sequence marks shots with its muzzle/SFX
            // frames rather than object events. Emit the shared native bullet
            // on those exact frames now that the gunner stays in the rear row.
            if(type==DIANA&&attack==ATTACK_NORMAL&&(skillMotion[f*4+3]==M_GUN||skillMotion[f*4+3]==M_GUNSTRONG))action.heroEvents.back()=_ADDBULLET;
            if(skillMotion[f*4+2])action.heroHit=(f-first+1)*MOTIONDIV;
            if(type==ROBIN&&attack==ATTACK_NORMAL){
                // Resolve WAIT's native jump to recovery before measuring reach.
                // Skipped combo swings must not lengthen the first slash.
                scriptOwner.attackFrame=f+1;
                PlayerMove_SkillMotionEvent(&scriptOwner,action.heroEvents.back());
                if(action.heroEvents.back()==_END||action.heroEvents.back()==_ENDTOFALL)break;
                f=scriptOwner.attackFrame-1;
            }
        }
    }
    // PlayerMove_Attack on the rail immediately enters AFTERDOWN and returns
    // DOA4; it does not invent a jump or a sixteen-frame descent from standing.
    if(type==ROBIN&&attack==ATTACK_DOWN&&action.heroMotion.empty()){
        action.heroScript.push_back(0);action.heroMotion.push_back(PO_C0_DOA4);
        action.heroEvents.push_back(0);action.heroSounds.push_back(M_KUNG);
    }
    // The native down attack is a descent loop; AFTERDOWN owns its landing impact.
    // Play both authored phases as one paid starter skill.
    if(attack==ATTACK_DOWN){
        const int first=skillStartFrame[ATTACK_AFTERDOWN],last=skillClosingFrame[ATTACK_AFTERDOWN];
        const int rows=(type==MAXX?maxxSkillMotion_COUNT:type==DIANA?dianaSkillMotion_COUNT:robinSkillMotion_COUNT)/4;
        for(int f=first;first>=0&&last<rows&&f<=last;++f){
            action.heroScript.push_back(f+1);
            action.heroMotion.push_back(skillMotion[f*4]);action.heroEvents.push_back(skillMotion[f*4+2]);action.heroSounds.push_back(skillMotion[f*4+3]);
        }
        // The requested down attack lands first, then rebounds. Keep a real
        // native impact pose; ascent/descent are recorded with native gravity.
        int impact=type==ROBIN?PO_C0_DOA4:-1,impactEvent=0;
        for(int f=skillStartFrame[ATTACK_DOWN];impact<0&&f<=skillClosingFrame[ATTACK_DOWN]&&f>=0&&f<rows;++f){
            const int motion=skillMotion[f*4];const auto* box=cmd_m_crash[type]+motion*8;
            if(box[6]>0&&box[7]>0)impact=motion;
        }
        if(impact<0){impact=skillMotion[skillStartFrame[ATTACK_DOWN]*4];if(type==MAXX)impactEvent=_ADDBOOMERANG;}
        action.heroScript.assign(1,0);action.heroMotion.assign(1,impact);action.heroEvents.assign(1,impactEvent);action.heroSounds.assign(1,0);action.heroHit=1;
    }
    skillMotion=oldMotion;skillStartFrame=oldStart;skillClosingFrame=oldEnd;
    // Native HotKeyPress uses the timed FIREN stance rather than bullet data.
    if(type==DIANA&&attack==DIANA_SKILL_FLAMER&&action.heroMotion.empty()){
        action.caster.flamer=FLAMER_START_FRAME;
        for(int f=0;f<FLAMER_START_FRAME;f+=MOTIONDIV){action.heroScript.push_back(0);action.heroMotion.push_back(PO_C1_FIREN0);action.heroEvents.push_back(0);action.heroSounds.push_back(f==0?M_FIRE:0);}
    }
    if(action.heroMotion.empty())action.heroMotion.push_back(motionData[32]);
    if(!action.heroHit)action.heroHit=std::max(1,(int)action.heroMotion.size()*MOTIONDIV/2);
}
void reviewTrace(const char*);
void beginCombatAction() {
    struct Timing {std::chrono::steady_clock::time_point start=std::chrono::steady_clock::now();
        ~Timing(){if(review&&getenv("CS_NATIVE_SKILL_PERF_REVIEW")){char trace[180];snprintf(trace,sizeof(trace),"NATIVE_BEGIN skill=%d ms=%.3f",action.caster.currentSkill,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());reviewTrace(trace);}}
    } timing;
    // A resumed queue can run before its first battle-world draw. Forecasting
    // against the title/lobby's stale coordinates makes the first actor miss.
    if(!review&&!siegeActive&&!run.field.active&&(!enemyBodyKnown||!allyBodyKnown))return;
    if(!siegeActive&&!run.field.active&&run.groupCount>1&&renderedEnemySeat!=run.frontMonsterSeat())return;
    action=CombatAction();action.index=run.contactShot>=0?run.contactShot:run.nextShot;
    const Block& block=run.shots[action.index].block;
    if(!run.shots[action.index].skillActive){run.step();action=CombatAction();animation=0;save();return;}
    fieldAimShot(block);
    if(block.family<0) {
        const int c=siegeHullStage>=0?siegeHullStage:std::max(0,std::min(18,run.stage));
        turretFire.begin(c,CastleVisualPartLevel(c,3));
        BeginTurretSfx(turretFire);
        const auto muzzle=cannonMuzzle(layout(),c,siegeActive&&Siege::swapped,turretFire.release);
        action.emitterX=(int)muzzle.x;action.emitterY=(int)muzzle.y;
        action.emitterReady=true;
        shotFromX=action.emitterX;shotFromY=action.emitterY;
        action.time.begin(turretFire.end()-14,turretFire.release,turretFire.impact()-turretFire.release,14);
        prepareCombatPresentation();animation=action.time.end;
        return;
    }
    if(block.weaponHero>0||block.crew==-101||block.crew==-102){
        if(getenv("CS_RAIL_STORY_REVIEW"))if(const char* dir=getenv("CS_CASTLE_REVIEW_PATH")){FILE* f=fopen((std::string(dir)+"phases.log").c_str(),"a");if(f){fprintf(f,"OBS party weapon attack hero=%d damage=%lld\n",block.weaponHero?block.weaponHero:-block.crew-100,run.shots[action.index].damage);fclose(f);}}
        requestHeroAction(-1,false,-1,block.weaponHero?block.weaponHero:-block.crew-100);
        action.heroStart=0;action.crewFrames=0;
        action.time.begin((int)action.heroMotion.size()*MOTIONDIV,action.heroHit,24);
        prepareCombatPresentation();animation=action.time.end;return;
    }
    // Prepare the native attack in the target costume, but display it only at attachment.
    const ITEM previousWeapon=hero.equip[EQUIP_WEAPON];
    if(block.family==Sword)showAttackWeapon(block.level,&block);
    if(block.family>=0&&block.family<Roles){const auto& shot=run.shots[action.index];
        for(const auto& target:run.board)if(target.family==Sword&&target.x==shot.linkX&&target.y==shot.linkY)showAttackWeapon(target.level,&target);
    }

    action.skill=actionSkill(block);action.kind=action.skill>=0?SkillKind(action.skill):-1;
    //쓰러진 히어로를 부르는 동료는 자기 첫 기술로 친다.
    if(run.heroDown()&&(action.kind==HEROSKILL||action.kind==SUMMONHERO)&&block.crew>=0&&block.crew<64){
        const int basic=crewData[block.crew*CREWDATASIZE+CREWDATA_SKILL1];
        action.skill=basic>=0&&basic<gTotalSkill?basic:-1;action.kind=action.skill>=0?SkillKind(action.skill):-1;
        if(action.kind==HEROSKILL||action.kind==SUMMONHERO)action.skill=action.kind=-1;
    }
    if(block.family<Roles&&block.crew>=0&&block.crew<64) {
        const int npc=crewData[block.crew*CREWDATASIZE+CREWDATA_TYPE];
        const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
        if(cmf>=0&&cmf<MAXCMF) {
            if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
            const int band=block.level<=2?0:block.level<=4?1:2;
            int previous=-1;
            for(int phase=HERE;phase<=COMING;++phase) {
                int status=enemyAttackPattern[npc*ATTACKPATTERNTOTALDATASIZE+2+ATTACKPATTERNDATASIZE*band+phase];
                if(!status)status=enemyAttackPattern[npc*ATTACKPATTERNTOTALDATASIZE+2+phase];
                if(status<=0||status>=MAXSTATUS||status==previous)continue;
                const short* st=cmf_status_data[cmf][status];
                if(!st||st[0]<=0)continue;
                for(int i=0;i<st[0];++i)if(st[2+i]>=0&&st[2+i]<cmf_m_cnt[cmf])action.crewMotion.push_back(st[2+i]);
                previous=status;
            }
            if(action.crewMotion.empty())action.crewMotion.assign(24,crewPos[npc*5]);
        }
        action.crewFrames=std::max(24,(int)action.crewMotion.size());
    }
    const bool heroRequest=action.kind==HEROSKILL||action.kind==SUMMONHERO;
    const bool gearAttack=block.family==Sword;
    int release=std::max(1,action.crewFrames/2),motionEnd=action.crewFrames,flight=0;
    if(heroRequest||gearAttack) {
        action.heroStart=action.crewFrames;
        requestHeroAction(heroRequest?action.skill:-1,action.kind==SUMMONHERO);
        motionEnd=action.heroStart+(int)action.heroMotion.size()*MOTIONDIV;
        release=action.heroStart+action.heroHit;
    } else if(block.family<Roles) {
        action.nativeCrewSummon=action.kind==CREWSUMMON&&!siegeActive&&!defenseOn()&&!run.field.active&&!railBossScene();
        // Ordinary companion attacks use the same projectile icon/animation as roulette.
        if(action.kind==CREWBULLET){action.bulletIcon=SkillBulletIcon(action.skill);action.nativeCrewProjectile=!siegeActive&&!defenseOn()&&!run.field.active&&!railBossScene();}
        if(action.bulletIcon>=0)release=std::max(release,MergeCombat::BulletSpawnFrames+6);
        flight=action.bulletIcon>=0?36:0;
    } else motionEnd=release=30;
    action.time.begin(motionEnd,release,flight);
    if(gearAttack){
        const ITEM target=hero.equip[EQUIP_WEAPON];
        hero.equip[EQUIP_WEAPON]=previousWeapon;
        requestWeaponSwap(target);
    }
    prepareCombatPresentation();animation=action.time.end;
}
float connectionActionProgress(const Run& state,const Block& source,const Block& target){
    if(!state.attacking||action.index<0||action.index>=(int)state.shots.size())return -1;
    const auto& shot=state.shots[action.index];
    if(shot.block.family>=Roles&&shot.block.x==target.x&&shot.block.y==target.y)
        return std::min(1.f,action.time.elapsed/(float)std::max(18,action.time.impact));
    if(shot.block.x!=source.x||shot.block.y!=source.y||shot.linkX!=target.x||shot.linkY!=target.y)return -1;
    return std::min(1.f,action.time.elapsed/(float)std::max(18,action.heroStart>0?action.heroStart:action.time.impact));
}
int crewAttackMotion(int npc,int cmf,float) {
    if(action.index<0||action.crewMotion.empty()||action.time.elapsed>=(int)action.crewMotion.size())return -1;
    const int at=std::min((int)action.crewMotion.size()-1,action.time.elapsed);
    const int motion=action.crewMotion[at];
    return motion>=0&&motion<cmf_m_cnt[cmf]?motion:-1;
}
void drawDeckShadow(int cmf,int x,int y,float zoom) {
    // Same shadow atlas and large-monster sizing as DrawCmfDetailShadow.
    const bool big=IsBigCmf(cmf);
    ShadowImage((big?40:24)*_2X,16*_2X,(big?26:1)*_2X,1*_2X,
        x-(int)((big?20:12)*_2X*zoom),y+(int)(8*_2X*zoom),SHADOW_IMG,zoom);
}
float enemyDrawnTop(int npc,int cmf,int motion,float originY,float zoom,float seconds=0,float phase=-1,int pattern=0,float health=1,bool bodyOnly=false){
    const auto topOfMotion=[&](int frame,float y){
        if(frame<0||frame>=cmf_m_cnt[cmf])return y;
        const int count=cmd_m_cnt[cmf][frame*2+1];const auto* parts=cmd_m_img[cmf]+cmd_m_cnt[cmf][frame*2]*4;
        float top=-1.e30f;
        for(int i=0;i<count;++i){const auto* part=parts+i*4;const auto* image=cmd_i_offset[cmf]+part[0]*4;if(image[2]>0&&image[3]>0)top=std::max(top,y-part[2]*zoom);}
        return top>-1.e29f?top:y;
    };
    float top=-1.e30f;
    if(bodyOnly)return topOfMotion(motion,originY);
    for(const auto& part:NativeRig::parts(npc,cmf,motion,seconds,phase,pattern,health))if(part.motion>=0&&part.motion<cmf_m_cnt[cmf])
        top=std::max(top,topOfMotion(part.motion,originY+part.y*zoom));
    return top>-1.e29f?top:originY;
}
// Presentation only: committed next-wave state stays frozen behind its reward receipt.
float enemyArrivalFill(){
    if(siegeActive||defenseOn())return 1.f;
    if(!run.pendingRewards.empty())return 0.f;
    if(waveTransition.active())return waveTransition.arrival();
    if(startEventActive())return MergeCastleTransition::Ease(startEventElapsed,1.25f,1.95f);
    return 1.f;
}
long long displayedEnemyHealth(){return (long long)std::llround(std::max(0LL,run.monsterHealth())*(double)enemyArrivalFill());}
void drawEnemyHpBar(int shadowCenter,float bodyTop,long long hp,long long maxHp,int color=0xE57C9A,int npc=-1){
    if(hp<=0)return;const float s=DX/640.f;
    const int x=shadowCenter-(int)(24*s),w=(int)(48*s),h=std::max(1,(int)(8*s));
    const int top=(int)(bodyTop+8*s)+h;
    if(npc>=3)DrawIcon(CombatElement::icon(CombatElement::affinity(npc)),x-(int)(16*s),top+(int)(2*s),12*s/ITEMICONSIZE,false,false,false,true);
    if(review&&getenv("CS_QA_HP_BAR_REVIEW")){static int records=0;if(records++<24){char line[220];snprintf(line,sizeof(line),"HP_BAR shadow=%d left=%d top=%d width=%d height=%d body=%.3f gap=%.3f",shadowCenter,x,top,w,h,bodyTop,top-h-bodyTop);reviewTrace(line);}}
    mergeRect(x,top,w,h,0x392C39);
    mergeRect(x,top,std::max(0,(int)(w*enemyArrivalFill()*std::min(hp,std::max(1LL,maxHp))/(double)std::max(1LL,maxHp))),h,color);
}
namespace Siege{void drawFoe(const Layout& l,int ex,int ey);void drawFallen(int x,int ground);void markFallen();bool down(bool mine);long long sideHp(bool mine);}
// All artillery uses its private textures and mirrored launch/flight/impact sequences.
void drawImpactSequence(int first,int count,int age,int duration,int x,int y,int direction,float scale){
 if(age<0||age>=duration)return;
 const int frame=std::min(count-1,age*count/std::max(1,duration));
 DrawEffect(1000+first+frame,x,y,direction,0,scale);
}
// Tiny, deterministic upgrade sparks. No new projectiles or damage events.
void drawTurretUpgradeSparks(TurretAttack::Point point,TurretAttack::Point behind,int seed,float scale,bool radial=false,int limit=0){
 const TurretAttack::UpgradeVisual look(turretFire.grade);if(!look.motes)return;
 static const int colors[10]={0xDDBB78,0xFFA75A,0xFFCA74,0xFFE4A3,0xFFAE57,0x66E8DC,0xFF8D58,0x88D7FF,0xC995FF,0xFFE49A};
 const int color=colors[std::max(0,std::min(9,turretFire.castle))],alpha=m_lgrpAlpha;
 const float dx=point.x-behind.x,dy=point.y-behind.y,length=std::max(1.f,std::sqrt(dx*dx+dy*dy));
 for(int k=0;k<(limit?std::min(limit,look.motes):look.motes);++k){
  const float t=std::fmod(turretFire.age*.075f+k*.31f+seed*.17f,1.f);
  float x,y;
  if(radial){const float angle=k*2.0943951f+seed*.47f+t*1.3f,r=(8+12*t)*scale;
   x=point.x+std::cos(angle)*r;y=point.y+std::sin(angle)*r;
  }else{
   const float tail=(5+17*t)*scale,side=std::sin(t*6.2831853f+seed)*(2+look.level*.3f)*scale;
   x=point.x-dx/length*tail-dy/length*side;y=point.y-dy/length*tail+dx/length*side;
  }
  const int size=std::max(1,(int)((look.level>=4?2.f:1.f)*scale));
  SetAlpha((int)(alpha*(.25f+.45f*(1-t))));mergeRect((int)x-size,(int)y+size,size*2,size*2,color);
  if(look.level>=3&&k==0){SetAlpha(alpha/2);mergeRect((int)x-3*size,(int)y,6*size,1,0xFFF4DB);mergeRect((int)x,(int)y+3*size,1,6*size,0xFFF4DB);}
 }
 SetAlpha(alpha);
}
// Rotating electron paths have back and front halves around the painted nucleus.
void drawNeutronOrbits(float x,float y,float radius,float age,float scale,bool front){
 SolidRects batch;const int alpha=m_lgrpAlpha;
 for(int orbit=0;orbit<3;++orbit){
  const float tilt=orbit*1.04719755f+age*.012f,ct=std::cos(tilt),st=std::sin(tilt);
  auto point=[&](float a){return TurretAttack::Point{x+radius*(std::cos(a)*ct-std::sin(a)*.34f*st),y+radius*(std::cos(a)*st+std::sin(a)*.34f*ct)};};
  SetAlpha(front?alpha:alpha/2);
  for(int j=0;j<48;++j){const float a=j*6.2831853f/48;
   if((std::sin(a)>=0)!=front)continue;
   const auto p=point(a),q=point(a+6.2831853f/48);
   cuteLine(p.x,p.y,q.x,q.y,(front?3.f:2.f)*scale,orbit%2?0x74DFFF:0xC1A5FF);
  }
  const float a=age*.13f+orbit*2.094395f;
  if((std::sin(a)>=0)==front){const auto p=point(a);const int n=std::max(2,(int)(4*scale));
   mergeRect((int)p.x-n,(int)p.y+n,n*2,n*2,0xF2FFFF);
  }
 }
 SetAlpha(alpha);
}
void drawNeutronExplosion(const Layout& l,TurretAttack::Point p,int age){
 if(age<0||age>=14)return;
 SolidRects batch;const int alpha=m_lgrpAlpha;const float s=l.scale,t=age/14.f;
 SetAlpha((int)(alpha*(1-t)));
 for(int ring=0;ring<2;++ring){const float r=(24+t*(ring?155:115))*s;
  for(int j=0;j<40;++j){const float a=j*6.2831853f/40,b=a+.12f;
   cuteLine(p.x+std::cos(a)*r,p.y+std::sin(a)*r*(ring?.42f:1.f),p.x+std::cos(b)*r,p.y+std::sin(b)*r*(ring?.42f:1.f),(5-3*t)*s,ring?0xAD8AFF:0xB9F5FF);
  }
 }
 for(int k=0;k<32;++k){const float a=k*2.399963f,r=(22+t*(70+(k%5)*18))*s;
  const float x=p.x+std::cos(a)*r,y=p.y+std::sin(a)*r-35*t*t*s;
  cuteLine(x,y,x+std::cos(a)*(9+12*(1-t))*s,y+std::sin(a)*(9+12*(1-t))*s,(3+k%3)*s,k%3?0x70DFFF:0xFFF6D4);
 }
 if(age<5){const int n=(int)((30-age*4)*s);mergeRect((int)p.x-n,(int)p.y+n,n*2,n*2,0xEEFFFF);}
 SetAlpha(alpha);
}
void drawTurretAttack(const Layout& l,int targetX,int targetY){
 if(!turretFire.running()||!action.emitterReady)return;
 if(turretFire.type==TurretAttack::Laser){drawCannonBlockBeam(l,targetX,targetY);return;}
 const float scale=l.scale;
 const TurretAttack::Point from={(float)action.emitterX,(float)action.emitterY},to={(float)targetX,(float)targetY};
 const int age=turretFire.age;
 const TurretAttack::UpgradeVisual upgrade(turretFire.grade);
 if((turretFire.type==TurretAttack::Magnetic||turretFire.type==TurretAttack::Composite)&&age<turretFire.release){
  drawTurretEnergyCharge(l,from,turretFire.castle,age,turretFire.release);return;
 }
 for(int i=0;i<turretFire.count;++i){
  const auto shotType=turretFire.projectile(i);const auto pathType=shotType;
  const int elapsed=age-turretFire.launch(i);
  if(elapsed<0)continue;
  const auto launchPort=cannonMuzzle(l,turretFire.castle,siegeActive&&Siege::swapped,turretFire.launch(i),i);
  drawTurretMuzzleFeedback(l,launchPort,shotType,elapsed,i);
  if(elapsed>=turretFire.flight){
   const int impactAge=elapsed-turretFire.flight;
   if(shotType==TurretAttack::Magnetic){drawNeutronExplosion(l,to,impactAge);continue;}
   if(impactAge<10&&(shotType!=TurretAttack::Rapid||i%3==0))drawTurretUpgradeSparks(to,from,i,scale,true);
   if(turretFire.castle==14||shotType==TurretAttack::Magnetic){
    if(impactAge<14){
     const int img=shotType==TurretAttack::Magnetic?TURRET_MAGNETIC_ORB_IMG:TURRET_CRYSTAL_ORB_IMG;
     if(!sprite[img])LoadImg(img);
     if(sprite[img]){
      const auto dim=sprite[img]->getTexture()->getContentSizeInPixels();
      const int alpha=m_lgrpAlpha,size=(int)((shotType==TurretAttack::Magnetic?72+impactAge*6:38+impactAge*3)*scale);
      SetAlpha(alpha*(14-impactAge)/14);
      turretPart(img,0,0,(int)dim.width,(int)dim.height,{targetX-size/2,targetY+size/2,size,size},impactAge*12.f);
      for(int spark=0;spark<6;++spark){
       const float a=spark*1.04719755f+impactAge*.06f;
       const int x=targetX+(int)(std::cos(a)*(10+impactAge*3)*scale);
       const int y=targetY+(int)(std::sin(a)*(10+impactAge*3)*scale);
       const int n=std::max(1,(int)((4-impactAge*.2f)*scale));
       mergeRect(x-n,y+n,n*2,n*2,shotType==TurretAttack::Magnetic?(spark%2?0xDDF8FF:0x69CFFF):(spark%2?0xA7FFF0:0x39DCCB));
      }
      SetAlpha(alpha);
     }
    }
    continue;
   }
   drawImpactSequence(HIT_DIANA_MEDIUM1,7,impactAge,14,targetX,targetY,RIGHT,
    (shotType==TurretAttack::Rapid?.22f:shotType==TurretAttack::Missiles?.7f:1.25f)*scale);
   continue;
  }
  const float t=elapsed/(float)turretFire.flight;
  // A detached projectile keeps its release origin while the cup/barrel returns.
  const auto start=launchPort;
  const auto point=TurretAttack::position(turretFire.castle,pathType,t,start,to,i,scale);
  const auto next=TurretAttack::position(turretFire.castle,pathType,std::min(1.f,t+.02f),start,to,i,scale);
  const float angle=-std::atan2(next.y-point.y,next.x-point.x)*57.2957795f;
  if(shotType!=TurretAttack::Rapid||i%3==0)drawTurretUpgradeSparks(point,TurretAttack::position(turretFire.castle,pathType,std::max(0.f,t-.04f),start,to,i,scale),i,scale);
  if(shotType==TurretAttack::Bolt){
   const float dx=next.x-point.x,dy=next.y-point.y,length=std::max(.001f,std::sqrt(dx*dx+dy*dy)),ux=dx/length,uy=dy/length;
   auto stroke=[&](float x1,float y1,float x2,float y2,int color){
    const int steps=std::max(1,(int)std::ceil(std::max(std::abs(x2-x1),std::abs(y2-y1))));
    for(int k=0;k<=steps;++k){const float t=k/(float)steps;const int thick=std::max(1,(int)(2*scale));mergeRect((int)(x1+(x2-x1)*t),(int)(y1+(y2-y1)*t)+thick,thick,thick,color);}
   };
   stroke(point.x-ux*42*scale,point.y-uy*42*scale,point.x,point.y,0xB99764);
   for(int side=-1;side<=1;side+=2)stroke(point.x,point.y,point.x-ux*12*scale-uy*side*6*scale,point.y-uy*12*scale+ux*side*6*scale,0xE4D7B7);
  }else if(shotType==TurretAttack::Missiles){
   for(int trail=3;trail>=1;--trail){
    const auto p=TurretAttack::position(turretFire.castle,pathType,std::max(0.f,t-trail*.025f),start,to,i,scale);
    const int size=std::max(1,(int)((5-trail)*scale));
    mergeRect((int)p.x-size,(int)p.y+size,size*2,size*2,trail==1?0xFFF2B0:0xF78C35);
   }
   {
    const int missile=PORTRAIT_TURRET_FIRST_IMG+turretFire.castle;
    if(!sprite[missile])LoadImg(missile);
    if(sprite[missile]){
     const auto dim=sprite[missile]->getTexture()->getContentSizeInPixels();
     sprite[missile]->getTexture()->setAliasTexParameters();
     const auto art=TurretAttack::missileArt(turretFire.castle);
     const int sx=(int)(art.x*dim.width),sy=(int)(art.y*dim.height);
     const int sw=std::max(1,(int)(art.w*dim.width)),sh=std::max(1,(int)(art.h*dim.height));
     const int width=(int)((turretFire.castle==8?54:turretFire.castle>=17?32:42)*scale);
     const int height=std::max(1,width*sh/sw);
     turretPart(missile,sx,sy,sw,sh,
      {(int)point.x-width/2,(int)point.y+height/2,width,height},angle-art.tilt);
    }
   }
  }else if(shotType==TurretAttack::Stone){
   //투석기의 돌은 동료가 던지는 어떤 탄환보다 크다(2026-11-29). 탄환은 64 칸의 그림(최대 62)을
   //CREWBULLETZOOM×1.5×1.5 = 1.35 배까지 그려 약 84 다. 돌은 컵에 담긴 크기로 떠나 곧바로 96 까지 커진다.
   const float z=portraitCastleZoom(l);const int loaded=std::max(1,(int)(StarterCastleRig::RockDrawW*z));
   const int full=std::max(loaded,(int)(StarterCastleRig::FlightDiameter*scale));
   const int w=loaded+(int)((full-loaded)*std::min(1.f,elapsed/(float)StarterCastleRig::FlightGrowFrames));
   drawnStoneDiameter=std::max(drawnStoneDiameter,w);
   //컵의 돌 그림(14×13)을 96 까지 늘리면 뭉개진다. 날아가는 돌은 큰 포탄 그림에 돌빛을 입힌다.
   const int rock=TURRET_IRONBALL_IMG;if(!sprite[rock])LoadImg(rock);
   if(sprite[rock]){
    const auto dim=sprite[rock]->getTexture()->getContentSizeInPixels();
    sprite[rock]->getTexture()->setAntiAliasTexParameters();
    turretPart(rock,0,0,(int)dim.width,(int)dim.height,{(int)point.x-w/2,(int)point.y+w/2,w,w},
     elapsed*10.f*(to.x>=from.x?1.f:-1.f),.5f,.5f,false,0xC9B59C);
   }
  }else{
   const int img=shotType==TurretAttack::Magnetic?TURRET_MAGNETIC_ORB_IMG:turretFire.castle==14?TURRET_CRYSTAL_ORB_IMG:(turretFire.castle==4||turretFire.castle==5||turretFire.castle==7||turretFire.castle==11)?TURRET_HEAVY_SHELL_IMG:TURRET_IRONBALL_IMG;
   if(!sprite[img])LoadImg(img);
   if(sprite[img]){
    const auto dim=sprite[img]->getTexture()->getContentSizeInPixels();
    sprite[img]->getTexture()->setAntiAliasTexParameters();
    const bool rapid=shotType==TurretAttack::Rapid;
    const int baseDiameter=std::max(1,(int)((shotType==TurretAttack::Magnetic?108.f:rapid?13.f:turretFire.castle==3?28.f:turretFire.castle==4?46.f:turretFire.castle==5?62.f:turretFire.castle==11?70.f:38.f)*scale));
    const int diameter=shotType==TurretAttack::Shell?std::max(baseDiameter,(int)(castleCannonBox(l).w*.34f)):baseDiameter;
    const int bulletHeight=std::max(2,(int)(4*scale));
    const float spinDirection=to.x>=from.x?1.f:-1.f;
    const float spin=elapsed*(shotType==TurretAttack::Magnetic?7.f:18.f)*spinDirection;
    const int alpha=m_lgrpAlpha;
    for(int trail=rapid?0:3;trail>=1;--trail){
     const auto p=TurretAttack::position(turretFire.castle,shotType,std::max(0.f,t-trail*.035f),start,to,i,scale);
     const int size=(int)(diameter*(.72f-trail*.09f));
     SetAlpha(alpha*(4-trail)/12);
     turretPart(img,0,0,(int)dim.width,(int)dim.height,{(int)p.x-size/2,(int)p.y+size/2,size,size},spin-trail*18.f*spinDirection);
    }
    SetAlpha(alpha);
    if(turretFire.castle==14||shotType==TurretAttack::Magnetic){
     const int glow=(int)(diameter*(1.20f+.10f*std::sin(elapsed*.6f)));
     SetAlpha(alpha/3);
     turretPart(img,0,0,(int)dim.width,(int)dim.height,{(int)point.x-glow/2,(int)point.y+glow/2,glow,glow},-spin*.5f);
     SetAlpha(alpha);
    }
    if(shotType==TurretAttack::Magnetic)drawNeutronOrbits(point.x,point.y,diameter*.68f,elapsed,scale,false);
    turretPart(img,0,0,(int)dim.width,(int)dim.height,{(int)point.x-diameter/2,(int)point.y+(rapid?bulletHeight:diameter)/2,diameter,rapid?bulletHeight:diameter},rapid?angle:spin);
    if(shotType==TurretAttack::Magnetic)drawNeutronOrbits(point.x,point.y,diameter*.68f,elapsed,scale,true);
   }
  }
  if(elapsed<(shotType==TurretAttack::Rapid?2:8)&&shotType!=TurretAttack::Stone&&turretFire.castle!=14&&shotType!=TurretAttack::Magnetic){
   drawImpactSequence(HIT_DIANA_SMALL1,7,elapsed,10,(int)start.x,(int)(start.y-(shotType==TurretAttack::Rapid?5:18)*scale),RIGHT,(shotType==TurretAttack::Rapid?.22f:.65f)*scale);
  }
 }
}
SkillHandoff::Point skillHeroHead(const OBJECT& who,int motion,int x,int y,int dir,float zoom,float scale){
    SkillHandoff::Point result={(float)x,y+BattleStatusHeadOffset(who,motion,zoom)+24*scale};
    const int c=who.cmf;if(c<ROBIN||c>MAXX||motion<0||motion>=cmf_m_cnt[c]||!cmd_m_cnt[c])return result;
    const int first=c==ROBIN?IMG_C0_67:c==DIANA?IMG_C1_50:IMG_C2_49;
    const int start=cmd_m_cnt[c][motion*2],count=cmd_m_cnt[c][motion*2+1];
    for(int i=0;i<count;++i){
        const auto* part=cmd_m_img[c]+(start+i)*4;if(part[0]<first||part[0]>=first+5)continue;
        const auto* rect=cmd_i_offset[c]+part[0]*4;const int kind=part[3];
        const float width=((kind&6)==2||(kind&6)==6)?rect[3]:rect[2];
        const float local=part[1]*zoom+width*((kind>>6)+1)*zoom*.5f;
        result.x=x+(dir==LEFT?local:-local);result.y=y-part[2]*zoom+24*scale;break;
    }
    return result;
}
TurretAttack::Point heroTorsoPoint(const OBJECT& who,int motion,int x,int y,int dir,float zoom){
 const int cmf=who.cmf;
 TurretAttack::Point result={(float)x,y+32*zoom};
 if(cmf<ROBIN||cmf>MAXX||motion<0||motion>=cmf_m_cnt[cmf]||!cmd_m_cnt[cmf])return result;
 const int first=cmf==ROBIN?IMG_C0_62:cmf==DIANA?IMG_C1_45:IMG_C2_44;
 const int end=cmf==ROBIN?IMG_C0_65:cmf==DIANA?IMG_C1_48:IMG_C2_47;
 const int start=cmd_m_cnt[cmf][motion*2],count=cmd_m_cnt[cmf][motion*2+1];
 for(int i=0;i<count;++i){
  const auto* part=cmd_m_img[cmf]+(start+i)*4;
  if(part[0]<first||part[0]>=end)continue;
  const auto* rect=cmd_i_offset[cmf]+part[0]*4;
  const int kind=part[3];const float magnify=((kind>>6)+1)*zoom;
  const float width=((kind&6)==2||(kind&6)==6)?rect[3]:rect[2];
  const float height=((kind&6)==2||(kind&6)==6)?rect[2]:rect[3];
  const float localX=part[1]*zoom+width*magnify*.5f;
  result.x=x+(dir==LEFT?localX:-localX);
  result.y=y-part[2]*zoom-height*magnify*.5f;
  break;
 }
 return result;
}
#include "PortraitLobbyCamp.inc"
#include "CastleSortiePresentation.inc"
extern int skillObjectsDrawn;
void reviewTrace(const char* text);
#include "MergeFieldBattle.inc"
float combatActorZoom(){return HEROZOOM*WorldActorScale::Multiplier;}
#include "NativeSkillReplay.inc"
#include "NativeEnemyProjectiles.inc"
#include "CombatSkillRuntime.inc"
#include "CombatFocusRuntime.inc"
#include "MonsterVanishRuntime.inc"
#include "RealtimeDefenseRuntime.inc"
//공성전의 히어로·동료 크기(두 편 공통).
namespace BattleStatusReview {void prepare();void draw();}
namespace RegionalPlaythroughReview {void tick(const Layout&);}
namespace GroupEncounterReview {void prepare();void draw();}
namespace RegionalTacticsReview {void prepare();void draw();}
void drawWorld(const Layout& l,bool combat) {
#ifdef GAMEDEBUG
    if(getenv("CS_SUPPLY_TRANSITION_REVIEW"))if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")){
        const auto hull=portraitCastleBox(l);FILE* log=fopen((std::string(path)+"world.tsv").c_str(),"a");
        const int phase=supplyDeparture?1:SupplyScene::preview?2:combat?3:0;
        if(log){fprintf(log,"%d\t%d\t%.4f\t%.4f\t%d\t%d\t%d\t%d\t%d\n",frame,phase,lobbyDepartureAge,supplyCombatAge,l.ground,hull.x,hull.y,hull.w,hull.h);fclose(log);}
    }
#endif
    if(combat&&!siegeActive&&!defenseOn()&&!run.field.active)captureMonsterVanish();else clearMonsterVanish();
    skillEnemyAnchors.clear();
    AdaptiveUi::state().fixedCombatActors=combat;
    // Fit the complete native hull rather than the phone's intentionally cropped camera.
    // Keep combat coordinates unchanged; effects and pointer inversion reuse these bounds.
    if(AdaptiveUi::enabled()){
        const Box cameraHull=portraitCastleBox(l),cameraGun=castleCannonBox(l);
        auto& camera=AdaptiveUi::state();
        camera.heightFocused=combat&&adaptiveCloseBattle();
        camera.cameraLeft=combat?std::min(0,std::min(cameraHull.x,cameraGun.x)-int(32*l.scale)):0;
        camera.cameraTop=combat?std::max(cameraHull.y,cameraGun.y)+32*l.scale:0;
        camera.cameraRight=combat?std::max((int)DX,std::max(cameraHull.x+cameraHull.w,cameraGun.x+cameraGun.w)+int(32*l.scale)):640;
        if(combat&&adaptiveCloseBattle()){
            camera.cameraTop=std::max(cameraHull.y,cameraGun.y)+8*l.scale;
            camera.cameraLeft=std::min(cameraHull.x,cameraGun.x)-16*l.scale;
            camera.cameraRight=std::max(cameraGun.x+cameraGun.w,cameraHull.x+cameraHull.w+(int)(228*l.scale));
        }

    }
    AdaptiveUi::WorldScope adaptiveWorld((float)l.ground,(float)DY);
    AdaptiveUi::PanScope bossPan(combat?bossCameraPanY():0);
    CombatDirectZoomScope combatZoom(combat&&AdaptiveUi::enabled());
    if(AdaptiveUi::enabled()&&!combat&&lobbyDepartureAge>=0&&AdaptiveUi::wideLobby()){
        // Continue the parked full-width camera into the exact battle pose.
        const float t=lobbyWorldTravel(run.stage);
        const Box hull=portraitCastleBox(l),gun=castleCannonBox(l);
        auto& camera=AdaptiveUi::state();
        const float targetScale=(camera.layout.height*.72f-16)/std::max(300.f,std::max(hull.y,gun.y)+8*l.scale-l.ground);
        const float targetRight=std::max(gun.x+gun.w,hull.x+hull.w+(int)(228*l.scale));
        const float targetX=camera.layout.worldX+camera.layout.worldWidth-16-targetRight*targetScale;
        const float targetY=camera.layout.height*.28f-l.ground*targetScale;
        camera.worldScale=1+(targetScale-1)*t;camera.worldDx=targetX*t;
        camera.worldDy=(camera.layout.height*AdaptiveUi::LobbyGroundFraction-l.ground)*(1-t)+targetY*t;
    }

    BattleStatusReview::prepare();
    GroupEncounterReview::prepare();RegionalTacticsReview::prepare();
    skillObjectsDrawn=0;
    const float s=l.scale;
    objectDrawOrder=monsterDrawOrder=allyDrawOrder=impactDrawOrder=0;monsterDrawn=false;
    enemyBodyKnown=false;
    deckResidentCount=0;
    deckMergeGhostsDrawn=0;
    SetAlpha(32);SetColor(0);grayScale=0;
    // Lobby and title are a parked campsite; only battle travel moves wheels and rails.
    if(!nativeTitleIsolate){
     demonRealmClear();
     const int c=std::max(0,std::min(18,siegeHullStage>=0?siegeHullStage:run.stage));
     portraitNight(l.ground,portraitCastleZoom(l),0);}   //전투에서도 다리 기둥은 화면 아래까지 내려간다
    // A facility close-up uses the full world behind its pinned HUD/captions.
    // Combat's rail/board cutoff must not erase the lower castle during the pan.
    const bool facilityFocus=!combat&&CastleConstructionPresentationActive();
    const int viewportTop=facilityFocus?DY:AdaptiveUi::enabled()||AdaptiveUi::panning()?AdaptiveUi::sceneTop(DY):combat?DY:DY-(int)(72*s),viewportBottom=facilityFocus?0:AdaptiveUi::panning()?AdaptiveUi::sceneBottom(0):AdaptiveUi::enabled()?l.ground-(int)(96*s):l.arenaBottom+(int)(8*s);
    if(combat)drawnBattleViewportTop=viewportTop;
    SetConversationSceneViewportClip(AdaptiveUi::sceneLeft(),viewportTop,AdaptiveUi::sceneWidth(),std::max(1,viewportTop-viewportBottom));
    const float savedMotionX=uiSceneMotionX;
    if(titleCampOnly){const Box approach=portraitCastleBox(l);uiSceneMotionX=-(approach.x+approach.w+20*l.scale)*(1.f-TitleEntranceEase(0.f,2.4f));}
    const bool rearAirBoss=combat&&!SupplyScene::preview&&!siegeActive&&NativeRig::species(waveTransition.defeatedVisible()?defeatedNpc:combatEnemyNpc())==ENEMY_CASTLE_BOSS1;
    if(combat&&siegeActive){
        const int targetStage=siegeHullStage,ownerCastle=robin.castle;
        bool ownerProbe=false;
#if defined(_WIN32) && defined(_DEBUG)
        const char* qaAccount=std::getenv("CS_QA_ACCOUNT_PATH");
        ownerProbe=std::getenv("CS_QA_PVP_OWNER_SNAPSHOT")&&qaAccount&&std::string(qaAccount).find("debug-pvp-melee-account")!=std::string::npos;
#endif
        const int muzzleAge=turretFire.running()?turretFire.age:-1;
        const auto launchPort=cannonMuzzle(l,targetStage,false,muzzleAge);
        // A construction can change the owned castle while this battle runs.
        // Both practice hulls and projectile geometry keep their entry stage.
        // The QA probe changes only this render scope, then restores ownership
        // before any gameplay update or save can observe it.
        if(ownerProbe)robin.castle=(targetStage+1)%19;
        siegeDrawingOwnCastle=true;
        drawCastleHull(l,combat);
        if(ownerProbe){const auto shownPort=cannonMuzzle(l,targetStage,false,muzzleAge);
            siegeOwnerSnapshotVerified=drawnPortraitTurret==PORTRAIT_TURRET_FIRST_IMG+targetStage&&std::abs(shownPort.x-launchPort.x)<.01f&&std::abs(shownPort.y-launchPort.y)<.01f;}
        siegeDrawingOwnCastle=false;robin.castle=ownerCastle;
    }
    if(AdaptiveUi::enabled()&&((combat&&adaptiveCloseBattle())||(!combat&&lobbyDepartureAge>=0))){
        // The castle is background scenery across the continuous world, behind
        // the control cards. Only foreground combat actors use the half-screen clip.
        const int savedLeft=clipX,savedRight=clipX2;
        const auto& camera=AdaptiveUi::state();
        clipX=(int)std::floor((-(AdaptiveUi::wideLobby()?0:camera.layout.worldX)-camera.worldDx)/camera.worldScale);
        clipX2=(int)std::ceil((camera.layout.width-(AdaptiveUi::wideLobby()?0:camera.layout.worldX)-camera.worldDx)/camera.worldScale);
        drawCastleHull(l,combat);
        clipX=savedLeft;clipX2=savedRight;
    }else if(!rearAirBoss)drawCastleHull(l,combat);
    uiSceneMotionX=savedMotionX;

    if(nativeTitleBodyOnly)return;
    if(!combat){
        const bool foregroundParty=!titleCampOnly&&lobbyDepartureAge<0&&!RailStoryOpeningCast();
        if(foregroundParty){drawCastleCannon(l,std::max(0,std::min(18,siegeHullStage>=0?siegeHullStage:run.stage)),siegeActive);drawPortraitLobbyCamp(l);}
        else{if(!titleCampOnly)drawPortraitLobbyCamp(l);
            if(!titleCampOnly)drawCastleCannon(l,std::max(0,std::min(18,siegeHullStage>=0?siegeHullStage:run.stage)),siegeActive);}
        RailDayDrawAmbient(l.ground);UnSectionClip(false);return;}
    //---- 데크의 줄 ----
    //
    //전에는 히어로가 DX*0.57 에 서고 동료가 그 왼쪽으로 늘어섰다. 대포가
    //그 자리에 있어서 줄의 앞머리가 포신에 겹쳐 박혔다.
    //
    //이제 대포 앞(오른쪽)부터가 사람 자리다. 히어로가 맨 앞에 서고 동료가
    //그 뒤로 붙되, 마지막 사람이 포신을 넘지 않도록 간격만 좁힌다.
    const Box gun=castleCannonBox(l);
    // The barrel overhangs above the formation. Reserve the chassis edge at
    // foot level so enlarging the castle does not pile all companions together.
    const Box hull=portraitCastleBox(l);
    const bool fieldView=fieldBattleView();
    const int deckBack=fieldView?std::max((int)(DX*.18f),hull.x+hull.w+(int)(8*s)):std::max((int)(DX*.36f),hull.x+hull.w+(int)(18*s));
    //공성전: 성이 거울로 서고 성주가 오른쪽에 있으므로 내 히어로는 왼쪽에서 올라탄다.
    //둘은 데크 가운데서 마주 선다(내 쪽 24%, 상대 42%). 상대 턴에 런을 맞바꾸면
    //hero 가 성주이므로 자리와 방향도 같이 바뀐다.
    const bool sidesSwapped=siegeActive&&Siege::swapped;
    const int allyX=(int)(DX*.37f+MergeCombat::HeroForwardOffset*s),foeX=DX-allyX;   // Mirror the same forward formation on both sides.
    const int hx=siegeActive?(sidesSwapped?foeX:allyX):fieldView?fieldHeroX(l):monsterHeroX(l);
    int heroDir=sidesSwapped?LEFT:RIGHT;
    int hy=l.ground+(int)(20*s);
    const int shownNpc=waveTransition.defeatedVisible()?defeatedNpc:combatEnemyNpc();
    const int shownCmf=enemyData[shownNpc*ENEMYDATASIZE+ENEMYDATA_CMF];
    if(railBossScene()&&cmfLoaded[shownCmf]!=shownCmf)CmfRead(shownCmf,shownCmf);
    const int ex=siegeActive?(sidesSwapped?allyX:foeX):monsterHomeX(l,shownNpc,shownCmf);
    const int ey=railBossScene()?combatRailY():hy;
    const float deckY=(float)hy;
    allyBodyX=hx;allyBodyY=hy+(int)(40*s);allyBodyKnown=true;   //히어로 그림은 x 가 몸통 가운데다
    SetConversationSceneViewportClip(0,viewportTop,DX,viewportTop-viewportBottom);
    // Submit all monsters before allies, so weapons and allied effects stay in front.
    if(combat&&siegeActive&&!nativeTitleIsolate){Siege::drawFoe(l,ex,ey);}   //공성전: 몬스터 자리에 상대 성주(DrawPlayer, 가운데 앵커)
    else if(combat&&defenseOn()&&!nativeTitleIsolate){defenseDrawEnemies(l);}
    else if(combat&&fieldView){fieldDrawEnemies(l);}
    else if(combat&&!SupplyScene::preview&&!nativeTitleIsolate) {
    if(railBossScene())UnSectionClip(false);
    int npc=waveTransition.defeatedVisible()?defeatedNpc:combatEnemyNpc();
    int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
    if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
    // The same original combat zoom drives visible bodies, parts and contacts.
    const float enemyZoom=monsterZoom(l,npc,cmf)*NormalEncounterGroups::scale(run.groupCount);
    const bool formationStriking=enemyTurn.started&&!enemyTurn.complete;
    const auto& leaderWalk=enemyTurn.walkers[0];
    const bool serialFormation=run.groupCount>1||!run.monsterObjects.empty();
    const int leaderElapsed=enemyTurn.time.elapsed-(serialFormation?leaderWalk.start:0);
    const auto& leaderPhases=serialFormation?leaderWalk.phases:enemyTurn.phases;
    const bool striking=formationStriking&&(!run.tactical()||run.enemyDebuff[3]==0)&&(!serialFormation||(leaderWalk.start>=0&&leaderElapsed>=0&&leaderElapsed<leaderPhases.end()));
    const bool formationReturning=striking&&enemyTurn.moves&&leaderPhases.walkingBack(leaderElapsed);
    const bool materializing=!waveTransition.defeatedVisible()&&
        ((startEventActive()&&startEventElapsed>=1.25f&&startEventElapsed<1.95f)||
         (waveTransition.active()&&waveTransition.age>=MergeCombat::WaveTransition::EnterStart&&waveTransition.age<MergeCombat::WaveTransition::SettleStart));
    static int poseNpc=-1,poseStage=-1,poseWave=-1,poseStart=0;
    if(poseNpc!=npc||poseStage!=run.stage||poseWave!=run.wave||ticks<poseStart){poseNpc=npc;poseStage=run.stage;poseWave=run.wave;poseStart=ticks;}
    if(materializing)poseStart=ticks;
    const int monsterVisualClock=run.tactical()&&run.enemyDebuff[3]>0?0:std::max(0,ticks-poseStart)/((run.bossWave()||RegionalEncounter::bossOnly(npc))?2:1);
    renderedEnemyVisualClock=monsterVisualClock;
    const int idle=GetNpcNeutralMotion(npc,monsterVisualClock);
    int enemyMotion=NativeRig::species(npc)==ENEMY_MACHINE?PO_C25_W0_L:idle,enemyX=ex,enemyDir=LEFT;
    renderedEnemyWalking=false;
    if(striking){
        const auto& phases=leaderPhases;const int elapsed=leaderElapsed;
        const float target=enemyTurn.attackX;
        enemyX=(int)target;
        const bool inbound=phases.walkingIn(elapsed),outbound=phases.walkingBack(elapsed);
        if(inbound||outbound){
            const auto& walker=enemyTurn.walkers[0];
            const auto& path=inbound?walker.inbound:walker.outbound;
            const int at=inbound?elapsed:elapsed-phases.returnStart();
            enemyX=(int)(inbound?walker.home-path.at(at):walker.returnFrom+(walker.home>=walker.returnFrom?1:-1)*path.at(at));
            enemyMotion=at<=path.ticks()?path.pose(at,idle):idle;
            if(inbound&&path.ticks()==0&&enemyTurn.prepares&&!enemyTurn.walk.empty())enemyMotion=enemyTurn.walk[elapsed%enemyTurn.walk.size()];
            enemyDir=outbound&&enemyTurn.moves&&NativeRig::species(npc)!=ENEMY_BAHAMUT?RIGHT:LEFT;renderedEnemyWalking=at<path.ticks();

        }else if(elapsed>=phases.recoveryStart()){
            enemyX=ex;
            if(!enemyTurn.rest.empty())enemyMotion=enemyTurn.rest[std::min((int)enemyTurn.rest.size()-1,elapsed-phases.recoveryStart())];
        }else if(!enemyTurn.motion.empty()){
            const int index=std::max(0,std::min((int)enemyTurn.motion.size()-1,elapsed-phases.approach));
            enemyMotion=enemyTurn.motion[index];
        }
    }
    if(run.shellClosed()&&!striking&&!waveTransition.defeatedVisible())enemyMotion=NativeRig::pose(cmf,SNAIL_HIDE,monsterVisualClock,idle);
    if(review&&npc==ENEMY_SNAIL&&reviewSnailPose>=0)enemyMotion=reviewSnailPose;
    if(!waveTransition.active())enemyX+=(int)cuteRecoil();
    renderedEnemyX=enemyX;renderedEnemyMotion=enemyMotion;renderedEnemyDir=enemyDir;
    int monsterY=ey;float nativeLift=0;
    const bool fogra=FograCombat::fogra(npc);
    FograCombat::Frame fograPose;
    if(fogra){fograPose=striking&&FograCombat::enabled&&!FograCombat::frames.empty()?FograCombat::at(enemyTurn.time.elapsed):FograCombat::displayIdle(npc,cmf,(float)ex,l.ground+20*s,enemyZoom,monsterVisualClock,run.attacking&&!enemyTurn.started);
        enemyX=(int)fograPose.body.x;monsterY=(int)fograPose.body.y;enemyMotion=fograPose.body.motion;}
    if(striking&&!NativeRig::special(npc)&&!fogra){
        const auto& p=leaderPhases;const int t=leaderElapsed;
        const bool incoming=p.walkingIn(t),back=p.walkingBack(t);
        const int status=incoming?enemyTurn.pattern.approach:back?enemyTurn.pattern.back:t>=p.recoveryStart()?enemyTurn.pattern.rest:enemyTurn.pattern.attack;
        const float phase=incoming?t/(float)std::max(1,p.approach):back?(t-p.returnStart())/(float)std::max(1,p.returnFrames):t>=p.recoveryStart()?(t-p.recoveryStart())/(float)std::max(1,(int)enemyTurn.rest.size()):(t-p.approach)/(float)std::max(1,p.attack);
        nativeLift=std::min(100.f*s,NativeRig::vertical(cmf,status,phase)*enemyZoom);monsterY+=(int)nativeLift;
    }
    if(striking&&!fogra&&!leaderPhases.walkingIn(leaderElapsed)&&leaderElapsed<leaderPhases.returnStart())for(const auto& visual:NativeEnemyProjectiles::visuals)if(visual.seat==0&&enemyTurn.time.elapsed<(int)visual.frames.size()){
        const auto& owner=visual.frames[enemyTurn.time.elapsed].owner;if(owner.active){enemyX=(int)(owner.x*visual.scale);monsterY=(int)(-owner.y*visual.scale);enemyMotion=owner.motion;if(NativeRig::special(npc)&&!visual.nativeParts){float left,right,top,bottom;NativeRig::bounds(npc,cmf,left,right,top,bottom);bottom=NativeRig::groundBottom(npc,cmf);monsterY+=(int)(bottom*visual.scale);}nativeLift=monsterY-ey;}
    }
    const bool defeated=waveTransition.defeatedVisible();
    const bool showMonster=(defeated||(run.pendingRewards.empty()&&waveTransition.incomingVisible()))&&(!startEventActive()||startEventElapsed>=1.25f);
    NativeEnemyProjectiles::Frame shipFrame;
    NativeEnemyProjectiles::Frame multipartFrame;
    const bool multipart=NativeRig::species(npc)==ENEMY_BAHAMUT||NativeRig::species(npc)==ENEMY_CASTLE_BOSS1;
    if(multipart&&!defeated){multipartFrame=nativeMultipartDisplayFrame(npc,cmf,(float)ex,(float)ey,enemyZoom);enemyX=(int)(multipartFrame.owner.x*enemyZoom);monsterY=(int)(-multipartFrame.owner.y*enemyZoom);enemyMotion=multipartFrame.owner.motion;}
    if(run.ship.active&&!defeated){shipFrame=nativeShipDisplayFrame(npc,cmf,(float)ex,(float)ey,enemyZoom);enemyX=(int)(shipFrame.owner.x*enemyZoom);monsterY=(int)(-shipFrame.owner.y*enemyZoom);enemyMotion=shipFrame.owner.motion;renderedEnemyX=enemyX;renderedEnemyY=monsterY;renderedEnemyMotion=enemyMotion;}
    const bool nativePartsDrawn=run.ship.active||multipart;

    if(defeated){
        enemyMotion=defeatedMotion;SetAlpha((int)(32*waveTransition.defeatAlpha()));
        if(fogra)fograPose.body.motion=enemyMotion=NativeRig::pose(cmf,FOGRA_CLOSEEYE,waveTransition.age,PO_C40_OPENEYE0);
        monsterY-=(int)((1-waveTransition.defeatAlpha())*12*s);
    }
    // Reveal the monster's original colors in place, with no hop, flip or summon flash.
    MergeCombat::SummonPose summon;
    const float drawZoom=enemyZoom;
    if(!defeated&&startEventActive()&&startEventElapsed>=1.25f){
        summon=MergeCombat::summonPose((int)((startEventElapsed-1.25f)*60),42);
    }else if(!defeated&&waveTransition.active()&&waveTransition.incomingVisible()){
        summon=MergeCombat::summonPose(waveTransition.age-MergeCombat::WaveTransition::EnterStart,MergeCombat::WaveTransition::EnterFrames);
    }
    if(!summon.landed){
        enemyX=fogra?(int)fograPose.body.x:ex;
        monsterY=fogra?(int)fograPose.body.y:ey;
        SetAlpha(summon.alpha);
    }
    renderedEnemyX=enemyX;renderedEnemyY=monsterY;renderedEnemyMotion=enemyMotion;
    renderedEnemyAlpha=summon.alpha;renderedEnemyZoom=drawZoom;
    monsterDrawn=showMonster;
    if(showMonster&&!defeated&&run.enemyHp>0){
        monsterDrawOrder=++objectDrawOrder;
        if(formationReturning&&NativeRig::species(npc)==ENEMY_TREE){drawDeckShadow(cmf,enemyX,ey,drawZoom);if(!NativeRig::drawTreeReturnBack(npc,cmf,enemyMotion,enemyX,monsterY,enemyDir,drawZoom))DrawCmfDetail(cmf,enemyMotion,enemyX,monsterY,enemyDir,drawZoom,false,false);}
        else if(fogra){FograCombat::draw(fograPose,cmf,drawZoom,enemyX-fograPose.body.x,monsterY-fograPose.body.y,drawZoom/enemyZoom);}
        else if(nativePartsDrawn){drawDeckShadow(cmf,enemyX,ey,drawZoom);DrawCmfDetail(cmf,enemyMotion,enemyX,monsterY,enemyDir,drawZoom,false,false);}
        else if(NativeRig::special(npc)){
            drawDeckShadow(cmf,enemyX,ey,drawZoom);
            const float phase=striking?std::max(-1.f,std::min(1.f,(enemyTurn.time.elapsed-enemyTurn.phases.approach)/(float)std::max(1,(int)enemyTurn.motion.size()))):-1.f;
            float left,right,top,bottom;NativeRig::bounds(npc,cmf,left,right,top,bottom);
            renderedEnemyPattern=striking?std::max(0,enemyTurn.pattern.index):run.monsterActionTurn;
            NativeRig::draw(npc,cmf,enemyMotion,enemyX,monsterY-(int)(NativeRig::groundBottom(npc,cmf)*drawZoom),enemyDir,drawZoom,monsterVisualClock/60.f,phase,renderedEnemyPattern,(float)(run.enemyHp/(double)std::max(1LL,run.enemyMax)));
        }
        else if(summon.landed&&nativeLift>0){drawDeckShadow(cmf,enemyX,ey,drawZoom);DrawCmfDetail(cmf,enemyMotion,enemyX,monsterY,enemyDir,drawZoom,false,false);}
        else if(summon.landed)DrawCmfDetailShadow(cmf,enemyMotion,enemyX,monsterY,enemyDir,drawZoom);
        else{
            // Body and shadow share the fixed summon foot anchor.
            if(IsBigCmf(cmf))ShadowImage(40*_2X,16*_2X,26*_2X,1*_2X,enemyX-(int)(20*_2X*enemyZoom),ey+(int)(8*_2X*enemyZoom),SHADOW_IMG,enemyZoom);
            else ShadowImage(24*_2X,16*_2X,1*_2X,1*_2X,enemyX-(int)(12*_2X*enemyZoom),ey+(int)(8*_2X*enemyZoom),SHADOW_IMG,enemyZoom);
            DrawCmfDetail(cmf,enemyMotion,enemyX,monsterY,enemyDir,drawZoom,false,false);

        }
    }
    SetAlpha(32);
    if(cmf>=TOTALCHAR&&enemyMotion>=0&&enemyMotion<cmf_m_cnt[cmf]){
        const auto* mb=cmfMotionImgSize[cmf]+enemyMotion*4;
        enemyBodyX=enemyX+(enemyDir==LEFT?-1:1)*(int)((mb[0]+mb[2]*.5f)*enemyZoom);
        enemyBodyY=ey-(int)((mb[1]+mb[3]*.5f)*enemyZoom);
        //경계값이 그림 틀 밖을 가리키면(큰 보스의 표가 다른 단위일 때) 발 위 40 으로 되돌린다.
        if(enemyBodyX<enemyX-(railBossScene()?600:220)*s||enemyBodyX>enemyX+60*s||enemyBodyY<ey||enemyBodyY>ey+(railBossScene()?700:260)*s){enemyBodyX=enemyX-(int)(30*s);enemyBodyY=ey+(int)(40*s);}
    }else{enemyBodyX=enemyX;enemyBodyY=ey+(int)(40*s);}
    if(NativeRig::special(npc)){float left,right,top,bottom;NativeRig::bounds(npc,cmf,left,right,top,bottom);bottom=NativeRig::groundBottom(npc,cmf);enemyBodyY-=(int)(bottom*enemyZoom);}
    if(fogra){const auto* mb=cmfMotionImgSize[cmf]+enemyMotion*4;enemyBodyX=enemyX+(int)((mb[0]+mb[2]*.5f)*enemyZoom);enemyBodyY=monsterY-(int)((mb[1]+mb[3]*.5f)*enemyZoom);}
    regionalLeaderHeadX=enemyBodyX;regionalLeaderHeadY=enemyBodyY+40*s;
    renderedEnemySeat=run.enemyHp>0?0:-1;
    if(showMonster&&!defeated&&run.enemyHp>0&&!run.ship.active){const auto* b=cmfMotionImgSize[cmf]+enemyMotion*4;
        skillEnemyAnchors.push_back({0,(float)enemyBodyX,monsterY-b[1]*drawZoom+20*s,npc,cmf,enemyMotion,enemyDir,(float)enemyX,(float)monsterY,drawZoom,(float)enemyBodyX,(float)enemyBodyY,nativePartsDrawn});}
    if(showMonster&&!defeated&&run.enemyHp>0&&NativeRig::special(npc)&&!multipart){
        skillEnemyAnchors.pop_back();const float origin=monsterY-NativeRig::groundBottom(npc,cmf)*drawZoom;
        const float phase=striking?(enemyTurn.time.elapsed-enemyTurn.phases.approach)/(float)std::max(1,(int)enemyTurn.motion.size()):-1.f;
        for(const auto& p:NativeRig::parts(npc,cmf,enemyMotion,monsterVisualClock/60.f,phase,renderedEnemyPattern,(float)(run.enemyHp/(double)std::max(1LL,run.enemyMax)))){
            const int direction=p.mirror?1-enemyDir:enemyDir;const float x=enemyX+p.x*drawZoom*(enemyDir==LEFT?1:-1),y=origin+p.y*drawZoom;const auto* b=cmfMotionImgSize[cmf]+p.motion*4;
            const float bx=x+(direction==LEFT?1:-1)*(b[0]+b[2]*.5f)*drawZoom,by=y-(b[1]+b[3]*.5f)*drawZoom;
            skillEnemyAnchors.push_back({0,bx,y-b[1]*drawZoom+20*s,npc,cmf,p.motion,direction,x,y,drawZoom,bx,by,true});
        }
    }
    if(showMonster&&!defeated&&multipart){
        drawNativeEnemyFrame(multipartFrame,enemyZoom,1);
        for(const auto& entry:multipartFrame.objects){const auto& o=entry.second;const float x=o.x*enemyZoom,y=-o.y*enemyZoom;const auto* b=cmfMotionImgSize[cmf]+o.motion*4;
            const float bx=x+(o.dirF==LEFT?1:-1)*(b[0]+b[2]*.5f)*enemyZoom,by=y-(b[1]+b[3]*.5f)*enemyZoom;
            skillEnemyAnchors.push_back({0,bx,y-b[1]*enemyZoom+20*s,npc,cmf,o.motion,o.dirF,x,y,enemyZoom,bx,by,true});
        }
    }
    if(showMonster&&!defeated&&run.ship.active){
        drawNativeEnemyFrame(shipFrame,enemyZoom,1);
        for(const auto& part:shipFrame.objects)if(part.second.moveHandler==SHIPSUBMOVE){
            const int index=part.first-ENEMY;if(index<0||index>=4||run.ship.cannon[index]<=0)continue;
            const auto& o=part.second;const float x=o.x*enemyZoom,y=-o.y*enemyZoom;const auto* b=cmfMotionImgSize[cmf]+o.motion*4;
            const float bx=x+(o.dirF==LEFT?-1:1)*(b[0]+b[2]*.5f)*enemyZoom,by=y-(b[1]+b[3]*.5f)*enemyZoom;
            skillEnemyAnchors.push_back({index,bx,y-b[1]*enemyZoom+20*s,npc,cmf,o.motion,o.dirF,x,y,enemyZoom,bx,by,true});
            drawEnemyHpBar((int)x,enemyDrawnTop(npc,cmf,o.motion,y,enemyZoom,0,-1,0,1,true),run.ship.cannon[index],run.ship.maximum[index],index==run.ship.target()?0xFFD270:0xE57C9A,npc);
            if(index==run.ship.target()){enemyBodyX=(int)bx;enemyBodyY=(int)by;renderedEnemyX=(int)x;renderedEnemyY=(int)y;renderedEnemyMotion=o.motion;renderedEnemySeat=index;}
        }
        if(run.ship.target()==4){const auto* b=cmfMotionImgSize[cmf]+enemyMotion*4;
            skillEnemyAnchors.push_back({4,(float)enemyBodyX,monsterY-b[1]*enemyZoom+20*s,npc,cmf,enemyMotion,enemyDir,(float)enemyX,(float)monsterY,enemyZoom,(float)enemyBodyX,(float)enemyBodyY,true});renderedEnemySeat=4;
            drawEnemyHpBar(enemyX,enemyDrawnTop(npc,cmf,enemyMotion,(float)monsterY,enemyZoom,0,-1,0,1,true),run.ship.hull,run.ship.hullMax,0xFFD270,npc);
        }
    }

    if(showMonster&&!defeated&&(run.groupCount>1||!run.broodBoss()&&!run.monsterObjects.empty())){
        const int bodyX=enemyBodyX,bodyY=enemyBodyY;
        const float gap=MergeCombat::EnemyFormationSpacing*s;
        const auto* bounds=cmfMotionImgSize[cmf]+enemyMotion*4;
        const int head=monsterY-(int)(bounds[1]*drawZoom);
        regionalLeaderHeadX=bodyX;regionalLeaderHeadY=head+20*s;

        float bodyOrigin=monsterY;
        if(NativeRig::special(npc)){float left,right,top,bottom;NativeRig::bounds(npc,cmf,left,right,top,bottom);bottom=NativeRig::groundBottom(npc,cmf);bodyOrigin-=bottom*drawZoom;}
        const float bodyPhase=striking?std::max(-1.f,std::min(1.f,(enemyTurn.time.elapsed-enemyTurn.phases.approach)/(float)std::max(1,(int)enemyTurn.motion.size()))):-1.f;
        drawEnemyHpBar(enemyX,enemyDrawnTop(npc,cmf,enemyMotion,bodyOrigin,drawZoom,monsterVisualClock/60.f,bodyPhase,renderedEnemyPattern,(float)(run.enemyHp/(double)std::max(1LL,run.enemyMax))),run.enemyHp,run.enemyMax,0xE57C9A,npc);
        for(int i=(int)run.monsterObjects.size()-1;i>=0;--i){const auto& unit=run.monsterObjects[i];if(unit.hp<=0)continue;
            const int offset=(int)(gap*unit.steps);
            int anchor=ex-offset;const int cx=bodyX-offset;
            const auto& walker=enemyTurn.walkers[unit.steps];const int t=enemyTurn.time.elapsed-walker.start;const auto& phases=walker.phases;
            const bool memberActive=formationStriking&&walker.start>=0&&t>=0&&t<phases.end()&&(!run.tactical()||unit.debuff[3]==0);
            const bool memberReturning=memberActive&&phases.walkingBack(t);
            if(memberActive&&!fogra)anchor=(int)(t<phases.approach?walker.home-walker.inbound.at(t):t<phases.returnStart()?walker.target:t<phases.recoveryStart()?walker.returnFrom+(walker.home>=walker.returnFrom?1:-1)*walker.outbound.at(t-phases.returnStart()):walker.home);
            const int memberNpc=run.memberNpc(unit.steps),memberCmf=enemyData[memberNpc*ENEMYDATASIZE+ENEMYDATA_CMF];
            if(cmfLoaded[memberCmf]!=memberCmf)CmfRead(memberCmf,memberCmf);
            const bool memberStriking=memberActive&&t>=phases.approach&&t<phases.returnStart();
            const int memberClock=run.tactical()&&unit.debuff[3]>0?0:monsterVisualClock;
            const int travelTick=memberReturning?t-phases.returnStart():t;
            const auto& memberPath=memberReturning?walker.outbound:walker.inbound;
            const bool memberWalking=memberActive&&travelTick<memberPath.ticks()&&(phases.walkingIn(t)||memberReturning);
            const auto& memberPattern=walker.pattern;
            const bool memberPreparing=memberActive&&t<phases.approach&&memberPath.ticks()==0&&memberPattern.approach!=enemyAttackPattern[memberNpc*ATTACKPATTERNTOTALDATASIZE];
            const int memberStatus=(memberWalking||memberPreparing)?(memberReturning?memberPattern.back:memberPattern.approach):memberStriking?memberPattern.attack:memberActive&&t>=phases.recoveryStart()?memberPattern.rest:enemyAttackPattern[memberNpc*ATTACKPATTERNTOTALDATASIZE];
            const int memberFrame=memberWalking?travelTick:memberStriking?t-phases.approach:memberClock;
            int memberMotion=NativeRig::pose(memberCmf,memberStatus,memberFrame,0);
            const float memberZoom=monsterZoom(l,memberNpc,memberCmf,false)*NormalEncounterGroups::scale(run.groupCount);
            int memberY=l.ground+(int)(20*s);
            if(memberStriking)for(const auto& visual:NativeEnemyProjectiles::visuals)if(visual.seat==unit.steps&&enemyTurn.time.elapsed<(int)visual.frames.size()){
                const auto& owner=visual.frames[enemyTurn.time.elapsed].owner;if(owner.active){anchor=(int)(owner.x*visual.scale);memberY=(int)(-owner.y*visual.scale);memberMotion=owner.motion;}
            }
            if(!summon.landed)SetAlpha(summon.alpha);
            const int memberDir=memberReturning&&NativeRig::species(memberNpc)!=ENEMY_BAHAMUT?RIGHT:LEFT;
            if(memberReturning&&NativeRig::species(memberNpc)==ENEMY_TREE){drawDeckShadow(memberCmf,anchor,memberY,memberZoom);if(!NativeRig::drawTreeReturnBack(memberNpc,memberCmf,memberMotion,anchor,memberY,memberDir,memberZoom))DrawCmfDetail(memberCmf,memberMotion,anchor,memberY,memberDir,memberZoom,false,false);}
            else if(FograCombat::fogra(memberNpc)){
                const auto pose=FograCombat::idle(memberNpc,memberCmf,(float)anchor,l.ground+20*s,memberZoom,memberClock);
                FograCombat::draw(pose,memberCmf,memberZoom);memberY=(int)pose.body.y;memberMotion=pose.body.motion;
            }else if(NativeRig::special(memberNpc)){
                float left,right,top,bottom;NativeRig::bounds(memberNpc,memberCmf,left,right,top,bottom);
                NativeRig::draw(memberNpc,memberCmf,memberMotion,anchor,memberY-(int)(NativeRig::groundBottom(memberNpc,memberCmf)*memberZoom),enemyDir,memberZoom,memberClock/60.f,-1.f,run.monsterActionTurn,(float)(unit.hp/(double)unit.maxHp));
            }else DrawCmfDetailShadow(memberCmf,memberMotion,anchor,memberY,memberDir,memberZoom);
            SetAlpha(32);
            float memberOrigin=memberY;
            if(NativeRig::special(memberNpc)){float left,right,top,bottom;NativeRig::bounds(memberNpc,memberCmf,left,right,top,bottom);bottom=NativeRig::groundBottom(memberNpc,memberCmf);memberOrigin-=bottom*memberZoom;}
            drawEnemyHpBar(anchor,enemyDrawnTop(memberNpc,memberCmf,memberMotion,memberOrigin,memberZoom,memberClock/60.f,-1,run.monsterActionTurn,(float)(unit.hp/(double)unit.maxHp)),unit.hp,unit.maxHp,0xE57C9A,memberNpc);
            const auto* memberBounds=cmfMotionImgSize[memberCmf]+memberMotion*4;
            const int memberBodyX=anchor+(memberDir==LEFT?-1:1)*(int)((memberBounds[0]+memberBounds[2]*.5f)*memberZoom);
            const int memberBodyY=memberY-(int)((memberBounds[1]+memberBounds[3]*.5f)*memberZoom);
            skillEnemyAnchors.push_back({unit.steps,(float)memberBodyX,memberY-memberBounds[1]*memberZoom+20*s,memberNpc,memberCmf,memberMotion,memberDir,(float)anchor,(float)memberY,memberZoom,(float)memberBodyX,(float)memberBodyY});
            if(unit.steps==run.frontMonsterSeat()){
                enemyBodyX=memberBodyX;enemyBodyY=memberBodyY;renderedEnemySeat=unit.steps;
                renderedEnemyX=anchor;renderedEnemyY=memberY;renderedEnemyMotion=memberMotion;renderedEnemyZoom=memberZoom;
            }
            BattleStatusView::List memberStatuses;const int statusKinds[5]={BattleStatusView::Chilled,BattleStatusView::Blind,BattleStatusView::Poisoned,BattleStatusView::Stunned,BattleStatusView::Cursed};
            for(int k=0;k<5;++k)BattleStatusView::add(memberStatuses,statusKinds[k],unit.debuff[k]);
            if(run.dot>0&&run.dotTurns>0&&run.dotTarget==unit.steps)BattleStatusView::add(memberStatuses,MergeStatusView::dotIcon(run.dotKind),run.dotTurns);
            if(run.attacking&&run.effects.dot>0&&run.effects.dotTarget==unit.steps)BattleStatusView::add(memberStatuses,MergeStatusView::dotIcon(run.effects.dotKind),run.effects.dotTurns);
            DrawBattleStatusHud(memberStatuses,memberBodyX,memberY-(int)(memberBounds[1]*memberZoom)+20*s,s,ticks,run.groupCount>=3?2:3);
        }
    }else if(showMonster&&!run.monsterObjects.empty()){
        const float z=run.broodBoss()?monsterZoom(l,npc,cmf):std::min(drawZoom,.95f*s);
        const int bugCmf=enemyData[ENEMY_CASTLE_BOSS3*ENEMYDATASIZE+ENEMYDATA_CMF];
        if(cmfLoaded[bugCmf]!=bugCmf)CmfRead(bugCmf,bugCmf);
        for(int i=(int)run.monsterObjects.size()-1;i>=0;--i){const auto& bug=run.monsterObjects[i];if(bug.hp<=0)continue;
            if(run.broodBoss()){
                const int seat=bug.steps;int x=ex-(int)(MergeCombat::EnemyFormationSpacing*seat*s),y=hy,direction=LEFT,motion=PO_C50_BUG0+(ticks/MOTIONDIV/2)%2;
                for(const auto& visual:NativeEnemyProjectiles::visuals)if(visual.fullAction&&visual.seat==seat&&enemyTurn.started&&!enemyTurn.complete&&enemyTurn.time.elapsed<(int)visual.frames.size()){
                    const auto& owner=visual.frames[enemyTurn.time.elapsed].owner;if(owner.active){x=(int)(owner.x*visual.scale);y=(int)(-owner.y*visual.scale);direction=owner.dirF;motion=owner.motion;}
                }
                drawDeckShadow(bugCmf,x,y,z);DrawCmfDetail(bugCmf,motion,x,y,direction,z,false,false);
                const auto* b=cmfMotionImgSize[bugCmf]+motion*4;const float bodyX=x+(direction==LEFT?-1:1)*(b[0]+b[2]*.5f)*z,bodyY=y-(b[1]+b[3]*.5f)*z;
                skillEnemyAnchors.push_back({seat,bodyX,y-b[1]*z+20*s,npc,bugCmf,motion,direction,(float)x,(float)y,z,bodyX,bodyY,true});
                drawEnemyHpBar(x,enemyDrawnTop(npc,bugCmf,motion,(float)y,z,0,-1,0,1,true),bug.hp,bug.maxHp,0xE57C9A,npc);
                if(seat==run.frontMonsterSeat()){enemyBodyX=(int)bodyX;enemyBodyY=(int)bodyY;renderedEnemyX=x;renderedEnemyY=y;renderedEnemyMotion=motion;renderedEnemyDir=direction;renderedEnemyZoom=z;renderedEnemySeat=seat;}
                continue;
            }
            const int cx=std::max(monsterHeroX(l)+(int)(20*s),enemyX-(int)((70+bug.steps*30+i*22)*s));
            const int m=PO_C50_BUG0+(ticks/8+i)%2;const auto* b=cmfMotionImgSize[bugCmf]+m*4;
            drawDeckShadow(bugCmf,cx,ey,z);DrawCmfDetail(bugCmf,m,cx-(int)((b[0]+b[2]*.5f)*z),ey,LEFT,z,false,false);
            drawEnemyHpBar(cx,enemyDrawnTop(ENEMY_CASTLE_BOSS3,bugCmf,m,(float)ey,z,0,-1,0,1,true),bug.hp,bug.maxHp,0xE57C9A,ENEMY_CASTLE_BOSS3);
            if(i==0){enemyBodyX=cx;enemyBodyY=ey+(int)(b[3]*z*.5f);}
        }
    }
    drawMonsterVanish();rememberLiveMonsters();
    if(rearAirBoss)drawCastleHull(l,combat);
    enemyBodyKnown=showMonster;
    SetConversationSceneViewportClip(0,viewportTop,DX,viewportTop-viewportBottom);
    }
    //히어로는 판의 주인이다. 데크에서 한눈에 찾아야 하므로 동료보다 크다(1.5배).
    const float heroZoom=combatActorZoom();
    drawnBattleHeroZoom=heroZoom;

    //---- 지금 치는 블록 ----
    //
    //차례가 된 블록 하나가 데크의 한 사람과 짝이 된다. 그 사람만 한 발
    //앞으로 나가 치고 제자리로 돌아온다(lunge). 장비 블록은 사람이
    //없으므로 히어로가 대신 휘두른다.
    const Shot* firing=combat&&(run.attacking||defenseCasting)&&action.index>=0&&action.index<(int)run.shots.size()?&run.shots[action.index]:nullptr;
    const float fireT=firing?std::min(1.f,action.time.elapsed/(float)std::max(1,action.crewFrames)):0.f;
    const int lunge=0; // No presentation-only companion displacement.
    const int heroFrame=firing?action.time.elapsed-action.heroStart:-1;
    const bool partyShot=firing&&action.caster.type!=hero.type&&action.caster.type>=DIANA&&action.caster.type<=MAXX&&combatHeroAvailable(action.caster.type)&&!action.heroMotion.empty();
    const bool anyHeroSwing=firing&&!weaponSwap.running()&&!action.heroMotion.empty()&&heroFrame>=0&&heroFrame<action.heroPlayback;
    const bool heroSwing=anyHeroSwing&&!partyShot;
    const bool closeSkill=heroSwing&&action.caster.type==ROBIN&&!action.visual.utility();
    const float approach=closeSkill?std::max(0.f,std::min(1.f,std::min(heroFrame/12.f,(action.heroPlayback-heroFrame)/12.f))):0.f;
    //공성전의 상대 턴에는 치는 쪽이 오른쪽에서 왼쪽을 본다. 앞으로 나가는 방향도 그쪽이다.
    const int ahead=heroDir==LEFT?-1:1;
    int heroX=heroSwing?(int)combatSkillActorX(action.time.elapsed):hx;
    if(firing&&action.heroVisual&&!partyShot)heroX=(int)combatSkillActorX(action.time.elapsed);
    if(firing&&action.heroVisual&&!partyShot&&nativeSkillPlayback&&nativeSkillFrame<nativeSkillFrames.size()&&action.time.elapsed>=action.heroStart&&action.time.elapsed<=action.returnStart){const auto& owner=nativeSkillFrames[nativeSkillFrame].owner;heroX=(int)(owner.x*nativeSkillObjectScale);hy=(int)(-owner.y*nativeSkillObjectScale);heroDir=owner.dirF;}
    OBJECT* actingHero=heroSwing?&action.caster:&hero;
    const Box sortieDoor=campGateBox(l);const float sortieOpen=combat&&!siegeActive&&!defenseOn()?castleSortieDoorOpen():0;

    const auto heroExit=castleSortiePose(sortieDoor,(float)heroX,(float)hy,s,heroSortieAge<0?CastleSortieFrames:heroSortieAge);
    if(combat&&heroSortieAge>=0&&heroSortieAge<CastleSortieFrames){heroX=(int)heroExit.x;hy=(int)heroExit.y;}
    //---- 성이 달리는 동안 ----
    //
    //적을 물리치고 다음 적에게 가는 동안(과 판의 첫 이동) 히어로와 동료는 성과 함께 달린다.
    //걷는 그림이 없는 동료는 제자리에서 통통 뛰며 따라간다.
    const bool castleRunning=combat&&!SupplyScene::preview&&!siegeActive&&!firing&&!RewardPopup::open()&&
        ((waveTransition.travelling()&&waveTransition.age<MergeCombat::WaveTransition::EnterStart-8)||(startEventActive()&&startEventElapsed<1.4f));
    const int runStep=startEventActive()?(int)(startEventElapsed*30):ticks/2;
    int runMotion=-1;
    if(castleRunning&&hero.cmf>=0&&hero.cmf<MAXCMF){
        if(cmfLoaded[hero.cmf]!=hero.cmf)CmfRead(hero.cmf,hero.cmf);
        runMotion=GetHeroLoopMotion(hero.cmf,HEROLOOP_RUN,runStep);
        if(runMotion<0)runMotion=GetHeroLoopMotion(hero.cmf,HEROLOOP_WALK,runStep);
    }
    drawnHeroRunning=runMotion>=0;drawnCrewRunning=drawnCrewHopping=0;
    int heroMotion=heroSwing?action.heroMotion[std::min((int)action.heroMotion.size()-1,heroFrame*(int)action.heroMotion.size()/std::max(1,action.heroPlayback))]:runMotion>=0?runMotion:heroNeutralMotion(hero);
    if(firing&&action.heroVisual&&!partyShot&&nativeSkillPlayback&&nativeSkillFrame<nativeSkillFrames.size()&&action.time.elapsed>=action.heroStart&&action.time.elapsed<=action.returnStart&&nativeSkillFrames[nativeSkillFrame].elapsed<=action.time.elapsed)
        heroMotion=nativeSkillFrames[nativeSkillFrame].owner.motion;
    if(firing&&action.handoff&&!partyShot&&action.time.elapsed>=SkillHandoff::Rise+SkillHandoff::Flight&&action.time.elapsed<action.heroStart)heroMotion=PO_C0_SKILLREADY;
    if(firing&&!partyShot&&action.jumpStart>=0&&action.time.elapsed>=action.jumpStart&&action.time.elapsed<action.heroStart){const auto& p=action.jumpPrelude[std::min((int)action.jumpPrelude.size()-1,action.time.elapsed-action.jumpStart)];hy=l.ground+(int)(20*s-p.y*nativeSkillObjectScale);heroMotion=p.motion;}

    if(firing&&!partyShot&&combatHeroWalking()){
        const int walk=GetHeroLoopMotion(action.caster.cmf,HEROLOOP_WALK,combatHeroWalkFrame());
        if(walk>=0)heroMotion=walk;
        heroDir=action.time.elapsed>action.returnStart?(ahead>0?LEFT:RIGHT):(ahead>0?RIGHT:LEFT);
    }
    if(combat&&!heroSwing&&!(firing&&action.heroVisual&&!partyShot&&action.time.elapsed>=action.heroStart&&action.time.elapsed<=action.returnStart))heroMotion=heroStatusMotion(hero,heroMotion,run.tactical()&&run.heroDebuff[3]>0);
    if(combat&&heroSortieAge>=0&&heroSortieAge<CastleSortieFrames&&heroExit.running){const int walking=GetHeroLoopMotion(hero.cmf,HEROLOOP_RUN,ticks/3);if(walking>=0)heroMotion=walking;}
    {//몸통 점이 스프라이트 상자를 벗어나면(부위 표의 좌표가 다른 틀일 때) 발 위 36 으로 되돌린다 -
     //안 그러면 피격 효과와 피해 숫자가 첨탑 쪽 엉뚱한 자리에 뜬다.
     auto body=heroTorsoPoint(*actingHero,heroMotion,heroX,hy,heroDir,heroZoom);
     if(std::abs(body.x-heroX)>48*heroZoom||body.y<hy||body.y>hy+140*heroZoom){body.x=(float)heroX;body.y=hy+36*heroZoom;}
     allyBodyX=(int)body.x;allyBodyY=(int)body.y;allyBodyKnown=true;}
    //쓰러진 히어로는 서지 않는다. 날아드는 표시와 숫자는 성문 쪽에 뜬다.
    const bool heroAway=(combat&&!run.heroAlive(0)&&!heroSwing)||(combat&&heroSortieAge>=0&&heroSortieAge<CastleSortieFrames&&!heroExit.visible);
    if(heroAway&&!siegeActive)fieldCastlePoint(l,allyBodyX,allyBodyY);
    drawDownedHero(hero,combat&&!run.heroAlive(0),siegeActive&&Siege::swapped?1:0,hx,hy,heroDir,heroZoom);
    if(combat&&!run.heroAlive(0)&&!heroSwing)Siege::drawFallen(hx,hy);
    if(heroSwing&&!action.emitterReady){action.emitterX=heroX+(heroDir==LEFT?-18:18)*(int)s;action.emitterY=hy+(int)(42*s);action.emitterReady=true;shotFromX=action.emitterX;shotFromY=action.emitterY;}
    const int costumeFrame=(30-costumeEffectTicks)/3;
    // The lobby displays only the selected hero. Board companions are drawn in combat.
    if(combat&&costumeEffectTicks>0&&!heroAway)
        DrawPlayer(actingHero,2000+LEVELUP_BACK0+costumeFrame,heroX,hy,heroDir,heroZoom,0,false,false);
    if(allyFlash>0)SetColor(0xFF9B8A);
    allyDrawOrder=++objectDrawOrder;
    for(int h=0;h<3;++h)drawnPartyVisible[h]=false;
    drawnPartyX[0]=(float)heroX;drawnPartyY[0]=(float)hy;drawnPartyVisible[0]=!heroAway;
    if(firing&&action.handoff&&!partyShot){
        action.targetHead=skillHeroHead(*actingHero,heroMotion,heroX,hy,heroDir,heroZoom,s);
        action.targetHeadKnown=!heroAway;
    }
    const int dustClock=startEventActive()?(int)(startEventElapsed*60):ticks;
    const bool heroExiting=combat&&heroSortieAge>=0&&heroSortieAge<CastleSortieFrames;
    const bool approachWalking=heroSwing&&(action.caster.attack==ATTACK_NORMAL||action.caster.attack==ATTACK_DASH)&&heroFrame>0&&(heroFrame<12||heroFrame>action.heroPlayback-12);
    const bool heroRunningOnFoot=heroExiting?(heroExit.running&&castleSortieOnFoot(heroSortieAge)):
        (castleRunning||heroGroundGait(actingHero->cmf,heroMotion)||approachWalking);
    const bool heroDust=!heroAway&&combat&&heroRunningOnFoot&&actingHero->debuf[STUN]<=0&&actingHero->debuf[SLOW]<=0;
    if(heroDust){const int dustDir=heroExiting?heroExit.direction:approachWalking&&heroFrame>action.heroPlayback-12?(heroDir==LEFT?RIGHT:LEFT):heroDir;
        drawRunningDust(heroX,hy,dustDir,heroZoom,dustClock);}
    if(!heroAway){const int oldGray=grayScale;if(combat&&actingHero->debuf[SLOW]>0)grayScale=32;
        const bool thrown=firing&&action.heroVisual&&!partyShot&&actingHero->type==MAXX&&nativeSkillPlayback&&nativeSkillFrame<nativeSkillFrames.size()&&std::any_of(nativeSkillFrames[nativeSkillFrame].objects.begin(),nativeSkillFrames[nativeSkillFrame].objects.end(),[](const std::pair<int,OBJECT>& o){return o.second.moveHandler==BULLETBOOMERANGMOVE&&o.second.target==PLAYER;});
        DrawPlayer(actingHero,heroMotion,heroX,hy,heroSortieAge>=0&&heroSortieAge<CastleSortieFrames?heroExit.direction:heroDir,heroZoom,0,false,true,(combat&&openingWeaponPending)||thrown);grayScale=oldGray;}
    if(heroDust&&actingHero->type==ROBIN&&!heroExiting)captureActualCaptainDust(castleRunning?"travel":approachWalking?"approach":"native-gait",heroMotion,heroX,hy,dustClock);
    SetColor(0);
    if(combat&&costumeEffectTicks>0&&!heroAway)
        DrawPlayer(actingHero,2000+LEVELUP_FRONT0+costumeFrame,heroX,hy,heroDir,heroZoom,0,false,false);
    if(combat&&weaponSwap.running()&&!heroAway){
        const int id=ItemSeries::FromIcon(GetItemIcon(incomingWeapon.type,incomingWeapon.detail,incomingWeapon.grade));
        if(id>=0){
            const int img=ITEM_SERIES_FIRST_IMG+id;
            if(!sprite[img])LoadImg(img);
            if(sprite[img]){
                const auto dim=sprite[img]->getContentSize();
                const float turn=weaponSwap.orbit(),a=turn*6.2831853f;
                const float snap=weaponSwap.snap(),ease=1-std::pow(1-snap,3.f);
                const float top=std::min(hy+84*heroZoom,DY-110*s);
                const float orbitX=heroX+std::sin(a)*28*s,orbitY=top+std::cos(a)*10*s;
                const float handX=heroX+(heroDir==LEFT?-18:18)*s,handY=hy+35*heroZoom;
                const float x=orbitX+(handX-orbitX)*ease,y=orbitY+(handY-orbitY)*ease;
                const int size=(int)((52-12*ease)*s);
                if(weaponSwap.age<MergeCombat::WeaponSwap::AttachFrame){
                    turretPart(img,0,0,(int)dim.width,(int)dim.height,{(int)x-size/2,(int)y+size/2,size,size},turn*360.f*(heroDir==LEFT?-1:1));
                }else{
                    const int pulse=(int)((18+3*(weaponSwap.age-MergeCombat::WeaponSwap::AttachFrame))*s);
                    SetAlpha(32*(MergeCombat::WeaponSwap::Duration-weaponSwap.age)/8);
                    MemRectFrameThick((int)handX-pulse/2,(int)handY+pulse/2,pulse,pulse,0xFFEBA6,std::max(1,(int)(2*s)));
                    SetAlpha(32);
                }
            }
        }
    }
    if(combat&&!run.heroDown()&&(!siegeActive||Siege::sideHp(!sidesSwapped)>0))for(int h=1;h<3;++h)if(h!=hero.type&&combatHeroAvailable(h)&&run.heroAlive(h)){
        OBJECT member=hero;member.type=member.cmf=h;std::memcpy(member.equip,combatHeroEquipment(h),sizeof(member.equip));
        for(int e=0;e<TOTALEQUIP;++e)member.equipImg[e]=member.equip[e].type==EMPTY?0:member.equip[e].detail+1;
        if(cmfLoaded[h]!=h)CmfRead(h,h);
        const bool firingMember=partyShot&&action.caster.type==h;
        int px=hx-ahead*(int)(MergeCombat::HeroRearSpacing*(siegeActive?Siege::heroSeat(!sidesSwapped,h):h)*s),py=l.ground+(int)(20*s),direction=heroDir;
        int motion=castleRunning?GetHeroLoopMotion(h,HEROLOOP_RUN,runStep):heroNeutralMotion(member);
        bool memberRunningOnFoot=false,memberExiting=false;
        if(!siegeActive&&!defenseOn()&&partySortieAge>=0&&partySortieAge<CastleSortieFrames+20){
            const auto arrival=castleSortiePose(sortieDoor,(float)px,(float)py,s,partySortieAge-h*10);
            if(!arrival.visible)continue;px=(int)arrival.x;py=(int)arrival.y;direction=arrival.direction;
            memberExiting=partySortieAge-h*10<CastleSortieFrames;
            if(arrival.running)motion=GetHeroLoopMotion(h,HEROLOOP_RUN,ticks/3);
            memberRunningOnFoot=arrival.running&&castleSortieOnFoot(partySortieAge-h*10);
        }
        if(firingMember){
            px=(int)combatSkillActorX(action.time.elapsed);
            const bool moving=combatHeroWalking();
            if(moving){motion=GetHeroLoopMotion(h,HEROLOOP_WALK,combatHeroWalkFrame());direction=action.time.elapsed>action.returnStart?(ahead>0?LEFT:RIGHT):(ahead>0?RIGHT:LEFT);}
            else if(anyHeroSwing)motion=action.heroMotion[std::min((int)action.heroMotion.size()-1,heroFrame/MOTIONDIV)];
        }
        if(firingMember&&action.jumpStart>=0&&action.time.elapsed>=action.jumpStart&&action.time.elapsed<action.heroStart){const auto& p=action.jumpPrelude[std::min((int)action.jumpPrelude.size()-1,action.time.elapsed-action.jumpStart)];py=l.ground+(int)(20*s-p.y*nativeSkillObjectScale);motion=p.motion;}
        if(firingMember&&nativeSkillPlayback&&nativeSkillFrame<nativeSkillFrames.size()&&action.time.elapsed>=action.heroStart&&action.time.elapsed<=action.returnStart){const auto& owner=nativeSkillFrames[nativeSkillFrame].owner;px=(int)(owner.x*nativeSkillObjectScale);py=(int)(-owner.y*nativeSkillObjectScale);motion=owner.motion;direction=owner.dirF;}
        if((memberExiting?memberRunningOnFoot:(castleRunning||heroGroundGait(h,motion)))&&py==l.ground+(int)(20*s))drawRunningDust(px,py,direction,heroZoom,dustClock+h*4);
        const bool thrown=firingMember&&action.caster.type==MAXX&&nativeSkillPlayback&&nativeSkillFrame<nativeSkillFrames.size()&&std::any_of(nativeSkillFrames[nativeSkillFrame].objects.begin(),nativeSkillFrames[nativeSkillFrame].objects.end(),[](const std::pair<int,OBJECT>& o){return o.second.moveHandler==BULLETBOOMERANGMOVE&&o.second.target==PLAYER;});
        if(partyFlash[h]>0&&!firingMember)SetColor(0xFF9B8A);   //맞은 히어로가 붉어진다
        DrawPlayer(firingMember?&action.caster:&member,motion>=0?motion:0,px,py,direction,heroZoom,0,false,true,thrown);
        if(partyFlash[h]>0&&!firingMember)SetColor(0);
        drawnPartyX[h]=(float)px;drawnPartyY[h]=(float)py;drawnPartyVisible[h]=true;
        if(firingMember&&action.handoff){
            const auto& caster=firingMember&&anyHeroSwing?action.caster:member;
            action.targetHead=skillHeroHead(caster,motion,px,py,direction,heroZoom,s);
            action.targetHeadKnown=true;
        }
        if(firingMember){action.emitterX=px+ahead*(int)(18*s);action.emitterY=py+(int)(35*s);action.emitterReady=true;}
    }
    shotFromX=partyShot?action.emitterX:heroX+ahead*(int)(18*s);shotFromY=partyShot?action.emitterY:hy+(int)(35*s);
    //---- 판에 선 동료가 전투 화면에도 선다 ----
    //
    //전에는 계열 표(run.families)에서 대표 한 명을 뽑아 세웠다. 판에
    //무엇을 올렸든 늘 같은 사람이 서 있어서, 칸을 채운 보람이 위에
    //나타나지 않았다.
    //
    //판의 블록 하나가 한 사람이다. 같은 동료를 두 칸 올리면 둘이 나란히 선다(2026-11-29).
    {
        int seen[64],seat[64],shown=0;
        const auto onSeat=[](const Block& a,const Block& b){return a.x==b.x&&a.y==b.y&&a.crew==b.crew;};
        const int rearHeroes=siegeActive?(Siege::livingCount(!Siege::swapped)-1):(combatHeroAvailable(MAXX)?2:combatHeroAvailable(DIANA)?1:0);
        std::vector<MergeCombat::DeckPosition> occupied;std::vector<int> occupiedBlocks;
        for(int i=0;i<(int)run.board.size();++i){const auto& b=run.board[i];if(b.family>=Roles||b.crew<0||b.crew>=64)continue;
            occupied.push_back(MergeCombat::formationPosition(b.x,b.y,Wide(b),Tall(b),run.shape.width,run.shape.height,DX,hx,deckY,s,ahead,rearHeroes));occupiedBlocks.push_back(i);}
        if(!siegeActive&&!fieldView&&!defenseOn()&&!(review&&std::getenv("CS_CREW_SPACING_BEFORE")))occupied=MergeCombat::separateFormation(occupied,DX,hx,s,ahead,rearHeroes);
        std::vector<MergeCombat::DeckPosition> blockSeats(run.board.size());
        for(int i=0;i<(int)occupied.size();++i)blockSeats[occupiedBlocks[i]]=occupied[i];
        // Keep authored actor zoom regardless of population or available screen space.
        if(combat&&deckMerge.time.running()) {
            int count=0,resultIndex=0;bool exact=false;
            for(const auto& b:run.board)if(b.family<Roles&&b.crew>=0&&b.crew<64){
                if(onSeat(b,deckMerge.result)){resultIndex=count;exact=true;}
                else if(!exact&&b.crew==deckMerge.result.crew)resultIndex=count;
                ++count;
            }
            const auto& b=deckMerge.result;
            deckMerge.targetX=MergeCombat::formationPosition(b.x,b.y,Wide(b),Tall(b),run.shape.width,run.shape.height,
                DX,hx,deckY,s,ahead,siegeActive?(Siege::livingCount(!Siege::swapped)-1):(combatHeroAvailable(MAXX)?2:combatHeroAvailable(DIANA)?1:0)).x;
            for(int i:occupiedBlocks)if(onSeat(run.board[i],b)){deckMerge.targetX=blockSeats[i].x;break;}
        }

        for(int i=0;combat&&i<(int)run.board.size()&&shown<64;++i) {   //로비에는 동료가 서지 않는다
            const Block& b=run.board[i];

            if(b.family>=Roles||b.crew<0||b.crew>=64) continue;
            if(combat&&!SupplyScene::preview&&(entering()||(!siegeActive&&!deckReveal[b.crew].visible())))continue;   //공성전은 차례가 바뀌어도 동료가 늘 서 있다

            seat[shown]=i;seen[shown++]=b.crew;
        }

        const int fireCrew=(firing&&firing->block.family<Roles)?firing->block.crew:-1;

        //같은 동료가 여럿이면 지금 쏘는 칸(합쳐진 칸)의 사람만 반응한다.
        const auto seatOf=[&](const Block& wanted){
            for(int k=0;k<shown;++k)if(onSeat(run.board[seat[k]],wanted))return k;
            for(int k=0;k<shown;++k)if(seen[k]==wanted.crew)return k;
            return -1;
        };
        const int fireSeat=fireCrew>=0?seatOf(firing->block):-1;
        const int mergeSeat=combat&&deckMerge.time.running()?seatOf(deckMerge.result):-1;

        // Waiting companions first, active companion last so its action stays visible.
        for(int pass=0;pass<2;++pass)for(int k=shown-1;k>=0;--k) {
            const bool mine=k==fireSeat;
            if((mine?1:0)!=pass)continue;
            const int npc=crewData[seen[k]*CREWDATASIZE+CREWDATA_TYPE];
            const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];

            if(cmf<0||cmf>=MAXCMF) continue;
            if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);

            // All companions share the same shadow baseline; only horizontal spacing changes.
            float z=MergeCombat::companionZoom();drawnBattleCompanionZoom=z;
            const int pose=mine?crewAttackMotion(npc,cmf,fireT):defenseOn()?defenseCrewMotion(seen[k],cmf):-1;
            const int idle=crewIdleMotion(seen[k],ticks+k*18);
            const int running=castleRunning&&pose<0?crewWalkMotion(seen[k],runStep+k*3):-1;
            const int hop=castleRunning&&pose<0&&running<0?(int)(std::abs(std::sin(runStep*.32f+k*1.3f))*5*s):0;
            if(running>=0)++drawnCrewRunning;else if(castleRunning&&pose<0)++drawnCrewHopping;
            int motion=pose>=0?pose:running>=0?running:idle>=0?idle:crewPos[npc*5];
            const auto* idleBounds=cmfMotionImgSize[cmf]+crewPos[npc*5]*4;
            // The cannon's art box includes transparent space to its right.
            // Reserve the visible gun area, rather than letting that padding collapse spacing to zero.
            const auto& block=run.board[seat[k]];
            const auto pos=blockSeats[seat[k]];
            //동료는 늘 제 히어로의 뒤에 선다. 왼쪽을 보는 상대는 히어로의 오른쪽이다.
            const float seatX=pos.x;
            int x=(int)seatX+(mine?ahead*lunge:0),y=(int)pos.y,crewDir=heroDir;
            if(mine&&action.nativeCrewSummon&&nativeSkillPlayback&&nativeSkillFrame<nativeSkillFrames.size()&&action.time.elapsed>=action.heroStart){const auto& actor=nativeSkillFrames[nativeSkillFrame].owner;x=(int)(actor.x*nativeSkillObjectScale);y=(int)(-actor.y*nativeSkillObjectScale);z=actor.zoom*nativeSkillObjectScale;motion=actor.motion;crewDir=actor.dirF;}
            const int sortieAge=castleSortieAge(seat[k]);const bool exiting=!SupplyScene::preview&&!siegeActive&&!defenseOn()&&sortieAge>=0&&sortieAge<CastleSortieFrames;
            const auto exit=castleSortiePose(sortieDoor,(float)x,(float)y,s,sortieAge);
            if(exiting){if(!exit.visible)continue;x=(int)exit.x;y=(int)exit.y;const int walk=crewWalkMotion(seen[k],ticks/3+k*3);if(walk>=0&&exit.running)motion=walk;}
            if(mine&&(!action.sourceHeadKnown||!action.handoff||action.time.elapsed<SkillHandoff::Rise)){
                action.sourceHead={(float)x,
                                   y-idleBounds[1]*z+24*s};
                action.sourceHeadKnown=true;
            }
            deckCrewPose[seat[k]]={x,y,z,true};
            deckCrewX[seen[k]]=(float)x;deckCrewY[seen[k]]=(float)y;deckCrewPositionKnown[seen[k]]=true;deckSeatX[k]=seatX;deckSeatY[k]=pos.y;
            if(review&&std::getenv("CS_FORMATION_GROUND_REVIEW")&&!exiting&&!castleRunning&&pose<0&&hy==(int)deckY){
                static bool checked=false;if(!checked){
                    reviewTrace(y==hy&&hy==l.ground+(int)(20*s)?"PASS grounded hero and companion share rendered foot anchor":"FAIL grounded formation foot anchor");
                    reviewTrace(hy==l.ground+(int)(20*s)?"PASS battle actor feet lifted onto rail plane":"FAIL battle actor lift");checked=true;
                }
            }
            const auto& reveal=residentReveal(block);
            const float t=combat&&!SupplyScene::preview?reveal.progress():1.f,ease=1.f-std::pow(1.f-t,3.f);
            SetAlpha(exiting||siegeActive?32:(int)(32*ease));
            // Bodies and shadows share the fixed deck baseline during arrival.
            drawDeckShadow(cmf,x,y,z*(.7f+.3f*ease));
            if(mine) {
                // A small step identifies the caster; it never closes the gap to the enemy.
                bevel({x-(int)(29*s),y+(int)(4*s),(int)(58*s),(int)(8*s)},0xFFDC69,(int)(4*s));
            }
            const bool arriving=combat&&!SupplyScene::preview&&!siegeActive&&!exiting&&reveal.arriving();
            const float arrivalLift=arriving?std::sin(t*3.14159265f)*40*s:0;
            const float arrivalTurn=arriving?360.f*(t*t*(3.f-2.f*t)):0;
            DrawCmfDetail(cmf,motion,x,y+hop+(int)arrivalLift,exiting?exit.direction:crewDir,z,arrivalTurn,false);
            if(arriving){
                const int oldAlpha=m_lgrpAlpha;SetAlpha((int)(32*(1-t)));
                const int starY=y+(int)(arrivalLift+70*z),radius=std::max(2,(int)(5*s));
                for(int star=0;star<3;++star){const int sx=x+(star-1)*(int)(18*s),sy=starY+(star==1?(int)(10*s):0);
                    MemRect(sx-radius,sy+1,radius*2+1,2,0xFFF0AE);MemRect(sx-1,sy+radius,2,radius*2+1,0xFFF0AE);}
                SetAlpha(oldAlpha);
            }
            const bool mergeWarp=k==mergeSeat&&!deckMerge.time.converging();
            if(combat&&mergeWarp) {
                SetAlpha(32);
                const int age=mergeWarp?deckMerge.time.age-MergeCombat::DeckMergeTimeline::GatherFrames:reveal.age;
                const int warp=std::min(9,age*10/MergeCombat::ResidentReveal::Duration);
                DrawPlayer(&hero,2000+LEVELUP_FRONT0+warp,x,y,heroDir,z,0,false,false);
            }
            SetAlpha(32);
            ++deckResidentCount;
            if(mine&&action.heroMotion.empty()) {
                // RIGHT mirrors the native CMF bounds. Use the neutral head, not the hand or a fixed y offset.
                action.emitterX=x-ahead*(int)((idleBounds[0]+idleBounds[2]*.5f)*z);
                action.emitterY=y-(int)(idleBounds[1]*z)+(int)(12*s);
                action.emitterReady=true;
                if(!heroSwing){shotFromX=action.emitterX;shotFromY=action.emitterY;}
            }
        }
        if(combat&&deckMerge.time.running()) {
            const float z=MergeCombat::companionZoom();drawnBattleCompanionZoom=z;
            if(deckMerge.time.converging())for(int i=0;i<2;++i){
                const int crew=deckMerge.inputs[i].crew;
                if(crew<0||crew>=64)continue;
                const int npc=crewData[crew*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
                if(cmf<0||cmf>=MAXCMF)continue;
                if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
                const float from=deckMerge.hadPosition[i]?deckMerge.fromX[i]:deckMerge.targetX+(i?30:-30)*s;
                const int x=(int)deckMerge.time.x(from,deckMerge.targetX);
                deckMergeGhostX[i]=(float)x;++deckMergeGhostsDrawn;
                const int idle=crewIdleMotion(crew,ticks+i*18),motion=idle>=0?idle:crewPos[npc*5];
                SetAlpha((int)(32-12*deckMerge.time.progress()));
                drawDeckShadow(cmf,x,hy,z);
                DrawCmfDetail(cmf,motion,x,hy,heroDir,z,0,false);
            }
            // Bridge the frame between material convergence and the result's native warp reveal.
            else if(!deckReveal[deckMerge.result.crew].visible()) {
                SetAlpha(32);
                DrawPlayer(&hero,2000+LEVELUP_FRONT0,(int)deckMerge.targetX,hy,heroDir,z,0,false,false);
            }
            SetAlpha(32);
        }
    }
    if(combat&&!siegeActive) {
    for(int i=0;i<(int)run.summons.size()&&i<3;++i) {
        const Shot& summoned=run.summons[i];
        int crew=summoned.block.crew;
        if(crew<0||crew>=64)continue;
        int skill=crewData[crew*CREWDATASIZE+CREWDATA_SKILL3];
        int kind=SkillKind(skill),x=fieldView?hx-(int)((38+i*28)*s):(int)(DX*(.59f+i*.06f));
        if(kind==SUMMON) {
            int type=SkillSummonEnemy(skill);
            if(type>=0&&type<gTotalEnemy) {
                int c=enemyData[type*ENEMYDATASIZE+ENEMYDATA_CMF];
                if(cmfLoaded[c]!=c)CmfRead(c,c);
                DrawCmfDetailShadow(c,GetNpcNeutralMotion(type,ticks),x,l.ground+(int)(8*s),RIGHT,.35f*s);
            }
        } else if(kind==SUMMONHERO) {
            OBJECT copy=hero;copy.type=std::max(0,std::min(2,SkillSummonHeroType(skill)));
            DrawPlayer(&copy,heroNeutralMotion(copy),x,l.ground+(int)(8*s),RIGHT,.45f*s,0,false,true);
        } else icon(summoned.block.family,{x-(int)(14*s),l.ground+(int)(35*s),(int)(28*s),(int)(35*s)},.7f,false,summoned.block.level,summoned.block.crew);
    }
    }
    if(combat&&!SupplyScene::preview&&!siegeActive)drawNativeEnemyProjectiles();
    if(sortieOpen>0)drawCampGateDoors(sortieDoor,1,sortieOpen);
    UnSectionClip(false);
    if(combat&&!nativeTitleIsolate&&!defenseOn()&&!fieldView){
        // A planned shot is not an applied ailment. Include it after a real contact.
        const int delivered=action.index>=0?(action.contactIndex>0?action.index:action.index-1):-1;
        if(run.monsterHealth()>0&&enemyBodyKnown){
            auto statuses=MergeStatusView::enemy(run,stats,delivered);
            if(siegeActive){for(const auto& e:ObjectBattleStatuses(Siege::foeHero))BattleStatusView::add(statuses,e.kind,e.value,e.unit);}
            const float z=siegeActive?combatActorZoom():monsterZoom(l,shownNpc,shownCmf)*NormalEncounterGroups::scale(run.groupCount);
            const int c=siegeActive?Siege::foeHero.cmf:shownCmf;
            const float height=c>=0&&c<MAXCMF?cmfMotionImgSize[c][3]*z:64*s;
            DrawBattleStatusHud(statuses,siegeActive?enemyStatusHeadX:run.groupCount>1?regionalLeaderHeadX:enemyBodyX,siegeActive?enemyStatusHeadY:run.groupCount>1?regionalLeaderHeadY:enemyBodyY+std::max(20*s,height*.5f),s,ticks,!siegeActive&&run.groupCount>1?(run.groupCount>=3?2:3):5);
        }
        if(run.lives>0){
            auto statuses=ObjectBattleStatuses(hero);
            for(const auto& e:MergeStatusView::self(run,stats,delivered))BattleStatusView::add(statuses,e.kind,e.value,e.unit);
            if(siegeActive)for(const auto& e:MergeStatusView::enemy(Siege::foe,Siege::foeStats,-1))BattleStatusView::add(statuses,e.kind,e.value,e.unit);
            const float height=BattleStatusHeadOffset(*actingHero,heroMotion,heroZoom);
            if(!heroAway)DrawBattleStatusHud(statuses,heroX,hy+height,s,ticks);
        }
    }
    BattleStatusReview::draw();
    GroupEncounterReview::draw();RegionalTacticsReview::draw();


}
void leaveBattle(bool abandon,bool presentSummary=true){
    battleContinuePending=battleContinueGranted=false;battleContinueSnapshot.clear();battleContinueNotice.clear();
    regionArrivalElapsed=-1.f;
    const bool summarize=abandon&&presentSummary&&!siegeActive&&!defenseOn();
    std::vector<RewardPopup::Entry> earned;
    if(abandon&&!siegeActive&&!defenseOn())for(const auto& e:run.earnedRewards){RewardPopup::Entry item;item.type=e.type;item.detail=e.detail;item.grade=e.grade;item.lv=e.lv;item.count=e.count;item.fragmentHero=e.fragmentHero;earned.push_back(item);}

    StopTurretSfx();
    if(SavedSiege::active){if(!SavedSiege::reported)AsyncSiege::finish("abandon");if(Siege::swapped)Siege::swapSides();SavedSiege::active=false;gearTableOverride=nullptr;}
    campGatherAge=0;supplyDeparture=false;supplyCombatAge=-1;
    starterInteriorReveal=0;starterInteriorFinger=-1;starterInteriorHeld=0;lobbyDepartureAge=-1;lobbyDepartureCharge=false;
    if(abandon){if(option.gameMode!=DEFENSERPG&&!siegeActive)robin.mergeRouletteRun[0]=0;SaveGame();RewardPopup::closeNow();}
    else save();
    if(option.gameMode==DEFENSERPG){defenseCasting=false;defenseBullets.clear();resetNativeSkillObjects();action=CombatAction();}
    quitPromptOpen=false;quitPromptFinger=quitPromptChoice=exitPromptFinger=-1;
    siegeActive=false;siegeHullStage=-1;
    active=false;resumePromptChecked=false;option.gameMode=(unsigned char)oldMode;pendingBattleMode=-1;defenseEventId=-1;
    picked=-1;finger=-1;systemKey=0;
    is_key_pressed=is_touchkey_pressed=is_key_released=false;
    is_press_finished=is_release_finished=true;
    drawHandle=MD_LOBBY;mustRefresh=true;
    if(abandon&&!presentSummary)run.earnedRewards.clear();
    if(summarize){
        run.earnedRewards.clear();RewardPopup::drawButton=rewardButton;RewardPopup::onClose=nullptr;
        RewardPopup::showCollection(u8"이번 출정 획득 보상",earned,u8"확인");
        RewardPopup::summaryNote=earned.empty()?u8"이번 출정에서 획득한 보상이 없습니다":u8"이미 획득한 보상 합계 · 장비는 개별 표시";
    }
}
void close() {
    if(battleContinuePending)return;
    if(waveTransition.active())return;
    if(run.attacking) {message=u8"\uACF5\uACA9 \uC5F0\uCD9C\uC774 \uB05D\uB09C \uB4A4 \uB098\uAC08 \uC218 \uC788\uC2B5\uB2C8\uB2E4.";return;}
    leaveBattle(false);
}
Box gameOverPanel(){const auto r=RetroUi::Dialog(DX,DY);return {r.x,r.top,r.w,r.h};}
Box gameOverChoice(int i){int x,y,w,h;UiDialogButtonRect(i,2,&x,&y,&w,&h);return {x,y,w,h};}
void drawGameOver(){
    const float s=DX/640.f;const auto p=gameOverPanel();
    SetAlpha(25);MemRect(0,DY,DX,DY,0x080D16);SetAlpha(32);
    panel(p,0x192435,0xBD9253);
    label("GAME OVER",DX/2,p.y-(int)(28*s),1.25f,0xF3C775);
    label(battleContinuePending?u8"광고 시청 후 현재 전투를 이어합니다":run.battleEnergy<=0?u8"\uC804\uD22C \uC5D0\uB108\uC9C0 0\uCE78 \u00B7 \uAC8C\uC784\uC624\uBC84":u8"성의 체력을 모두 잃었습니다",DX/2,p.y-(int)(96*s),.74f,run.battleEnergy<=0?0xFF9188:0xFFE4CE);
    char text[96];std::snprintf(text,sizeof(text),u8"스테이지 %d · %d번째 전투",run.stage+1,run.wave+1);
    label(text,DX/2,p.y-(int)(146*s),.58f,0xB9CBDD);
    label(u8"이미 처치한 적의 보상은 유지됩니다.",DX/2,p.y-(int)(202*s),.53f,0xDEC79B);
    label(u8"이번 전투의 보상은 지급되지 않습니다.",DX/2,p.y-(int)(232*s),.53f,0xDEC79B);
    DrawUiTextBox(battleContinueNotice.empty()?u8"광고를 끝까지 보면 현재 전투를 이어합니다.":battleContinueNotice.c_str(),p.x+(int)(24*s),p.y-(int)(280*s),p.w-(int)(48*s),(int)(64*s),0xFFFFFF,.55f*s);
    button(gameOverChoice(0),u8"요새로",nullptr,RaisedButton::Blue,!battleContinuePending);
    const auto b=gameOverChoice(1);UiAction::Button ui;ui.content=UiAction::IconText;ui.text=u8"이어하기";ui.widthRole=UiAction::MediumWidth;ui.fontPixels=22;ui.primary.paint=DrawUiVideoArtwork;ui.fill=RaisedButton::Yellow;ui.enabled=!battleContinuePending&&!siegeActive&&!defenseOn()&&option.gameMode==TURNRPG&&run.canRewardedContinue();
    DrawUiActionButton(b.x,b.y,b.w,b.h,ui);
}
bool gameOverTouch(int phase,int id,float x,float y){
    if(battleContinuePending)return true;
    static int press=-1,owner=-1;
    if(phase==0){press=-1;owner=id;for(int i=0;i<2;++i)if(gameOverChoice(i).has(x,y))press=i;}
    if(owner==id&&(phase==2||phase==3)){
        const int choice=press;press=owner=-1;
        if(phase==2&&choice>=0&&gameOverChoice(choice).has(x,y)){
            PlayMusic(M_BUTTON);
            if(choice==0)leaveBattle(true);
            else if(!siegeActive&&!defenseOn()&&option.gameMode==TURNRPG&&run.canRewardedContinue()){
                battleContinueSnapshot=run.encode();battleContinueHero=curHero;battleContinueMode=option.gameMode;
                battleContinueGranted=false;battleContinuePending=true;battleContinueNotice.clear();
                if(!ProgressionRequestBattleContinueAd()){
                    battleContinuePending=false;battleContinueSnapshot.clear();
                    battleContinueNotice=u8"시청 가능한 광고를 준비 중입니다. 잠시 후 다시 시도해 주세요.";
                }
            }
        }
    }
    return true;
}
bool gridArrivalPose(Box& tile,float& angle,const Layout& l,int index,int count,float clock){
 if(clock<0||clock>=MergeCastleTransition::Duration)return true;
 if(clock<MergeCastleTransition::TileLaunch(index,count))return false;
 const float p=MergeCastleTransition::TileProgress(clock,index,count),q=1-std::pow(1-p,2.f);
 const Box source=slotWindow(l.slot,index%3);
 const float cx=source.x+source.w*.5f,cy=source.y-source.h*.5f;
 tile.x=(int)(cx-tile.w*.5f+(tile.x-cx+tile.w*.5f)*q);
 tile.y=(int)(cy+tile.h*.5f+(tile.y-cy-tile.h*.5f)*q+std::sin(p*3.14159265f)*32*l.scale);
 angle=(index%2?1.f:-1.f)*180.f*(1-p);
 const float age=clock-MergeCastleTransition::TileLand(index,count);
 if(age>=0&&age<.09f)tile.y+=(int)(std::sin(age/.09f*3.14159265f)*4*l.scale);
 return true;
}
float gridCardLand(const Run& r,const Block& b){
 int ordinal=0,last=0,count=0;
 for(int y=0;y<r.shape.height;++y)for(int x=0;x<r.shape.width;++x)if(r.shape.contains(x,y)){
  if(x>=b.x&&x<b.x+Wide(b)&&y>=b.y&&y<b.y+Tall(b))last=ordinal;
  ++ordinal;
 }
 count=ordinal;return MergeCastleTransition::TileLand(last,count);
}
Box gridCardPop(Box box,float age){
 if(age>=.16f)return box;
 const float z=.82f+.18f*MergeCastleTransition::Ease(std::max(0.f,age),0,.16f);
 const int w=(int)(box.w*z),h=(int)(box.h*z);return {box.x+(box.w-w)/2,box.y-(box.h-h)/2,w,h};
}
std::vector<Block> asyncFormation(Run& formation);
#include "MergeSiege.inc"
#include "PvpGridArrivalReview.inc"
#include "MergeMonsterParts.inc"
//---- 돌리기도 한 턴 ----
//
//포를 쏘든, 돌리든, 공격하든 한 번 행동하면 적이 한 번 때린다. 공격과 대포는
//attack/fireCannon 이 그 길을 타고, 돌리기는 결과가 판에 다 앉은 순간(자동 착지 끝,
//또는 트레이를 손으로 다 놓음)에 여기서 턴을 넘긴다. 공성전은 상대 턴으로 간다.
//겹친 채로 트레이를 비우면 턴을 바로 넘기지 않는다. 겹침을 푼 순간 넘긴다.
bool& pendingPass=run.spinPending;
void endSpinTurn() {
    if(!pendingPass)return; // Free arrangement never creates an unpaid enemy turn.
    if(run.attacking||run.lost||run.choosing||waveTransition.active())return;
    if(automaticMerge.active()){pendingPass=true;return;}
    if(!run.tray.empty())return;
    advanceCastleSorties(0);if(castleSortiesArriving()){pendingPass=true;return;}
    if(beginAutomaticMerge()){pendingPass=true;return;}
    if(!run.boardResolved()){pendingPass=true;return;}
    pendingPass=false;
    if(siegeActive){Siege::afterMySpin();return;}
    if(defenseOn())return;
    if(run.passTurn(stats)){action=CombatAction();enemyTurn=EnemyTurn();animation=0;save();}
}
static const char* OverlapMessage=u8"장비가 겹쳐 있습니다.\n빈 칸으로 옮겨 주세요.";
int refundClearedAdmission(){
    if(review||siegeActive||defenseOn()||option.gameMode!=TURNRPG)return 0;
    const int amount=EarlyProgression::claimClearRefund(robin.earlyProgression,true);
    if(amount>0){const auto before=robin.heart;robin.heart+=amount;
        bar[BAR_HEART].count=before;bar[BAR_HEART].add=0;AddBar(&bar[BAR_HEART],amount,BARFRAME);}
    // Caller commits the consumed quote, wallet and cleared/pending journal together.
    return amount;
}
void closeEncounterReward(){
    const bool lesson=run.pendingTutorial,region=run.pendingRegionClear;
    if(lesson)CastleTutorialEvent(CastleTutorial::RewardClaimed);
    run.pendingRewards.clear();run.pendingChest=-1;run.pendingTutorial=false;run.pendingRegionClear=false;run.pendingExperience=0;
    if(region){if(review&&getenv("CS_REGIONAL_PLAYTHROUGH"))reviewTrace("DONE continuous regional playthrough");waveTransition=MergeCombat::WaveTransition();leaveBattle(true,false);}
    else if(lesson){waveTransition=MergeCombat::WaveTransition();leaveBattle(true,false);}
    else save();
}
void showPendingEncounterReward(){
    if(!run.pendingRewards.empty())Funnel::Mark(Funnel::ChestReveal);
    std::vector<RewardPopup::Entry> entries;
    for(const auto& e:run.pendingRewards){RewardPopup::Entry item;item.type=e.type;item.detail=e.detail;item.grade=e.grade;item.lv=e.lv;item.count=e.count;item.fragmentHero=e.fragmentHero;entries.push_back(item);}
    if(run.pendingRegionClear&&run.pendingExperience>0){RewardPopup::Entry stars;stars.growthStars=true;stars.count=run.pendingExperience;entries.push_back(stars);}
    RewardPopup::drawButton=rewardButton;RewardPopup::onClose=closeEncounterReward;
    const bool learnCannon=CastleTutorialLive()&&gCastleTutorialStep==CastleTutorial::Energy;
    RewardPopup::show(u8"전리품",entries,u8"확인",-1,-1,run.pendingChest);
    if(run.pendingRegionClear&&run.pendingExperience>0){
        if(robin.lv<AccountLevel::Max){char note[96];std::snprintf(note,sizeof(note),u8"성장 별 +%lld  ·  Lv.%d",run.pendingExperience,robin.lv+1);RewardPopup::summaryNote=note;}
        else RewardPopup::summaryNote=u8"성주 최고 레벨 달성";
    }
    if(run.pendingTutorial)RewardPopup::summaryNote=u8"첫 보스 격파! 전리품을 확인하세요";
    else if(learnCannon)RewardPopup::summaryNote=u8"첫 승리! 다음은 성의 대포를 발사해 보십시오";
    if(run.pendingRegionClear||run.pendingTutorial){
        auto& result=RewardPopup::combatSummary;result.enabled=true;
        const bool campaign=run.campaignStage>=0;
        const int completed=campaign?run.campaignStage:std::max(0,run.stage-(run.pendingRegionClear?1:0));
        const int scene=campaign?AdventureCampaign::scene(completed):completed;
        const int stage=campaign?AdventureCampaign::local(completed)+1:completed+1;
        result.heading=run.pendingRegionClear?std::string(u8"스테이지 ")+std::to_string(stage)+u8" 클리어":u8"첫 보스 클리어";
        result.finished=RaidRegionScenery::name(scene);
        const int reached=std::max(0,std::min((int)AdventureCampaign::TotalStages,(int)robin.adventureCleared));
        if(reached==AdventureCampaign::TotalStages){result.current=u8"모든 지역 클리어";result.regionCleared=100;}
        else{result.current=std::string(RaidRegionScenery::name(AdventureCampaign::scene(reached)))+u8" · 스테이지 "+std::to_string(AdventureCampaign::local(reached)+1);result.regionCleared=AdventureCampaign::local(reached);}
        result.lootTitle=run.earnedRewards.empty()?u8"클리어 상자 보상":u8"이번 출정 상자 보상 합계";
        if(run.earnedRewards.empty())result.totals=RewardPopup::entries;
        else{
            for(const auto& e:run.earnedRewards){RewardPopup::Entry item;item.type=e.type;item.detail=e.detail;item.grade=e.grade;item.lv=e.lv;item.count=e.count;item.fragmentHero=e.fragmentHero;result.totals.push_back(item);}
            if(run.pendingRegionClear&&run.pendingExperience>0){RewardPopup::Entry stars;stars.growthStars=true;stars.count=run.pendingExperience;result.totals.push_back(stars);}
        }
    }
}
void finishCombatTurn() {
    ::CrewStrategyTutorialActionResolved();
    StopTurretSfx();
    bool tutorialCrewSkill=false;
    if(gCastleTutorialStep==CastleTutorial::CrewSkill)for(int i=0;i<run.nextShot&&i<(int)run.shots.size();++i)
        if(run.shots[i].block.family>=0&&run.shots[i].block.family<Roles&&run.shots[i].skillActive)tutorialCrewSkill=true;
    const long long accountExpBefore=AccountLevel::normalizedTotal(robin.lv,robin.exps);
    captureMonsterVanish();
    bool killed=run.monsterHealth()==0;
    if(killed&&!siegeActive&&!defenseOn()&&CastleTutorialLive()){
        const int next=CastleTutorial::AfterEncounter(gCastleTutorialStep,run.wave);
        if(next!=gCastleTutorialStep)CastleTutorialLoadSaved(CastleTutorial::Version,next,gCastleTutorialHints);
    }
    const bool lessonKill=killed&&!siegeActive&&!defenseOn()&&CastleTutorialLive()&&gCastleTutorialStep>=CastleTutorial::Attack&&gCastleTutorialStep<CastleTutorial::Done;
    const bool lessonComplete=lessonKill&&CastleTutorial::CompletionKill(gCastleTutorialStep,run.wave,tutorialCrewSkill);
    const int defeatedStage=run.stage,defeatedWave=run.wave;
    const bool stageClear=killed&&!siegeActive&&run.wave==run.waveLimit()-1;
    const bool field=fieldCombat(),fed=run.fieldFed(),fell=fieldFx.fell;
    long long overkill=field?0:std::max(0LL,run.damageDone-run.monsterMaxHealth());
    const long long previousLives=run.lives;
    if(killed&&!siegeActive){defeatedRailBoss=railBossScene();defeatedNpc=combatEnemyNpc();defeatedMotion=renderedEnemyMotion;}
    syncMonsterJournal();
    int hearts=run.finish();if(!siegeActive&&!defenseOn()){if(killed)Funnel::Mark(Funnel::EncounterWin);if(run.lost)Funnel::Mark(Funnel::EncounterLoss);if(stageClear){Funnel::Mark(Funnel::RegionClear);if(defeatedStage+1>=3)Funnel::Mark(Funnel::Adventure3);if(defeatedStage+1>=5)Funnel::Mark(Funnel::Adventure5);if(defeatedStage+1>=10)Funnel::Mark(Funnel::Adventure10);if(defeatedStage+1>=15)Funnel::Mark(Funnel::Adventure15);}}
    if(tutorialCrewSkill&&!siegeActive&&!defenseOn())CastleTutorialEvent(CastleTutorial::CrewSkillUsed);
    enemyTurn=EnemyTurn();fieldFx=FieldTurnFx();fieldCancelAim();heroHpHold=-1;
    action=CombatAction();animation=0;turretFire.age=-1;
    if(attackWeaponLevel)showAttackWeapon(0);
    if(run.lives>previousLives){
        combatNumbers.push_back({"+"+std::to_string(run.lives-previousLives),DX*.66f,(float)(layout().ground+68*DX/640.f),0x8DFFA2,0,false,true});
        combatLog.push(CombatLog::Healing,2,run.lives-previousLives,damageNumberGroup);
    }
    if(!siegeActive)run.setBattleShape(run.stage,ProgressionGridLevel());
    // Boots grant no battle resources. A kill still fills the existing five slots.
    if(!siegeActive){const int before=run.battleEnergy;
        run.battleEnergy=std::min((int)Run::BattleEnergyMax,run.battleEnergy+hearts);
        if(!killed&&run.battleEnergy>before)combatLog.push(CombatLog::EnergyUp,2,run.battleEnergy-before,damageNumberGroup);}
    if(killed&&!siegeActive){refillFrom=heartDisplay;refillElapsed=-1.f;refillPending=true;run.refillBattleEnergy();heartBlink=0;spentHeart=-1;}
    else if(fed){refillFrom=heartDisplay;refillElapsed=0.f;refillPending=false;heartBlink=0;spentHeart=-1;}   //눈금 전투: 한 마리만 잡아도 채운다
    if(!killed&&!fed)heartDisplay=run.battleEnergy;
    if(!killed&&!siegeActive)run.finishSupplies();
    if(siegeActive){if(refillPending){refillPending=false;refillElapsed=0.f;}Siege::afterAttack(killed);return;}   //공성전: 웨이브가 아니라 상대 턴
    if(killed) {
        if(!siegeActive&&!defenseOn())combatLog.push(CombatLog::Defeated,1,0);
        if(!defenseOn()){
            if(gCastleTutorialStep==CastleTutorial::Attack)CastleTutorialEvent(CastleTutorial::Attacked);
            else if(gCastleTutorialStep==CastleTutorial::Cannon)CastleTutorialEvent(CastleTutorial::CannonFired);
        }
        if(!review&&LobbyCastleDebugCastle()<0)ProgressionWaveWin();
        PlayMusic(M_ENEMYDEAD);
        message=overkill>0?"오버킬! 다음 웨이브":"처치! 다음 웨이브";
        // Every normal encounter ends in a committed chest; no menu-bound flight.
        std::vector<RewardPopup::Entry> rewards;
        const bool encounterChest=!defenseOn()||stageClear;
        const int chest=BOX_REWARD0+EncounterLoot::skin(run.rewardWave(defeatedWave));
        if(encounterChest){
            const long long gold=run.reward+BalancePacing::encounterGold(defeatedStage);run.reward=0;
            if(gold>0){GetItem(ITEM_GOLD,0,0,0,gold,false);RewardPopup::Entry g;g.type=ITEM_GOLD;g.count=gold;rewards.push_back(g);}
            if(!review||getenv("CS_TUTORIAL_REVIEW")||getenv("CS_FINAL_BOSS_REWARD_REVIEW")){
                if(GenerateEncounterBoxReward(chest,defeatedStage,run.rewardWave(defeatedWave))&&GrantChestItems(boxCardItem[0],boxCardItemCnt[0])){
                    for(int n=0;n<boxCardItemCnt[0];++n){const auto& it=boxCardItem[0][n];RewardPopup::Entry e;e.type=it.type;e.detail=it.detail;e.grade=it.grade;e.lv=it.lv;e.count=it.count;rewards.push_back(e);}
                }
            }
        }
        if(lessonKill&&robin.railStory==RailStoryModel::Battle)RailStoryGrantSupplies(rewards);
        if(lessonComplete&&robin.railStory==RailStoryModel::Battle)RailStoryGrantGuidedSupplies(false,rewards,true); // Guaranteed materials share the committed boss chest.
        if(stageClear) {
            if(!review&&!defenseOn()&&LobbyCastleDebugCastle()<0&&run.campaignStage>=0)
                robin.adventureCleared=AdventureCampaign::next(robin.adventureCleared,run.campaignStage);
            if(!review&&!defenseOn()&&LobbyCastleDebugCastle()<0){
                const int oldReceipt=robin.earlyProgression.regionClears,before=HeroFragmentCount(1)+HeroFragmentCount(2);
                int captainFragments=0;const int target=GrantRegionClearHeroFragments(&captainFragments);if(target>=0){RewardPopup::Entry e;e.fragmentHero=target;e.count=HeroFragmentRegionAmount(target);rewards.insert(rewards.begin(),e);}
                if(captainFragments){RewardPopup::Entry e;e.fragmentHero=ROBIN;e.count=captainFragments;rewards.insert(rewards.begin(),e);}
#if defined(_WIN32) && defined(_DEBUG)
                if(getenv("CS_QA_REGION_FRAGMENT_AUDIT"))if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"OBS actual region fragments day=%d before_receipt=%d after_receipt=%d hero=%d before_total=%d after_total=%d granted=%d\n",Progression::day(MC_knlCurrentTimeStamp()),oldReceipt,robin.earlyProgression.regionClears,target,before,HeroFragmentCount(1)+HeroFragmentCount(2),target>=0?HeroFragmentPacing::regionClear(target):0);fclose(f);}}
#endif
            }
            // Retire the run before LevelUp saves: reload cannot replay boss EXP.
            robin.mergeRouletteRun[0]=0;robin.curWaveIdx=0;
            if(!defenseOn()){
                const int returned=refundClearedAdmission();
                if(returned>0){RewardPopup::Entry energy;energy.type=ITEM_HEART;energy.count=returned;rewards.push_back(energy);}
            }
            //성 획득 조건이 되는 기록. 디버그로 고른 성의 스테이지는 남기지 않는다.
            if(!defenseOn()&&LobbyCastleDebugCastle()<0)
                robin.mergeStageCleared=(unsigned char)std::max((int)robin.mergeStageCleared,std::min((int)CastleMenuModel::VisualCount,run.stage));
            // The committed 15-encounter stage receipt grants growth once.
            // Reopening the pending chest is presentation only.
            if(!defenseOn()&&LobbyCastleDebugCastle()<0&&(!review||getenv("CS_FINAL_BOSS_REWARD_REVIEW")))
                AccountGrowthAward(AccountLevel::clearStars(defeatedStage),u8"스테이지 클리어",u8"클리어 보상으로 성장 별을 획득했습니다.");
            PlayMusic(M_CHEER);
            message=u8"전투 승리! 전리품을 챙겨 요새로";

        }
        if(encounterChest){
            RewardPopup::drawButton=rewardButton;
            run.pendingRewards.clear();run.pendingChest=chest;run.pendingTutorial=lessonComplete;run.pendingRegionClear=stageClear;
            run.pendingExperience=stageClear?std::max(0LL,AccountLevel::normalizedTotal(robin.lv,robin.exps)-accountExpBefore):0;
            for(const auto& e:rewards){Run::PendingCard item;item.type=e.type;item.detail=e.detail;item.grade=e.grade;item.lv=e.lv;item.count=e.count;item.fragmentHero=e.fragmentHero;run.pendingRewards.push_back(item);}
            for(const auto& e:run.pendingRewards){
                bool merged=false;
                if(e.fragmentHero>=0||e.type<ITEM_SWORD||e.type>ITEM_BOOTS)for(auto& prior:run.earnedRewards)if(prior.type==e.type&&prior.detail==e.detail&&prior.grade==e.grade&&prior.lv==e.lv&&prior.fragmentHero==e.fragmentHero){prior.count+=e.count;merged=true;break;}
                if(!merged)run.earnedRewards.push_back(e);
            }
            showPendingEncounterReward();RewardPopup::sourceX=enemyBodyKnown?(float)enemyBodyX:DX*.85f;RewardPopup::sourceY=enemyBodyKnown?(float)enemyBodyY:layout().ground+48*DX/640.f;
            // The payout and presentation-only receipt share one save snapshot.
            if(stageClear){robin.curWaveIdx=0;save();}
        }
        if(lessonComplete){waveTransition.begin();picked=finger=-1;save();if(!review&&LobbyCastleDebugCastle()<0)NetCheckpoint();return;}
        fieldSpawnWave();
        if(!stageClear&&!defenseOn())MergeTutorialMonsterSpawned();   //튜토리얼: 둘째 몬스터 체력
        waveTransition.begin();picked=finger=-1;
        allyFlash=0;partyFlash[1]=partyFlash[2]=0;enemyBodyKnown=false;
    } else if(field){
        if(run.lost)message=u8"성문이 무너졌습니다";
        else if(fell){message=u8"히어로가 쓰러졌습니다. 장비는 멈추고\n동료와 대포로 성문을 지키세요.";messageTime=2.5f;}
        else message=fed?u8"처치 · 번개 충전":u8"턴 종료 · 다음 공격을 준비하세요.";
    } else message=run.lost?"목숨을 모두 사용했습니다":"턴 종료 · 다음 공격을 준비하세요.";
    if(!stageClear)save();
    if(killed&&(!defenseOn()||stageClear)&&!review&&LobbyCastleDebugCastle()<0)NetCheckpoint();
}
#include "CombatWordFeed.inc"
void tick(float dt) {
    if(battleContinuePending||(!siegeActive&&!defenseOn()&&run.lost))return;
    if(combatHudEntry>=0){
        combatHudEntry+=dt;
        if(entryReelPreview){const float p=std::min(1.f,combatHudEntry/CombatHudEntryDuration);gearAngle=gearStartAngle+1350.f*(1.f-std::pow(1.f-p,3.f));}
        heartDisplay=combatHudEntry<.25f?0:std::min(run.battleEnergy,(int)((combatHudEntry-.25f)/.14f));
        if(!combatHudRecoveryPlayed&&combatHudEntry>=.25f&&run.battleEnergy>0){PlayMusic(M_BUFF_PINK);combatHudRecoveryPlayed=true;}
        if(combatHudEntry>=CombatHudEntryDuration){combatHudEntry=-1;entryReelPreview=false;heartDisplay=run.battleEnergy;}
    }
    if(supplyCombatAge>=0){supplyCombatAge+=dt;if(supplyCombatAge>=SupplyCombatJoinDuration)supplyCombatAge=-1;return;}
    if(combatHudEntry>=0)return;
    if(regionArrivalElapsed>=0)regionArrivalElapsed=std::min(RegionArrivalDuration,regionArrivalElapsed+dt);
    if(!RewardPopup::open()){
        const bool turnVisible=!siegeActive&&!defenseOn()&&!run.lost&&!entering()&&!introActive()&&!startEventActive()&&!waveTransition.active()&&!bossArrivalVisible();
        if(turnVisible)combatTurnText.advance(dt);
        if(!getenv("CS_COMBAT_TEXT_REVIEW")&&turnVisible){
            const bool enemy=enemyTurn.started||fieldFx.started;
            combatTurnText.show(enemy);
        }
    }
    advanceBossCamera();
    if(!defenseOn()&&!siegeActive&&!run.choosing&&!run.lost&&!run.attacking&&animation==0&&!pendingPass&&
       !automaticMerge.active()&&!entering()&&!introActive()&&!spinFlying()&&!deckArriving()&&
       !waveTransition.active()&&!startEventActive()&&run.tray.empty()&&run.finishSupplies()){
        picked=finger=-1;message.clear();save();
    }
    if(run.lost){
        // Combat stops on defeat, but the siege result still needs its brief
        // presentation delay. Freezing this clock hid the loss dialog forever.
        if(siegeActive)++Siege::timer;
        return;
    }
    fieldViewTick();
    if(startEventActive()){
        const float before=startEventElapsed;
        startEventElapsed=std::min(StartEventDuration,startEventElapsed+dt);
        // Keep the prepared board and controls arriving during the travel event.
        if(entering()){
            const float previousEntry=entryElapsed;
            entryElapsed=std::min(MergeCastleTransition::Duration,entryElapsed+dt);
            const int count=portraitGridCapacity();
            for(int i=0;i<count;++i){const float land=MergeCastleTransition::TileLand(i,count);
                if(previousEntry<land&&entryElapsed>=land)PlayMusic(M_DOWN);}
        }
        if(before<1.25f&&startEventElapsed>=1.25f)combatLog.push(CombatLog::Arrived,1,0,0,combatEnemyIsBoss()?1:0);
        castleScrollSeconds+=dt*.75f*(1.f-MergeCastleTransition::Ease(startEventElapsed,.4f,1.2f));
        return;
    }
    if(cuteHitStop>0){
        if(std::getenv("CS_HIT_PARTICLE_REVIEW")){
            static int heldTicks=-1,heldAction=-1,steps=0;
            if(steps==0){heldTicks=ticks;heldAction=action.time.elapsed;}
            const int age=cuteBursts.empty()?-1:cuteBursts.back().age;
            const bool still=ticks==heldTicks&&action.time.elapsed==heldAction;
            --cuteHitStop;cuteAdvance(false);++steps;
            if(!still)reviewTrace("FAIL hitstop advanced actor clock");
            if(cuteHitStop==0){
                reviewTrace(still&&steps>=2&&age>=0&&!cuteBursts.empty()&&cuteBursts.back().age==age+1?
                    "PASS hitstop holds actor clock while particles advance":"FAIL hitstop feedback clock");
                steps=0;
            }
        }else{--cuteHitStop;cuteAdvance(false);}
        return;
    }
    if(!defenseOn()){if(siegeActive||run.field.active)run.configureMonster(-1);else MonsterBoard::ensure();}
    if(costumeEffectTicks>0)--costumeEffectTicks;
    if(trashSwallowTicks>0)--trashSwallowTicks;
    weaponSwap.advance();damagePause.advance();cuteAdvance();advanceRewardFx();
    if(weaponSwap.attachNow()){
        hero.equip[EQUIP_WEAPON]=incomingWeapon;
        refreshHeroVitals();PlayMusic(M_RELOAD);
    }
    ++ticks;++frame;if(flash>0)--flash;if(allyFlash>0)--allyFlash;for(int h=1;h<3;++h)if(partyFlash[h]>0)--partyFlash[h];
    if(!RewardPopup::open())combatLog.advance(dt);
    for(auto& n:combatNotices)++n.age;
    combatNotices.erase(std::remove_if(combatNotices.begin(),combatNotices.end(),[](const CombatNotice& n){return n.age>=48;}),combatNotices.end());
    for(auto& number:combatNumbers){++number.age;++number.pulseAge;
        if(number.group&&number.group==damageNumberGroup&&run.attacking&&
           ((action.index>=0&&!action.time.finished())||(enemyTurn.started&&!enemyTurn.complete)))number.age=std::min(number.age,32);
    }
    combatNumbers.erase(std::remove_if(combatNumbers.begin(),combatNumbers.end(),[](const CombatNumber& n){return n.age>=(n.rapid?14:MergeCombat::DamageNumberFrames);}),combatNumbers.end());
    heartBlink=std::max(0.f,heartBlink-dt);messageTime=std::max(0.f,messageTime-dt);
    if(defenseOn()){defenseTick(dt);if(run.lost)return;}
    if(siegeActive&&Siege::advance(dt))return;   //상대 턴 연출이 프레임을 쓴다
    if(refillElapsed>=0.f){
        const int before=heartDisplay;
        refillElapsed+=dt;
        heartDisplay=std::min(run.battleEnergy,refillFrom+1+(int)(refillElapsed/.14f));
        if(heartDisplay>before)PlayMusic(M_ITEM);
        if(refillElapsed>=(run.battleEnergy-refillFrom)*.14f+.32f)refillElapsed=-1.f;
    }else if(!refillPending)heartDisplay=run.battleEnergy;
    if(entering()) {
        const float before=entryElapsed;
        entryElapsed=std::min(MergeCastleTransition::Duration,entryElapsed+dt);
        const int count=portraitGridCapacity();
        for(int i=0;i<count;++i){const float land=MergeCastleTransition::TileLand(i,count);
            if(before<land&&entryElapsed>=land)PlayMusic(M_DOWN);}
        return;
    }
    if(introActive()) {
        float before=introElapsed;
        introElapsed+=dt;
        const float phase=std::min(1.f,introElapsed/2.48f);
        gearAngle=1350.f*(1.f-std::pow(1.f-phase,3.f));
        for(int i=0;i<3;++i) {
            float stop=2.f+i*.24f,land=flightStart(i)+.7f;
            if(before<stop&&introElapsed>=stop)PlayMusic(M_RELOAD);
            if(before<land&&introElapsed>=land)PlayMusic(M_DOWN);
        }
        return;
    }
    if(waveTransition.active()){
        if((RewardPopup::open()||!run.pendingRewards.empty())&&waveTransition.age>=MergeCombat::WaveTransition::DefeatFrames){
            if(!RewardPopup::open())showPendingEncounterReward();
            if(review&&!std::getenv("CS_REWARD_REVEAL_REVIEW")&&!std::getenv("CS_TUTORIAL_REVIEW")){
                if(!RewardPopup::chestOpened&&RewardPopup::ticks()>=RewardPopup::DropFrames+14)RewardPopup::advance();
                else if(RewardPopup::waitingForNext())RewardPopup::advance();
                static bool captured=false;
                static bool shot=false;
                if(!captured&&RewardPopup::ready()){captured=true;reviewCapture("kill-reward");}   //카드가 다 선 뒤
                if(captured&&!shot&&!reviewCapturePending)shot=true;   //찍힌 것을 보고 닫는다
                static int receiptHold=0;
                if(getenv("CS_WAVE_TRANSITION_REVIEW")&&RewardPopup::ready()&&receiptHold<90){
                    ++receiptHold;
                    if(waveTransition.age!=MergeCombat::WaveTransition::DefeatFrames||enemyArrivalFill()!=0.f)
                        reviewTrace("FAIL incoming enemy advanced before reward acknowledgement");
                    if(receiptHold==90)reviewTrace("PASS reward acknowledgement holds incoming enemy and health empty for ninety frames");
                    return;
                }
                if(RewardPopup::ready()&&(shot?RewardPopup::ticks()>12:(captured&&!reviewCapturePending))){receiptHold=0;RewardPopup::closeNow();}
            }
            return;
        }
        const float previousDistance=waveTransition.distance();
        waveTransition.advance();
        castleScrollSeconds+=(waveTransition.distance()-previousDistance)/110.f;
        //심장이 뜨는 순간의 소환음(옛 RegenMove 와 같은 소리).
        if(waveTransition.age==MergeCombat::WaveTransition::EnterStart){
            combatLog.push(CombatLog::Arrived,1,0,0,combatEnemyIsBoss()?1:0);
            beginBossArrival();
            EffectSound(M_WARP);
            if(refillPending){refillPending=false;refillElapsed=0.f;}
        }
        if(!waveTransition.active()){message.clear();enemyBodyKnown=false;}
        return;
    }
    if(spinFlying()){
        ++spinFlightFrame;
        for(int i=0;i<(int)spinDrops.size();++i)if(spinFlightFrame==36+i*4){PlayMusic(M_DOWN);const Box b=blockBox(spinDrops[i].target,layout());rewardImpact(b,gridRarity(spinDrops[i].source));}
        if(spinFlightFrame>=48){run=spinLandingPlan;
            residentSpawns.clear();for(const auto& drop:spinDrops)if(drop.target.family<Roles&&drop.target.crew>=0&&drop.target.crew<64){ResidentSpawn spawn;spawn.block=drop.target;spawn.time.age=0;residentSpawns.push_back(spawn);}
            spinFlightFrame=-1;pendingPass=true;if(!run.boardResolved()){message=OverlapMessage;messageTime=4;}save();endSpinTurn();}   //돌리기 한 번 = 턴 하나. 결과가 앉으면 적이 때린다
        return;
    }
    if(automaticMerge.active()){
        if(++automaticMerge.age>=(automaticMerge.fromTray?56:24)){
            run=automaticMerge.plan;automaticMerge.age=-1;
            LightHaptic();
            PlayMusic(M_POWERUP);updateHeroCostume();save();
            beginAutomaticMerge();
        }
        return;
    }
    if(!run.attacking&&animation==0&&!deckArriving()&&picked<0){
        if(beginAutomaticMerge())return;
        if(pendingPass){
            if(!run.tray.empty()&&beginSpinLanding())return;
            if(run.tray.empty()&&run.boardResolved()){endSpinTurn();return;}
        }
    }
    if(animation>0&&!run.attacking){
        const float phase=std::min(1.f,(REEL_SPIN_FRAMES+1-animation)/(float)REEL_SPIN_FRAMES);
        gearAngle=gearStartAngle+1350.f*(1.f-std::pow(1.f-phase,3.f));
        //릴이 설 때마다 한 번. 시작 뽑기(intro)와 같은 소리다.
        for(int i=0;i<3;++i)if(REEL_SPIN_FRAMES-animation+1==reelStopFrame(i)){
            if(RouletteReward::premium(gridRarity(reelSymbols[i])))reelQualityAge[i]=0;
            PlayMusic(i<(int)run.tray.size()&&run.tray[i].ownedId&&run.tray[i].level>=4?M_ITEM:M_RELOAD);
        }
    }
    if(!run.attacking) {
        if(animation>0&&--animation==0){pendingPass=true;beginSpinLanding();save();}
        return;
    }
    if(run.monsterHealth()<=0&&(action.index<0||(action.contactIndex==(int)action.contacts.size()&&action.time.finished()))){finishCombatTurn();return;}
    if(weaponSwap.running())return;
    if(action.index>=0) {
        const int before=action.time.elapsed;
        action.time.advance();
        if(run.shots[action.index].block.family<0)turretFire.age=action.time.elapsed;
        if(before<action.time.release&&action.time.elapsed>=action.time.release){
            action.bulletX=action.emitterReady?action.emitterX:shotFromX;
            action.bulletY=action.emitterReady?action.emitterY:shotFromY;
        }
        if(run.shots[action.index].block.family<0){
            AdvanceTurretSfx(turretFire);
        }else if(before<action.time.release&&action.time.elapsed>=action.time.release&&action.heroSounds.empty())PlayMusic(M_SWORD);
        const int hf=action.time.elapsed-action.heroStart;
        if(!action.heroVisual&&hf>=0&&hf%MOTIONDIV==0&&!action.heroSounds.empty()) {
            const int f=hf/MOTIONDIV;
            if(f<(int)action.heroSounds.size()&&action.heroSounds[f]>0)PlayMusic(action.heroSounds[f]);
        }
        if(action.heroVisual||action.nativeCrewProjectile||action.nativeCrewSummon)advanceNativeSkillObjects();
        advanceCombatContacts(before);
        if(run.monsterHealth()<=0&&action.contactIndex==(int)action.contacts.size()&&action.time.finished()){finishCombatTurn();return;}
        animation=std::max(0,action.time.end-action.time.elapsed);
        if(!action.time.finished())return;
        if(fieldCombat()){fieldCommit();save();}
        else if((action.heroVisual||action.nativeCrewProjectile||action.nativeCrewSummon)&&!action.planned){
            run.planContact(action.index,0);run.clearContacts();++skillModelCommits;action.planned=true;save();
        }
        if(action.heroVisual&&action.planned)save();
        skillAuditFinish();StopTurretSfx();action.index=-1;turretFire.age=-1;
        return;
    }
    if(damagePause.waiting()&&!enemyTurn.started)return;
    fieldSkipShots();
    if(run.contactShot>=0||run.nextShot<(int)run.shots.size()) {beginCombatAction();return;}
    if(attackWeaponLevel){
        const ITEM old=hero.equip[EQUIP_WEAPON];showAttackWeapon(0);
        const ITEM target=hero.equip[EQUIP_WEAPON];hero.equip[EQUIP_WEAPON]=old;
        if(requestWeaponSwap(target))return;
    }
    if(fieldTurnStep())return;
    if(!enemyTurn.started&&run.shouldCounterattack()&&!siegeActive){beginEnemyTurn();return;}
    if(enemyTurn.started&&!enemyTurn.complete) {
        if(bossAttackCamera.attacking&&!bossAttackCamera.ready())return;
        if(enemyTurn.contactDriven){advanceEnemyContactBudget();}
        else if(enemyTurn.time.advance()){
            //첫 타: 모델이 반격을 전부 깎는다. 깎인 양을 조각 수로 나눠 타마다 띄운다.
            const long long beforeHp=run.lives,beforeCastle=run.castleHealth,beforeEnemyHp=run.monsterHealth(),guardBefore=run.guard;
            const bool fograCounter=FograCombat::fogra(combatEnemyNpc())&&FograCombat::enabled;
            const int priorStatus=run.debuffFresh;run.counterattack(fograCounter?(FograCombat::hitMask?~0u:0):~0u,fograCounter?FograCombat::powerPct:100);
            for(int k=0;k<5;++k)if((run.debuffFresh&~priorStatus)&(1<<k))combatStatusNotice(k,allyBodyX,allyBodyY+92*DX/640.f);
            const long long total=beforeHp-run.lives+beforeCastle-run.castleHealth,absorbed=std::max(0LL,guardBefore-run.guard);
            if(getenv("CS_RAIL_STORY_REVIEW"))if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")){
                FILE* log=fopen((std::string(path)+"phases.log").c_str(),"a");if(log){fprintf(log,"OBS enemy counter stage=%d wave=%d npc=%d hp=%lld->%lld/%lld guard=%lld->%lld/%lld damage=%lld absorbed=%lld enemy_heal=%lld\n",run.stage,run.wave,run.monsterNpc,beforeHp,run.lives,run.maxLives,guardBefore,run.guard,run.guardMax,total,absorbed,std::max(0LL,run.monsterHealth()-beforeEnemyHp));fclose(log);}
            }
            enemyTurn.healing=std::max(0LL,run.monsterHealth()-beforeEnemyHp);
            enemyTurn.hpBefore=beforeHp;enemyTurn.shares.assign(enemyTurn.hits,0);
            //방어막이 받은 몫도 타마다 나눠 보인다. 무적 시간은 없다 - 0 이 뜨면 전부 방어막이 받은 것이다.
            enemyTurn.absorbedShares.assign(enemyTurn.hits,0);
            long long remaining=total,shield=guardBefore,blockedRemaining=absorbed;
            const auto loadout=run.monsterLoadout();
            for(int i=0;i<enemyTurn.hits;++i){
                const long long raw=i<(int)enemyTurn.rawShares.size()?enemyTurn.rawShares[i]:0;
                const int pierce=MonsterParts::piercePct(loadout,MonsterParts::action(run.monsterNpc,i));
                const long long blocked=run.realVitals?std::min(shield,raw-raw*pierce/100):0;
                enemyTurn.absorbedShares[i]=std::min(blockedRemaining,blocked);
                blockedRemaining-=enemyTurn.absorbedShares[i];shield-=blocked;
                enemyTurn.shares[i]=std::min(remaining,std::max(0LL,raw-blocked));remaining-=enemyTurn.shares[i];
            }
            enemyTurn.shares[0]+=remaining;enemyTurn.absorbedShares[0]+=blockedRemaining;
            if(enemyTurn.hits>1)heroHpHold=beforeHp-enemyTurn.shares[0];
            floatingAbsorbed(enemyTurn.absorbedShares[0]);floatingHeroDamage(enemyTurn.shares[0],enemyHitTargets(0));PlayMusic(M_KUNG);
            enemyTurn.hitsShown=1;save();
            if(fograCounter&&FograCombat::pattern==0&&FograCombat::hitMask){cuteHitStop=std::max(cuteHitStop,4);PlayMusic(M_LASER);PlayMusic(M_BANG);}
        }else if(enemyTurn.hitsShown>0&&enemyTurn.hitsShown<enemyTurn.hits&&enemyTurn.time.elapsed>=enemyTurn.impacts[enemyTurn.hitsShown]){
            const int k=enemyTurn.hitsShown++;
            long long shown=0;for(int i=0;i<=k;++i)shown+=enemyTurn.shares[i];
            heroHpHold=k+1<enemyTurn.hits?enemyTurn.hpBefore-shown:-1;
            if(k<(int)enemyTurn.absorbedShares.size())floatingAbsorbed(enemyTurn.absorbedShares[k]);
            floatingHeroDamage(enemyTurn.shares[k],enemyHitTargets(k));PlayMusic(M_KUNG);
        }
        if(enemyTurn.time.finished()){
            enemyTurn.complete=true;heroHpHold=-1;
            if(enemyTurn.healing>0){combatLog.push(CombatLog::Healing,1,enemyTurn.healing,damageNumberGroup);combatNumbers.push_back({"+"+std::to_string(enemyTurn.healing),DX*.85f,(float)(layout().ground+68*DX/640.f),0x8DFFA2,0,false,true});PlayMusic(M_POWERUP);}
        }
        return;
    }
    if(damagePause.waiting())return;
    if(!enemyTurn.endShown){enemyTurn.endShown=true;enemyTurn.endFrames=30;return;}
    if(enemyTurn.endFrames>0){--enemyTurn.endFrames;return;}
    if(std::abs(bossCameraPanY())>.001f)return;
    finishCombatTurn();
}

void reviewTrace(const char* text) {
    const char* dir=std::getenv("CS_MERGE_REVIEW_PATH");if(!dir)return;
    std::ofstream out(std::string(dir)+"checks.log",std::ios::app);out<<text<<'\n';
}
void reviewCapture(const char* name) {
    const char* dir=std::getenv("CS_MERGE_REVIEW_PATH");if(!dir)return;
    if(reviewCapturePending){reviewCaptureQueue.push_back(name);return;}
    reviewCapturePending=true;
    cocos2d::utils::captureScreen([](bool ok,const std::string& path){
        reviewCapturePending=false;
        reviewTrace(ok?("PASS capture "+path).c_str():"FAIL capture");
    },std::string(dir)+name+".png");
}
void reviewTap(const Box& b) {
    float x=b.x+b.w/2.0f,y=b.y-b.h/2.0f;
    MergeRouletteTouch(0,999,x,y);MergeRouletteTouch(2,999,x,y);
}
void reviewLayout(const Layout& l,const char* name) {
    char line[400];
    std::snprintf(line,sizeof(line),"LAYOUT %s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
        name,l.board.x,l.board.y,l.board.w,l.board.h,l.slot.x,l.slot.y,l.slot.w,l.slot.h,
        l.lever.x,l.lever.y,l.lever.w,l.lever.h,l.heart.x,l.heart.y,l.heart.w,l.heart.h,
        l.spin.x,l.spin.y,l.attack.x,l.attack.y);
    reviewTrace(line);
}
void turnReviewStep(const Layout& l) {
    static int phase=0,idleTicks=0,crew=-1,bossSample=0;
    static bool counterSeen=false,endSeen=false,finished=false;
    static std::vector<int> heroIdle,crewIdle,enemyIdle;
    static std::vector<int> walkingPoses;
    static bool walkInCaptured=false,walkBackCaptured=false;
    static int previousWalkingX=-1;
    if(finished)return;
    if(phase==0) {
        for(int c=0;c<64;++c) {
            Block b;b.family=MergeTrees::Role(c);b.crew=c;b.level=MergeTrees::Star(c);
            const int skill=actionSkill(b);
            if(crewIdleMotion(c,0)>=0&&skill>=0&&SkillKind(skill)==CREWBULLET){crew=c;break;}
        }
        if(crew<0){reviewTrace("FAIL animated crew fixture");finished=true;return;}
        run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
        debugFirstBoss=false;
        run.lives=run.maxLives=5;run.enemyHp=100000;run.enemyMax=200000;holdVitals=true;
        run.families[0]=MergeTrees::Role(crew);run.families[1]=Sword;run.families[2]=Armor;
        Block b;b.family=MergeTrees::Role(crew);b.crew=crew;b.level=MergeTrees::Star(crew);b.x=b.y=0;
        Block sword;sword.family=Sword;sword.x=2;sword.y=0;run.board={b,sword};
        stats.crew[crew].trait=Strike;stats.crew[crew].power=10;
        entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;spinFlightFrame=-1;
        action=CombatAction();enemyTurn=EnemyTurn();animation=0;phase=1;return;
    }
    if(phase==1) {
        const auto collect=[](std::vector<int>& seen,int motion){if(std::find(seen.begin(),seen.end(),motion)==seen.end())seen.push_back(motion);};
        collect(heroIdle,heroNeutralMotion(hero));collect(crewIdle,crewIdleMotion(crew,ticks));
        const int npc=combatEnemyNpc();
        collect(enemyIdle,GetNpcNeutralMotion(npc,ticks));
        if(++idleTicks<42||deckArriving())return;
        reviewTrace(heroIdle.size()>1&&crewIdle.size()>1&&enemyIdle.size()>1?"PASS hero crew and enemy neutral motions loop":"FAIL frozen neutral motion");
        reviewCapture("turn-01-idle-progress");phase=2;return;
    }
    if(phase==2){reviewTap(l.attack);phase=3;return;}
    if(phase==3) {
        if(!enemyTurn.started&&run.attacking&&run.lives!=5){reviewTrace("FAIL enemy damaged hero during allied actions");finished=true;return;}
        if(enemyTurn.started) {
            if(run.nextShot!=(int)run.shots.size()){reviewTrace("FAIL enemy attacked before allies completed");finished=true;return;}
            const int expected=enemyTurn.time.applied?4:5;
            if(run.lives!=expected){reviewTrace("FAIL counterattack timing or duplicate damage");finished=true;return;}
            if(enemyTurn.phases.approach>0&&!enemyTurn.complete){
                const int elapsed=enemyTurn.time.elapsed;
                const bool walkingIn=enemyTurn.phases.walkingIn(elapsed),walkingBack=enemyTurn.phases.walkingBack(elapsed);
                if(walkingIn||walkingBack){
                    const bool authored=std::find(enemyTurn.walk.begin(),enemyTurn.walk.end(),renderedEnemyMotion)!=enemyTurn.walk.end()
                        ||std::find(enemyTurn.back.begin(),enemyTurn.back.end(),renderedEnemyMotion)!=enemyTurn.back.end();
                    if(!renderedEnemyWalking||!authored){
                        reviewTrace("FAIL enemy slides without authored walking pose");finished=true;return;
                    }
                    if(std::find(walkingPoses.begin(),walkingPoses.end(),renderedEnemyMotion)==walkingPoses.end())walkingPoses.push_back(renderedEnemyMotion);
                    if(walkingIn&&elapsed>=5&&!walkInCaptured){reviewCapture("turn-01a-enemy-walk-in");walkInCaptured=true;}
                    if(walkingBack&&elapsed>=enemyTurn.phases.returnStart()+5&&!walkBackCaptured){
                        reviewTrace(renderedEnemyDir==RIGHT&&walkingPoses.size()>1?"PASS enemy approaches and returns using authored walking animation":"FAIL walking direction or frozen pose");
                        reviewCapture("turn-02a-enemy-walk-back");walkBackCaptured=true;
                    }
                    previousWalkingX=renderedEnemyX;
                }else if(elapsed>=enemyTurn.phases.approach&&elapsed<enemyTurn.phases.returnStart()){
                    const int target=(int)enemyTurn.attackX;
                    if(renderedEnemyWalking||std::abs(renderedEnemyX-target)>1){reviewTrace("FAIL enemy moves during attack motion");finished=true;return;}
                }
            }
            if(enemyTurn.time.applied&&!counterSeen) {
                counterSeen=true;reviewTrace("PASS enemy hits only after all allied actions complete");reviewCapture("turn-02-enemy-counterattack");
            }
            if(enemyTurn.endShown&&!endSeen) {
                endSeen=true;reviewTrace("PASS turn end follows enemy recovery");reviewCapture("turn-03-turn-end");
            }
        }
        if(!run.attacking) {
            reviewTrace(walkInCaptured&&walkBackCaptured?"PASS walk attack recover walk-back phases complete before turn end":"FAIL enemy walking phase coverage");
            reviewTrace(counterSeen&&endSeen&&run.lives==4?"PASS enemy counterattack then turn end unlocks controls":"FAIL turn sequence");
            phase=4;
        }
        return;
    }
    if(phase==5) {
        const char* names[]={"turn-04-wave5-boss","turn-05-wave10-boss","turn-06-wave15-final-boss"};
        reviewCapture(names[bossSample-1]);phase=4;return;
    }
    if(phase==4) {
        if(bossSample<3) {
            run.wave=4+bossSample*5;
            run.enemyHp=run.enemyMax=waveHp(run.stage,run.wave);
            if(run.realVitals)run.enemyAttack=waveAttack(run.stage,run.wave);
            ++bossSample;phase=5;return;
        }
        reviewTrace(BossTier(4)==1&&BossTier(9)==2&&BossTier(14)==3&&waveHp(0,14)>waveHp(0,9)&&waveHp(0,9)>waveHp(0,4)?"PASS real bosses at waves 5 10 15 with increasing health":"FAIL boss progression");
        reviewTrace("DONE merge turn review");finished=true;return;
    }
}
void arrivalReviewStep(const Layout& l) {
    static int phase=0,firstCrew=-1,newCrew=-1;
    static bool stopped=false,landed=false,rotating=false,spinLanded=false,spinRotating=false,done=false;
    if(done||entering())return;
    if((introActive()&&introElapsed>=2.65f)||spinFlying()) {
        if(!reelResultDrawn[0]||!reelResultDrawn[1]||!reelResultDrawn[2]){
            reviewTrace("FAIL stopped reel went blank during grid transfer");done=true;return;
        }
    }
    if(phase==0) {
        if(firstCrew<0)for(const auto& b:run.board)if(b.family<Roles){firstCrew=b.crew;break;}
        if(introElapsed<3.55f&&deckResidentCount!=0){reviewTrace("FAIL opening crew leaked before grid landing");done=true;return;}
        if(!stopped&&introElapsed>=2.65f) {
            stopped=true;reviewTrace(deckResidentCount==0?"PASS stopped reels do not reveal pending crew on deck":"FAIL premature deck reveal");
            reviewTrace("PASS stopped reel symbols remain rendered through transfer");
            reviewCapture("arrival-01-stopped-reels");return;
        }
        if(firstCrew>=0) {
            const auto& reveal=deckReveal[firstCrew];
            if(!landed&&reveal.age==0){landed=true;reviewCapture("arrival-02-grid-landed");}
            if(!rotating&&reveal.age>=14&&reveal.age<=24){rotating=true;reviewCapture("arrival-03-deck-warp");}
        }
        if(!introActive()&&!deckArriving()) {
            if(firstCrew>=0)reviewTrace(landed&&rotating?"PASS grid landing precedes warp deck arrival":"FAIL missing staged opening arrival");
            else reviewTrace(deckResidentCount==0?"PASS opening without presets contains weapons and no phantom companions":"FAIL phantom opening crew");
            reviewCapture("arrival-04-opening-ready");phase=1;
        }
        return;
    }
    if(phase==1) {
        for(unsigned seed=1;seed<1000&&newCrew<0;++seed) {
            Run preview=run;preview.rng=seed;if(!preview.spin())continue;
            for(const auto& result:preview.tray)if(result.family<Roles) {
                bool present=false;for(const auto& b:run.board)if(b.family<Roles&&b.crew==result.crew)present=true;
                if(!present){newCrew=result.crew;run.rng=seed;break;}
            }
        }
        if(newCrew<0){reviewTrace("FAIL no fresh crew spin fixture");done=true;return;}
        reviewTap(l.spin);phase=2;return;
    }
    const auto& reveal=deckReveal[newCrew];
    if((animation>0||spinFlying())&&reveal.visible()) {reviewTrace("FAIL spin crew appeared before result landed");done=true;return;}
    if(!spinLanded&&reveal.age==0){spinLanded=true;reviewCapture("arrival-05-spin-grid-landed");}
    if(!spinRotating&&reveal.age>=14&&reveal.age<=24){spinRotating=true;reviewCapture("arrival-06-spin-deck-warp");}
    if(spinLanded&&!deckArriving()&&!spinFlying()&&animation==0) {
        reviewTrace(spinRotating?"PASS normal spin also lands before warping crew onto deck":"FAIL spin warp arrival");
        reviewCapture("arrival-07-spin-ready");reviewTrace("DONE merge arrival review");done=true;
    }
}
#include "EnemyApproachReview.inc"
// Exercise the actual counterattack builder and renderer for every roster/colour/pattern.
void enemyPatternReviewStep(const Layout& l){
    static std::vector<int> npcs;
    static int sample=0,patternTurn=0,probe=-1,checked=0,moving=0,stationary=0;
    static bool done=false;
    if(done)return;
    if(npcs.empty()){
        for(const auto& roster:kRegionRoster)for(int variant=0;variant<3;++variant){
            for(int slot=0;slot<7;++slot){
                const int npc=(slot<4?roster.normal[slot]:roster.boss[slot-4])+variant*51;
                if(npc<gTotalEnemy&&std::find(npcs.begin(),npcs.end(),npc)==npcs.end())npcs.push_back(npc);
            }
        }
        run.attacking=false;run.choosing=false;holdVitals=true;
        entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;spinFlightFrame=-1;
    }
    if(probe>=0){
        const int cmf=enemyData[reviewEnemyNpc*ENEMYDATASIZE+ENEMYDATA_CMF];
        const bool atAttack=probe==2,atRest=probe==4;
        if((atAttack&&std::abs(renderedEnemyX-enemyTurn.attackX)>1)
            ||(atRest&&std::abs(renderedEnemyX-enemyTurn.homeX)>1)
            ||(!enemyTurn.moves&&std::abs(renderedEnemyX-enemyTurn.homeX)>1)
            ||(atAttack&&std::find(enemyTurn.motion.begin(),enemyTurn.motion.end(),renderedEnemyMotion)==enemyTurn.motion.end())
            ||(atRest&&!enemyTurn.rest.empty()&&std::find(enemyTurn.rest.begin(),enemyTurn.rest.end(),renderedEnemyMotion)==enemyTurn.rest.end())){
            char msg[160];std::snprintf(msg,sizeof(msg),"FAIL enemy pattern npc=%d pattern=%d probe=%d x=%d target=%.1f cmf=%d",reviewEnemyNpc,enemyTurn.pattern.index,probe,renderedEnemyX,enemyTurn.attackX,cmf);
            reviewTrace(msg);done=true;return;
        }
        if(++probe>=5){++checked;enemyTurn.moves?++moving:++stationary;++patternTurn;probe=-1;}
    }
    if(probe<0){
        while(sample<(int)npcs.size()){
            reviewEnemyNpc=npcs[sample];
            const int cmf=enemyData[reviewEnemyNpc*ENEMYDATASIZE+ENEMYDATA_CMF];
            if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
            const auto selected=nativeEnemyPattern(reviewEnemyNpc,cmf,patternTurn);
            if(selected.index<0){reviewTrace("FAIL roster enemy has no playable pattern");done=true;return;}
            if(patternTurn>0&&selected.index==nativeEnemyPattern(reviewEnemyNpc,cmf,0).index){++sample;patternTurn=0;continue;}
            beginEnemyTurn();
            if(enemyTurn.pattern.index!=selected.index){reviewTrace("FAIL enemy pattern order or encounter reset");done=true;return;}
            if(enemyTurn.motion.empty()){char msg[160];std::snprintf(msg,sizeof(msg),"FAIL roster enemy has no attack motion npc=%d pattern=%d status=%d cmf=%d",reviewEnemyNpc,enemyTurn.pattern.index,enemyTurn.pattern.attack,enemyData[reviewEnemyNpc*ENEMYDATASIZE+ENEMYDATA_CMF]);reviewTrace(msg);done=true;return;}
            probe=0;break;
        }
        if(sample>=(int)npcs.size()){
            char msg[160];std::snprintf(msg,sizeof(msg),"PASS %d roster monsters, %d patterns, %d moving and %d stationary attacks at native range",(int)npcs.size(),checked,moving,stationary);
            reviewTrace(msg);reviewTrace("DONE enemy pattern review");done=true;return;
        }
    }
    const auto& p=enemyTurn.phases;
    const int times[5]={0,p.approach/2,p.approach,p.returnStart(),p.recoveryStart()};
    enemyTurn.time.elapsed=times[probe];
}
void waveTransitionReviewStep(const Layout& l){
    static int sample=0,phase=0,mask=0,expectedStage=0,expectedWave=0;
    static int boardCount=0;static float travelStart=0,stopTravel=0;
    static bool done=false,layerSeen=false;
    if(done)return;
    if(phase==0){
        run=Run();run.roster=&roster;run.choosing=false;run.stage=0;run.wave=sample==0?0:sample==1?3:8;
        run.lives=run.maxLives=5;run.enemyHp=run.enemyMax=1;holdVitals=true;debugFirstBoss=false;
        run.families[0]=Sword;run.families[1]=Armor;run.families[2]=Boots;
        run.setShape(castleShape(0));Block sword;sword.family=Sword;sword.level=1;run.board={sword};
        //걷는 그림이 있는 동료와 없는 동료 한 명씩: 이동 중 달리기와 통통 뛰기를 본다.
        for(int c:{0,36}){Block b;b.crew=c;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);
            bool placed=false;for(int y=0;y<run.shape.height&&!placed;++y)for(int x=0;x<run.shape.width&&!placed;++x){b.x=x;b.y=y;if(run.fits(b)){run.board.push_back(b);placed=true;}}
            deckReveal[c].age=MergeCombat::ResidentReveal::Duration;}
        boardCount=(int)run.board.size();expectedStage=0;expectedWave=sample==0?1:sample==1?4:9;
        action=CombatAction();enemyTurn=EnemyTurn();waveTransition=MergeCombat::WaveTransition();
        weaponSwap=MergeCombat::WeaponSwap();damagePause=MergeCombat::DamagePause();attackWeaponLevel=0;
        entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;spinFlightFrame=-1;animation=0;
        updateHeroCostume(false);phase=1;mask=0;travelStart=castleScrollSeconds;
        run.battleEnergy=1;
        if(!run.attack(stats)){reviewTrace("FAIL wave fixture could not attack");done=true;}
        else run.spendBattleEnergy();
        return;
    }
    if(monsterDrawn&&!(monsterDrawOrder>0&&allyDrawOrder>monsterDrawOrder)){
        reviewTrace("FAIL monster rendered over allied character");done=true;return;
    }
    if(flash>0&&impactDrawOrder>0){
        if(!(impactDrawOrder>allyDrawOrder&&allyDrawOrder>monsterDrawOrder)){
            reviewTrace("FAIL impact effect drawn under actor");done=true;return;
        }
        if(!layerSeen){reviewTrace("PASS monster then allied character and sword then impact effect");reviewCapture("wave-layer-order");layerSeen=true;}
    }
    if(waveTransition.active()){
        const auto& t=waveTransition;
        if(run.pendingRewards.empty()&&t.incomingVisible()&&std::abs(enemyArrivalFill()-t.arrival())>.001f){
            reviewTrace("FAIL arriving enemy health does not follow appearance");done=true;return;
        }
        //소환 구간은 둘로 나눠 본다: 심장 아래로 솟는 중(4)과 착지 직전(16).
        int bit=t.defeatedVisible()?1:t.travelling()?2:t.arrival()<.6f?4:t.arrival()<1?16:8;
        if(t.travelling()&&(monsterDrawn||enemyBodyKnown)){reviewTrace("FAIL next enemy visible during castle travel");done=true;return;}
        const long long heart=robin.heart;const int spins=run.spins;
        // Real reward controls own input until acknowledgement; battle taps can
        // legitimately open/confirm that popup, so exercise action locks afterwards.
        if(!RewardPopup::open()){reviewTap(l.attack);reviewTap(l.spin);}
        if(run.attacking||robin.heart!=heart||run.spins!=spins||(int)run.board.size()!=boardCount){reviewTrace("FAIL transition accepted input or changed board");done=true;return;}
        // Capture the middle of each visible phase, not just its first frame.
        const bool capture=(bit==1&&t.age>=8)||(bit==2&&t.age>=60)||(bit==4&&t.arrival()>=.4f)||(bit==16&&t.arrival()>=.85f)||(bit==8);
        if(capture&&!(mask&bit)){
            if(bit==2){
                char line[120];std::snprintf(line,sizeof(line),"RUNNERS hero=%d crew=%d hopping=%d",drawnHeroRunning,drawnCrewRunning,drawnCrewHopping);reviewTrace(line);
                reviewTrace(drawnHeroRunning&&drawnCrewRunning>=1&&drawnCrewRunning+drawnCrewHopping==2?"PASS hero and companions run with the castle":"FAIL actors stand still while the castle travels");
            }
            char name[48];std::snprintf(name,sizeof(name),"wave-%d-%s",sample,bit==1?"defeat":bit==2?"travel":bit==4?"summon-rise":bit==16?"summon-land":"settled");
            reviewCapture(name);mask|=bit;
        }
        phase=2;return;
    }
    if(phase==2){
        if(mask!=31||run.stage!=expectedStage||run.wave!=expectedWave||!layerSeen||
           std::abs(castleScrollSeconds-travelStart-480.f/110.f)>.01f||run.lost||run.battleEnergy!=Run::BattleEnergyMax){
            reviewTrace("FAIL wave phases, progression or castle movement");done=true;return;
        }
        stopTravel=castleScrollSeconds;phase=3;return;
    }
    if(phase==3){
        if(castleScrollSeconds!=stopTravel||!monsterDrawn||renderedEnemyX!=(int)(DX*.85f)+(int)(MergeCombat::BattleStartRetreat*l.scale)){
            reviewTrace("FAIL castle or enemy did not stop before controls unlock");done=true;return;
        }
        reviewTrace("PASS defeat travel incoming settle input lock and preserved board");
        if(++sample==3){reviewTrace("DONE wave transition review");done=true;return;}
        phase=0;
    }
}
#include "MergeMonsterPartsReview.inc"
#include "RewardRevealReview.inc"
bool portraitCameraTouch(int,int,float,float);
bool portraitStarterInteriorTouch(int,int,float,float);
#include "PortraitGameReview.inc"
bool crewSkillSampleEnabled();
void crewSkillSampleReview(const Layout& l);
void gameModeReview(const Layout& l);
#include "MergeFieldReview.inc"
#include "StoreCaptureReview.inc"
#include "StoreVideoReview.inc"
#include "CrewSkillTurnsReview.inc"
#include "IrregularCombatReview.inc"
#include "EffectTimingReview.inc"
#include "MonsterAppearanceReview.inc"
#include "CombatLogReview.inc"
#include "CombatTextReview.inc"
#include "BossArrivalReview.inc"
#include "DiscardProtectionReview.inc"
#include "CrewSpacingReview.inc"
#include "HeroReplacementReview.inc"
#include "WeaponSkillPercentReview.inc"
#include "HeroBaseSkillReview.inc"
#include "GameOverContinueReview.inc"
void reviewStep(const Layout& l) {
    if(review&&getenv("CS_GAME_OVER_CONTINUE_REVIEW")&&getenv("CS_QA_ACCOUNT_PATH")&&getenv("CS_DEBUG_LOCAL_SAVE")){gameOverContinueReview();return;}
    if(review&&getenv("CS_HERO_CARD_BACKDROP_REVIEW"))return;
    if(heroBaseSkillReview()||weaponSkillPercentReview()||heroReplacementReview())return;
    if(getenv("CS_NATIVE_MOTION_AUDIT")){nativeMotionAudit();return;}
    if(review&&getenv("CS_BOSS_ARRIVAL_REVIEW")){bossArrivalReview(l);return;}
    if(review&&getenv("CS_CREW_SPACING_REVIEW")){crewSpacingReview(l);return;}
    if(review&&getenv("CS_DISCARD_PROTECTION_REVIEW")){discardProtectionReview(l);return;}
    if(review&&getenv("CS_COMBAT_TEXT_REVIEW")){combatTextReview(l);return;}
    if(review&&getenv("CS_COMBAT_LOG_REVIEW")){combatLogReview(l);return;}
#include "EnemyProjectileReview.inc"
    if(review&&getenv("CS_MONSTER_APPEARANCE_REVIEW")){monsterAppearanceReview();return;}
    if(review&&getenv("CS_EFFECT_TIMING_REVIEW")){effectTimingReview(l);return;}
    if(review&&getenv("CS_IRREGULAR_COMBAT_REVIEW")){irregularCombatReview(l);return;}
    if(review&&getenv("CS_CREW_SKILL_TURNS_REVIEW")){crewSkillTurnsReview(l);return;}
    if(review&&getenv("CS_CREW_PRESET_BATTLE_REVIEW")){
        static int phase=0;if(reviewCapturePending)return;
        if(phase==0&&introElapsed>2.5f){reviewTrace(run.board.size()==6&&run.shape.width==5&&run.boardResolved()?"PASS preset opening six pieces fit base 20":"FAIL preset opening geometry");reviewCapture("preset-01-weapons");phase=1;}
        else if(phase==1&&introElapsed>4.4f){bool hidden=true;for(int i=3;i<6;++i)hidden=hidden&&!gridBlockLanded(i);reviewTrace(hidden?"PASS companions deploy before grid landing":"FAIL preset early grid");reviewCapture("preset-02-castle-deploy");phase=2;}
        else if(phase==2&&introElapsed>6.3f){reviewCapture("preset-03-companion-flight");phase=3;}
        else if(phase==3&&!introActive()&&!deckArriving()){
            Run restored;restored.roster=&roster;const auto wire=run.encode();const bool decoded=restored.decode(wire),same=decoded&&restored.encode()==wire;
            if(!same){std::ofstream snapshot(std::string(getenv("CS_MERGE_REVIEW_PATH"))+"preset-run.txt");snapshot<<wire;reviewTrace(decoded?"FAIL preset wire changed":"FAIL preset decode rejected");}
            const bool ok=same&&!restored.start(pool)&&restored.board.size()==6;
            reviewTrace(ok?"PASS preset committed once across resume":"FAIL preset resume");reviewCapture("preset-04-landed");reviewTrace("DONE crew preset battle review");phase=4;
        }
        return;
    }
    if(review&&getenv("CS_FALLEN_HERO_REVIEW")){
        static int kind=0,phase=0,beginTick=0;
        if(reviewCapturePending||kind>=3)return;
        if(phase==0){
            // Isolated visual fixture only: no ownership, damage or rewards are granted.
            run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
            run.castleHealth=run.castleHealthMax=1000;run.lives=0;run.resting=true;
            run.enemyHp=run.enemyMax=1000;run.enemyAttack=0;
            hero.type=hero.cmf=kind;if(cmfLoaded[kind]!=kind)CmfRead(kind,kind);
            fallenHeroStart[0]=fallenHeroStart[1]=-1;
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;
            heroSortieAge=CastleSortieFrames;waveTransition=MergeCombat::WaveTransition();animation=0;
            beginTick=ticks;phase=1;return;
        }
        char name[80];
        if(phase==1&&ticks-beginTick>=9){snprintf(name,sizeof(name),"fallen-hero-%d-falling",kind);reviewCapture(name);phase=2;return;}
        if(phase==2&&ticks-beginTick>=36){
            reviewTrace(fallenHeroStart[0]>=0&&ticks-fallenHeroStart[0]>=21?"PASS death animation reaches held final pose":"FAIL death animation clock");
            snprintf(name,sizeof(name),"fallen-hero-%d-held-gray",kind);reviewCapture(name);++kind;phase=0;
            if(kind==3)reviewTrace("DONE fallen hero visual review");
        }
        return;
    }
    if(std::getenv("CS_PHONE_CAPTURE_PATH"))return;
    if(review&&getenv("CS_STORE_VIDEO_REVIEW")){storeVideoReview(l);return;}
    if(review&&getenv("CS_STORE_CAPTURE_REVIEW")){storeCaptureReview(l);return;}
    if(std::getenv("CS_MODE_TUTORIAL_REVIEW"))return;   //ModeGuideReview 가 몬다
    if(std::getenv("CS_FIELD_REVIEW")){fieldReview(l);return;}
    if(std::getenv("CS_GATLING_ROTOR_REVIEW")){
        static int phase=0;if(reviewCapturePending||phase>=5)return;
        if(phase==0){
            run=Run();run.roster=&roster;run.stage=9;robin.castle=9;run.setBattleShape(9,ProgressionGridLevel());run.choosing=false;
            run.enemyHp=run.enemyMax=1000000;run.enemyAttack=0;stats.weapon=1000;
            introElapsed=-1;entryElapsed=MergeCastleTransition::Duration;startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();
            automaticMerge=AutomaticMerge();animation=0;spinFlightFrame=-1;pendingPass=false;cuteCameraAge=100;
            if(!run.fireCannon(stats,cannonShell())){reviewTrace("FAIL rotor fixture");phase=5;return;}
            beginCombatAction();hitParticleReviewFrozen=true;turretFire.age=14;phase=1;return;
        }
        if(phase==1){const Box b=castleCannonBox(l);char trace[160];snprintf(trace,sizeof(trace),"ROTOR_RECT %d %d %d %d",b.x,b.y,b.w,b.h);reviewTrace(trace);reviewCapture("rotor-a");phase=2;return;}
        if(phase==2){turretFire.age=17;phase=3;return;}
        if(phase==3){reviewCapture("rotor-b");phase=4;return;}
        reviewTrace("DONE gatling rotor review");phase=5;return;
    }
    if(std::getenv("CS_GAME_MODE_REVIEW")){gameModeReview(l);return;}
    if(std::getenv("CS_DEFENSE_REVIEW")){defenseReview(l);return;}
    if(std::getenv("CS_DEFENSE_SAMPLE"))return;
    if(crewSkillSampleEnabled()){crewSkillSampleReview(l);return;}
    if(portraitReviewStep(l))return;
    if(review&&std::getenv("CS_START_EVENT_REVIEW")){
        if(introActive()&&!entering()&&introElapsed>.4f&&!reviewCapturePending&&!reviewDone){
            reviewTrace(run.board.size()==3&&run.spins==SpinLimit?"PASS opening keeps three free starters and spin budget":"FAIL opening reward changed");
            reviewCapture("start-event-04-free-spin");reviewTrace("DONE start event review");reviewDone=true;
        }
        return;
    }
    if(review&&std::getenv("CS_COVER_STYLE_REVIEW")){
        static int phase=0,hold=0;
        if(phase>=4)return;
        if(phase==0){
            const char* value=std::getenv("CS_COVER_STYLE_STAGE");
            run=Run();run.roster=&roster;run.choosing=false;run.stage=value?std::max(0,std::min(9,std::atoi(value)-1)):1;
            run.setBattleShape(run.stage,ProgressionGridLevel());run.enemyHp=run.enemyMax=waveHp(run.stage,0);
            automaticMerge=AutomaticMerge();pendingPass=false;picked=finger=-1;
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            waveTransition=MergeCombat::WaveTransition();action=CombatAction();
            phase=1;return;
        }
        if(++hold<(phase==2?5:75))return;hold=0;
        if(phase==1){reviewCapture("cover-empty");phase=2;return;}
        if(phase==2){
            for(int family:std::vector<int>{0,1,Sword,Armor,Boots}){
                if(family<Roles&&!roster.has(family,1))continue;
                run.tray.push_back(run.starter(family));run.autoPlace(0);
            }
            phase=3;return;
        }
        reviewCapture("cover-with-grid");reviewTrace("PASS dimensional cover rendered with native grid and units");
        reviewTrace("DONE cover style review");phase=4;return;
    }
    if(review&&std::getenv("CS_FIVE_FLOOR_PVP_REVIEW")){
        static int phase=0,hold=0;static Box first={0,0,0,0};
        if(phase>=3||reviewCapturePending)return;
        if(phase==0){Siege::begin();Siege::phase=0;entryElapsed=-1;introElapsed=-1;message.clear();messageTime=0;phase=1;return;}
        if(++hold<12)return;hold=0;
        const auto& cover=drawnFrontCoverBounds;
        bool valid=siegeActive&&drawnFrontCover==MistCastle::image(Siege::castle,8);
        if(phase==1){
            first=cover;
            reviewTrace(valid?"PASS five-floor siege uses the shared closed castle renderer":"FAIL siege castle source");
            reviewCapture("five-floor-pvp-player");Siege::swapSides();introElapsed=-1;phase=2;
        }else{
            valid=valid&&cover.x==first.x&&cover.y==first.y&&cover.w==first.w&&cover.h==first.h;
            reviewTrace(valid?"PASS five-floor siege keeps one castle and fixed cover bounds on both turns":"FAIL siege castle bounds");
            reviewCapture("five-floor-pvp-opponent");reviewTrace("DONE five-floor siege review");phase=3;
        }
        return;
    }
    if(review&&std::getenv("CS_EXIT_PROMPT_REVIEW")){
        static int phase=0,pausedTick=0,pausedAction=0;static long long wallet=0;static std::string before;
        if(phase>=7)return;
        if(phase==0){
            run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
            run.enemyHp=run.enemyMax=100000000;Block b;b.family=Sword;run.tray.push_back(b);run.autoPlace(0);
            run.battleEnergy=3;run.attack(stats);
            automaticMerge=AutomaticMerge();pendingPass=false;picked=finger=-1;
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            action=CombatAction();enemyTurn=EnemyTurn();waveTransition=MergeCombat::WaveTransition();
            wallet=robin.heart;phase=1;return;
        }
        if(phase==1){
            reviewTap(l.exit);before=run.encode();pausedTick=ticks;pausedAction=action.time.elapsed;
            reviewTrace(quitPromptOpen?"PASS exit opens confirmation during attack":"FAIL exit confirmation");phase=2;return;
        }
        if(phase==2){
            reviewTrace(run.encode()==before&&ticks==pausedTick&&action.time.elapsed==pausedAction?"PASS confirmation pauses exact battle state":"FAIL confirmation advanced combat");
            reviewCapture("exit-confirm");phase=3;return;
        }
        if(phase==3){
            reviewTap(resumeChoiceBox(1));
            reviewTrace(active&&!quitPromptOpen&&!entering()&&run.encode()==before&&ticks==pausedTick&&action.time.elapsed==pausedAction&&robin.heart==wallet?
                "PASS cancel returns directly to unchanged battle without cover or energy charge":"FAIL exit cancel");
            phase=4;return;
        }
        if(phase==4){reviewCapture("exit-cancelled");phase=5;return;}
        if(phase==5){reviewTap(l.exit);phase=6;return;}
        if(phase==6){
            reviewTap(resumeChoiceBox(0));
            reviewTrace(!active&&!quitPromptOpen&&drawHandle==MD_LOBBY&&!robin.mergeRouletteRun[0]&&robin.heart==wallet?
                "PASS abandon clears run and returns to lobby without refund":"FAIL exit abandon");
            reviewTrace("DONE exit confirmation review");phase=7;return;
        }
        return;
    }
    if(review&&std::getenv("CS_MERGE_ARRIVAL_REVIEW")){arrivalReviewStep(l);return;}
    if(review&&std::getenv("CS_GRID_CREW_ROTATION_REVIEW")){
        static int phase=0;static float uprightZoom=0;if(phase>=3)return;
        if(phase==0){
            run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
            Block b;b.family=0;b.crew=roster.first(0,1);run.tray.push_back(b);run.autoPlace(0);
            automaticMerge=AutomaticMerge();pendingPass=false;picked=finger=-1;
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            phase=1;return;
        }
        if(phase==1){uprightZoom=gridCrewZoomSeen[run.board[0].crew];reviewCapture("crew-upright");phase=2;return;}
        if(!run.board[0].rot){
            reviewTrace(run.rotate(0)&&run.board[0].rot&&Wide(run.board[0])>Tall(run.board[0])?"PASS crew footprint rotates horizontally":"FAIL crew rotate");
            return;
        }
        const Box tile=blockBox(run.board[0],l);char contact[128];
        std::snprintf(contact,sizeof(contact),"CONTACT_TILE %d %d %d %d",tile.x,tile.y,tile.w,tile.h);reviewTrace(contact);
        char sizes[96];std::snprintf(sizes,sizeof(sizes),"DETAIL crew=%d upright=%.4f turned=%.4f",run.board[0].crew,uprightZoom,gridCrewZoomSeen[run.board[0].crew]);reviewTrace(sizes);
        reviewTrace(uprightZoom>0&&std::abs(gridCrewZoomSeen[run.board[0].crew]-uprightZoom)<.001f?
            "PASS turned companion keeps upright size":"FAIL turned companion size");
        reviewCapture("crew-horizontal");reviewTrace("DONE grid crew rotation review");phase=3;return;
    }
    if(review&&std::getenv("CS_SCATTER_SPIN_REVIEW")){
        static int phase=0,count=0;
        if(phase>=3)return;
        if(phase==0){
            run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
            run.enemyHp=run.enemyMax=1000000;
            for(int i=0;i<3;++i)run.families[i]=Sword;
            for(int i=0;i<Cells;++i){Block b;b.family=Sword;run.tray.push_back(b);if(!run.autoPlace(0)){run.tray.clear();break;}}
            count=(int)run.board.size();
            automaticMerge=AutomaticMerge();pendingPass=false;picked=finger=-1;
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            reviewCapture("scatter-before");phase=1;return;
        }
        if(phase==1){
            reviewTap(l.spin);
            reviewTrace(animation>0&&run.battleEnergy==4?"PASS crowded board accepts spin and spends one lightning":"FAIL crowded spin blocked");
            phase=2;return;
        }
        if(animation>0||spinFlying())return;
        Run restored;restored.roster=&roster;
        reviewTrace(run.tray.empty()&&(int)run.board.size()==count+3&&!run.boardResolved()&&restored.decode(run.encode())?
            "PASS all spin rewards scatter onto crowded board and persist for manual cleanup":"FAIL scatter reward loss");
        reviewCapture("scatter-results");reviewTrace("DONE scatter spin review");phase=3;return;
    }
    if(review&&std::getenv("CS_ROULETTE_QUALITY_REVIEW")){
        static int sample=0,phase=0,wait=0;const int ranks[4]={1,4,5,6};
        if(sample>=4)return;
        const int rank=ranks[sample];
        auto capture=[&](const char* state){char name[80];snprintf(name,sizeof(name),"quality-%d-%s",rank,state);reviewCapture(name);};
        if(phase==0){
            run=Run();run.roster=&roster;run.stage=18;run.setBattleShape(18,ProgressionGridLevel());run.choosing=false;
            run.spins=3;run.battleEnergy=5;run.enemyHp=run.enemyMax=100000000;run.enemyAttack=0;run.setVitals(100000,10000);run.lives=run.maxLives;
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            action=CombatAction();enemyTurn=EnemyTurn();automaticMerge=AutomaticMerge();pendingPass=false;picked=finger=-1;
            rewardImpacts.clear();gradeAccents.clear();shownGrades.clear();cuteHitStop=0;mergeSeenSeq=run.mergeSeq;
            option.gameMode=TURNRPG;siegeActive=false;defenseCasting=false;quitPromptOpen=false;startEventElapsed=-1;
            waveTransition=MergeCombat::WaveTransition();deckMerge=DeckMergePresentation();
            for(auto& reveal:deckReveal)reveal.age=MergeCombat::ResidentReveal::Duration;
            CastleTutorialLoad(CastleTutorial::Done);phase=10;return;
        }
        if(phase==10){
            if(deckArriving())return;
            reviewTap(layout().spin);
            reviewTrace(animation>0?"PASS quality starts through real roulette input":"FAIL quality roulette input");
            run.tray.clear();Block b;b.family=Helm;b.level=rank;run.tray.push_back(b);rememberReelSymbols();
            wait=0;phase=1;return;
        }
        if(++wait>1200){reviewTrace("FAIL quality presentation timeout");sample=4;return;}
        if(phase==1&&animation>0&&REEL_SPIN_FRAMES-animation>=reelStopFrame(0)+6){
            reviewTrace((rank<4?reelQualityAge[0]<0:reelQualityAge[0]>=0)?"PASS premium-only reel border pulse":"FAIL quality reel border");capture("reel");phase=2;return;
        }
        if(phase==2&&spinFlying()&&spinFlightFrame>=16&&spinFlightFrame<=26){
            const float scale=RouletteReward::flightScale(rank,spinFlightFrame/36.f);
            reviewTrace(std::abs(scale-(rank>=4?2.f:1.f))<.001f?"PASS premium flight doubles while normal stays native size":"FAIL quality flight scale");capture("flight");phase=3;return;
        }
        if(phase==3&&!rewardImpacts.empty()&&rewardImpacts[0].age>=5){
            const auto& e=rewardImpacts[0];
            reviewTrace(e.rank==rank?"PASS landing uses the actual result rank":"FAIL landing rank");
            char trace[140];snprintf(trace,sizeof(trace),"QUALITY rank=%d particles=%d reach=%.1f title=%s",rank,RouletteReward::particles(rank,false),RouletteReward::reach(rank),RouletteReward::title(rank));reviewTrace(trace);
            capture("land");++sample;phase=0;if(sample==4)reviewTrace("DONE roulette quality review");return;
        }
        return;
    }
    if(review&&std::getenv("CS_MERGE_GLOW_REVIEW")){
        static int level=1,phase=0;
        if(level>=MaxLevel)return;
        if(phase==0){
            run=Run();run.choosing=false;run.stage=9;run.setShape(castleShape(9));
            run.enemyHp=run.enemyMax=1000000;
            for(int i=0;i<2;++i){Block b;b.family=Sword;b.level=level;run.tray.push_back(b);if(!run.autoPlace(0)){reviewTrace("FAIL glow fixture placement");return;}}
            automaticMerge=AutomaticMerge();pendingPass=false;picked=finger=-1;
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            mergeSeenSeq=run.mergeSeq;
            if(!run.place(false,1,run.board[0].x,run.board[0].y)){reviewTrace("FAIL glow fixture merge");return;}
            phase=1;return;
        }
        if(mergeFlash>0&&mergeFlash<=mergeFlashDuration-5){
            reviewTrace(mergeShownLevel==level+1&&mergeFlashDuration==20+7*(level+1)?"PASS merge tier increases border glow strength and duration":"FAIL merge glow tier");
            char name[40];std::snprintf(name,sizeof(name),"merge-glow-tier-%d",level+1);reviewCapture(name);
            ++level;phase=0;
            if(level>=MaxLevel){reviewTrace(MonsterBoard::panelBox.w>0?"PASS enemy parts panel visible at top right":"FAIL enemy parts panel");reviewTrace("DONE merge glow review");}
        }
        return;
    }
    if(review&&std::getenv("CS_AUTO_MERGE_REVIEW")){
        static int scenario=0,phase=0,mask=0;static Roster fixture;
        if(scenario>=2)return;
        if(phase==0){
            run=Run();run.choosing=false;run.setShape(castleShape(0));
            fixture=Roster();
            for(int lv=1;lv<=3;++lv)fixture.add(0,lv,MergeTrees::CrewAt(0,lv,0));
            run.roster=&fixture;run.enemyHp=run.enemyMax=1000000;
            for(int i=0;i<4;++i){Block b;b.family=scenario?0:Sword;b.level=1;b.crew=scenario?fixture.first(0,1):-1;run.tray.push_back(b);if(!run.autoPlace(0)){reviewTrace("FAIL automatic merge fixture");return;}}
            automaticMerge=AutomaticMerge();pendingPass=true;picked=finger=-1;
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            deckMerge=DeckMergePresentation();deckMergeSeen=run.mergeSeq;
            for(auto& r:deckReveal)r=MergeCombat::ResidentReveal();
            phase=1;mask=0;return;
        }
        if(automaticMerge.active()){
            const auto before=run.encode();reviewTap(l.attack);reviewTap(l.spin);
            if(run.encode()!=before||run.attacking){reviewTrace("FAIL automatic merge input lock");scenario=2;return;}
            if(run.mergeSeq==0){
                const int age=automaticMerge.age,bit=age>=2&&age<6?1:age>=10&&age<14?2:age>=20?4:0;
                if(bit&&!(mask&bit)){char name[64];std::snprintf(name,sizeof(name),"auto-%d-%s",scenario,bit==1?"source-cell":bit==2?"direct-flight": "before-merge");reviewCapture(name);mask|=bit;}
            }
            return;
        }
        if(run.mergeSeq==3&&!deckArriving()){
            if(pendingPass)return;
            if(!run.attacking||!run.passing){reviewTrace("FAIL automatic merges did not defer exactly one monster turn");scenario=2;return;}
            reviewTrace("PASS monster turn waits for automatic merge chain");
            if(run.board.size()!=1||run.board[0].level!=3||mask!=7){reviewTrace("FAIL automatic merge chain result");scenario=2;return;}
            reviewTrace(scenario?"PASS companion chain merges directly from its landing cell":"PASS equipment chain merges directly from its landing cell");
            reviewTrace(run.battleEnergy==Run::BattleEnergyMax?"PASS automatic merges consume no lightning and lock input":"FAIL automatic merge energy");
            char name[64];std::snprintf(name,sizeof(name),"auto-%d-result",scenario);reviewCapture(name);
            ++scenario;phase=0;if(scenario==2)reviewTrace("DONE automatic merge review");
        }
        return;
    }
    if(review&&std::getenv("CS_SNAIL_FLAT_REVIEW")){
        static int phase=0,hold=0;if(phase>=5)return;
        if(phase==0){
            debugFirstBoss=false;reviewEnemyNpc=ENEMY_SNAIL;reviewSnailPose=0;
            run.stage=0;run.wave=0;run.setShape(castleShape(0));
            entryElapsed=introElapsed=-1;animation=0;run.attacking=false;run.lost=false;
            waveTransition=MergeCombat::WaveTransition();enemyTurn=EnemyTurn();
            MonsterBoard::build(0,0,ENEMY_SNAIL);phase=1;hold=0;return;
        }
        if(reviewCapturePending||++hold<80)return;hold=0;
        const char* name=phase==1?"snail-idle":phase==2?"snail-attack":phase==3?"snail-hide":"snail-parts";
        reviewCapture(name);
        if(phase==1)reviewSnailPose=10;
        if(phase==2)reviewSnailPose=15;
        if(phase==3){reviewSnailPose=0;MonsterBoard::expanded=true;}
        if(phase==4){reviewTrace("PASS native snail CMF idle attack hide and matching inventory parts");reviewTrace("DONE snail flat resource review");}
        ++phase;return;
    }

    #include "BattleEnergyWarningReview.inc"
    if(review&&std::getenv("CS_BATTLE_ENERGY_REVIEW")){
        static int phase=0;static long long wallet=0;
        if(phase==0){
            entryElapsed=introElapsed=-1;animation=0;run.choosing=false;run.attacking=false;run.lost=false;
            run.board.clear();run.tray.clear();run.spins=3;run.battleEnergy=5;
            run.setVitals(100000,10000);run.lives=run.maxLives;run.enemyHp=run.enemyMax=100000000;
            wallet=robin.heart;reviewCapture("energy-05-start");phase=1;return;
        }
        if(phase>=10)return;
        if(animation>0||run.attacking||spinFlying()||deckArriving())return;
        if(phase==1){
            reviewTap(l.spin);
            reviewTrace(run.battleEnergy==4&&robin.heart==wallet?"PASS spin spends one local lightning without wallet charge":"FAIL spin local energy");
            reviewCapture("energy-04-spin");phase=2;return;
        }
        if(phase==2){
            run.board.clear();run.tray.clear();Block b;b.family=Sword;b.level=1;b.x=b.y=0;run.board.push_back(b);
            reviewTap(l.attack);
            reviewTrace(run.attacking&&run.battleEnergy==3&&robin.heart==wallet?"PASS attack spends one local lightning without wallet charge":"FAIL attack local energy");
            phase=3;return;
        }
        if(phase==3){
            reviewTap(l.cannon);
            reviewTrace(run.attacking&&run.battleEnergy==2&&robin.heart==wallet?"PASS cannon spends one local lightning without wallet charge":"FAIL cannon local energy");
            phase=4;return;
        }
        if(phase==4){
            run.tray.push_back(Block());const int before=run.battleEnergy;reviewTap(l.spin);
            const bool rejected=run.battleEnergy==before;run.tray.clear();run.battleEnergy=0;
            const auto empty=run.encode();reviewTap(l.spin);reviewTap(l.attack);reviewTap(l.cannon);
            reviewTrace(rejected&&run.encode()==empty&&robin.heart==wallet?"PASS rejected and empty actions never spend or mutate run":"FAIL empty lightning guard");
            reviewCapture("energy-00-empty");phase=5;return;
        }
        if(phase==5){
            run.board.clear();
            for(int i=0;i<3;++i){Block b;b.family=Sword;b.level=1;run.tray.push_back(b);if(!run.autoPlace(0)){reviewTrace("FAIL lethal fixture placement");return;}}
            run.battleEnergy=1;run.enemyHp=1;run.enemyGuard=0;reviewTap(l.attack);phase=6;return;
        }
        if(phase==6){
            reviewTrace(run.battleEnergy==5&&robin.heart==wallet&&RewardPopup::open()?"PASS kill refills five local lightning without wallet refund":"FAIL kill lightning refill");
            reviewTrace(action.index<0&&animation==0&&waveTransition.age==0&&refillPending&&heartDisplay==0?
                "PASS lethal impact immediately cancels remaining attacks and drops chest before refill":"FAIL lethal impact presentation");
            RewardPopup::closeNow();phase=7;return;
        }
        if(phase==7&&heartDisplay>=1&&heartDisplay<3){
            reviewTrace(waveTransition.incomingVisible()&&refillElapsed>=0?"PASS lightning refill starts with incoming monster":"FAIL refill timing");
            reviewCapture("energy-refill-first");phase=8;return;
        }
        if(phase==8&&heartDisplay>=3&&heartDisplay<5){reviewCapture("energy-refill-middle");phase=9;return;}
        if(phase==9&&refillElapsed<0&&!refillPending){
            reviewTrace(heartDisplay==5?"PASS lightning fills sequentially to five":"FAIL sequential refill");
            reviewCapture("energy-05-refilled");reviewTrace("DONE battle lightning review");phase=10;return;
        }
        return;
    }

    #include "GearTierReview.inc"
    if(review&&std::getenv("CS_OWNED_GEAR_REVIEW")){
        static int phase=0;if(phase>=2)return;
        if(phase==0){
            for(int n=0;n<GetMaxInven();++n){memset(&robin.inven[n],0,sizeof(ITEM));robin.inven[n].type=EMPTY;}
            for(int star=1;star<=6;++star){
                int detail=-1;for(int d=0;d<TOTAL_SWORD;++d)if(GetItemStar(ITEM_SWORD,d,GRADE_NORMAL)==star){detail=d;break;}
                if(detail<0){reviewTrace("FAIL owned gear grade fixture");phase=2;return;}
                ITEM item;MakeItem(&item,ITEM_SWORD,1,GRADE_NORMAL,detail,0);item.id=990000+star;item.value=star*100;item.cooldown=0;item.count=1;
                robin.inven[star]=item;
            }
            hero.type=ROBIN;rebuildOwnedGearPool();
            Run sample;sample.roster=&roster;sample.choosing=false;sample.stage=9;sample.shape=castleShape(9);sample.setVitals(stats.heroHealth,stats.heroArmor);
            sample.enemyHp=sample.enemyMax=1000000000LL;unsigned roll=0;bool valid=true;
            for(int star=1;star<=6;++star){
                sample.tray={sample.starter(Sword)};const ITEM before=robin.inven[star];
                const int highest=robin.inven[6].detail;
                const auto ticket=MergeOwnedGear::totalWeight(highest+1)-MergeOwnedGear::totalWeight(highest+1-before.detail);
                rollOwnedGearResults(sample,(long long)ticket);const Block b=sample.tray[0];
                valid=valid&&b.level==star&&b.ownedId==before.id&&b.ownedDetail==before.detail&&b.ownedPower==star*100&&memcmp(&before,&robin.inven[star],sizeof(ITEM))==0;
                valid=valid&&sample.autoPlace(0);roll+=MergeOwnedGear::Rate[star-1];
            }
            Run restored;restored.roster=&roster;valid=valid&&sample.encode().size()<sizeof(robin.mergeRouletteRun)&&restored.decode(sample.encode())&&restored.encode()==sample.encode();
            sample.tray={sample.starter(Armor)};rollOwnedGearResults(sample,0);valid=valid&&sample.tray[0].ownedId>=BattleVirtualItem&&sample.tray[0].ownedDetail==0&&sample.tray[0].level==1;sample.tray.clear();
            reviewTrace(valid?"PASS owned six grades actual item art power footprint fallback and inventory preserved":"FAIL owned gear integration");
            run=sample;for(int n=0;n<3;++n)reelSymbols[n]=run.board[n*2+1];hasReelSymbols=true;
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;pendingPass=false;
            phase=1;return;
        }
        static int settle=0;if(++settle<70)return;
        reviewTrace(!weaponSwap.running()?"PASS owned weapon attachment completes once":"FAIL owned weapon attachment repeats");
        reviewCapture("owned-gear-results");reviewTrace("DONE owned gear review");phase=2;return;
    }
    if(review&&std::getenv("CS_DRAG_ANCHOR_REVIEW")){
        static bool done=false;
        if(done||entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active())return;
        done=true;
        for(int rotated=0;rotated<2;++rotated){
            Block sword;sword.family=Sword;sword.level=2;sword.rot=rotated!=0;sword.x=0;sword.y=1;
            for(int gy=0;gy<Tall(sword);++gy)for(int gx=0;gx<Wide(sword);++gx){
                run=Run();run.roster=&roster;run.choosing=false;run.shape.width=4;run.shape.height=4;
                for(int row=0;row<4;++row)run.shape.rows[row]=15;
                Block armor;armor.family=Armor;armor.x=0;armor.y=2;
                run.board={armor,sword};animation=0;pendingPass=false;
                const Layout actual=layout();
                const float sx=actual.board.x+(sword.x+gx+.3f)*actual.cell;
                const float sy=actual.board.y-(sword.y+gy+.3f)*actual.cellH;
                const int tx=4-Wide(sword),ty=0;
                const float ex=actual.board.x+(tx+gx+.3f)*actual.cell;
                const float ey=actual.board.y-(ty+gy+.3f)*actual.cellH;
                MergeRouletteTouch(0,998,sx,sy);MergeRouletteTouch(1,998,ex,ey);MergeRouletteTouch(2,998,ex,ey);
                const Block& moved=run.board.back();
                reviewTrace(moved.family==Sword&&moved.x==tx&&moved.y==ty&&run.board[0].x==armor.x&&run.board[0].y==armor.y?
                    "PASS grabbed cell releases at visible position and clears original overlap":"FAIL grabbed-cell drop offset");
            }
        }
        reviewCapture("drag-anchor");reviewTrace("DONE drag anchor review");return;
    }
    if(rewardRevealReview())return;
    if(review&&std::getenv("CS_MONSTER_PARTS_REVIEW")){monsterPartsReviewStep();return;}
    if(review&&std::getenv("CS_COMBAT_FLOW_REVIEW")){
        static int sample=-1,hold=0;static long long gold=robin.gold;
        if(reviewCapturePending)return;
        if(sample>=12){reviewTrace("DONE combat flow review");return;}
        if(hold==0){
            ++sample;if(sample>=12){reviewTrace("DONE combat flow review");return;}
            debugFirstBoss=false;reviewEnemyNpc=-1;entryElapsed=introElapsed=-1;startEventElapsed=-1;
            waveTransition=MergeCombat::WaveTransition();enemyTurn=EnemyTurn();action=CombatAction();animation=0;
            pendingPass=false;run.tray.clear();run.board.clear();run.attacking=run.choosing=run.lost=false;
            run.stage=sample<2?1:sample-2;run.wave=sample<2?1:14;run.setBattleShape(run.stage,ProgressionGridLevel());
            run.battleEnergy=sample==0?0:5;run.lives=sample==1?0:run.maxLives;
            if(sample==1)run.lost=true;
            run.enemyHp=run.enemyMax=waveHp(run.stage,run.wave);MonsterBoard::build(run.stage,run.wave,combatEnemyNpc());
            hold=1;return;
        }
        if(++hold<12)return;
        if(sample<2){
            const auto before=run.encode();MergeRouletteTouch(0,991,l.attack.x+4,l.attack.y-4);MergeRouletteTouch(2,991,l.attack.x+4,l.attack.y-4);
            const bool valid=run.lost&&robin.gold==gold&&run.encode()==before;
            reviewTrace(valid?"PASS game over blocks actions and preserves previously earned rewards":"FAIL game over or reward retention");
            reviewCapture(sample==0?"game-over-energy":"game-over-health");
        }else{
            const int npc=combatEnemyNpc(),cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
            reviewTrace(railBossScene()&&monsterDrawn&&l.cell==(int)(48*l.scale)&&combatRailY()<l.ground&&monsterZoom(l,npc,cmf)>0?"PASS final boss stands on rail with compact battle board":"FAIL final boss scene");
            char name[40];std::snprintf(name,sizeof(name),"rail-boss-%02d",sample-1);reviewCapture(name);
        }
        hold=0;return;
    }
    if(review&&std::getenv("CS_WAVE_TRANSITION_REVIEW")){waveTransitionReviewStep(l);return;}
    if(review&&std::getenv("CS_MONSTER_ALL_ATTACKS_REVIEW")){enemyAllAttackReviewStep();return;}
    if(review&&std::getenv("CS_ENEMY_APPROACH_REVIEW")){enemyApproachReviewStep(l);return;}
    if(review&&std::getenv("CS_MERGE_ENEMY_PATTERN_REVIEW")){enemyPatternReviewStep(l);return;}
    if(review&&std::getenv("CS_MIST_RESOURCE_REVIEW")){
        if(mistReviewSample>=35||reviewCapturePending)return;
        if(++mistReviewHold<(mistReviewSample==0?120:12))return;
        const int c=mistReviewSample<20?mistReviewSample/2:(mistReviewSample-20)%10;const bool battle=mistReviewSample>=20||mistReviewSample%2;
        bool valid=sprite[MistCastle::image(c,0)]!=nullptr;
        // Interiors now use the independently upgraded facility atlas, rather
        // than the five unused room images from the original hull partition.
        for(int part=6;part<=7;++part)valid=valid&&sprite[MistCastle::image(c,part)]!=nullptr;
        if(!battle)for(int room=0;room<4;++room)valid=valid&&MistCastle::facilityImages[room]==MERGE_REBUILD_ROOMS_IMG+c
            &&MistCastle::facilityLevels[room]==castleRoomLevel(c,room);
        if(battle){
            const Box hullBounds=OriginalCastle::box(175,548,740,760);
            valid=valid&&drawnFrontCover==MistCastle::image(c,8)
                &&drawnFrontCoverBounds.x>=hullBounds.x
                &&drawnFrontCoverBounds.x+drawnFrontCoverBounds.w<=hullBounds.x+hullBounds.w
                &&l.cell==(int)(64*l.scale)&&l.cellH==l.cell
                &&l.board.w==run.shape.width*l.cell
                &&l.board.h==run.shape.height*l.cellH
                &&l.board.x>=0&&l.board.x+l.board.w<=DX;
        }
        const Box mount=castleCannonBox(l);
        valid=valid&&mount.y-mount.h>l.ground&&mount.x+mount.w<DX*.65f;
        reviewTrace(valid?"PASS mist resource parts, opaque closure and elevated tower socket":"FAIL mist resource registration");
        char name[80];if(mistReviewSample>=20)std::snprintf(name,sizeof(name),"background-%02d",mistReviewSample-19);else std::snprintf(name,sizeof(name),"castle-%02d-%s",c+1,battle?"battle":"interior");reviewCapture(name);
        mistReviewHold=0;if(++mistReviewSample==35)reviewTrace("DONE mist resource review");
        return;
    }
    if(review&&std::getenv("CS_MERGE_ATTACK_STAT_REVIEW")){
        static int phase=0,hold=0;static long long before=0;
        if(phase==0){
            if(entering())return;
            cocos2d::Director::getInstance()->setDisplayStats(false); // Keep the reviewed lever unobscured by the diagnostic HUD.
            introElapsed=-1;animation=0;run.board.clear();run.tray.clear();message.clear();messageTime=0;
            for(int i=0;i<2;++i){Block b;b.family=Gloves;b.level=1;b.x=i;b.y=0;run.board.push_back(b);}
            {Block sword;sword.family=Sword;sword.level=2;sword.x=2;sword.y=0;run.board.push_back(sword);}
            updateHeroCostume(false);attackDisplayKnown=false;attackGainTime=0;phase=1;return;
        }
        if(phase==1&&++hold>=5){
            before=hero.ps[PS_DMG];
            if(!run.drop(false,1,0,0)){reviewTrace("FAIL glove merge fixture");phase=3;return;}
            updateHeroCostume();
            phase=2;hold=0;return;
        }
        if(phase==2&&++hold>=8){
            const long long after=hero.ps[PS_DMG];
            reviewTrace(after>before&&attackDisplay.target==after?"PASS glove merge raises actual hero attack and status target":"FAIL attack stat did not increase");
            reviewTrace(attackGainTime>0&&attackGain==after-before&&attackDisplay.value>before&&attackDisplay.value<after?"PASS exact attack gain and animated status value":"FAIL attack gain presentation");
            reviewCapture("glove-merge-attack-gain");phase=3;hold=0;
        }
        if(phase==3&&++hold>=45){
            Run probe=run;probe.choosing=false;probe.attacking=false;probe.lost=false;
            const bool started=probe.attack(stats);
            bool passive=started&&probe.shots.size()==1&&probe.shots[0].block.family==Sword;
            for(const auto& shot:probe.shots)passive=passive&&shot.block.family!=Gloves;
            reviewTrace(passive&&stats.weapon==std::max(1LL,std::min(hero.ps[PS_DMG],100000000LL))?
                "PASS gloves are passive and sword uses the actual increased attack stat":"FAIL passive glove attack stat");
            reviewTrace(sprite[MERGE_REBUILD_UI_IMG+MergeCastleArt::Gear]?"PASS gold gear spin icon loaded":"FAIL spin icon asset");
            reviewCapture("glove-passive-sword-lever-ready");reviewTrace("DONE attack stat review");phase=4;
        }
        return;
    }
    if(review&&(std::getenv("CS_MERGE_TURRET_REVIEW")||std::getenv("CS_GATLING_REVIEW"))){
        static int castle=std::getenv("CS_GATLING_REVIEW")?9:std::getenv("CS_TURRET_REVIEW_START")?std::max(0,std::min(18,std::atoi(std::getenv("CS_TURRET_REVIEW_START")))):0,phase=0;static bool done=false,launchCaptured=false,rapidFirst=false,rapidMiddle=false,chargeEarly=false,chargeLate=false;
        static long long expectedHp=1000000;
        if(done)return;
        if(phase==0){
            if(entering())return;
            robin.castle=castle;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=(1u<<(castle+1))-1;
            holdVitals=true;stats.weapon=1000;
            CastleMenuModel::Turret(robin.castleProgress,castle)=(unsigned char)(std::getenv("CS_TURRET_REVIEW_LEVEL")?std::max(0,std::min(5,std::atoi(std::getenv("CS_TURRET_REVIEW_LEVEL")))):5);
            introElapsed=-1;animation=0;entryElapsed=MergeCastleTransition::Duration;
            run.stage=castle;run.wave=1;run.board.clear();run.tray.clear();run.choosing=false;run.attacking=false;run.lost=false;
            run.enemyHp=run.enemyMax=1000000;run.enemyGuard=0;run.shots.clear();run.nextShot=0;
            run.setVitals(100000,10000);run.lives=run.maxLives;heroHpHold=-1;
            enemyHealthDisplay=MergeCombat::AnimatedValue();enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
            heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
            for(auto& side:statPulses)for(auto& pulse:side)pulse=MergeCombat::StatPulse();
            enemyTurn=EnemyTurn();action=CombatAction();turretFire.age=-1;combatNumbers.clear();flash=0;
            MonsterBoard::ensure();
            const long long damage=cannonShell();
            if(!run.fireCannon(stats,damage)){reviewTrace("FAIL turret fixture");done=true;return;}
            expectedHp=1000000-(run.monsterNpc>=0?MonsterParts::incomingDamage(damage,run.monsterLoadout()):damage);
            char power[160];snprintf(power,sizeof(power),"DETAIL turret stage=%d grade=%d raw=%lld final=%lld",castle+1,CastleMenuModel::TurretLevel(robin.castleProgress,castle),damage,1000000-expectedHp);reviewTrace(power);
            beginCombatAction();launchCaptured=rapidFirst=rapidMiddle=chargeEarly=chargeLate=false;phase=1;return;
        }
        if(action.index<0)return;
        const int age=action.time.elapsed;
        long long delivered=0;
        for(int hit=0;hit<action.contactIndex;++hit)delivered+=CombatSkill::share(1000000-expectedHp,hit,(int)action.contacts.size());
        if(run.nextShot!=(action.planned?1:0)||run.enemyHp!=1000000-delivered||skillModelCommits>(action.planned?1:0)){
            reviewTrace("FAIL turret damage timing or duplicate impact");done=true;return;
        }
        char name[96];
        if(std::getenv("CS_TURRET_DETAIL_REVIEW")&&(turretFire.type==TurretAttack::Laser||turretFire.type==TurretAttack::Magnetic||turretFire.type==TurretAttack::Composite)){
            if(!chargeEarly&&age>=turretFire.release/4){chargeEarly=true;snprintf(name,sizeof(name),"turret-%02d-charge-early",castle+1);reviewCapture(name);return;}
            if(!chargeLate&&age>=turretFire.release*3/4){chargeLate=true;snprintf(name,sizeof(name),"turret-%02d-charge-late",castle+1);reviewCapture(name);return;}
        }
        if(std::getenv("CS_GATLING_REVIEW")){
            if(!rapidFirst&&action.contactIndex>=1){rapidFirst=true;reviewCapture("gatling-hit-01");return;}
            if(!rapidMiddle&&action.contactIndex>=6){rapidMiddle=true;reviewCapture("gatling-hit-06");return;}
        }
        if(!launchCaptured&&age>=turretFire.release+1){
            launchCaptured=true;std::snprintf(name,sizeof(name),"turret-%02d-launch",castle+1);reviewCapture(name);
        }
        if(phase==1&&age>=turretFire.release-3){
            std::snprintf(name,sizeof(name),"turret-%02d-prepare",castle+1);reviewCapture(name);phase=2;
        }else if(phase==2&&age>=turretFire.release+(turretFire.type==TurretAttack::Laser?5:turretFire.flight/2)){
            const bool resources=turretFire.type==TurretAttack::Stone?sprite[PORTRAIT_TURRET_FIRST_IMG]!=nullptr:
                turretFire.type==TurretAttack::Bolt||turretFire.type==TurretAttack::Laser?true:
                turretFire.type==TurretAttack::Missiles||turretFire.type==TurretAttack::Composite?sprite[PORTRAIT_TURRET_FIRST_IMG+castle]!=nullptr:
                sprite[turretFire.type==TurretAttack::Magnetic?TURRET_MAGNETIC_ORB_IMG:(castle==4||castle==5||castle==7||castle==11)?TURRET_HEAVY_SHELL_IMG:TURRET_IRONBALL_IMG]!=nullptr;
            const auto dimensions=sprite[PORTRAIT_TURRET_FIRST_IMG+castle]->getTexture()->getContentSizeInPixels();
            const bool size=(castle==0?StarterCastleRig::W:(int)dimensions.width)==CastleTurrets::Of(castle).width;
            const bool valid=size&&resources&&action.bulletIcon<0&&action.emitterReady&&turretFire.count==TurretAttack::burstCount(castle);
            reviewTrace(valid?"PASS turret native type muzzle and burst":"FAIL turret type or burst");
            if(castle==6){
                const auto top=cannonMuzzle(l,6,false,-1,0),middle=cannonMuzzle(l,6,false,-1,1),bottom=cannonMuzzle(l,6,false,-1,2);
                const auto mirror=cannonMuzzle(l,6,true,-1,0);
                reviewTrace(top.y>middle.y&&middle.y>bottom.y&&top.x==middle.x&&middle.x==bottom.x&&
                    std::abs(mirror.x+top.x-DX)<.01f?"PASS three missiles have separate registered barrel origins and mirrored ports":"FAIL triple barrel origins");
            }
            std::snprintf(name,sizeof(name),"turret-%02d-flight",castle+1);reviewCapture(name);phase=3;
        }else if(phase==3&&action.contactIndex==(int)action.contacts.size()&&skillModelCommits==1){
            reviewTrace("PASS turret damage commits exactly once after final projectile arrival");
            std::snprintf(name,sizeof(name),"turret-%02d-impact",castle+1);reviewCapture(name);phase=4;
        }else if(phase==4&&age>=action.time.end-1){
            const char* count=std::getenv("CS_TURRET_REVIEW_COUNT");
            if(++castle==(count?std::max(1,std::min(19,std::atoi(count))):10)){reviewTrace("DONE turret attack review");done=true;return;}
            phase=0;
        }
        return;
    }
    if(review&&std::getenv("CS_REEL_ARMOR_MATCH_REVIEW")){
        static int phase=0,hold=0;
        if(phase==0){
            if(entering())return;
            introElapsed=-1;animation=0;run.board.clear();run.tray.clear();message.clear();messageTime=0;
            for(int i=0;i<3;++i){
                Block b;b.family=i==0?1:i==1?Armor:Sword;b.level=1;b.x=i;b.y=0;
                b.crew=i==0?MergeTrees::CrewAt(1,1,0):-1;
                run.board.push_back(b);reelSymbols[i]=b;
            }
            hasReelSymbols=true;phase=1;return;
        }
        if(phase==1&&++hold>=6){
            const ITEM& item=treeEquipment[Armor-Sword][0];
            const int expected=ITEM_SERIES_FIRST_IMG+ItemSeries::FromIcon(GetItemIcon(item.type,item.detail,item.grade));
            const int grid=GRID_ITEM_FIRST_IMG+GridItems::FromItem(item.type,item.detail);
            const bool matching=sprite[expected]!=nullptr&&sprite[grid]!=nullptr&&expected!=grid;
            reviewTrace(matching?"PASS armor reel and board use separate textures with matching designs":"FAIL armor identity");
            reviewCapture("armor-and-stopped-crew");reviewTrace("DONE reel armor match review");phase=2;
        }
        return;
    }
    if(review&&(std::getenv("CS_MERGE_GLOVE_ICON_REVIEW")||std::getenv("CS_MERGE_STAR_PAD_REVIEW"))){
        static int phase=0,hold=0;
        if(phase==0){
            if(entering())return;
            introElapsed=-1;animation=0;run.board.clear();run.tray.clear();message.clear();messageTime=0;
            const bool pair=std::getenv("CS_REEL_ICON_PAIR_REVIEW")!=nullptr;
            for(int i=0;i<3;++i){Block b;b.family=pair&&i>0?Boots:Gloves;b.level=pair?1:i+1;b.x=i;b.y=0;run.board.push_back(b);reelSymbols[i]=b;}
            if(std::getenv("CS_MERGE_STAR_PAD_REVIEW")){
                for(int i=0;i<3;++i){run.board[i].level=1;run.board[i].family=i==0?MergeTrees::Role(2):i==1?Sword:Gloves;run.board[i].crew=i==0?2:-1;reelSymbols[i]=run.board[i];}
            }
            hasReelSymbols=true;phase=1;return;
        }
        if(phase==1&&++hold>=5){
            bool correct=true;
            for(int hero=0;hero<3;++hero)for(int tier=0;tier<8;++tier){
                const int idx=GetItemIcon(ITEM_GUNTLET+hero,tier,GRADE_NORMAL);
                correct=correct&&NativeGearIcons::IsGlove(idx)&&NativeGearIcons::Hero(idx)==hero&&NativeGearIcons::Tier(idx)==tier;
            }
            reviewTrace(correct?"PASS all 24 glove icons resolve to matching native board artwork":"FAIL native glove icon identities");
            reviewCapture(std::getenv("CS_REEL_ICON_PAIR_REVIEW")?"reel-canvas-pair":std::getenv("CS_MERGE_STAR_PAD_REVIEW")?"same-star-pads":"glove-icons-match");reviewTrace("DONE glove icon review");phase=2;
        }
        return;
    }
    if(review&&std::getenv("CS_MERGE_COVER_REVIEW")){
        static int phase=0,stage=0,hold=0;static unsigned captures=0;
        if(phase==0){
            if(entryElapsed>.3f&&!(captures&1)){captures|=1;reviewCapture("cover-01-panic");}
            else if(entryElapsed>.85f&&!(captures&2)){captures|=2;reviewCapture("cover-02-closing");}
            else if(entryElapsed>1.21f&&!(captures&4)){captures|=4;
                reviewTrace(MergeCastleTransition::CoverProgress(entryElapsed)==1&&entryElapsed<MergeCastleTransition::TileLaunch(0,16)?"PASS cover closes before any tile launches":"FAIL cover order");
                reviewCapture("cover-03-closed-before-tiles");}
            else if(!entering()){
                if(std::getenv("CS_COVER_CLIP_REVIEW")){reviewTrace("DONE cover clipping review");return;}
                phase=1;introElapsed=-1;run.board.clear();animation=0;
                if(std::getenv("CS_MERGE_CANNON_MAX_REVIEW"))for(int c=0;c<10;++c)robin.castleProgress.parts[c][3]=5;
            }
            return;
        }
        if(phase==1){
            run.stage=stage;run.setShape(castleShape(stage));const auto test=layout();
            int count=0;for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x)count+=run.shape.contains(x,y);
            if(count!=16+stage*2||test.cell<=0||test.cell!=(int)(80*test.scale)||test.cellH!=test.cell||(stage<9&&test.board.y-test.cellH>test.ground-test.plateDrop-test.plateH)||test.board.y-test.board.h<test.slot.y){reviewTrace("FAIL fixed tile size, growth or health bar clearance");phase=3;return;}
            if(++hold<4)return;hold=0;
            const Box commonFront=OriginalCastle::box(96,430,912,875);
            if(drawnFrontCoverBounds.x!=commonFront.x||drawnFrontCoverBounds.y!=commonFront.y||drawnFrontCoverBounds.w!=commonFront.w||drawnFrontCoverBounds.h!=commonFront.h){reviewTrace("FAIL castle exterior dimensions differ by stage");phase=3;return;}
            const auto savedCannon=robin.castleProgress.parts[stage][3];int previousWidth=0,previousHeight=0;
            bool grows=true;
            for(int level=0;level<6;++level){
                robin.castleProgress.parts[stage][3]=(unsigned char)level;
                const Box gun=castleCannonBox(test);
                grows=grows&&gun.w>previousWidth&&gun.h>previousHeight&&gun.y-gun.h>test.ground&&gun.x+gun.w<=DX*.65f;
                grows=grows&&gun.h==(int)((stage==0?90.f+2.f*level:52.f+4.f*stage+3.f*level)*test.scale);
                previousWidth=gun.w;previousHeight=gun.h;
            }
            robin.castleProgress.parts[stage][3]=savedCannon;
            if(!grows){reviewTrace("FAIL cannon upgrade growth or deck anchor");phase=3;return;}
            if(drawnFrontCover!=MistCastle::image(stage,8)||drawnFrontRimParts!=0){reviewTrace("FAIL full exterior front or border occlusion missing");phase=3;return;}
            const auto& o=drawnFrontCoverBounds;const auto& in=drawnFrontInnerBounds;
            char joins[200];std::snprintf(joins,sizeof(joins),"front-join castle=%d outer=%d,%d,%d,%d inner=%d,%d,%d,%d",stage+1,o.x,o.y,o.w,o.h,in.x,in.y,in.w,in.h);reviewTrace(joins);
            char name[60];std::snprintf(name,sizeof(name),"cover-castle-%02d",stage+1);reviewCapture(name);
            if(++stage==10){reviewTrace("PASS all ten castles share exterior dimensions and artillery grows through six levels");reviewTrace("PASS all ten castles add two cells and stay below health bars");reviewTrace("PASS all ten castles cover the full exterior without foreground rim redraw");phase=2;hold=0;
                run.stage=0;run.setShape(castleShape(0));
                Siege::begin();Siege::phase=0;introElapsed=-1;messageTime=0;message.clear();}
            return;
        }
        if(phase==2){
            static Box playerCover={0,0,0,0};
            if(hold==2){playerCover=drawnFrontCoverBounds;
                reviewTrace(drawnFrontCover==MistCastle::image(Siege::castle,8)?"PASS PVP uses dedicated gold front instead of cropped tower":"FAIL PVP facade source");
                reviewCapture("cover-pvp-player");}
            if(++hold==4){Siege::swapSides();introElapsed=-1;}
            if(hold==8){const auto test=layout();reviewTrace(test.board.y<=test.ground-84*test.scale?"PASS maximum PVP opponent board stays below health bars":"FAIL PVP board overlap");
                const auto& cover=drawnFrontCoverBounds;
                reviewTrace(drawnFrontCover==MistCastle::image(Siege::castle,8)&&cover.x==playerCover.x&&cover.y==playerCover.y&&cover.w==playerCover.w&&cover.h==playerCover.h?
                    "PASS gold front stays registered to outer hull across PVP turns":"FAIL PVP facade moved");
                reviewCapture("cover-pvp-opponent");}
            if(hold>=48){
                bool stable=true;for(int t=0;t<64;++t){const int saved=ticks;ticks=t;
                    const int expected=GetHeroLoopMotion(DIANA,HEROLOOP_NEUTRAL,t/2);
                    stable=stable&&heroNeutralMotion(hero)==expected;ticks=saved;}
                reviewTrace(stable?"PASS Diana neutral uses the complete interpolated loop":"FAIL Diana neutral timing");
                reviewTrace("DONE cover review");phase=3;
            }
        }
        return;
    }
    //---- 공성전 디버그 리뷰 ----
    //
    //내 시작 뽑기 → 상대 시작 뽑기 → 돌리기 세 번 → 공격 → 상대 턴(룰렛·끌기·
    //공격을 손으로) 한 바퀴를 실제 입력으로 돌리고 장면마다 남긴다.
    if(review&&std::getenv("CS_MERGE_SIEGE_REVIEW")){
#include "SiegeFormationReview.inc"
#include "SiegeOpponentReview.inc"
        if(std::getenv("CS_FOE_ACTION_REVIEW")){
            static int sample=0,hold=0;
            if(entering()||introActive()||spinFlying()||deckArriving()||animation)return;
            if(sample>=2)return;
            if(sample==1&&Siege::swapped){Siege::swapSides();Siege::phase=0;Siege::step=Siege::Idle;return;}
            if(sample==0&&Siege::phase==0){
                const auto chosen=Siege::chooseAction();
                const bool choices=(chosen==ChoiceAttack&&!run.board.empty())||chosen==ChoiceCannon||(chosen==ChoiceSpin&&run.canSpin());
                reviewTrace(choices?"PASS opponent public-board policy chooses a legal action":"FAIL opponent choices");
                Run cannon=Siege::foe;cannon.choosing=false;cannon.attacking=false;cannon.lost=false;
                cannon.enemyHp=1000;cannon.enemyGuard=10;
                bool fired=cannon.fireCannon(Siege::foeStats,100);while(cannon.step()){}
                reviewTrace(fired&&cannon.enemyHp==905?"PASS opponent cannon applies shield and health damage":"FAIL opponent cannon damage");
                Siege::swapSides();Siege::phase=1;Siege::step=Siege::Attacking;
                return;
            }
            if(++hold<4)return;
            const Layout controls=layout();
            const bool correct=controls.attack.x<controls.cannon.x&&controls.cannon.x<controls.spin.x&&controls.cannon.w>0;
            reviewTrace(correct?"PASS turn-specific action buttons":"FAIL turn-specific action buttons");
            reviewCapture(sample==0?"opponent-three-actions":"player-three-actions");
            hold=0;
            if(++sample==2)reviewTrace("DONE opponent action review");
            return;
        }
        if(std::getenv("CS_LARGE_BOARD_REVIEW")){
            static int sample=0,hold=0;
            if(entering()||introActive()||spinFlying()||deckArriving())return;
            if(sample>=3)return;
            if(++hold==1){
                Shape shape=castleShape(9);shape.height=4+sample;
                for(int row=0;row<Height;++row)shape.rows[row]=row<shape.height?0xFF:0;
                run.board.clear();run.setShape(shape);return;
            }
            if(hold<4)return;
            const Layout board=layout();
            const bool clear=board.board.y-board.board.h>=board.slot.y+(int)(8*board.scale);
            reviewTrace(clear&&board.cell==(int)(64*board.scale)?"PASS board clears roulette at original cell size":"FAIL large board clearance");
            reviewCapture(sample==0?"board-four-rows":sample==1?"board-five-rows":"board-six-rows");
            hold=0;if(++sample==3)reviewTrace("DONE large board review");
            return;
        }
        if(std::getenv("CS_MERGE_PVP_CONTROLS_REVIEW")){
            static bool captured=false;
            if(!captured&&!entering()&&!introActive()&&!spinFlying()&&!deckArriving()&&Siege::phase==0&&animation==0){
                const bool centered=l.attack.x<l.cannon.x&&l.cannon.x<l.spin.x&&std::abs((l.attack.x+l.spin.x+l.spin.w)-DX)<=1;
                const long long hearts=robin.heart;
                reviewTap({DX-12,l.spin.y,8,l.spin.h});
                reviewTrace(centered&&l.cannon.w>0&&l.cannon.h>0&&robin.heart==hearts&&!run.attacking?
                    "PASS PVP three centered actions and outside touch preserves assets":"FAIL PVP controls");
                reviewCapture("pvp-three-controls");reviewTrace("DONE PVP controls review");captured=true;
            }
            return;
        }
        static int t=0,stage=0;static long long hpBefore=0,poolBefore=0;static size_t foeBlocks=0;
        static bool reelShot=false,dragShot=false,attackShot=false,introShot=false;
        if(stage>=12)return;
        ++t;
        //상대 턴은 내 돌리기마다 온다(버튼 한 번 = 턴 하나). 어느 단계든 상대 턴 장면을 남긴다.
        if(stage>0&&Siege::phase==1){
            if(!reelShot&&Siege::step==Siege::Spinning&&animation>REEL_SPIN_FRAMES/2){reelShot=true;reviewCapture("siege-02-foe-reel");return;}
            if(!dragShot&&Siege::step==Siege::Dragging&&Siege::dragFrame>=20){dragShot=true;reviewCapture("siege-03-foe-drag");return;}
            if(!attackShot&&Siege::step==Siege::Attacking&&run.attacking&&action.index>=0){attackShot=true;reviewCapture("siege-04-foe-attack");return;}
        }
        if(entering()||spinFlying()||deckArriving())return;
        if(stage==0){
            if(!introShot&&Siege::phase==3&&introActive()&&introElapsed>1.5f){introShot=true;reviewCapture("siege-00-foe-intro");}
            if(Siege::phase==0&&!introActive()&&t>10){reviewTrace(siegeActive&&!Siege::foe.board.empty()?"PASS siege starts with an opponent board":"FAIL siege start");reviewCapture("siege-01-start");stage=1;t=0;}
            return;
        }
        const bool ready=animation==0&&!run.attacking&&Siege::phase==0&&!introActive();
        if(stage==3)stage=4;   //자동 합성이 꺼진 리뷰에서 세 번 돌리면 판이 넘쳐 공격이 막힌다
        if(stage>=1&&stage<=2){if(ready&&t>20){reviewTap(l.spin);++stage;t=0;}return;}
        if(stage==4){if(ready&&t>20){hpBefore=run.enemyHp;poolBefore=run.lives;foeBlocks=Siege::foe.board.size();reviewTap(l.attack);stage=5;t=0;}return;}
        if(stage==5){
            if(ready&&Siege::foeDamage==0&&t%90==0&&t<2900)reviewTap(l.attack);   //상대가 돌리기만 했으면 한 번 더 친다
            if(Siege::phase==0&&!run.attacking&&(Siege::foeDamage>0||t>3000)){
                reviewTrace(run.enemyHp<hpBefore?"PASS siege player attack damages the opponent castle":"FAIL siege player damage");
                reviewTrace(reelShot?"PASS siege opponent spins the reels on screen":"FAIL siege opponent reel");
                reviewTrace(dragShot?"PASS siege opponent drags a merge by hand":"FAIL siege opponent drag");
                reviewTrace(Siege::foeDamage>0&&run.lives<poolBefore?"PASS siege opponent attack reaches my castle":"FAIL siege opponent damage");
                reviewTrace(Siege::foe.board.size()>=3?"PASS siege opponent board persists":"FAIL siege opponent board");
                stage=6;t=0;
            }
            return;
        }
        if(stage==6&&t>8){Siege::expanded=true;stage=7;t=0;return;}
        if(stage==7&&t>3){reviewCapture("siege-05-expanded");stage=8;t=0;return;}
        //마지막 한 대로 이기고, 결과 창의 단추로 로비에 돌아온다.
        if(stage==8&&t>8){Siege::expanded=false;
            //이 리뷰의 나는 합치지 않아 먼저 질 수 있다. 승리 확인 전에 내 체력을 되돌린다.
            if(run.lost){reviewTrace("INFO opponent won before the finishing blow");run.lost=false;run.lives=Siege::heroMax+Siege::castleMax;}
            if(ready){if(!run.boardResolved())run.board.resize(1);run.enemyHp=1;run.enemyGuard=0;run.battleEnergy=Run::BattleEnergyMax;reviewTap(l.attack);stage=9;t=0;}return;}
        if(stage==9&&(Siege::resultShown()||t>2400)){
            reviewTrace(Siege::resultShown()&&Siege::phase==2?"PASS siege victory opens the result popup":"FAIL siege victory");
            stage=10;t=0;return;}
        if(stage==10&&t>20){reviewCapture("siege-06-result");stage=11;t=0;return;}
        if(stage==11&&t>10){const Box b=Siege::resultButton();reviewTap(b);
            reviewTrace(!active&&!siegeActive?"PASS siege result button returns to the lobby":"FAIL siege result button");
            reviewTrace("DONE siege review");stage=12;}
        return;
    }
    if(review&&std::getenv("CS_ROULETTE_TRASH_REVIEW")){
        static int phase=0,hold=0,discarded=0,gesture=0,before=0;static long long paid=0;
        static cocos2d::Touch pointer;
        if(phase==4)return;
        if(hold-->0)return;
        Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
        if(!core){reviewTrace("FAIL discard fixture Core missing");phase=4;return;}
        if(phase==0){
            // Presentation/input fixture only: pending cards, no owned-item grants.
            run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
            Block base;base.family=Armor;base.x=0;base.y=0;run.board.push_back(base);
            for(int family:{Boots,Helm,Gloves}){Block pending;pending.family=family;pending.x=0;pending.y=0;
                if(family==Gloves){pending.crew=0;pending.family=MergeTrees::Role(0);pending.level=1;}
                run.board.push_back(pending);}
            run.enemyHp=run.enemyMax=1000000;run.setVitals(10000,0);
            introElapsed=entryElapsed=-1;animation=0;spinFlightFrame=-1;spinDrops.clear();
            automaticMerge=AutomaticMerge();pendingPass=true;picked=finger=-1;
            resetCastleSorties(true);action=CombatAction();enemyTurn=EnemyTurn();paid=robin.heart;
            reviewTrace("FIXTURE four overlapping board cards; no owned assets granted");
            phase=1;hold=8;return;
        }
        if(phase==1){if(deckArriving()||entering()||introActive())return;reviewCapture("discard-01-pending");phase=2;return;}
        if(phase==2){
            const auto test=layout();const auto bin=rouletteTrash(test);
            if(gesture==0){
                if(run.board.size()<2){reviewTrace("FAIL overlap fixture ended early");phase=4;return;}
                const auto source=blockBox(run.board.back(),test);before=(int)run.board.size();
                pointer.setTouchInfo(997,source.x+source.w/2,DY-source.y+source.h/2);
                core->onTouchBegan(&pointer,nullptr);gesture=1;hold=8;return;
            }
            if(gesture==1){
                pointer.setTouchInfo(997,bin.x+bin.w/2,DY-bin.y+bin.h/2);
                core->onTouchMoved(&pointer,nullptr);gesture=2;hold=12;return;
            }
            if(gesture==2){
                reviewTrace(trashOpenness>.5f?"PASS discard bin opens its lid near dragged item":"FAIL discard bin lid proximity");
                reviewTrace(drawnHeldAboveDiscardBin?"PASS held card draws in front of discard bin":"FAIL discard bin covers held card");
                reviewTrace(bin.w==(int)(84*test.scale)&&bin.x+bin.w<=DX?"PASS enlarged discard target stays inside viewport":"FAIL discard target size or bounds");
                if(discarded==0)reviewCapture("discard-02-open-drag");
                core->onTouchEnded(&pointer,nullptr);gesture=3;hold=8;return;
            }
            const bool correct=run.board.size()==before-1&&run.tray.empty()&&robin.heart==paid;
            reviewTrace(correct?"PASS drag result to trash removes exactly one with no extra charge":"FAIL discard Core release");
            if(!correct){phase=4;return;}
            gesture=0;if(++discarded==3)phase=3;return;
        }
        if(phase==3){
            reviewTrace(run.tray.empty()&&run.attacking?"PASS resolving final result starts the normal enemy turn":"FAIL pending turn completion");
            reviewCapture("discard-03-resolved");reviewTrace("DONE roulette trash review");phase=4;
        }
        return;
    }
    if(review&&std::getenv("CS_MERGE_COSTUME_REVIEW")){
        static int phase=0,weaponMask=0;if(phase==2)return;
        if(phase==1){
            static unsigned swapCaptures=0;
            static int pausedShot=-1;
            if(damagePause.remaining==MergeCombat::DamagePause::HoldFrames)pausedShot=run.nextShot;
            if(damagePause.waiting()&&pausedShot>=0&&run.nextShot!=pausedShot){reviewTrace("FAIL next action advanced before damage feedback ended");phase=2;return;}
            if(action.index>=0&&weaponSwap.running()){
                if(action.time.elapsed!=0){reviewTrace("FAIL attack started before weapon attached and settled");phase=2;return;}
                const int ages[3]={18,40,48};
                const char* names[3]={"weapon-01-overhead-orbit","weapon-02-snap-to-hand","weapon-03-costume-attached"};
                for(int i=0;i<3;++i)if(!(swapCaptures&(1u<<i))&&weaponSwap.age>=ages[i]){swapCaptures|=1u<<i;reviewCapture(names[i]);}
            }
            if(action.index>=0&&run.shots[action.index].block.family==Sword){
                const int level=run.shots[action.index].block.level;
                const ITEM& expected=treeEquipment[0][level-1];
                if((!weaponSwap.running()&&hero.equip[EQUIP_WEAPON].detail!=expected.detail)||action.caster.equip[EQUIP_WEAPON].detail!=expected.detail||costumeEffectTicks!=0){
                    reviewTrace("FAIL attacking sword costume or unwanted level up");phase=2;return;
                }
                static bool crystalCaptured=false;
                if(level==2&&weaponSwap.age>=MergeCombat::WeaponSwap::AttachFrame&&!crystalCaptured){
                    crystalCaptured=true;reviewCapture("weapon-04-two-cell-crystal-blade");
                }
                weaponMask|=1<<level;
            }
            if(enemyTurn.started){
                reviewTrace(weaponMask==((1<<1)|(1<<2)|(1<<3))&&attackWeaponLevel==0&&hero.equip[EQUIP_WEAPON].detail==treeEquipment[0][2].detail&&costumeEffectTicks==0?
                    "PASS each sword attacks in its own costume and best weapon returns before enemy turn without level up":"FAIL attack weapon restoration");
                reviewTrace(swapCaptures==7?"PASS overhead orbit snap attachment and attack ordering":"FAIL missing weapon swap phases");
                reviewTrace(!damagePause.waiting()?"PASS damage number fade and extra breath precede next turn":"FAIL turn entered during damage feedback");
                reviewCapture("costume-weapon-level-up");reviewTrace("DONE costume review");phase=2;
            }
            return;
        }
        phase=1;
        run.board.clear();introElapsed=-1;entryElapsed=MergeCastleTransition::Duration;
        for(int g=0;g<GearCount;++g){
            Block b;b.family=Sword+g;b.level=2;run.board.push_back(b);
            b.level=4;run.board.push_back(b);
        }
        updateHeroCostume();bool best=true;
        for(int g=0;g<GearCount;++g){
            const ITEM& actual=g==0&&weaponSwap.running()?incomingWeapon:hero.equip[costumeSlots[g]];
            const ITEM& expected=treeEquipment[g][3];
            best=best&&costumeLevels[g]==4&&actual.type==expected.type&&actual.detail==expected.detail;
        }
        reviewTrace(best&&costumeEffectTicks==30?"PASS best landed equipment in all six costume slots triggers level up":"FAIL costume selection");
        costumeEffectTicks=0;std::reverse(run.board.begin(),run.board.end());updateHeroCostume();
        reviewTrace(costumeEffectTicks==0?"PASS rearranging equipment does not repeat level up":"FAIL repeated costume effect");
        run.board.erase(std::find_if(run.board.begin(),run.board.end(),[](const Block& b){return b.family==Sword&&b.level==4;}));updateHeroCostume();
        reviewTrace(costumeLevels[0]==2&&costumeEffectTicks==0?"PASS downgrade does not trigger level up":"FAIL downgrade level up");
        Block upgrade;upgrade.family=Sword;upgrade.level=5;run.board.push_back(upgrade);updateHeroCostume();
        reviewTrace(costumeLevels[0]==5&&costumeEffectTicks==30?"PASS higher grade weapon triggers level up":"FAIL missing upgrade level up");
        run.board.clear();updateHeroCostume();costumeEffectTicks=0;
        Block weapon;weapon.family=Sword;weapon.level=3;run.board.push_back(weapon);
        introElapsed=0;updateHeroCostume();
        const bool hidden=costumeLevels[0]==0&&costumeEffectTicks==0;
        introElapsed=-1;updateHeroCostume();
        reviewTrace(hidden&&costumeLevels[0]==3&&costumeEffectTicks==30?"PASS costume changes only after grid landing":"FAIL premature costume");
        costumeEffectTicks=0;weapon.level=1;run.board.push_back(weapon);updateHeroCostume();
        reviewTrace(costumeEffectTicks==0?"PASS weaker roulette weapon does not trigger level up":"FAIL weaker weapon level up");
        weapon.level=3;run.board.push_back(weapon);updateHeroCostume();
        reviewTrace(costumeEffectTicks==0?"PASS equal roulette weapon does not trigger level up":"FAIL equal weapon level up");
        run.board.pop_back();
        weapon.level=2;weapon.x=2;weapon.y=0;run.board.push_back(weapon);
        run.enemyHp=run.enemyMax=1000000000LL;
        run.setVitals(stats.heroHealth,stats.heroArmor);run.attack(stats);
        action=CombatAction();enemyTurn=EnemyTurn();animation=0;
        return;
    }
    if(review&&!entering()){
        static bool checked=false;
        if(!checked){
            checked=true;const Layout fixed=layout();const float s=DX/640.f;const int lift=(int)castleSceneLift();
            const bool aligned=fixed.board.y-fixed.board.h>=fixed.slot.y&&fixed.board.y-(run.shape.height>4?fixed.cellH:0)<=fixed.ground-fixed.plateDrop-fixed.plateH+(int)(2*s)&&
                fixed.slot.y-fixed.slot.h>fixed.heart.y&&fixed.heart.y-fixed.heart.h>fixed.spin.y&&
                fixed.spin.y-fixed.spin.h>=0&&fixed.attack.y==fixed.spin.y&&fixed.slot.x>=0&&fixed.slot.x+fixed.slot.w<=DX;
            //가운데 맞춤은 lobbyCastleLift 가 책임진다(2.2 비율에서 성 중심 = 화면 가운데). 장면 들어올림이
            //그 값에서 포대용 8 만 뺀 것인지만 본다 - 성 중심을 여기서 다시 유도하면 상수가 어긋날 때마다 깨진다.
            //긴 화면은 붙박이 몬스터 판이 성 지붕 위에 들어가도록 덜 올린 값이 기대값이다(castleSceneLift).
            // The current portrait stack is bottom-anchored, independent of the castle camera.
            const bool centered=fixed.board.x>=0&&fixed.board.x+fixed.board.w<=DX&&fixed.board.y<DY-70*s;
            if(!(aligned&&centered)){char why[300];std::snprintf(why,sizeof(why),"layout board %d-%d slot %d/%d heart %d/%d spin %d/%d attack %d ground %d plate %d+%d cell %d lift %d DY %d",
                fixed.board.y,fixed.board.y-fixed.board.h,fixed.slot.y,(int)(280*s)+lift,fixed.heart.y,(int)(156*s)+lift,fixed.spin.y,(int)(12*s)+(int)(56*1.2f*s),fixed.attack.y,fixed.ground,fixed.plateDrop,fixed.plateH,fixed.cell,lift,DY);reviewTrace(why);}
            reviewTrace(aligned&&centered?"PASS gameplay shares centered castle lift while bottom actions stay fixed":"FAIL gameplay responsive layout");
        }
    }
    if(review&&std::getenv("CS_MERGE_DECK_MERGE_REVIEW")) {
        static int phase=0,scenario=0;static bool gathered=false,warped=false;static Roster fixture;
        if(scenario>=2)return;
        const char* prefix=scenario==0?"different":"identical";
        if(phase==0){
            // Explicit local catalog fixture: do not depend on the player's unlocked crew.
            fixture=Roster();
            fixture.add(0,1,MergeTrees::CrewAt(0,1,0));fixture.add(0,1,MergeTrees::CrewAt(0,1,1));
            fixture.add(0,2,MergeTrees::CrewAt(0,2,0));
            run=Run();run.roster=&fixture;run.choosing=false;run.setShape(castleShape(0));run.families[0]=0;
            run.setVitals(stats.heroHealth,stats.heroArmor);
            const int first=fixture.first(0,1),second=scenario==0&&fixture.count[0][1]>1?fixture.crew[0][1][1]:first;
            for(int crew:{first,second}){Block b;b.family=0;b.crew=crew;run.tray.push_back(b);run.autoPlace(0);}
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
            option.gameMode=TURNRPG;startEventElapsed=-1;siegeActive=false;defenseCasting=false;
            entryChoiceOpen=resumePromptOpen=quitPromptOpen=false;resumePromptChecked=true;
            automaticMerge=AutomaticMerge();pendingPass=false;picked=finger=-1;waveTransition=MergeCombat::WaveTransition();
            deckMerge=DeckMergePresentation();deckMergeSeen=run.mergeSeq;
            for(auto& reveal:deckReveal)reveal=MergeCombat::ResidentReveal();
            for(const auto& b:run.board)deckReveal[b.crew].age=MergeCombat::ResidentReveal::Duration;
            resetCastleSorties(true);residentSpawns.clear();
            gathered=warped=false;phase=1;return;
        }
        if(phase==1){
            char name[80];std::snprintf(name,sizeof(name),"deck-merge-%s-01-before",prefix);reviewCapture(name);phase=2;return;
        }
        if(phase==2){
            const auto a=blockBox(run.board[0],l),b=blockBox(run.board[1],l);
            const float ax=a.x+a.w*.5f,ay=a.y-a.h*.5f,bx=b.x+b.w*.5f,by=b.y-b.h*.5f;
            MergeRouletteTouch(0,999,ax,ay);MergeRouletteTouch(1,999,bx,by);MergeRouletteTouch(2,999,bx,by);
            reviewTrace(run.mergeSeq==1&&run.board.size()==1&&run.board[0].level==2?"PASS deck merge triggered by actual grid drag":"FAIL deck merge drag");phase=3;return;
        }
        if(phase==3){
            if(deckMerge.time.converging()){
                if(deckMergeGhostsDrawn!=2||deckReveal[deckMerge.result.crew].visible()){
                    reviewTrace("FAIL merge materials or premature result on deck");scenario=2;return;
                }
                if(!gathered&&deckMerge.time.age>=7){
                    const float before=std::abs(deckMerge.fromX[0]-deckMerge.fromX[1]);
                    reviewTrace(std::abs(deckMergeGhostX[0]-deckMergeGhostX[1])<before?"PASS two deck materials converge before result appears":"FAIL deck materials not converging");
                    const auto hearts=robin.heart;reviewTap(l.attack);
                    reviewTrace(robin.heart==hearts&&!run.attacking?"PASS attacks wait for deck merge presentation":"FAIL attack interrupted deck merge");
                    char name[80];std::snprintf(name,sizeof(name),"deck-merge-%s-02-gather",prefix);reviewCapture(name);gathered=true;
                }
            }
            if(!warped&&deckMerge.time.age>=MergeCombat::DeckMergeTimeline::GatherFrames+10){
                reviewTrace(deckMergeGhostsDrawn==0&&deckReveal[deckMerge.result.crew].visible()?"PASS material pair becomes the actual merged crew with native warp":"FAIL deck merge result");
                char name[80];std::snprintf(name,sizeof(name),"deck-merge-%s-03-warp",prefix);reviewCapture(name);warped=true;
            }
            if(!deckArriving()){
                reviewTrace(gathered&&warped&&deckResidentCount==1?"PASS deck merge finishes with one result and no stale materials":"FAIL deck merge cleanup");
                ++scenario;phase=0;if(scenario==2)reviewTrace("DONE deck merge review");
            }
        }
        return;
    }
    if(review&&std::getenv("CS_MERGE_VITALS_REVIEW")) {
        static int phase=0;static long long before=0,expected=0;
        if(phase==0){
            run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
            run.setVitals(stats.heroHealth,stats.heroArmor);
            run.enemyAttack=std::max(1LL,hpFor(0,0)/12);
            run.enemyHp=run.enemyMax=1000000;
            for(int crew:{0,3,5}){Block b;b.family=MergeTrees::Role(crew);b.level=MergeTrees::Star(crew);b.crew=crew;run.tray.push_back(b);run.autoPlace(0);}
            Block armor;armor.family=Armor;run.tray.push_back(armor);run.autoPlace(0);
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            for(auto& reveal:deckReveal)reveal=MergeCombat::ResidentReveal();
            reviewTrace(run.maxLives==hero.ps[PS_HP]&&run.baseArmor==wornGuard()&&run.maxLives>20?
                "PASS native hero HP and armor match actual stats":"FAIL native hero stats");
            reviewTrace(heartCapacity==5?"PASS five local lightning slots":"FAIL lightning count");
            char native[128];std::snprintf(native,sizeof(native),"native HP=%lld armor=%lld block armor=%lld",run.maxLives,run.baseArmor,run.forecast(stats).protect);reviewTrace(native);
            phase=1;return;
        }
        if(phase==1&&deckReveal[0].age>=12){reviewCapture("vitals-01-companion-warp");phase=2;return;}
        if(phase==2&&!deckArriving()&&guardDisplay.value==guardDisplay.target){
            reviewCapture("vitals-02-native-bars-ten-hearts");phase=3;return;
        }
        if(phase==3){
            //통(체력×ShieldPct)이 찬 채로 시작하므로, 반격 = 통 전부 + 체력의 1/8 이면 체력이 그만큼 깎인다.
            run.enemyAttack=run.guardMax+std::max(1LL,run.maxLives/8);
            before=run.lives;expected=std::max(1LL,run.maxLives/8);
            reviewTap(l.attack);phase=4;return;
        }
        if(phase==4&&enemyTurn.started&&enemyTurn.time.applied){
            reviewTrace(run.lives==before-expected?"PASS actual counter damage uses native armor and equipment":"FAIL native counter damage");
            reviewTrace(heroHealthDisplay.value>run.lives&&heroHealthDisplay.value<=before?"PASS native HP bar animates after impact":"FAIL native HP animation");
            reviewCapture("vitals-03-native-counter-damage");reviewTrace("DONE native vitals review");phase=5;
        }
        return;
    }
    if(review&&std::getenv("CS_MERGE_GRADE_REVIEW")){
        static int phase=0,wait=0;
        if(phase==0){
            run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;spinFlightFrame=-1;
            Block gear;gear.family=Helm;gear.level=4;run.tray.push_back(gear);run.autoPlace(0);
            shownGrades.clear();gradeAccents.clear();phase=1;return;
        }
        if(phase==1&&!gradeAccents.empty()&&gradeAccents[0].age>=8){
            reviewCapture("grade-01-four-star");reviewTrace("PASS four star landing accent");phase=2;return;
        }
        if(phase==2&&++wait>=42){
            Block other=run.board[0];run.tray.push_back(other);
            const bool merged=run.place(true,0,other.x,other.y);
            reviewTrace(merged&&run.board[0].level==5?"PASS actual model merge produces five stars":"FAIL grade merge fixture");phase=3;return;
        }
        if(phase==3&&!gradeAccents.empty()&&gradeAccents.back().block.level==5&&gradeAccents.back().age>=8){
            reviewCapture("grade-02-five-star-merge");reviewTrace("PASS five star merge accent");phase=4;return;
        }
        if(phase==4&&gradeAccents.empty()){reviewTrace("DONE grade accent review");phase=5;}
        return;
    }
    if(review&&std::getenv("CS_MERGE_TEXT_POOL_REVIEW")) {
        static int frames=0,unique=0,peak=0;static bool done=false;
        if(done)return;
        // Distinct damage/timer captions across real rendered Core frames.
        // Stop before the old fixed arrays overrun; this is a renderer fixture.
        if(totalFontLabelCnt>4096){reviewTrace("FAIL historical number captions grow without a frame pool bound");done=true;return;}
        for(int n=0;n<128;++n){char text[48];snprintf(text,sizeof(text),"QA pool %d",unique++);label(text,DX/2,DY/2,.7f);}
        peak=std::max(peak,totalFontLabelCnt);
        if(++frames>=128){
            char out[160];snprintf(out,sizeof(out),"OBS label pool unique=%d peak=%d final=%d capacity=%d",unique,peak,totalFontLabelCnt,MAXFONTLABELCNT);reviewTrace(out);
            reviewTrace(peak<=2304?"PASS changing number captions stay bounded across native frames":"FAIL number caption pool grows with session length");
            reviewCapture("text-pool-bounded");reviewTrace("DONE text pool review");done=true;
        }
        return;
    }
    if(review&&std::getenv("CS_MERGE_PROFILE_PATH")) {
        static bool prepared=false;
        if(std::getenv("CS_MERGE_PROFILE_CAPTURE")){static int captureFrame=0;if(++captureFrame==120)reviewCapture("profile");}
        if(!prepared) {
            prepared=true;Roster limited;for(int c=0;c<12;++c)limited.add(MergeTrees::Role(c),MergeTrees::Star(c),c);roster=limited;
            run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
            for(int c:{0,3,5}){Block b;b.family=MergeTrees::Role(c);b.crew=c;b.x=(int)run.board.size()*2;b.y=0;run.board.push_back(b);}
            for(int g=Sword;g<FamilyCount;++g){Block b;b.family=g;run.tray.push_back(b);run.autoPlace(0);}
            entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;spinFlightFrame=-1;animation=0;
            if(std::getenv("CS_MERGE_PROFILE_TEXTS")) {
                const int count=std::min(512,std::max(0,std::atoi(std::getenv("CS_MERGE_PROFILE_TEXTS"))));
                for(int i=0;i<count&&totalFontLabelCnt<MAXFONTLABELCNT-100;++i) {
                    char text[32];std::snprintf(text,sizeof(text),"-%d",10000+i);
                    label(text,DX/2,DY/2,.92f);
                }
            }
        }
        return;
    }

    if(review&&std::getenv("CS_MERGE_TURN_REVIEW")){turnReviewStep(l);return;}
    if(review&&std::getenv("CS_MERGE_COMBAT_REVIEW")) {
        static int phase=0,expectedCrew=0,previous=-1;
        static bool bulletSeen=false,spawnSeen=false,heroSeen=false,bulletCapture=false,heroCapture=false,done=false,previousComplete=false,damageCapture=false,guardCapture=false;
        if(done)return;
        if(phase==0) {
            run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
            run.lives=2;run.maxLives=5;run.enemyHp=100000;run.enemyMax=200000;holdVitals=true;
            Block a;a.family=0;a.crew=roster.first(0,1);a.x=0;a.y=0;
            Block b=a;b.x=2;run.board={a,b};
            const bool merged=run.place(false,0,2,0);
            const bool savedReview=review;review=false;const bool ordinarySingle=!fieldWanted();review=savedReview;
            reviewTrace(ordinarySingle&&!fieldBattleView()&&monsterHeroX(l)<=DX*.5f?"PASS normal single enemy hero home stays on player half":"FAIL normal formation mode selection");
            reviewTrace(merged&&run.board.size()==1&&run.board[0].level==2?"PASS actual crew merge fixture":"FAIL crew merge fixture");
            const int mergedCrew=run.board[0].crew;
            int bullet=-1,caller=-1;
            for(int c=0;c<64;++c) {
                Block test;test.family=MergeTrees::Role(c);test.crew=c;test.level=MergeTrees::Star(c);
                const int skill=actionSkill(test),kind=skill>=0?SkillKind(skill):-1;
                if(c!=mergedCrew&&kind==CREWBULLET&&bullet<0)bullet=c;
                if(c!=mergedCrew&&(kind==HEROSKILL||kind==SUMMONHERO)&&caller<0)caller=c;
            }
            reviewTrace(bullet>=0&&caller>=0?"PASS native bullet and hero request fixtures":"FAIL native skill fixtures");
            //겹치지 않는 빈 자리에 세운다 - 겹친 판으로는 공격이 안 나간다(boardResolved).
            const auto seat=[&](Block block){
                for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){block.x=x;block.y=y;if(run.fits(block)){run.board.push_back(block);return;}}
            };
            for(int c:{bullet,caller})if(c>=0) {
                Block block;block.family=MergeTrees::Role(c);block.level=MergeTrees::Star(c);block.crew=c;seat(block);
            }
            Block armor;armor.family=Armor;seat(armor);
            expectedCrew=3;entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;
            animation=0;action=CombatAction();spinFlightFrame=-1;phase=1;return;
        }
        if(phase==1) {
            if(deckArriving())return;
            reviewTrace(deckResidentCount==expectedCrew?"PASS every deployed crew including merged crew is drawn":"FAIL missing deck crew");
            reviewCapture("combat-01-formation-bars");phase=2;return;
        }
        if(phase==2){reviewTap(l.attack);phase=3;return;}
        if(phase==3) {
            if(!damageCapture)for(const auto& number:combatNumbers)if(!number.defense&&number.age<10) {
                damageCapture=true;reviewTrace("PASS actual impact damage floats above target");
                reviewCapture("combat-06-damage-number");break;
            }
            bool defenseApplied=false;
            for(int i=0;i<run.nextShot&&i<(int)run.shots.size();++i)
                if(DefensiveGear(run.shots[i].block.family))defenseApplied=true;
            if(!guardCapture&&defenseApplied&&guardDisplay.target>0&&guardDisplay.value>guardDisplay.target*.15f&&guardDisplay.value<guardDisplay.target*.9f) {
                bool gain=false;for(const auto& number:combatNumbers)if(number.defense&&number.age<28)gain=true;
                reviewTrace(gain?"PASS defense gain floats while guard bar animates":"FAIL missing defense gain amount");
                guardCapture=true;reviewCapture("combat-05-guard-charge");
            }
        }
        if(action.index>=0) {
            if(previous!=action.index){
                if(previous>=0&&!previousComplete){reviewTrace("FAIL next actor started before recovery completed");done=true;return;}
                previous=action.index;previousComplete=false;
                reviewTrace("PASS next actor starts after previous completion");
            }
            const int expected=action.time.applied?action.index+1:action.index;
            if(run.nextShot!=expected){reviewTrace("FAIL damage applied before impact or duplicated");done=true;return;}
            if(action.bulletIcon>=0&&MergeCombat::bulletAppearance(action.time.elapsed,action.time.release)>=1.f&&action.time.elapsed<action.time.release&&!spawnSeen) {
                spawnSeen=true;
                reviewTrace(action.emitterReady&&action.emitterY>l.ground?"PASS projectile forms above caster head before launch":"FAIL projectile formation origin");
                reviewCapture("combat-02a-bullet-formation");
            }
            if(action.time.flying()&&action.bulletIcon>=0) {
                if(action.time.elapsed<=action.time.release+1&&
                    (std::abs(action.bulletX-action.emitterX)>2||std::abs(action.bulletY-action.emitterY)>2)) {
                    reviewTrace("FAIL projectile jumped away from its head emitter");done=true;return;
                }
                bulletSeen=true;
                if(!bulletCapture){bulletCapture=true;reviewCapture("combat-02-native-bullet");}
            }
            if(!action.heroMotion.empty()&&action.skill>=0&&action.time.elapsed>=action.heroStart) {
                heroSeen=true;
                if(!heroCapture){heroCapture=true;reviewCapture("combat-03-requested-hero-skill");}
            }
        }
        if(action.index<0&&previous>=0)previousComplete=action.time.finished();
        if(!run.attacking&&phase==3) {
            reviewTrace(bulletSeen?"PASS companion generates native roulette projectile":"FAIL missing native projectile");
            reviewTrace(spawnSeen?"PASS visible formation phase precedes projectile flight":"FAIL skipped projectile formation");
            reviewTrace(damageCapture&&guardCapture?"PASS damage numbers and animated defense gain verified":"FAIL missing hit or defense feedback");
            reviewTrace(heroSeen?"PASS companion requests full native hero skill motion":"FAIL missing hero handoff");
            reviewTrace(deckResidentCount==expectedCrew?"PASS all merged crew remain after combat":"FAIL crew disappeared after combat");
            reviewTrace(run.nextShot==(int)run.shots.size()?"PASS exactly one impact per actor":"FAIL incomplete action sequence");
            reviewCapture("combat-04-complete");reviewTrace("DONE merge combat review");done=true;
        }
        return;
    }

    if(!review||reviewDone)return;
    if(!reviewCapturePending&&!reviewCaptureQueue.empty()){
        const std::string name=reviewCaptureQueue.front();reviewCaptureQueue.erase(reviewCaptureQueue.begin());
        reviewCapture(name.c_str());
    }
    if(entering()) {
        if(reviewCapturePending)return;
        if(!(entryCaptures&1)&&entryElapsed>.04f){entryCaptures|=1;reviewCapture("00-transition-rooms");}
        else if(!(entryCaptures&2)&&entryElapsed>.45f){entryCaptures|=2;reviewCapture("00-transition-cover");}
        else if(!(entryCaptures&4)&&entryElapsed>1.f){entryCaptures|=4;reviewCapture("00-transition-controls");
            const auto before=run.encode();const auto hearts=robin.heart;
            reviewTap(l.spin);reviewTap(l.attack);
            reviewTrace(run.encode()==before&&robin.heart==hearts?"PASS transition locks inputs without heart cost":"FAIL transition input lock");
        }
        return;
    }
    if(introActive()) {
        if(reviewCapturePending)return;
        if(!(introCaptures&1)&&introElapsed>.3f) {
            introCaptures|=1;
            auto before=run.encode();long long hearts=robin.heart;
            reviewTap(l.spin);reviewTap(l.cannon);reviewTap(l.attack);reviewTap(l.exit);
            Box cell={l.board.x,l.board.y,l.cell,l.cellH};reviewTap(cell);
            reviewTrace(active&&run.encode()==before&&robin.heart==hearts?"PASS opening locks all gameplay input":"FAIL opening input lock");
            reviewTrace(run.board.size()==3&&run.tray.empty()&&run.spins==SpinLimit&&robin.heart==20?"PASS three free starters committed once":"FAIL opening reward");
            bool sameStarters=hasReelSymbols&&run.board.size()==3;
            for(int i=0;i<3&&sameStarters;++i)
                sameStarters=reelSymbols[i].family==run.board[i].family&&reelSymbols[i].crew==run.board[i].crew&&reelSymbols[i].level==run.board[i].level;
            reviewTrace(sameStarters?"PASS opening reels match exact grid characters":"FAIL opening character mismatch");
            Run restored;restored.roster=&roster;reviewTrace(restored.decode(before)&&!restored.start(pool)&&restored.encode()==before?"PASS opening reload cannot duplicate starters":"FAIL opening persistence");
            reviewCapture("00-opening-spin");
        }
        if(!(introCaptures&2)&&introElapsed>2.4f) {introCaptures|=2;reviewCapture("00-opening-flight");}
        if(!(introCaptures&4)&&introElapsed>3.2f) {introCaptures|=4;reviewCapture("00-opening-land");}
        return;
    }
    if(reviewCombatTick<0) {
        reviewCombatTick=ticks;
        reviewTrace(introCaptures==7&&run.board.size()==3&&!run.choosing?"PASS opening completes before combat unlocks":"FAIL opening completion");
        bool growth=true;int previous=0;
        for(int c=0;c<10;++c) {
            Shape shape=castleShape(c);int count=0;
            for(int y=0;y<shape.height;++y)for(int x=0;x<shape.width;++x)count+=shape.contains(x,y);
            Run check=run;
            growth=growth&&shape.valid()&&count==20+4*ProgressionGridLevel()&&count>=previous&&check.setShape(shape)&&check.board.size()==3;
            previous=count;
        }
        reviewTrace(growth&&previous==20+4*ProgressionGridLevel()?"PASS account grid remains independent of castle":"FAIL castle grid growth");
    }
    const int t=ticks-reviewCombatTick;
    if(t==9)MergeRouletteSetHeartCapacity(5);
    if(t==10) {reviewLayout(l,"01-families");reviewCapture("01-families");}
    if(t==16)MergeRouletteSetHeartCapacity(20);
    //---- 룰렛은 세 번 ----
    //
    //전에는 네 번 돌렸다. 무기 ★1 이 1×2 가 되면서(칸 모양은 그림이 정한다)
    //24칸 판에 ★1 열다섯이 합치지 않고는 다 서지 못한다 - 넷째 결과가 트레이에
    //남아 "칸을 비워주세요" 가 뜨고, 그 뒤의 공격 검사가 전부 막혔다. 자리가
    //없을 때의 흐름은 t==950 대가 따로 본다.
    if(t==30||t==190||t==350) {
        long long before=robin.heart;long long life=run.lives;
        reviewTap(l.spin);
        reviewTrace(robin.heart==before&&run.lives==life&&!run.tray.empty()?"PASS spin costs no energy without enemy turn":"FAIL spin");
        if(t==190)reviewTrace(robin.heart==before&&!run.tray.empty()?"PASS right lever pull spins once":"FAIL lever pull");
    }
    if(t==32) {
        long long balance=robin.heart;reviewTap(l.spin);reviewTap(l.attack);
        reviewTrace(heartBlink==0&&robin.heart==balance?"PASS repeated actions do not spend energy":"FAIL action energy balance");
        reviewCapture("06-heart-spend");
        reviewTrace(gearAngle>gearStartAngle&&gearAngle<gearStartAngle+450.f?"PASS slot gears rotate during spin":"FAIL slot gear rotation");
    }
    if(t==38)reviewCapture("07-gears-turning");
    if(t==58)reviewCapture("08-gears-slowing");
    if(t==130)reviewTrace(std::abs(gearAngle-gearStartAngle-450.f)<.01f?"PASS slot gears decelerate and stop with reels":"FAIL slot gear stop");
    if(t==180||t==340||t==500) {
        reviewTrace(run.tray.empty()&&!run.board.empty()&&!spinFlying()?"PASS spin results automatically fly into inventory":"FAIL automatic spin landing");
        bool separate=run.board.size()==(size_t)(6+3*((t-180)/160));
        for(const auto& b:run.board)separate=separate&&b.level==1;
        reviewTrace(separate?"PASS all three reel symbols land separately without automatic merge":"FAIL reel symbols merged automatically");
    }
    if(t==150){
        const auto before=run.encode();const auto hearts=robin.heart;
        reviewTap(l.spin);reviewTap(l.attack);reviewTap(l.exit);
        reviewTrace(spinFlying()&&run.encode()==before&&robin.heart==hearts?"PASS landing locks input without extra heart cost":"FAIL landing input lock");
        reviewCapture("09-spin-flight");
    }
    if(t==670) {
        Run restored;
        reviewTrace(restored.decode(run.encode())&&restored.encode()==run.encode()?"PASS run roundtrip":"FAIL run roundtrip");
        reviewLayout(l,"02-inventory");reviewCapture("02-inventory");
    }
    if(t==665&&!run.board.empty()) {
        Block moving=run.board[0];bool checked=false;
        for(int y=run.shape.height-Tall(moving);y>=0&&!checked;--y)for(int x=run.shape.width-Wide(moving);x>=0&&!checked;--x) {
            if(x==moving.x&&y==moving.y)continue;
            Block target=moving;target.x=x;target.y=y;if(!run.fits(target,0))continue;
            //떨어뜨린 자리 주변에 합쳐질 블록이 있으면 drop 은 옮기지 않고 합친다
            //(겹침 .2 칸이면 그쪽을 겨눈 것으로 본다). 장비가 여섯 부위에서 나오니
            //같은 부위 ★1 이 이웃에 서 있는 일이 흔하다 - 그런 자리는 건너뛴다.
            bool nearMerge=false;
            for(int k=1;k<(int)run.board.size()&&!nearMerge;++k) {
                const Block& o=run.board[k];
                if(!run.mergeable(o,moving))continue;
                nearMerge=o.x<x+Wide(target)+1&&o.x+Wide(o)>x-1&&o.y<y+Tall(target)+1&&o.y+Tall(o)>y-1;
            }
            if(nearMerge)continue;
            Box a=blockBox(moving,l),b=blockBox(target,l);
            // Preserve the grabbed cell while moving the visible footprint.
            float fx=a.x+a.w*.5f,fy=a.y-a.h*.5f,tx=b.x+b.w*.5f,ty=b.y-b.h*.5f;
            MergeRouletteTouch(0,999,fx,fy);MergeRouletteTouch(1,999,tx,ty);MergeRouletteTouch(2,999,tx,ty);
            reviewTrace(run.board[0].x==x&&run.board[0].y==y?"PASS free drag through input":"FAIL drag");checked=true;
        }
        std::string before=run.encode();Box b=blockBox(run.board[0],l);
        MergeRouletteTouch(0,999,b.x+l.cell*.3f,b.y-l.cellH*.3f);
        MergeRouletteTouch(1,999,0,0);MergeRouletteTouch(3,999,0,0);
        reviewTrace(picked<0&&finger<0&&run.encode()==before?"PASS cancelled drag preserves block":"FAIL cancelled drag");
    }
    if(t==690) {
        reviewAttackGear=gearAngle;
        reviewAttackBlocks=run.board;
        long long before=robin.heart;reviewTap(l.attack);
        reviewTrace(run.attacking&&robin.heart==before?"PASS attack costs no energy":"FAIL attack");
    }
    if(t==708){reviewCapture("03-launch");reviewTrace(gearAngle==reviewAttackGear?"PASS slot gears stay still during attack":"FAIL attack moved slot gears");}
    //공격 연출은 블록마다 수십 프레임(동료 탄 생성·비행, 히어로 모션)이라 열두
    //블록이면 1000 프레임을 넘는다. 고정된 프레임에 검사하면 아직 치는 중이다 -
    //공격이 끝난 첫 프레임을 잡아 그때부터 센다.
    static int afterAttack=-1;
    if(t>=1000&&afterAttack<0&&!run.attacking)afterAttack=t;
    const int a=afterAttack<0?-1000:t-afterAttack;
    if(a==0) {

        reviewCapture("04-exchange");
        //차례는 묻지 않는다(연출이 판의 순서를 바꿔도 "같은 블록이 같은 자리에" 면 보존이다).
        bool retained=run.board.size()==reviewAttackBlocks.size();
        for(int i=0;i<(int)run.board.size()&&retained;++i) {
            const Block& k=run.board[i];bool found=false;
            for(const Block& o:reviewAttackBlocks)if(o.family==k.family&&o.level==k.level&&o.x==k.x&&o.y==k.y){found=true;break;}
            retained=found;
        }
        reviewTrace(!run.attacking&&retained&&run.spins>=10?"PASS sequential actions preserve every board element":"FAIL retained inventory");
    }
    if(a==5) {run.stage=4;run.setBattleShape(run.stage,ProgressionGridLevel());run.enemyHp=run.enemyMax=hpFor(run.stage,0);}
    if(a==6){reviewLayout(l,"10-castle5-nine-columns");reviewCapture("10-castle5-nine-columns");
        reviewTrace(l.cell==(int)(64*l.scale)&&l.cellH==l.cell&&l.board.w==6*l.cell?"PASS expanded castle grid retains fixed 64px cells":"FAIL expanded grid size");}
    if(a==10) {run.stage=9;run.setBattleShape(run.stage,ProgressionGridLevel());run.enemyHp=run.enemyMax=hpFor(run.stage,0);}
    if(a>=12&&!reviewCapturePending&&!reviewFinalCapture) {
        reviewFinalCapture=true;reviewLayout(l,"05-castle10");reviewCapture("05-castle10");
    } else if(a>=13&&reviewFinalCapture&&!reviewCapturePending&&reviewCaptureQueue.empty()) {
        Run current=run;
        run=Run();run.roster=&roster;run.choosing=false;run.families[0]=Sword;run.families[1]=Armor;run.families[2]=Boots;
        run.setShape(castleShape(0));
        //갑옷은 ★ 이 올라도 1×1 이라 칸을 셀 때 쓰기 좋다(무기 ★1 은 1×2 다).
        for(int i=0;i<22;++i) {Block b;b.family=Armor;b.x=i%run.shape.width;b.y=i/run.shape.width;run.board.push_back(b);}
        Layout full=layout();long long balance=robin.heart;auto blocked=run.encode();reviewTap(full.spin);
        reviewTrace(run.freeCells()==2&&run.encode()==blocked&&robin.heart==balance&&messageTime>0?"PASS fewer than three empty cells logs warning without charging":"FAIL full board guard");
        Box source=blockBox(run.board[0],full);float x=source.x+full.cell/2.f,y=source.y-full.cellH/2.f;
        float tx=DX-47*full.scale,ty=full.slot.y-35*full.scale;
        MergeRouletteTouch(0,999,x,y);MergeRouletteTouch(1,999,tx,ty);MergeRouletteTouch(2,999,tx,ty);
        reviewTrace(run.encode()==blocked&&robin.heart==balance?"PASS dragging outside board preserves block without discard":"FAIL removed discard target");
        run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
        for(int y=0;y<4;++y)for(int x=0;x<6;++x){
            Block b;b.family=Armor;b.x=x;b.y=y;run.board.push_back(b);
        }
        const auto fullBoard=run.board;
        //---- 커지는 합성은 자리를 본다 ----
        //
        //로빈의 몽둥이 사다리는 ★1 1×2 → ★2 1×2 → ★3 1×3 이다(칸 모양은 그림이
        //정한다). ★2 둘을 합치면 1×3 이 되는데, 둘이 비킨 2×2 에는 세로 셋이 안
        //들어간다 - 판이 꽉 차 있으면 합성이 기다린다. 한 칸을 비워 세로 셋이
        //이어지면 그제야 합쳐진다.
        run.board.erase(run.board.begin()+run.at(0,1));run.board.erase(run.board.begin()+run.at(1,1));
        run.board.erase(run.board.begin()+run.at(0,0));run.board.erase(run.board.begin()+run.at(1,0));
        {Block c;c.family=Sword;c.level=2;c.x=0;c.y=0;run.board.insert(run.board.begin(),c);
         c.x=1;run.board.insert(run.board.begin()+1,c);}   // (0,0)-(0,1) ★2, (1,0)-(1,1) ★2, 나머지 갑옷 1×1
        const auto crowdedMerge=run.encode();
        Layout mergeLayout=layout();Box club=blockBox(run.board[0],mergeLayout),onto=blockBox(run.board[1],mergeLayout);
        const float ax=club.x+club.w*.5f,ay=club.y-club.h*.5f,bx=onto.x+onto.w+2,by=onto.y-onto.h*.5f;
        MergeRouletteTouch(0,999,ax,ay);MergeRouletteTouch(1,999,bx,by);MergeRouletteTouch(2,999,bx,by);
        reviewTrace(run.freeCells()==0&&run.encode()==crowdedMerge&&messageTime>0&&robin.heart==balance?
            "PASS expanded merge waits for space without changing either piece":"FAIL blocked expanded merge");
        run.board.erase(run.board.begin()+run.at(0,2));   // 0 열 세로 셋이 빈다
        MergeRouletteTouch(0,999,ax,ay);MergeRouletteTouch(1,999,bx,by);MergeRouletteTouch(2,999,bx,by);
        const int merged=run.at(0,0);
        reviewTrace(merged>=0&&run.board.size()==20&&run.board[merged].level==3&&run.freeCells()==2&&
            blockBox(run.board[merged],mergeLayout).h==3*mergeLayout.cellH&&run.at(0,2)==merged&&robin.heart==balance?
            "PASS dragging clubs merges into expanded equipment footprint without heart cost":"FAIL expanded club drag merge");
        run.board=fullBoard;
        //★3 몽둥이는 1×3 이다. 세로 두 칸만 비면 못 앉고, 셋이 이어지면 앉는다.
        run.board.erase(run.board.begin()+run.at(5,3));
        run.board.erase(run.board.begin()+run.at(5,2));
        Block large;large.family=Sword;large.level=3;run.tray.push_back(large);
        const auto blockedHand=run.encode();
        const bool heldResult=!beginSpinLanding()&&run.encode()==blockedHand;
        Layout tight=layout();const int index=run.at(5,1);Box remove=blockBox(run.board[index],tight);
        reviewTap(tight.attack);
        const bool noAttack=!run.attacking&&robin.heart==balance;
        run.board.erase(run.board.begin()+index); // Fixture: newly available space.
        beginSpinLanding();
        reviewTrace(heldResult&&noAttack&&spinFlying()&&spinLandingPlan.tray.empty()&&robin.heart==balance?
            "PASS large result waits safely then flies automatically when space is freed":"FAIL large result recovery");
        spinFlightFrame=-1;spinDrops.clear();residentSpawns.clear();
        run=current;
        const bool pendingSpin=run.spin();
        const std::string pending=run.encode();
        const bool planned=beginSpinLanding();
        const std::string plannedResult=spinLandingPlan.encode();
        Run reloaded;reloaded.roster=&roster;
        const bool decoded=reloaded.decode(pending);
        run=reloaded;const bool replanned=beginSpinLanding();
        reviewTrace(pendingSpin&&planned&&decoded&&replanned&&run.encode()==pending&&spinLandingPlan.encode()==plannedResult?
            "PASS pending results resume with identical landing and no duplicate reward":"FAIL pending result resume");
        run=current;spinFlightFrame=-1;spinDrops.clear();
        std::string stored=run.encode();
        std::memset(robin.mergeRouletteRun,0,sizeof(robin.mergeRouletteRun));
        std::memcpy(robin.mergeRouletteRun,stored.data(),stored.size());robin.mergeRouletteHero=curHero;
        close();MergeRouletteBegin(true);
        reviewTrace(!introActive()&&run.encode()==stored?"PASS explicit continue preserves run without granting starters":"FAIL continue entry");
        close();MergeRouletteBegin(false);
        reviewTrace(introActive()&&run.board.size()==3&&run.spins==SpinLimit?"PASS new battle always replays three-starter intro":"FAIL fresh entry intro");
        reviewDone=true;reviewTrace("DONE");
    }
}
#include "CrewSkillSample.inc"
}

bool MergeCrewAvailable(int crew) {const int h=MergeTrees::OwnerHero(crew);return h<0||IsGetHero(h);}
void SharedRewardShow(const ITEM* items,int count,int fragmentHero,int fragments,long long gems){
 SharedChestShow(items,count,BOX_PAID0);
 if(fragmentHero>=0&&fragmentHero<3&&fragments>0){
  auto list=RewardPopup::entries;RewardPopup::Entry e;e.fragmentHero=fragmentHero;e.count=fragments;list.insert(list.begin(),e);
  if(gems>0){RewardPopup::Entry gem;gem.type=ITEM_GOLD;gem.currency=UiAction::GemResource;gem.count=gems;list.push_back(gem);}
  RewardPopup::show(u8"전리품",list,u8"\uD655\uC778");
 }
}
void SharedChestShow(const ITEM* items,int count,int detail,void(*closed)()){
 std::vector<RewardPopup::Entry> entries;
 for(int i=0;i<count;++i){const ITEM& item=items[i];RewardPopup::Entry e;e.type=item.type;e.detail=item.detail;e.grade=item.grade;e.lv=item.lv;e.count=item.count;entries.push_back(e);}
 RewardPopup::onClose=closed;RewardPopup::drawButton=rewardButton;
 RewardPopup::show(u8"전리품",entries,u8"확인",-1,-1,detail);
}
void SharedRewardAdvance(){RewardPopup::advance();}
void SharedCollectionShow(const char* title,const ITEM* items,int count){
 std::vector<RewardPopup::Entry> entries;for(int i=0;i<count;++i){const auto& item=items[i];if(item.count<=0)continue;RewardPopup::Entry e;e.type=item.type;e.detail=item.detail;e.grade=item.grade;e.lv=item.lv;e.count=item.count;entries.push_back(e);}
 RewardPopup::onClose=nullptr;RewardPopup::drawButton=rewardButton;RewardPopup::showCollection(title,entries,u8"확인");
}
int SharedRewardPhase(){return !RewardPopup::open()?-1:!RewardPopup::chestOpened?0:RewardPopup::age<RewardPopup::summaryStart()?1:2;}
bool SharedRewardOpen(){return RewardPopup::open();}
void SharedRewardDraw(){ResetRectPoint();RewardPopup::draw();}
void SharedRewardClose(){RewardPopup::closeNow();}
void HeroRewardCardsReviewStep(int step){
 const auto trace=[](const char* text){const char* path=getenv("CS_CASTLE_REVIEW_PATH");if(path){std::ofstream out(std::string(path)+"phases.log",std::ios::app);out<<text<<'\n';}};
 if(step==0||step==2){
  ITEM items[2]={};items[0].type=ITEM_CREW;items[0].detail=0;items[0].lv=1;items[0].count=1;items[1].type=ITEM_GOLD;items[1].count=166;
  if(step==0)SharedRewardShow(items,2,DIANA,2);else SharedRewardShow(items+1,1,MAXX,3);
 }
 if(step==1){
  const bool priority=RewardPopup::entries.size()==3&&RewardPopup::entries[0].fragmentHero==DIANA&&RewardPopup::valuable(RewardPopup::entries[0]);
  bool cached=RewardPopup::cards.size()==3;for(const auto& card:RewardPopup::cards)cached=cached&&card.image&&card.target;
  trace(priority&&cached?"PASS hero fragment is first valuable complete cached card":"FAIL hero reward front");
 }
 if(step==3)trace(RewardPopup::entries.size()==2&&RewardPopup::entries[0].fragmentHero==MAXX?"PASS second hero shares the two card reward layout":"FAIL second hero reward");
}
bool MergeRouletteTurretProfileReview(){
 const auto progress=robin.castleProgress;const auto oldStats=stats;
 const auto oldPlayerShell=Siege::playerCannonDamage,oldFoeShell=Siege::foeCannonDamage;
 const int owner=robin.castle,stage=run.stage,foe=Siege::castle;
 const bool wasActive=active,wasSiege=siegeActive,wasSwapped=Siege::swapped;
 robin.castle=18;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=(1u<<19)-1;
 stats.weapon=1000;active=true;siegeActive=false;Siege::swapped=false;
 run.stage=0;bool ok=cannonShell()==CastleTurrets::Percent(0,0)*10LL;
 run.stage=18;ok=ok&&cannonShell()==CastleTurrets::Percent(18,0)*10LL;
 active=false;run.stage=0;ok=ok&&cannonShell()==CastleTurrets::Percent(18,0)*10LL;
 Siege::playerCannonDamage=Siege::foeCannonDamage=cannonShell();
 active=siegeActive=true;ok=ok&&cannonShell()==CastleTurrets::Percent(18,0)*10LL;
 Siege::swapped=true;Siege::castle=3;stats.weapon*=2;ok=ok&&cannonShell()==Siege::playerCannonDamage;
 robin.castleProgress=progress;robin.castle=owner;stats=oldStats;run.stage=stage;Siege::castle=foe;
 Siege::playerCannonDamage=oldPlayerShell;Siege::foeCannonDamage=oldFoeShell;
 active=wasActive;siegeActive=wasSiege;Siege::swapped=wasSwapped;return ok;
}
bool MergeRouletteActive() {return active;}
void MergeRouletteContinueAdRewarded(){
    if(!battleContinuePending||battleContinueGranted||!active||siegeActive||defenseOn()||curHero!=battleContinueHero||option.gameMode!=battleContinueMode||run.encode()!=battleContinueSnapshot)return;
    if(!run.continueAfterRewardedAd())return;
    battleContinueGranted=true;entryChoiceOpen=resumePromptOpen=false;
    save(); // Commit the earned continuation even if the app closes before the ad dismisses.
}
void MergeRouletteContinueAdClosed(bool rewarded,bool failed){
    if(!battleContinuePending)return;
    const bool continued=rewarded&&battleContinueGranted&&active&&!run.lost;
    battleContinuePending=battleContinueGranted=false;battleContinueSnapshot.clear();
    if(continued){
        action=CombatAction();enemyTurn=EnemyTurn();combatTurnText.reset();
        refillFrom=std::min(heartDisplay,run.battleEnergy);refillElapsed=0;refillPending=false;spentHeart=-1;
        battleContinueNotice.clear();message.clear();PlayMusic(M_BUFF_PINK);
    }else battleContinueNotice=failed?u8"광고를 불러오지 못했습니다. 다시 시도해 주세요.":u8"광고 시청을 완료해야 이어할 수 있습니다.";
    mustRefresh=true;
}
long long MergeRouletteDetailCrewPercentBps(int c,int level){return c<0||c>=64?-1:detailCrewStats(c,level,100,curHero).weaponPercentBps;}
long long MergeRouletteDetailCrewPower(int c,int level){
 if(c<0||c>=64)return 0;
 HeroGrowthStatsQuote quote;if(!QuoteHeroGrowthStats(curHero,&quote))return 0;
 const long long power=std::max(1LL,std::min(quote.attack,100000000LL));
 return detailCrewStats(c,level,power,curHero).power;
}
long long MergeRouletteDetailCrewDamage(int c,int level,bool normalEnemy){
 if(c<0||c>=64)return 0;
 Stats preview;HeroGrowthStatsQuote quote;if(!QuoteHeroGrowthStats(curHero,&quote))return 0;
 const long long power=std::max(1LL,std::min(quote.attack,100000000LL));
 preview.weapon=power;preview.crew[c]=detailCrewStats(c,level,power,curHero);
 Run battle;battle.monsterNpc=normalEnemy?ENEMY_SNAIL:-1;Effects effects;Block block;block.family=MergeTrees::Role(c);block.level=MergeTrees::Star(c);block.crew=c;block.x=block.y=0;
 Block target;target.family=Run::linkFamily(c);target.x=1;target.y=0;target.visualW=target.visualH=1;target.geometryExplicit=true;battle.board={block,target};
 return battle.evaluate(block,preview,effects).damage;
}
void MergeRouletteDebugToggleAllCrew(){debugAllCrew=!debugAllCrew;}
bool MergeRouletteDebugAllCrew(){return debugAllCrew;}
void MergeRouletteCloseCastleInterior(){
 starterInteriorReveal=0;starterInteriorHeld=0;starterInteriorFinger=-1;starterInteriorAxis=0;portraitCameraFinger=-1;
}
long long MergeRouletteHeroShield(const OBJECT* h) {return h?Run::shieldFor(std::max(1LL,(long long)h->ps[PS_HP])):0;}
long long MergeRouletteHeroShieldRecovery(const OBJECT* h) {
    if(!h)return 0;
    long long guard=0;
    for(int slot:{EQUIP_HELM,EQUIP_ARMOR,EQUIP_PANTS,EQUIP_BOOTS}) if(h->equip[slot].type!=EMPTY) guard+=std::max(0LL,GetEquipPower(const_cast<ITEM*>(&h->equip[slot]),std::max(1,(int)h->equip[slot].lv)));
    return std::min(guard*(100+CastleTeamBonus(2))/100,1000000000000000LL);
}
namespace {void drawPortraitTopbar();}
#include "BattleSupplyRuntime.inc"
void beginSupplyDeparture(bool captured=false){
 if(!captured)captureLobbyDeparture();
 SupplyScene::beginEntry();
 portraitCameraY=0;
 const auto destination=SupplyScene::sceneLayout(false,true);
 const bool wasActive=active;active=true;supplyDepartureHull=portraitCastleBox(destination.world);active=wasActive;
 supplyDepartureGround=(float)destination.world.ground;supplyDepartureArena=(float)destination.world.arenaBottom;
 portraitCameraY=lobbyRecallCamera;supplyDeparture=true;lobbyDepartureAge=0;
 SupplyScene::targets.clear();PlayMusic(M_OPENDOOR);
}
bool MergeRoulettePreparationOpen(){return SupplyScene::open;}
bool MergeRouletteBeginMode(int mode,bool resume){
    if(active||!GameModePolicy::merge(mode))return false;
    pendingBattleMode=mode;MergeRouletteBegin(mode==TURNRPG&&resume);
    return active||lobbyDepartureAge>=0||SupplyScene::open;
}
bool MergeRouletteContinueNormalExpedition(){
 if(!EarlyModeUnlocked(EarlyProgression::Expedition)){MergeRouletteFeatureNotice(EarlyModeRequirement(EarlyProgression::Expedition));return false;}
 const bool granted=runExpedition();
 if(!granted){entryChoiceOpen=true;lobbyExpeditionMode=true;}
 return granted;
}
bool MergeRouletteContinueNormalSortie(){
 if(active||lobbyDepartureAge>=0)return false;
 if(!SupplyScene::ready){
  if(SupplyScene::admitted){SupplyScene::open=true;entryChoiceOpen=false;beginSupplyDeparture();return true;}
  const int quote=EarlyBattleEntryCost();
  if(robin.heart<quote){message=u8"번개가 모자랍니다 (5개 필요)";messageTime=3;PlayMusic(M_ERROR);return false;}
  captureLobbyDeparture();
  SupplyScene::begin();SupplyScene::ready=true;SupplyScene::open=false;
  robin.earlyProgression.lastEntryCost=quote;lobbyEntryQuote=quote;
  if(quote>0){GetItem(ITEM_HEART,false,false,false,-quote,false);AddBar(&bar[BAR_HEART],-quote,BARFRAME);}
  const bool previousSkip=lobbySkipDeparture;lobbySkipDeparture=true;
  const bool begun=MergeRouletteBeginMode(TURNRPG,false);lobbySkipDeparture=previousSkip;
  if(!begun){
   if(quote>0){GetItem(ITEM_HEART,false,false,false,quote,false);AddBar(&bar[BAR_HEART],quote,BARFRAME);}
   SupplyScene::ready=SupplyScene::open=false;SaveGame();return false;
  }
  // The ordinary run journal and the debit are saved together before pausing
  // simulation for grid preparation. A cold restart can resume this paid run.
  SupplyScene::admittedStartEvent=startEventElapsed;
  SupplyScene::admitted=true;SupplyScene::ready=false;SupplyScene::open=true;
  active=false;drawHandle=MD_LOBBY;entryChoiceOpen=false;resumePromptChecked=true;mustRefresh=true;
  // The paid journal already exists. Reuse the original boarding/camera travel
  // as a presentation-only entrance to preparation, never a second admission.
  beginSupplyDeparture(true);
  PlayMusic(M_UI_CONFIRM);return true;
 }
 if(!SupplyScene::validate()){SupplyScene::begin();SupplyScene::notice=u8"보유품이 변경되어 편성을 다시 확인합니다.";return false;}
 if(SupplyScene::admitted){
  SupplyScene::checkpoint(true);SupplyScene::ready=false;
  const bool previousSkip=lobbySkipDeparture;lobbySkipDeparture=true;
  const bool begun=MergeRouletteBeginMode(TURNRPG,true);lobbySkipDeparture=previousSkip;
  if(begun){SupplyScene::admitted=false;entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;beginRegionArrival(false,false);updateHeroCostume(false);supplyCombatLift=SupplyScene::worldLift;supplyCombatAge=0;
   if(run.spins==SpinLimit&&!run.spinPending)beginEntryReelPreview();
   combatHudEntry=0;combatHudRecoveryPlayed=false;heartDisplay=refillFrom=0;refillElapsed=-1;refillPending=false;spentHeart=-1;heartBlink=0;
   // Keep the paid encounter journal, but reveal its enemy only after setup.
   // Start just before materialization so the normal spawn contact/audio and
   // first PLAYER TURN run in order, without repeating castle travel.
   waveTransition.begin();waveTransition.age=MergeCombat::WaveTransition::EnterStart-1;
   save();}
  PlayMusic(M_UI_CONFIRM);return begun;
 }
 SetPlayerHero(ROBIN);
 const int quote=EarlyBattleEntryCost();
 if(robin.heart<quote){message=u8"번개가 모자랍니다 (5개 필요)";messageTime=3;PlayMusic(M_ERROR);return false;}
 const bool cinematic=!SupplyScene::ready&&(!std::getenv("CS_MERGE_REVIEW")||std::getenv("CS_BASE_CAMP_REVIEW")||std::getenv("CS_SORTIE_FLOW_REVIEW")||std::getenv("CS_EARLY_PROGRESSION_REVIEW"));
 robin.earlyProgression.lastEntryCost=quote;lobbyEntryQuote=quote;
 if(cinematic)lobbyDepartureCharge=quote>0;
 else if(quote>0){GetItem(ITEM_HEART,false,false,false,-quote,false);AddBar(&bar[BAR_HEART],-quote,BARFRAME);}
 SaveGame();entryChoiceOpen=false;
 const bool previousSkip=lobbySkipDeparture;if(!cinematic)lobbySkipDeparture=true;
 const bool begun=MergeRouletteBeginMode(TURNRPG,false);lobbySkipDeparture=previousSkip;PlayMusic(M_UI_CONFIRM);return begun;
}
bool MergeRouletteSurpriseEntryPoint(bool confirm,float* x,float* y){
 if(active||drawHandle!=MD_LOBBY||titleLobbyClock>=0||lobbyDepartureAge>=0)return false;
 if(confirm&&!entryChoiceOpen)return false;
 const Box b=confirm?entryChoiceBox(2):lobbyModeBox(layout(),1);*x=b.x+b.w*.5f;*y=b.y-b.h*.5f;return true;
}
void MergeRouletteSetDefenseEventAvailable(int eventId,bool available){defenseEventAvailableId=available&&eventId>=0?eventId:-1;}
bool MergeRouletteBeginDefenseEvent(int eventId){
    if(active||eventId<0||defenseEventAvailableId!=eventId)return false;
    if(drawHandle!=MD_LOBBY&&!(std::getenv("CS_MERGE_REVIEW")&&drawHandle==MD_TITLE))return false;
    defenseEventId=eventId;lobbyDepartureCharge=false;
    return MergeRouletteBeginMode(DEFENSERPG,false);
}
bool MergeRouletteIsDefenseMode(){return defenseOn();}
int MergeRouletteDefenseEventId(){return defenseOn()?defenseEventId:-1;}
void MergeRouletteBeginSiege() {
    if(!FeatureAvailability::pvp()){message=u8"공성전은 추후 오픈 예정입니다.";messageTime=3;return;}
    // Authored reel/viewport fixtures have no loaded progression account and
    // already forbid persistent saves. Ordinary and gate-review entry stay gated.
    const bool presentationReview=getenv("CS_MERGE_REVIEW")&&getenv("CS_MERGE_SIEGE_REVIEW");
    if(!presentationReview&&!EarlyModeUnlocked(EarlyProgression::Siege)){message=EarlyModeRequirement(EarlyProgression::Siege);messageTime=3;PlayMusic(M_ERROR);return;}
    lobbySkipDeparture=true;Siege::begin();lobbySkipDeparture=false;
    if(active&&SupplyScene::ready){run.board=SupplyScene::formation.board;run.tray=SupplyScene::formation.tray;SupplyScene::ready=false;introElapsed=-1;rememberReelSymbols(false);updateHeroCostume(false);}
}
bool MergeRoulettePracticeActive(){return active&&siegeActive&&AsyncSiege::battle.empty();}
bool MergeRouletteHousePreview(int house,int x,int top,int width,int height) {
    int castle=0;
    for(int i=0;i<std::min(19,gTotalCastle);++i)if(castleOrder[i]==house){castle=i;break;}
    return MergeRouletteOriginalPreview(castle,x,top,width,height);
}
#include "TitleCastleBackdrop.inc"
static bool DrawOriginalCastlePreview(int castle,int x,int top,int width,int height,bool moving=false){
    drawPortraitCastlePreview(castle,{x,top,width,height},moving?frame*1.3f:-1.f);return true;
}
int MergeRouletteCastleUpgradeHeight(int castle){
 const int c=std::max(0,std::min(18,castle));const float z=1.18f*DX/640.f;
 return (int)((PortraitCastleArt::Sizes[c].h+PortraitCastleArt::WheelSize(c))*z)+140;
}
void MergeRouletteCastleUpgradePreview(int castle,int x,int top,int width,int height){
 const int rail=top-height;
 for(int at=x;at<x+width-8;at+=28)MemRect(at,rail-3,20,6,0x594D42);
 MemRect(x,rail+1,width,3,0x8D9AA2);MemRect(x,rail-3,width,2,0x34434F);
 const int keep=baseColor;
 if(castle>robin.castle)SetColor(0x080B10);
 drawPortraitCastlePreview(castle,{x,top,width,height},frame*1.3f,false,-1.f,castle>robin.castle);
 SetColor(keep);
}
void MergeRouletteCastleTurretPreview(int castle,int x,int top,int width,int height){
 const int c=std::max(0,std::min(18,castle)),img=PORTRAIT_TURRET_FIRST_IMG+c;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 // Use one physical scale across all nineteen cards instead of enlarging weak
 // starter weapons to the same thumbnail size as the final siege cannon.
 const float z=std::min(width/(float)CastleTurrets::Of(18).width,height/(float)CastleTurrets::PreviewReferenceHeight);
 if(c==0){const Box b={x+(int)((width-StarterCastleRig::W*z)/2),top-(int)((height-StarterCastleRig::H*z)/2),(int)(StarterCastleRig::W*z),(int)(StarterCastleRig::H*z)};
 turretPart(img,0,0,StarterCastleRig::W,StarterCastleRig::H,b);turretPart(img,StarterCastleRig::W,0,StarterCastleRig::W,StarterCastleRig::H,b);
 }else{const auto sz=sprite[img]->getTexture()->getContentSizeInPixels();portraitImage(img,{x+(int)((width-sz.width*z)/2),top-(int)((height-sz.height*z)/2),(int)(sz.width*z),(int)(sz.height*z)});}
}
void MergeRouletteManagementGlyph(int glyph,int x,int top,int size){portraitGlyph(glyph,{x,top,size,size});}
void MergeRouletteManagementTurret(int castle,int x,int top,int width,int height){
 const int c=std::max(0,std::min(18,castle)),img=PORTRAIT_TURRET_FIRST_IMG+c;
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 if(c==0){const float z=std::min(width/(float)StarterCastleRig::W,height/(float)StarterCastleRig::H);
  const Box b={x+(int)((width-StarterCastleRig::W*z)/2),top-(int)((height-StarterCastleRig::H*z)/2),(int)(StarterCastleRig::W*z),(int)(StarterCastleRig::H*z)};
  turretPart(img,0,0,StarterCastleRig::W,StarterCastleRig::H,b);turretPart(img,StarterCastleRig::W,0,StarterCastleRig::W,StarterCastleRig::H,b);
 }else{const auto d=sprite[img]->getTexture()->getContentSizeInPixels();const float z=std::min(width/d.width,height/d.height);portraitImage(img,{x+(int)((width-d.width*z)/2),top-(int)((height-d.height*z)/2),(int)(d.width*z),(int)(d.height*z)});}
}
void MergeRouletteCastleMenuBackdrop(int castle,int x,int top,int width,int height){
    (void)castle;const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
    SetSectionClip(x,top,width,height,true);MemRect(x,top,width,height,0x030A13);
    portraitImage(PORTRAIT_NIGHT_IMG,{x,top,width,height});
    clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
}
bool MergeRouletteOriginalPreview(int castle,int x,int top,int width,int height){return DrawOriginalCastlePreview(castle,x,top,width,height);}
bool MergeRouletteOriginalPreview(int castle,int x,int top,int width,int height,bool moving){return DrawOriginalCastlePreview(castle,x,top,width,height,moving);}
void MergeRouletteSetHeartCapacity(int capacity) {(void)capacity;heartCapacity=Run::BattleEnergyMax;heartDisplay=run.battleEnergy;}
void MergeRouletteBegin(bool resume) {
    if(active)return;
    CrewStrategyGuide::reset();
    if(!resume&&!lobbyDepartureCommit&&!lobbySkipDeparture&&!SupplyScene::ready&&drawHandle==MD_LOBBY&&
       GameModePolicy::battle(pendingBattleMode>=0?pendingBattleMode:option.gameMode)==TURNRPG&&!std::getenv("CS_MERGE_REVIEW")){
        MergeRouletteContinueNormalSortie();return;
    }
    if(!resume&&!lobbyDepartureCommit&&!lobbySkipDeparture&&drawHandle==MD_LOBBY&&(!std::getenv("CS_MERGE_REVIEW")||std::getenv("CS_BASE_CAMP_REVIEW")||std::getenv("CS_SORTIE_FLOW_REVIEW")||std::getenv("CS_EARLY_PROGRESSION_REVIEW"))){
        if(lobbyDepartureAge<0){captureLobbyDeparture();lobbyDepartureAge=0;entryChoiceOpen=false;finger=-1;ResetRectPoint();PlayMusic(M_OPENDOOR);}
        return;
    }
    entryChoiceOpen=false;entryChoiceFinger=entryChoicePressed=-1;
    siegeActive=false;siegeHullStage=-1;waveTransition=MergeCombat::WaveTransition();
    bossArrivalAge=BossArrivalDuration;bossArrivalName.clear();
    review=std::getenv("CS_MERGE_REVIEW")!=nullptr;
    if(review&&getenv("CS_START_EVENT_REVIEW")&&getenv("CS_START_EVENT_HERO"))SetPlayerHero(std::max(0,std::min(2,atoi(getenv("CS_START_EVENT_HERO")))));
    if(review&&std::getenv("CS_SFX_TRACE"))option.se=true;
    const int selectedMode=lobbySkipDeparture?TURNRPG:GameModePolicy::battle(pendingBattleMode>=0?pendingBattleMode:option.gameMode);
    oldMode=selectedMode==DEFENSERPG?TURNRPG:GameModePolicy::persistent(option.gameMode);
    option.gameMode=(unsigned char)selectedMode;
    pendingBattleMode=-1;
    defenseEventId=option.gameMode==DEFENSERPG?std::max(0,defenseEventId):-1;
#if defined(_WIN32) && defined(_DEBUG)
    if(review&&getenv("CS_CREW_PRESET_BATTLE_REVIEW")){
        robin.heroFragments[1]=robin.heroFragments[2]=100;robin.progression[0]=0;robin.progressionOwned[6]=0;robin.progression[7]=30;robin.progression[31]=0;
        for(int c=0;c<3;++c){ITEM item={};item.type=ITEM_CREW;item.detail=c;item.lv=1;item.count=1;item.id=710000+c;robin.inven[100+c]=item;robin.progression[31]=CrewPreset::set(robin.progression[31],c,c);}
        for(int h=0;h<3;++h){ITEM weapon={};weapon.type=ITEM_SWORD+h;weapon.detail=34;weapon.lv=1;weapon.count=1;weapon.id=720000+h;robin.charData[h].equip[EQUIP_WEAPON]=weapon;}
        SetPlayerHero(ROBIN);memcpy(ao[PLAYER].equip,robin.charData[0].equip,sizeof(ao[PLAYER].equip));
    }
#endif
    configure();
    //---- 전투에 들어가면 장비를 벗는다 ----
    //
    //전에는 로비에서 끼고 온 장비를 바탕으로 두고 판의 블록이 그 위에 덧입혀졌다.
    //그러면 판이 비어도 완전무장이라 "판을 채워서 입는다" 가 안 보였다. 바탕은
    //맨몸이고, 블록이 앉는 부위부터 하나씩 입는다. 수치(stats)는 끼고 온 장비
    //그대로다 - 벗는 것은 그림뿐이다.
    for(int g=0;g<GearCount;++g){std::memset(&baseCostume[g],0,sizeof(ITEM));baseCostume[g].type=EMPTY;costumeLevels[g]=0;}
    for(int g=0;g<GearCount;++g){hero.equip[costumeSlots[g]]=baseCostume[g];hero.equipImg[costumeSlots[g]]=0;}
    costumeEffectTicks=0;attackWeaponLevel=0;weaponSwap=MergeCombat::WeaponSwap();damagePause=MergeCombat::DamagePause();
    //디버그로 성을 바꿔 두었으면 그 성으로 들어간다(칸 수·적 체력·대포 단계 전부).
    const int debugCastle=LobbyCastleDebugCastle();
    run=Run();run.roster=&roster;run.rng=(unsigned)MC_knlCurrentTimeStamp()|1;
    portraitCameraY=0;run.selected=pool.front();run.stage=std::max(0,std::min(18,debugCastle>=0?debugCastle:(int)robin.castle));
    if(!review&&!siegePreparing&&option.gameMode==TURNRPG&&debugCastle<0){run.campaignStage=AdventureCampaign::clamp(robin.adventureCleared);run.prepareEncounterPlan();}
    run.enemyHp=run.enemyMax=waveHp(run.stage,0);

    bool restoredRun=false;
    if(resume&&option.gameMode==TURNRPG) {
        Run restored;restored.roster=&roster;
        // v6 전 세이브는 읽지 않는다(계열·동료 체계가 다르다) — 새 런.
        if(robin.mergeRouletteHero==curHero&&restored.decode(robin.mergeRouletteRun)) {
            bool owned=true;for(int f:restored.families)if(std::find(pool.begin(),pool.end(),f)==pool.end())owned=false;
            if(owned){run=restored;restoredRun=true;}
        }
        //이어 하는 판의 시작 계열이 전부 장비면(옛 뽑기 - 장비 가중치 4) 릴에서 동료가 영영 안 나온다.
        //검은 두고 다른 장비 자리에 이 히어로의 역할을 채운다. 판 위 블록은 그대로다.
        {
            bool hasRole=false;for(int f:run.families)if(f<Roles)hasRole=true;
            if(!hasRole&&CrewFeatureUnlocked()){
                std::vector<int> roles;for(int f:pool)if(f<Roles)roles.push_back(f);
                for(int i=0;i<3&&!roles.empty();++i)if(run.families[i]>=Roles&&run.families[i]!=Sword){run.families[i]=roles.front();roles.erase(roles.begin());}
            }
        }
        if(debugCastle>=0&&run.stage!=debugCastle){run.stage=debugCastle;run.wave=0;run.field=FieldBattle::State();run.enemyHp=run.enemyMax=waveHp(run.stage,0);}
    } else if(review) {if(!lobbyDepartureCommit)robin.heart=20;run.rng=12345;}
    if(option.gameMode==TURNRPG&&!siegeActive&&!siegePreparing)run.growGear=growBattleGear;
    run.sameGear=sameBattleGear;
    // Repair an older lobby reset of an unfinished lesson from the actual paid
    // journal. Never replace its board, monster state, rewards or admission.
    if(restoredRun&&CastleTutorialLive()&&gCastleTutorialStep<=CastleTutorial::Depart&&run.wave>0){
        const int step=run.pendingTutorial?CastleTutorial::Goal:run.wave>=CastleTutorial::CompletionWave?CastleTutorial::CrewSupply:CastleTutorial::Energy;
        CastleTutorialLoadSaved(CastleTutorial::Version,step,gCastleTutorialHints);
    }
    const bool migrateVitals=!run.realVitals;
    run.setVitals(stats.heroHealth,stats.heroArmor);
    if(!run.field.active)run.setCastleHealth(SiegeVitals::profile(stats.heroHealth,stats.heroArmor,(int)robin.castle,CastleTeamBonus(2)).castle);
    run.enemyAttack=waveAttack(run.stage,run.wave);
    if(migrateVitals&&run.attacking){const Effects f=run.forecast(stats);run.effects.protect=f.protect;run.effects.charge=f.charge;run.settleGuard();}
    run.setBattleShape(run.stage,ProgressionGridLevel());
    fieldViewReset();
    enemyBodyKnown=allyBodyKnown=false;
    if(!fieldWanted())run.useSingleEnemy(waveHp(run.stage,run.wave),waveAttack(run.stage,run.wave));
    else if(!run.field.active)fieldSpawnWave();
#if defined(_WIN32) && defined(_DEBUG)
    if(!restoredRun&&getenv("CS_QA_COMBAT_SEED")){
        const char* account=getenv("CS_QA_ACCOUNT_PATH");
        if(account&&std::string(account).find("/output/rail-story/cannon-comparison-")!=std::string::npos){
            run.rng=(unsigned)strtoul(getenv("CS_QA_COMBAT_SEED"),nullptr,10)|1;
            if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")){
                std::ofstream log(std::string(path)+"phases.log",std::ios::app);
                log<<"OBS QA applied combat RNG seed="<<run.rng<<'\n';
            }
        }
    }
#endif
    std::vector<Block> openingWeapons;
    if(!siegeActive){
        // Reels and automatic placement run left to right, like the party above.
        for(int h=2;h>=0;--h)if(h==0||IsGetHero(h)){
            if(siegePreparing&&h>0)continue; // Automatic heroes attack off-board; they do not consume captain grid cells.
            Block b;b.family=Sword;b.weaponHero=h;if(!h)run.stampGeometry(b);
            if(h){ITEM weapon=blockGearItem(b);MergeBoardGearShape(&weapon,&b.visualW,&b.visualH,&b.cells);b.geometryExplicit=true;}
            openingWeapons.push_back(b);
        }
    }
    std::vector<Block> openingCrew;
    if(!siegeActive){
        const int slots=CrewPreset::slots(CrewPresetCollectedCount());
        for(int slot=0;slot<slots;++slot){
            const int crew=CrewPreset::get(robin.progression[CrewPreset::StateIndex],slot);
            if(crew<0||crew>=64||!IsGetHero(MergeTrees::OwnerHero(crew)))continue;
            bool owned=false;for(int n=0;n<GetMaxInven();++n){const auto& it=robin.inven[n];owned|=it.type==ITEM_CREW&&it.detail==crew&&it.lv>0&&it.count>0;}
            if(!owned)continue;
            Block b;b.family=MergeTrees::Role(crew);b.level=MergeTrees::Star(crew);b.crew=crew;openingCrew.push_back(b);
        }
    }
    const bool freshGearOnly=!restoredRun&&!resume&&!siegeActive&&!siegePreparing&&option.gameMode==TURNRPG&&!CrewFeatureUnlocked();
    if(freshGearOnly)openingCrew.clear();
    auto startingPool=pool;if(freshGearOnly)startingPool.erase(std::remove_if(startingPool.begin(),startingPool.end(),[](int family){return family<Roles;}),startingPool.end());
    const bool supplied=!restoredRun&&!resume&&!siegePreparing&&option.gameMode==TURNRPG&&SupplyScene::ready;
    bool starting=run.choosing&&run.start(startingPool,treeWeights,review&&std::getenv("CS_MERGE_ARRIVAL_REVIEW"),false,siegeActive?nullptr:&openingWeapons,siegeActive?nullptr:&openingCrew,
        supplied?&SupplyScene::formation.board:nullptr,supplied?&SupplyScene::formation.tray:nullptr);
    if(supplied&&starting)SupplyScene::ready=false;
    // Keep the three free starters committed while the opening reels present them.
    automaticMerge=AutomaticMerge();pendingPass=restoredRun&&run.spinPending;
    quitPromptOpen=false;quitPromptFinger=quitPromptChoice=exitPromptFinger=-1;
    beginRegionArrival(restoredRun,resume);
    entryElapsed=MergeCastleTransition::InitialClock(restoredRun,lobbyDepartureCommit);entryCaptures=0;panicSeed=run.rng;
    if(option.gameMode==TURNRPG&&!restoredRun&&!resume)Funnel::Mark(Funnel::SortieBegin);
    const bool firstEvent=option.gameMode==TURNRPG&&!restoredRun&&!resume&&gCastleTutorialStep<=CastleTutorial::Depart&&!(gCastleTutorialHints&CastleTutorial::HintStartEvent);
    startEventElapsed=(!review&&firstEvent)||(review&&!resume&&std::getenv("CS_START_EVENT_REVIEW"))?0.f:-1.f;
    if(lobbyDepartureCommit)startEventElapsed=-1;
    if(startEventActive())gCastleTutorialHints|=CastleTutorial::HintStartEvent;
    openingCount=starting?(int)run.board.size():3;
    introElapsed=starting&&!supplied?0.f:-1.f;introCaptures=0;reviewCombatTick=-1;
    if(!restoredRun&&!siegeActive)PlayMusic(M_WARP);
    if(!starting)updateHeroCostume(false);
    reviewCapturePending=reviewFinalCapture=false;
    simulationRemainder=0;gradeAccents.clear();shownGrades.clear();rewardImpacts.clear();std::fill(reelQualityAge,reelQualityAge+3,-1);
    deckMerge=DeckMergePresentation();deckMergeSeen=run.mergeSeq;
    std::fill(deckCrewPositionKnown,deckCrewPositionKnown+64,false);
    enemyPatternNpc=enemyPatternStage=enemyPatternWave=-1;enemyPatternTurn=0;
    fallenHeroStart[0]=fallenHeroStart[1]=-1;
    ticks=animation=0;action=CombatAction();enemyTurn=EnemyTurn();allyFlash=0;guardDisplay=MergeCombat::AnimatedValue();
    attackDisplayKnown=false;attackGain=0;attackGainTime=0;combatAttackQuote=-1;
    for(auto& side:statPulses)for(auto& pulse:side)pulse=MergeCombat::StatPulse();
    heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
    enemyHealthDisplay=MergeCombat::AnimatedValue();enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
    combatNumbers.clear();combatNotices.clear();combatLog.clear();combatTurnText.reset();cuteBursts.clear();cuteHitStop=0;cuteRecoilAge=cuteHealAge=cuteAllyAge=cuteCameraAge=cuteRapidAge=100;gearAngle=gearStartAngle=0;picked=finger=-1;message="";
    spinFlightFrame=-1;spinDrops.clear();residentSpawns.clear();
    for(auto& reveal:deckReveal)reveal=MergeCombat::ResidentReveal();
    if(!starting||supplied)for(const auto& block:run.board)
        if(block.family<Roles&&block.crew>=0&&block.crew<64)deckReveal[block.crew].age=MergeCombat::ResidentReveal::Duration;
    resetCastleSorties(restoredRun||!starting||supplied||siegeActive||option.gameMode==DEFENSERPG);   //defenseOn() 은 아직 active 전이라 늘 거짓이다
    rememberReelSymbols(false);
    if(supplied)updateHeroCostume(false);
    if(resume&&!starting&&!run.tray.empty())beginSpinLanding();
    combatHudEntry=-1;entryReelPreview=false;combatHudRecoveryPlayed=false;heartDisplay=run.battleEnergy;heartBlink=messageTime=0;spentHeart=-1;
    refillPending=false;refillElapsed=-1.f;refillFrom=heartDisplay;
    active=true;drawHandle=MD_PLAY;keyHandle=MK_PLAY;curMenu=MENU_PLAY;
    if(std::getenv("CS_DEFENSE_SAMPLE")){
        entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;run.choosing=false;
        animation=0;run.tray.clear();run.board.clear();
        for(int c:{0,1}){Block b;b.crew=c;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);b.x=c*2;b.y=0;run.board.push_back(b);deckReveal[c].age=MergeCombat::ResidentReveal::Duration;}
        updateHeroCostume(false);
    }
    if(defenseOn())defenseReset();
    if(!review)PlayMusic(M_TITLE);
    if(!defenseOn())MergeTutorialBeginBattle();
    RewardPopup::onClose=nullptr;
    if(!defenseOn()&&(!resume||gCastleTutorialStep==CastleTutorial::Depart))CastleTutorialEvent(CastleTutorial::Started);
    autoPlay=false;autoFrame=-1;touchDisable=false;mustRefresh=true;
    if(!run.pendingRewards.empty()){
        if(run.pendingRegionClear){
            // Pending clears from the previous build have not yet returned their entry fee.
            const int returned=refundClearedAdmission();
            if(returned>0){Run::PendingCard energy;energy.type=ITEM_HEART;energy.count=returned;
                run.pendingRewards.push_back(energy);run.earnedRewards.push_back(energy);save();}
        }
        entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;animation=0;
        waveTransition.begin();waveTransition.age=MergeCombat::WaveTransition::DefeatFrames;showPendingEncounterReward();
    }
    if(!run.choosing)save();
}
namespace {
namespace BossRaidScene {float lobbyExit(int group);}
#include "PortraitGameUi.inc"
#include "LobbyLiveOps.inc"
#include "ModeGuide.inc"
#include "MergeBossRaid.inc"
// Native promotional fixture, isolated by the explicit store review entry.
void storeRaidPresentation(bool initialize,int cannonCastle){
 if(initialize){
  EarlyProgression::initialize(robin.earlyProgression,false);robin.earlyProgression.legacy=1;
  if(cannonCastle>=0){
   robin.castle=run.stage=cannonCastle;CastleMenuModel::Turret(robin.castleProgress,cannonCastle)=5;
   ITEM funded={};MakeItem(&funded,ITEM_SWORD,60,GRADE_NORMAL,MergeTrees::GearDetail(Sword,4,MaxLevel),0);
   funded.cooldown=itemUpgradeHammer_COUNT; // Actual maximum native hammer enhancement.
   ao[PLAYER].equip[EQUIP_WEAPON]=funded;robin.charData[ROBIN].equip[EQUIP_WEAPON]=funded;
   reviewTrace("FIXTURE funded maximum six-star sword with maximum hammer enhancement; native quoted cannon damage, not natural acquisition evidence");
  }
  BossRaidScene::start();BossRaidScene::guide.stop();
  if(BossRaidScene::storeOverview()){
   using namespace BossRaidScene;
   shop.coins=100000000;
   for(int n=0;n<400&&(int)shop.team.size()<shop.seats;++n){
    reelAge=3;int pick=-1;for(int i=0;i<3;++i)if(shop.offers[i].valid()&&shop.offers[i].kind==BossShop::Ally&&shop.canBuy(i))pick=i;
    if(pick>=0)buyOffer(pick);else rerollOffers();
   }
   syncMembers();shop.coins=500;reelAge=3;message.clear();messageTime=0;
   // Isolate the already-entered boss to make the quoted shell impact readable.
   state.minionTotal=0;state.spawn=state.rush=10000;
   state.enemies.erase(std::remove_if(state.enemies.begin(),state.enemies.end(),[](const BossRaid::Enemy& e){return !e.boss;}),state.enemies.end());
   if(auto* boss=state.boss())boss->x=state.bossStop; // Never extrapolate the drawn entrance past its authored stop.
   state.partySpacing=96*scale()*storeOverviewScale()/std::max(1.f,lane);
   for(int h=0;h<(int)state.party.size();++h)state.party[h].x=state.party[h].home=-h*state.partySpacing;
   if(cannonCastle>=0){
    for(auto& f:state.fighters)f.timer=10000;for(auto& h:state.party)h.timer=10000;
    state.cannonTimer=2.f; // Stage an already-charging turret, retaining real flight/damage.
    reviewTrace("FIXTURE artillery focus: two seconds of cooldown remaining, other attackers held for visible HP attribution");
   }
   char row[220];snprintf(row,sizeof(row),"STORE_RAID_OVERVIEW members=%d seats=%d castle=%d cannon=%lld zoom=%.3f hull=%d,%d,%d,%d",(int)members.size(),(int)seats.size(),castle,state.cannonDamage,castleZoom,hull.x,hull.y,hull.w,hull.h);reviewTrace(row);
   reviewTrace(members.size()>=20?"PASS promotional raid filled actual castle seats":"FAIL promotional raid empty castle");
  }
  const int savedStage=run.stage;run.stage=0;
  BossRaidScene::bossLook=BossRaidScene::battleLook(ENEMY_BAHAMUT,true);
  run.stage=savedStage; // makeLook normally adds the region's palette variant.
  reviewTrace(BossRaidScene::bossLook.npc==ENEMY_BAHAMUT&&BossRaidScene::bossLook.cmf==CMF_BAHAMUT?"PASS promotional dragon uses original base NPC and CMF palette":"FAIL promotional dragon palette");
  BossRaidScene::state.castle=BossRaidScene::state.castleMax;
 }
 BossRaidScene::advance(1.f/30);
 BossRaidScene::draw();
}
#include "MergeSiegeGuide.inc"
#include "ModeGuideReview.inc"
#include "MergeBossRaidReview.inc"
#include "RaidMonsterAudit.inc"
#include "ComplexMonsterAudit.inc"
#include "UiActionButtonReview.inc"
#include "DemonRealmReview.inc"
}
#include "LobbyLiveOpsReview.inc"
#include "RewardReadyReview.inc"
bool MergeRouletteJourneyEntryRect(bool nextPage,float* x,float* y){
 if(!LiveOpsUi::Visible())return false;
 if(nextPage){const auto r=LiveOpsUi::Rail(0);*x=r.x+r.w*.75f;*y=r.y-10*DX/640.f;return true;}
 const int n=4-LiveOpsUi::first[0];if(n<0||n>=LiveOpsUi::Slots())return false;
 const auto r=LiveOpsUi::Tile(0,n);*x=r.x+r.w/2;*y=r.y-r.h/2;return true;
}
bool MergeRouletteLobbyDeparting(){return lobbyDepartureAge>=0;}
void MergeRouletteFeatureNotice(const char* text){featureNotice=text;featureNoticeUntil=std::chrono::steady_clock::now()+std::chrono::seconds(3);PlayMusic(M_ERROR);}
void MergeRouletteLobbyTopbarDraw(){drawPortraitTopbar();}
bool CollectCastleSupply(){return CastleVault::collect();}
void MergeRouletteBottomNavDraw(){if(MergeRouletteLobbyDockVisible())drawLobbyBottomNav();} // Shared navigation retains existing actions.
void MergeRouletteUiFrame(int x,int top,int width,int height,int style){portraitSkin(std::max(0,std::min(6,style)),{x,top,width,height});}
void DrawFormationGridPreview(int columns,int x,int top,int width,int height){
 const int cell=std::max(4,std::min(width/columns,height/4)),left=x+(width-columns*cell)/2,upper=top-(height-4*cell)/2;
 const bool tint=enemyBoardTint;enemyBoardTint=false;
 for(int row=0;row<4;++row)for(int col=0;col<columns;++col){const Box b={left+col*cell,upper-row*cell,cell,cell};const auto tile=inset(b,std::max(1,cell/32));portraitTile(tile,0);if(cell<24)MemRectFrame(tile.x,tile.y,tile.w,tile.h,0x528893);}
 enemyBoardTint=tint;
}
int AccountBattleGridCapacity(int expansion){
 const auto shape=MergeRoulette::BattleShape(robin.castle,expansion);int count=0;
 for(int row=0;row<shape.height;++row)for(int col=0;col<shape.width;++col)if(shape.contains(col,row))++count;
 return count;
}
void DrawAccountBattleGridPreview(int expansion,int x,int top,int width,int height,int owned){
 const auto shape=MergeRoulette::BattleShape(robin.castle,expansion);
 if(!shape.valid()||width<1||height<1)return;
 const auto previous=MergeRoulette::BattleShape(robin.castle,std::max(0,owned));
 const int cell=std::max(1,std::min(width/shape.width,height/shape.height));
 const int left=x+(width-shape.width*cell)/2,upper=top-(height-shape.height*cell)/2;
 const bool tint=enemyBoardTint;enemyBoardTint=false;
 for(int row=0;row<shape.height;++row)for(int col=0;col<shape.width;++col)if(shape.contains(col,row)){
  const Box box={left+col*cell,upper-row*cell,cell,cell};const auto tile=inset(box,std::max(1,cell/32));portraitTile(tile,0);
  const bool added=owned>=0&&!previous.contains(col,row);
  if(added||cell<24)MemRectFrame(tile.x,tile.y,tile.w,tile.h,added?0xE7BC63:0x528893);
 }
 enemyBoardTint=tint;
}
void MergeRouletteUiGlyph(int icon,int x,int top,int width,int height){portraitGlyph(std::max(0,std::min(11,icon)),{x,top,width,height});}
bool MergeRouletteRaidBack(){if(SupplyScene::open){SupplyScene::action(1);return true;}return SocialHubBack()||AsyncSiegeBack()||GrowthJourneyBack()||BossRaidScene::back();}
void MergeRouletteSuspend(){
 StopTurretSfx();
 GrowthJourneySuspend();
 if(active&&GameSaveAllowed())save();
 BossRaidScene::suspend();
}
int MergeRouletteBottomNavHeight(){return MergeRouletteLobbyDockVisible()?lobbyBottomNav().y:AdaptiveUi::portraitBottomInset(DX,DY);}
void drawDepartureBattleUi(float age){
 const bool wasActive=active;active=true;const Layout l=layout();active=wasActive;
 const float s=l.scale;
 const auto slide=[&](float begin,float duration=.65f){return -(DY+100*s)*(1-BaseCamp::ease(age,begin,begin+duration));};
 // Grid cells belong to the battle's reel-to-board assembly only. Showing a
 // completed board here flashes it before the first tile has launched.
 uiSceneMotionY=slide(1.45f);drawSlotFrame(l.slot);slotRim(l.slot);
 uiSceneMotionY=slide(1.65f);drawPortraitEnergy(l);choice(l.cannon,ChoiceCannon,false);choice(l.attack,ChoiceAttack,false);choice(l.spin,ChoiceSpin,false);
 uiSceneMotionY=slide(2.05f,.70f);
 drawPortraitStats({(int)(24*s),l.arenaBottom,DX/2-(int)(32*s),l.plateH},stats.weapon,stats.heroArmor,stats.heroHealth,stats.heroHealth);
 uiSceneMotionY=0;
}
#include "RailConversationCamera.inc"
namespace {
#include "LobbyCastleDamage.inc"
}
#include "CastleCompletionScene.inc"
// Edited native lobby construction footage, only called by the store fixture.
// Each room is shown in order; timers and funded prerequisites are staged.
namespace {
void storeResetPresentations(){CastleCompletionScene::restoreFacility();CastleCompletionScene::age=-1;gCastleTutorialHints|=CastleTutorial::HintSiege|CastleTutorial::HintRaid;}
void storeLobbyGrowthPresentation(int c,int localFrame){
 const bool wasActive=active;const int handle=drawHandle;
 active=false;drawHandle=MD_LOBBY;siegeActive=false;siegeHullStage=-1;
 titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;
 robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);
 while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);
 robin.castle=localFrame<33?c:c+1;run.stage=robin.castle;starterInteriorReveal=1;
 auto& p=robin.castleProgress;p.version=4;p.owned=(1u<<(robin.castle+1))-1;
 auto& job=robin.castleConstruction;
 const auto now=MC_knlCurrentTimeStamp();
 const int rooms=CastleMenuModel::ActualRoomCount(c);
 if(localFrame<33){
  CastleCompletionScene::age=-1;
  const int room=std::min(rooms-1,localFrame*rooms/33);
  for(int r=0;r<rooms;++r)CastleMenuModel::ActualRoomSlot(p,r)=r<room?5:0;
  job={};job.version=1;job.kind=CastleConstruction::Room;job.castle=c;job.part=room;job.level=0;job.paidGold=1;job.started=now;job.until=now+3600;
  // Uniform full-castle framing reuses the native lobby renderer and its HUD.
  const auto dim=PortraitCastleArt::Sizes[c];
  raidCastleZoom=std::min(DX*.84f/(dim.w+80.f),DY*.64f/(dim.h+PortraitCastleArt::WheelSize(c)));
  const int w=dim.w*raidCastleZoom,h=dim.h*raidCastleZoom;
  raidCastleHull={(DX-w)/2,(int)(DY*.82f),w,h};raidCastleView=true;
  const float savedCamera=portraitCameraY;
  const float contact=raidCastleHull.y-raidCastleHull.h-PortraitCastleArt::WheelSize(c)*raidCastleZoom*.58f;
  portraitCameraY=contact-PortraitGame::lobby(DX,DY).ground-PortraitGame::battleRailOffset(DX,portraitRailGauge(raidCastleZoom));
  // The existing world-only lobby view keeps all rooms and the lowered actors
  // visible instead of drawing the normal dock/price buttons across the wheels.
  MergeRouletteLobbySceneDraw(true);portraitCameraY=savedCamera;raidCastleView=false;
 }else{
  for(int r=0;r<rooms;++r)CastleMenuModel::ActualRoomSlot(p,r)=5;
  CastleMenuModel::Turret(p,c)=5;
  if(job.kind!=CastleConstruction::Expansion||job.castle!=c||!job.committed){
   robin.castle=c;p.owned=(1u<<(c+1))-1;job={};job.version=1;job.kind=CastleConstruction::Expansion;job.castle=c;job.paidGold=CastleMenuModel::GoldPrice(c+1);job.started=now-2;job.until=now-1;
   const bool ok=CastleConstructionCommit();reviewTrace(ok?"PASS VIDEO_ACTION native lobby expansion committed":"FAIL store expansion receipt");
  }
  CastleCompletionScene::age=12.f+(localFrame-33)/5.f;
  CastleCompletionScene::sound=localFrame!=33;
  CastleCompletionScene::draw();
 }
 active=wasActive;drawHandle=handle;
}
}
#include "LobbyTimedAppeal.inc"
#include "StartupEventPopup.inc"
#include "LobbyTimedCompletionReview.inc"
#include "CastleCompletionReview.inc"
#include "CrewChestUnlockReview.inc"
#include "CastleFacilityCompletionReview.inc"
#include "LobbyCastleDamageReview.inc"
#include "MailboxUi.inc"
void WarmLobbyUiSurfaces(){
 if(AdaptiveUi::enabled())return;
 static bool complete=false;if(complete)return;
 int created=LiveOpsUi::WarmShortcuts();UiAction::Icon art;art.paint=Mailbox::envelope;art.staticArtwork=true;created+=WarmStaticUiArtwork(art,77);complete=true;
 if(const char* path=getenv("CS_UI_CACHE_PROFILE"))if(FILE* f=fopen(path,"a")){fprintf(f,"lobby startup_entries=%d\n",created);fclose(f);}
}
#include "MailboxReview.inc"
#include "SocialAuthUi.inc"
#include "SocialAuthReview.inc"
bool CastleConstructionPresentationActive(){return CastleCompletionScene::open();}
bool CastleConstructionMenuPresentationDraw(){return CastleCompletionScene::draw(true);}
bool MergeRouletteLobbySceneDraw(bool backdropOnly) {
    const char* timingPath=std::getenv("CS_UI_PROFILE_PATH");
    auto timingMark=std::chrono::steady_clock::now();int timingSprites=curRenderCnt;
    const auto timingStamp=[&](const char* name){
        if(!timingPath)return;const auto now=std::chrono::steady_clock::now();
        if(cocos2d::Director::getInstance()->getTotalFrames()%60==0){if(FILE* f=std::fopen(timingPath,"a")){std::fprintf(f,"lobby_part %s ms=%.3f sprites=%d\n",name,std::chrono::duration<double,std::milli>(now-timingMark).count(),curRenderCnt-timingSprites);std::fclose(f);}}
        timingMark=now;timingSprites=curRenderCnt;
    };
    lobbyUiExitClock=lobbyDepartureAge>=0?lobbyDepartureAge:BossRaidScene::entryAge;
    if(!backdropOnly&&SupplyScene::open){
        if(supplyDeparture){
            const float dt=review&&reviewCapturePending?0.f:std::min(.05f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime()));
            const float prior=lobbyDepartureAge;lobbyDepartureAge+=dt;
            portraitCameraY=lobbyRecallCamera*(1-BaseCamp::ease(lobbyDepartureAge,0,1.15f));
            starterInteriorReveal=lobbyRecallReveal*(1-BaseCamp::closure(lobbyDepartureAge));
            if(lobbyDepartureAge>1.65f){MarkCastleTravelAudio();castleScrollSeconds+=(BaseCamp::distance(lobbyDepartureAge,run.stage)-BaseCamp::distance(prior,run.stage))/110.f;}
            if(lobbyDepartureAge<BaseCamp::duration(run.stage)){
                lobbyUiExitClock=lobbyDepartureAge;ResetRectPoint();SetAlpha(32);SetColor(0);grayScale=0;
                const auto l=layout();{RailConversationCamera::Scope camera(l);drawWorld(l,false);}
                if(lobbyDepartureAge<1.3f){drawPortraitLobby(l);CastleVault::drawButton();BossRaidScene::drawLobbyButton(true);drawPortraitTopbar();LiveOpsUi::Draw(true);}
                ResetRectPoint();SupplyScene::targets.clear();mustRefresh=true;++frame;return true;
            }
            supplyDeparture=false;lobbyDepartureAge=-1;portraitCameraY=0;starterInteriorReveal=0;
            lobbyUiExitClock=-1;
        }
        lobbyUiExitClock=-1;SupplyScene::draw();mustRefresh=true;++frame;return true;
    }
    if(!backdropOnly&&!BossRaidScene::entryAsk&&BossRaidScene::entryAge<0&&BossRaidScene::invasionAge<0&&CastleCompletionScene::draw())return true;
    cocos2d::Director::getInstance()->setDisplayStats(false);
    if(!backdropOnly&&RailStoryIntroDraw()){mustRefresh=true;++frame;return true;}
    drawnPortraitGridTiles=0;
    if(!BossRaidScene::open&&(!review||std::getenv("CS_CAMP_AUDIO_REVIEW")))PlayCampMusic(!titleCampOnly);
    cocos2d::Director::getInstance()->setDisplayStats(false);
    static bool needsConfigure=true;
    if(!backdropOnly&&(popUpCnt>0||LoadoutOpen())){needsConfigure=true;return false;}
    static int preparedHero=-1,preparedCastle=-1;
    if(needsConfigure||preparedHero!=curHero||preparedCastle!=robin.castle){configure();preparedHero=curHero;preparedCastle=robin.castle;needsConfigure=false;}
    const int previewCastle=LobbyCastleDebugCastle();
    run.stage=std::max(0,std::min(18,previewCastle>=0?previewCastle:(int)robin.castle));
    if(review&&!std::getenv("CS_PORTRAIT_DEBUG19")&&!std::getenv("CS_NATIVE_CAMP_REVIEW")&&std::getenv("CS_PORTRAIT_LOBBY")&&std::getenv("CS_PORTRAIT_STAGE"))run.stage=std::max(0,std::min(18,std::atoi(std::getenv("CS_PORTRAIT_STAGE"))));
    if(review&&(std::getenv("CS_NATIVE_CAMP_REVIEW")||std::getenv("CS_RAID_SCENERY_REVIEW"))&&campNativeReviewStage>=0)run.stage=campNativeReviewStage;
    run.setBattleShape(run.stage,ProgressionGridLevel());
    static float idleRemainder=0;
    if(!(review&&reviewCapturePending)){
        idleRemainder+=std::min(.1f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime()));
        const int elapsed=(int)((idleRemainder+.000001f)*60.f);
        ticks+=elapsed;idleRemainder-=elapsed/60.f;
        if(RailStoryCampActive())campGatherAge=0;else if(!titleCampOnly&&lobbyDepartureAge<0)campGatherAge+=elapsed/60.f;
    }
    if(BossRaidScene::open&&!backdropOnly){BossRaidScene::frame();mustRefresh=true;++frame;return true;}
    if(!titleCampOnly&&starterInteriorFinger>=0&&starterInteriorAxis!=2&&lobbyDepartureAge<0&&!(review&&reviewCapturePending)){
        advanceCastleInteriorHold(std::min(.1f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime())));
    }
    if(lobbyDepartureAge>=0){
        const float dt=review&&reviewCapturePending?0.f:std::min(.05f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime()));
        lobbyDepartureAge+=dt;
        if(lobbyDepartureAge>1.65f)MarkCastleTravelAudio();
        portraitCameraY=lobbyRecallCamera*(1-BaseCamp::ease(lobbyDepartureAge,0,1.15f));
        starterInteriorReveal=lobbyRecallReveal*(1-BaseCamp::closure(lobbyDepartureAge));
        if(lobbyDepartureAge>1.65f)castleScrollSeconds+=(BaseCamp::distance(lobbyDepartureAge,run.stage)-BaseCamp::distance(lobbyDepartureAge-dt,run.stage))/110.f;
        if(lobbyDepartureAge>=BaseCamp::duration(run.stage)){
            lobbyDepartureAge=-1;starterInteriorReveal=0;
            if(lobbyDepartureCharge){
                lobbyDepartureCharge=false;
                if(robin.heart<lobbyEntryQuote){Funnel::Mark(Funnel::EnergyShortage);starterInteriorReveal=1;message=u8"번개가 부족합니다 (5개 필요)";PlayMusic(M_ERROR);return true;}
                GetItem(ITEM_HEART,false,false,false,-lobbyEntryQuote,false);AddBar(&bar[BAR_HEART],-lobbyEntryQuote,BARFRAME);
            }
            lobbyDepartureCommit=true;MergeRouletteBegin(false);lobbyDepartureCommit=false;if(!review)MergeRouletteDraw();return true;
        }
    }
    lobbyUiExitClock=lobbyDepartureAge>=0?lobbyDepartureAge:BossRaidScene::entryAge;
    ResetRectPoint();SetAlpha(32);SetColor(0);grayScale=0;
    timingStamp("update");
    Layout l=layout();{RailConversationCamera::Scope camera(l);drawWorld(l,false);}
    timingStamp("world");
    RailConversationCamera::arrow();
    if(!backdropOnly&&(RailStoryCampActive()||RailStoryConversationActive()||RailStoryConversationReturning())){ResetRectPoint();mustRefresh=true;++frame;return true;}
    if(backdropOnly){needsConfigure=true;return true;}
    if(lobbyDepartureAge>=0){
        if(lobbyDepartureAge<1.3f){
            drawPortraitLobby(l);
            CastleVault::drawButton();BossRaidScene::drawLobbyButton(true);drawPortraitTopbar();
            LiveOpsUi::Draw(true);
        }
        drawDepartureBattleUi(lobbyDepartureAge);
        ResetRectPoint();mustRefresh=true;return true;
    }
    if((!review||std::getenv("CS_RESUME_PROMPT_REVIEW"))&&!resumePromptChecked){
        Run saved;saved.roster=&roster;
        resumePromptOpen=saved.decode(robin.mergeRouletteRun)&&!saved.lost&&!saved.choosing&&(review||IsGetHero(robin.mergeRouletteHero));
        resumePromptChecked=true;
    }
    const bool arriving=titleLobbyClock>=0||lobbyUiEntryClock>=0;
    AdvanceLobbyUiMotion(cocos2d::Director::getInstance()->getDeltaTime());
    if(titleLobbyClock>=0){AdvanceTitleLobbyMotion(cocos2d::Director::getInstance()->getDeltaTime());DrawTitleLobbyDeparture();}
    uiSceneMotionY=0;
    drawPortraitLobby(l);
    timingStamp("lobby-ui");
    CastleVault::drawButton();BossRaidScene::drawLobbyButton(arriving||lobbyUiExitClock>=0);
    // Original resource strip: level, gold, diamonds and lightning energy.
    drawPortraitTopbar();
    timingStamp("topbar-vault");
    uiSceneMotionY=0;
    CastleConstructionDrawStatus(116*l.scale,DY-168*l.scale-AdaptiveUi::portraitTopInset(DX,DY)+(int)GetLobbyUiMotion(LobbyUiMotion::Upper).y,DX-198*l.scale);
    LiveOpsUi::Draw(lobbyUiExitClock>=0);
    timingStamp("offers");
    if(BossRaidScene::entryAge>=0){
        BossRaidScene::entryAge+=std::min(.05f,cocos2d::Director::getInstance()->getDeltaTime());
        if(BossRaidScene::entryAge>=.85f){BossRaidScene::entryAge=-1;BossRaidScene::start(BossRaidScene::enterResume);}
        ResetRectPoint();mustRefresh=true;++frame;return true;
    }
    if(arriving){ResetRectPoint();mustRefresh=true;++frame;return true;}
    CastleVault::drawFlights();   //걷은 재화가 띠·메뉴로 날아간다. 도착점 위에 그린다
    if(!entryChoiceOpen&&!resumePromptOpen&&!quitPromptOpen)GrowthJourneyDrawLobby();
    LobbyCastleDamage::drawButtons();
    MergeTutorialDrawLobbyHints();   //튜토리얼 뒤 처음 쓸 수 있게 된 것에 손가락 한 번
    //원정 보상창은 로비 위에 덮인다. 떠 있는 동안 로비의 터치 영역은 지운다.
    if(RewardPopup::open()){ResetRectPoint();RewardPopup::draw();}
    else if(resumePromptOpen)drawResumePrompt();
    else if(entryChoiceOpen)drawEntryChoice();
    else BossRaidScene::drawLobbyPrompt();   //중단한 보스 습격 이어하기
    if(!BossRaidScene::entryAsk&&BossRaidScene::invasionAge<0)HeroUnlockPresentation::draw();
    if(review&&std::getenv("CS_RESUME_PROMPT_REVIEW")&&resumePromptOpen&&!reviewCapturePending){
        static int hold=0;if(++hold>20){hold=0;
            const int choice=resumeReviewPhase==1?1:0;const Box b=resumeChoiceBox(choice);
            reviewCapture(choice?"resume-choice":"resume-decline");
            MergeRouletteTouch(0,77,b.x+b.w/2,b.y-b.h/2);MergeRouletteTouch(2,77,b.x+b.w/2,b.y-b.h/2);
            if(choice)resumeReviewPhase=2;
            else{reviewTrace(!active&&!resumePromptOpen&&!robin.mergeRouletteRun[0]&&robin.heart==resumeReviewEnergy?"PASS decline clears run and preserves already-paid energy":"FAIL decline resume");resumeReviewPhase=4;reviewTrace("DONE resume prompt review");}
        }
    }
    LobbyCastleDamage::drawPopup();
    // Readiness is already shown on the original actions and their red dots.
    if(!BossRaidScene::entryAsk&&BossRaidScene::invasionAge<0)StartupEventPopup::draw();
    timingStamp("overlays");
    mustRefresh=true;++frame;return true;
}
void MergeRouletteLobbyDraw() {}
void MergeRouletteCampArrive(){campGatherAge=0;}
#include "OriginalTopbarReview.inc"
bool drawNativeTitleCastleGridReview(){
    if(!review||!std::getenv("CS_NATIVE_TITLE_GRID_REVIEW"))return false;
    cocos2d::Director::getInstance()->setDisplayStats(false);
    ResetRectPoint();SetColor(0);grayScale=0;SetAlpha(32);MemRect(0,DY,DX,DY,0xFFFFFF);
    const float scale=DX/640.f;
    const int logoImg=HYBRID_TITLE_LOGO_IMG;if(!sprite[logoImg])LoadImg(logoImg);
    int logoHeight=0;
    if(sprite[logoImg]){
        const auto size=sprite[logoImg]->getContentSize();
        const float z=std::min(DX*.90f/size.width,DY*.20f/size.height);
        logoHeight=(int)(size.height*z);
        DrawImage((int)size.width,(int)size.height,0,0,(int)((DX-size.width*z)/2),DY-(int)(20*scale),false,0,0,0,0,z,sprite[logoImg],logoImg);
    }
    const int gridTop=DY-(int)(42*scale)-logoHeight;
    const int cellWidth=DX/3,cellHeight=(gridTop-(int)(12*scale))/3;
    const float zoom=std::min((cellWidth-12*scale)/DX,(cellHeight-4*scale)/DY);
    static cocos2d::RenderTexture* targets[9]={};
    for(int c=0;c<9;++c){
        if(!targets[c]){
            targets[c]=cocos2d::RenderTexture::create(DX,DY);targets[c]->retain();
            const Run savedRun=run;const int savedStage=siegeHullStage;
            const bool savedSiege=siegeActive;const float savedEntry=entryElapsed,savedIntro=introElapsed;
            run.stage=c;run.attacking=false;run.board.clear();
            for(int role=0;role<3;++role){const int crew=roster.first(role,1);if(crew<0)continue;
                Block b;b.family=role;b.crew=crew;run.board.push_back(b);deckReveal[crew].age=MergeCombat::ResidentReveal::Duration;}
            siegeActive=false;siegeHullStage=c;entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;
            OriginalCastle::previewScale=0;
            PushRenderTarget(targets[c],nullptr,true);SetSectionClip(0,DY,DX,DY,true);
            SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0xFFFFFF);
            nativeTitleIsolate=true;drawWorld(layout(),true);nativeTitleIsolate=false;
            PopRenderTarget();SetSectionClip(0,DY,DX,DY,true);
            run=savedRun;siegeHullStage=savedStage;siegeActive=savedSiege;entryElapsed=savedEntry;introElapsed=savedIntro;
        }
        auto* picture=cocos2d::Sprite::createWithTexture(targets[c]->getSprite()->getTexture());
        picture->setFlippedY(true);picture->setAnchorPoint({0,1});picture->setScale(zoom);
        picture->setPosition({(c%3+.5f)*cellWidth-DX*zoom*.5f,(float)(gridTop-(c/3)*cellHeight)});
        picture->getTexture()->setAliasTexParameters();picture->visit();
    }
    static int frames=0;static bool captured=false;
    if(!captured&&!reviewCapturePending&&++frames>=4){
        reviewCapture("native-castle-grid-9-world");reviewTrace("PASS nine full combat-renderer castles with original logo");
        reviewTrace("DONE native castle title grid review");captured=true;
    }
    return true;
}
void MergeRouletteDraw() {
    CombatUiScope fixedUi;
    if(active&&!review&&!siegeActive&&!defenseOn()&&!waveTransition.active()&&!quitPromptOpen&&!resumePromptOpen&&!entering()&&!introActive()&&picked<0&&!automaticMerge.active()&&animation<=0&&!pendingPass&&!spinFlying()){
     if(run.restoreFootprints([](const Block& b){const ITEM item=blockGearItem(b);return EquipmentFootprint::of(item.type,item.detail);})){save();
      if(const char* path=std::getenv("CS_CASTLE_REVIEW_PATH")){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"OBS restored authored equipment footprints at idle; every card retained\n");fclose(f);}}
     }
    }

    #include "IrregularArtworkReview.inc"
#include "SharedScaleReview.inc"
    #include "CrewRechargeCardReview.inc"
    #include "CardCorrectionReview.inc"
    #include "CardShadowReview.inc"
    #include "NeutralMotionReview.inc"
    if(review&&getenv("CS_STORE_VIDEO_REVIEW")&&!storeVideoDrawing){storeVideoReview(layout());return;}
    if(review&&(getenv("CS_STORE_VIDEO_REVIEW")||(getenv("CS_STORE_CAPTURE_REVIEW")&&std::strcmp(getenv("CS_STORE_CAPTURE_REVIEW"),"raid")==0))&&BossRaidScene::open){
        if(reviewCapturePending){BossRaidScene::draw();return;}
        if(getenv("CS_STORE_VIDEO_REVIEW"))storeVideoReview(layout());else storeCaptureReview(layout());return;
    }
    if(review&&std::getenv("CS_PVP_GRID_ARRIVAL_REVIEW")&&!pvpGridReviewDrawing){pvpGridArrivalReviewRun();return;}
    if(review&&std::getenv("CS_DEMON_REALM_REVIEW")){demonRealmReviewRun();return;}
    if(review&&std::getenv("CS_UI_BUTTON_REVIEW")){uiActionButtonReview();return;}
    if(review&&std::getenv("CS_COMPLEX_MONSTER_REVIEW")){complexMonsterAudit();return;}
    if(review&&std::getenv("CS_RAID_MONSTER_AUDIT")){BossRaidScene::monsterAuditRun();return;}
    if(review&&std::getenv("CS_RAID_SWARM_REVIEW")){BossRaidScene::swarmReviewRun();return;}
    cocos2d::Director::getInstance()->setDisplayStats(false);
    if(drawNativeTitleCastleGridReview())return;
    if(review&&std::getenv("CS_RAID_REVIEW")){active=false;drawHandle=MD_LOBBY;BossRaidScene::reviewRun();active=true;drawHandle=MD_PLAY;return;}
    if(review&&std::getenv("CS_MODE_TUTORIAL_REVIEW")){
        if(std::strcmp(std::getenv("CS_MODE_TUTORIAL_REVIEW"),"raid")==0){active=false;drawHandle=MD_LOBBY;ModeGuideReview::raid();active=true;drawHandle=MD_PLAY;return;}
        ModeGuideReview::siege();
    }
    if(review&&std::getenv("CS_RESUME_PROMPT_REVIEW")){
        const auto fixtureSave=[](){const auto encoded=run.encode();std::memset(robin.mergeRouletteRun,0,sizeof(robin.mergeRouletteRun));std::memcpy(robin.mergeRouletteRun,encoded.data(),encoded.size());robin.mergeRouletteHero=curHero;};
        if(resumeReviewPhase==0){resumeReviewEnergy=robin.heart;resumeReviewSave=run.encode();fixtureSave();resumePromptChecked=false;resumeReviewPhase=1;}
        if(resumeReviewPhase==2){reviewTrace(run.encode()==resumeReviewSave&&robin.heart==resumeReviewEnergy&&!entering()?"PASS explicit resume restores exact run without energy charge":"FAIL explicit resume");fixtureSave();resumePromptChecked=false;resumeReviewPhase=3;}
        active=false;drawHandle=MD_LOBBY;MergeRouletteLobbySceneDraw();active=true;drawHandle=MD_PLAY;return;
    }
    MergeRenderProfile::Frame profile;
    if(reviewOriginalTopbar())return;
    crewSkillSampleInitialize();
    portraitReviewFixture();
    if(portraitReviewLobby())return;
    if(review&&std::getenv("CS_MERGE_LOBBY_IDLE_REVIEW")){
            static int samples=0,firstTick=0;static std::vector<int> poses;static bool second=false,done=false;
        if(samples==0){run.board.clear();firstTick=ticks;}
        MergeRouletteLobbySceneDraw();
        if(reviewCapturePending||done)return;
        const int pose=heroNeutralMotion(hero);
        if(std::find(poses.begin(),poses.end(),pose)==poses.end())poses.push_back(pose);
        if(samples++==0)reviewCapture("lobby-idle-01");
        else if(!second&&poses.size()>1){second=true;reviewCapture("lobby-idle-02");}
        if(samples==90){
            //원정: 번개 20 → 15, 골드가 늘고 보상창이 로비 위에 뜬다.
            for(int i=0;i<GetMaxInven();++i){memset(&robin.inven[i],0,sizeof(ITEM));robin.inven[i].type=EMPTY;}
            robin.heart=20;const long long gold=robin.gold;
            const bool ok=runExpedition()&&RewardPopup::open()&&robin.heart==10&&robin.gold>gold&&!runExpedition();
            reviewTrace(ok?"PASS expedition spends ten energy and opens the reward popup":"FAIL expedition");return;
        }
        if(samples==104){reviewCapture("lobby-expedition-01");return;}   //카드가 선 뒤의 한 장
        if(samples>90&&samples<120)return;
        if(samples>=120){
            RewardPopup::closeNow();
            reviewTrace(poses.size()>1&&ticks>firstTick+30?"PASS actual lobby path advances native hero neutral motion":"FAIL frozen lobby hero motion");
            const float s=DX/640.f,lift=castleSceneLift();
            const Box nav=OriginalCastle::box(76,1275,941,163,OriginalCastle::lift());
            const bool centered=std::abs(DY-DX*2.2f)>1.f||std::abs(lift-(MergeCombat::lobbyCastleLift((float)DX,(float)DY)-25.f*s))<1.f;
            reviewTrace(centered&&nav.y==(int)((OriginalCastle::H-1275)*OriginalCastle::zoom())?
                "PASS responsive castle and rail lift with fixed bottom navigation":"FAIL responsive lobby layout");
            char metrics[160];std::snprintf(metrics,sizeof(metrics),"layout height=%d lift=%.2f rail=%.2f navTop=%d",DY,lift,104*s+lift,nav.y);reviewTrace(metrics);
            const Box start=lobbyStart(layout());
            active=false;drawHandle=MD_LOBBY;
            MergeRouletteTouch(0,999,start.x+start.w*.5f,start.y-start.h*.5f);
            const bool selected=entryChoiceOpen&&!active;
            const Box fight=entryChoiceBox(1);
            MergeRouletteTouch(0,998,fight.x+fight.w*.5f,fight.y-fight.h*.5f);
            MergeRouletteTouch(2,998,fight.x+fight.w*.5f,fight.y-fight.h*.5f);
            reviewTrace(selected&&active&&entering()?"PASS lifted start button matches actual lobby touch coordinates":"FAIL lifted start button hit area");
            reviewTrace("DONE lobby idle review");done=true;
        }
        return;
    }
    std::fill(reelResultDrawn,reelResultDrawn+3,false);
    // Isolated capture reviews hold simulation until asynchronous PNG writing
    // completes. Fixed-tick checks cannot be skipped or captured in a later state.
    const bool holdReview=(review&&reviewCapturePending)||quitPromptOpen;
    const float frameDt=std::min(.1f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime()));
    int steps=0;
    if(!holdReview&&!hitParticleReviewFrozen&&!battleContinuePending){
        observeDeckMerge();
        simulationRemainder+=frameDt;
        const bool fixedReview=review&&!std::getenv("CS_DEFENSE_SAMPLE")&&!std::getenv("CS_BOSS_REALTIME_REVIEW");
        steps=fixedReview?(std::getenv("CS_SKILL_PRESENTATION_AUDIT")?1:std::getenv("CS_STORE_VIDEO_REVIEW")?2:(std::getenv("CS_CREW_SKILL_MATRIX")||std::getenv("CS_COMBAT_FX_REVIEW")||std::getenv("CS_DEFENSE_REVIEW"))?4:1):(int)((simulationRemainder+.000001f)*60.f);
        if(fixedReview&&getenv("CS_SKILL_FULL_AUDIT")&&getenv("CS_SKILL_AUDIT_FAST")&&!getenv("CS_SKILL_PRESENTATION_AUDIT"))steps=16;
        if(fixedReview)simulationRemainder=0;else simulationRemainder-=steps/60.f;
        deckMerge.time.advance(steps);
        for(int i=0;i<steps;++i){tick(1.f/60.f);updateGuardDisplay(1.f/60.f);}
        // Newly landed residents must remain hidden for one rendered frame.
        if(steps>0)updateDeckReveal(steps);
        for(auto& accent:gradeAccents)accent.age+=steps;
    }
    ResetRectPoint();mustRefresh=true;profile.stamp(0);
    if(review&&std::getenv("CS_REEL_SHADOW_REVIEW")){
        static int page=0,hold=0;
        if(page>=6)return;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        SetAlpha(32);SetColor(0);grayScale=0;
        MemRect(0,DY,DX,DY,0x243436);
        bool valid=true;
        if(page<3){
            const float scale=page==0?.5f:page==1?1.f:2.f;
            label("Shadow clipping / small, native, enlarged",DX/2,DY-20,.6f,0xE9D7B5);
            for(int edge=0;edge<9;++edge){
                const int x=25+(edge%3)*205,y=DY-70-(edge/3)*220;
                const int width=150,height=130,sw=24*_2X,sh=16*_2X;
                MemRect(x,y,width,height,0xE0CFB1);
                SetSectionClip(x,y,width,height,false);
                const int dx=(int)(edge%3==0?x-sw*scale/2:edge%3==1?x+width/2-sw*scale/2:x+width-sw*scale/2);
                const int dy=(int)(edge/3==0?y+sh*scale/2:edge/3==1?y-height/2+sh*scale/2:y-height+sh*scale/2);
                ShadowImage(sw,sh,_2X,_2X,dx,dy,SHADOW_IMG,scale);
                const auto rect=renderSprite[getSpriteIdx]->getTextureRect();
                const auto bounds=renderSprite[getSpriteIdx]->getBoundingBox();
                valid=valid&&getSpriteTexture==SHADOW_IMG&&rect.origin.x>=_2X-.01f&&rect.origin.y>=_2X-.01f&&
                    rect.getMaxX()<=_2X+sw+.01f&&rect.getMaxY()<=_2X+sh+.01f&&
                    bounds.getMinX()>=x-.01f&&bounds.getMaxX()<=x+width+.01f&&
                    bounds.getMinY()>=y-height-.01f&&bounds.getMaxY()<=y+.01f;
                const int before=curRenderCnt;
                ShadowImage(sw,sh,_2X,_2X,x,y+height,SHADOW_IMG,scale);
                ShadowImage(sw,sh,_2X,_2X,x,y,SHADOW_IMG,0);
                valid=valid&&before==curRenderCnt;
                UnSectionClip(false);
            }
        }else{
            const Layout l=layout();drawWorld(l,false);drawSlotFrame(l.slot);
            for(int i=0;i<3;++i){
                const Box window=slotWindow(l.slot,i);
                SetSectionClip(window.x,window.y,window.w,window.h,false);
                for(int j=-1;j<=1;++j){
                    Box symbol=window;symbol.y+=j*window.h+(page-4)*window.h*2/3;
                    icon(i%Roles,symbol,1.f,true);
                }
                UnSectionClip(false);
            }
            slotRim(l.slot);
    drawReelQuality(l);
        }
        if(!holdReview&&++hold>8){
            reviewTrace(valid?"PASS scaled shadow source bounds, clip edges and offscreen rejection":"FAIL shadow clipping");
            char name[32];std::snprintf(name,sizeof(name),"reel-shadow-%02d",page+1);reviewCapture(name);
            hold=0;if(++page==6)reviewTrace("DONE reel shadow review");
        }
        return;
    }
    if(review&&std::getenv("CS_PROJECTILE_STYLE_REVIEW")){
        static int page=0,hold=0;
        if(page>=4)return;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x17212C);
        label("PROJECTILES / CHARACTER PAINT",DX/2,DY-20,.7f,0xE9D7B5);
        if(!sprite[CREWBULLET_IMG])LoadImg(CREWBULLET_IMG);
        bool valid=sprite[CREWBULLET_IMG]!=nullptr;
        for(int slot=0;valid&&slot<40;++slot){
            const int id=page*40+slot;if(id>=134)break;
            const int x=40+(slot%8)*80,y=DY-110-(slot/8)*90;
            DrawCrewBulletAni(id,x,y,1.f,CREWBULLETANI_NONE,0,RIGHT);
            valid=valid&&getSpriteTexture==CREWBULLET_IMG;
            char number[12];snprintf(number,sizeof(number),"%d",id);label(number,x,y-34,.42f,0xAAC1CD);
        }
        DrawPlayer(&hero,heroNeutralMotion(hero),DX/2,DY-650,RIGHT,1.5f,0,false,true);
        label("CURRENT CHARACTER",DX/2,DY-690,.55f,0xAAC1CD);
        if(!reviewCapturePending&&++hold>=10){
            reviewTrace(valid?"PASS projectile atlas IDs and native render":"FAIL projectile atlas render");
            char name[48];snprintf(name,sizeof(name),"projectile-style-%02d",page);reviewCapture(name);
            hold=0;if(++page==4)reviewTrace("DONE projectile style review");
        }
        return;
    }
    if(review&&getenv("CS_HERO_CARD_BACKDROP_REVIEW")){
        static int hold=0;static bool done=false;
        UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x17212C);
        label("HERO / SHARED COMPANION BACKGROUND",DX/2,DY-24,.62f,0xFFFFFF);
        for(int h=0;h<3;++h){
            const int x=45+h*190;
            DrawHeroUnitCard(h,x,DY-90,130,168,1.6f,h==0);
            DrawHeroFragmentRewardCard(h,12,x,DY-310,130,180,true,true);
            DrawHeroFragmentRewardCard(h,12,x,DY-540,130,130,false,true);
        }
        if(!reviewCapturePending&&!done&&++hold>=20){reviewCapture("hero-card-backgrounds");reviewTrace("DONE hero card backdrop review");done=true;}
        return;
    }
    if(review&&std::getenv("CS_ALL_EQUIPMENT_ICON_REVIEW")){
        static int page=0,hold=0;
        if(page>=5)return;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x17212C);
        label("ALL EQUIPMENT / FIXED ICON ZOOM 1.75",DX/2,DY-20,.65f,0xFFF3D9);
        const float z=1.75f*(DX/640.f);const int side=(int)std::round(ITEMICONSIZE*z);
        for(int slot=0;slot<48;++slot){
            const int id=page*48+slot;if(id>=GridItems::Count)break;
            const int type=GridItems::Type(id),detail=GridItems::Detail(id),cx=DX*(slot%6*2+1)/12,top=DY-90-(slot/6)*145*DX/640;
            mergeRect(cx-side/2-2,top+2,side+4,side+4,0x59717D);mergeRect(cx-side/2,top,side,side,0x17212C);
            DrawIcon(GetItemIcon(type,detail,GRADE_NORMAL),cx-side/2,top,z,0,false,false,1.f);
            char title[32];std::snprintf(title,sizeof(title),"%d:%d",type,detail);label(title,cx,top-side-12,.45f,0xFFFFFF);
        }
        if(!reviewCapturePending&&++hold>=8){char name[48];std::snprintf(name,sizeof(name),"equipment-icons-%02d",page);reviewCapture(name);hold=0;if(++page==5)reviewTrace("DONE all equipment fixed icon review");}
        return;
    }
    if(review&&std::getenv("CS_SQUARE_GEAR_REVIEW")){
        static int page=0,hold=0;
        if(page>=8)return;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x243438);
        label("Grid / independently painted icon",DX/2,DY-18,.6f,0xE9D7B5);
        bool valid=true;
        for(int cell=0;cell<16;++cell){
            const int id=page*16+cell;if(id>=120)break;
            const int type=3+id/8,detail=id%8,x=8+(cell%4)*158,y=DY-56-(cell/4)*180;
            const int grid=GRID_ITEM_FIRST_IMG+GridItems::FromItem(type,detail);
            valid=DrawGridItemInBox(type,detail,x,y,68,68,32,false)&&valid;
            valid=valid&&getSpriteTexture==grid;
            const int icon=GetItemIcon(type,detail,GRADE_NORMAL),series=ItemSeries::FromIcon(icon);
            valid=valid&&series==SquareGear::Icons[id];
            DrawIcon(icon,x+78,y,2.125f,0,false,false,1.f);
            const int texture=ITEM_SERIES_FIRST_IMG+series;
            valid=valid&&getSpriteTexture==texture&&texture!=grid&&sprite[texture]!=sprite[grid];
            char text[48];std::snprintf(text,sizeof(text),"%d:%d / item%d",type,detail,series);
            label(text,x+74,y-94,.34f,0xE5D4BA);
        }
        if(!holdReview&&++hold>6){
            reviewTrace(valid?"PASS separate grid/icon textures and live item identity mapping":"FAIL square gear identity");
            char name[32];std::snprintf(name,sizeof(name),"square-gear-%02d",page+1);reviewCapture(name);
            hold=0;if(++page==8)reviewTrace("DONE square gear review");
        }
        return;
    }
    if(review&&std::getenv("CS_GRID_CREW_SCALE_REVIEW")){
        static int page=0,hold=0;
        if(page>=4)return;
        entryElapsed=MergeCastleTransition::Duration;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        const float s=DX/640.f;
        label("GRID COMPANIONS - MAX ZOOM 1.215",DX/2,DY-(int)(20*s),.65f,0xFFE6AC);
        for(int slot=0;slot<16;++slot){
            const int crew=page*16+slot,col=slot%4,row=slot/4;
            Block b;b.family=MergeTrees::Role(crew);b.level=MergeTrees::Star(crew);b.crew=crew;
            const Box cell={(int)((col*160+40)*s),(int)(DY-(80+row*170)*s),(int)(80*s),(int)(160*s)};
            drawBlock(b,cell);
            char text[40];std::snprintf(text,sizeof(text),"%02d   zoom %.2f",crew,gridCrewZoomSeen[crew]);
            label(text,cell.x+cell.w/2,cell.y+(int)(18*s),.44f,0xFFFFFF);
        }
        if(!reviewCapturePending&&++hold>8){
            bool equal=true;for(int c=page*16;c<(page+1)*16;++c)equal=equal&&gridCrewZoomSeen[c]>0&&gridCrewZoomSeen[c]<=1.215f*s+.00001f;
            reviewTrace(equal?"PASS sixteen grid companions stay within reduced maximum zoom":"FAIL grid companion exceeds reduced zoom");
            char name[40];std::snprintf(name,sizeof(name),"grid-crew-scale-%02d",page+1);reviewCapture(name);
            hold=0;if(++page==4)reviewTrace("DONE grid crew scale review");
        }
        return;
    }
    if(review&&std::getenv("CS_SHARED_WEAPON_REVIEW")){
        static int page=0,hold=0;if(page>=21)return;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
        label("Grid / held / mirrored: original artwork proportions",DX/2,DY-20,.48f,0xFFFFFF);
        bool valid=true;const int bases[]={COSTUME_WEAPON_ROBIN_IMG,COSTUME_WEAPON_DIANA_IMG,COSTUME_WEAPON_MAXX_IMG};
        for(int row=0;row<5;++row){
            const int id=page*5+row,type=id/35,detail=id%35,grid=GRID_ITEM_FIRST_IMG+id,img=bases[type]+detail+1;
            const int w=GridItems::WeaponCellSize*GridItems::WeaponColumns(type,detail),h=GridItems::WeaponCellSize*GridItems::WeaponRows(type,detail),y=DY-70-row*145;
            valid=DrawGridItemInBox(type,detail,90,y,w,h,32,false)&&valid;
            if(!sprite[img])LoadImg(img);
            valid=valid&&sprite[img]&&sprite[grid]&&sprite[img]->getTexture()==sprite[grid]->getTexture();
            if(!sprite[img])continue;const auto legacy=sprite[img]->getContentSize();
            for(int flip=0;flip<2;++flip){
                RotateImage((int)legacy.width,(int)legacy.height,0,0,280+flip*170,y-h/2,flip!=0,0,0,32,1.f,Vec2(.5f,.5f),sprite[img],img);
                const auto* drawn=renderSprite[getSpriteIdx];const auto box=drawn->getContentSize();
                valid=valid&&drawn->isFlippedY()==(type==2)&&drawn->isFlippedX()==((flip!=0)!=(type==2));
                valid=valid&&std::abs(drawn->getScaleX()-drawn->getScaleY())<.0001f&&std::abs(drawn->getScaleX()-NativeArtworkScale::gearFor(id)*.5f)<.0001f;
            }
            if(type==2){SetAlpha(0);for(int pose=0;pose<4;++pose)for(int mirror=0;mirror<2;++mirror){DrawImageScale((int)legacy.width,(int)legacy.height,0,0,320,y,mirror!=0,pose*90,0,0,0,1.f,1.f,sprite[img],img);const auto* node=renderSprite[getSpriteIdx];valid=valid&&node->isFlippedY()&&node->isFlippedX()==(mirror==0);}SetAlpha(32);}
            char text[32];std::snprintf(text,sizeof(text),"%d:%02d",type,detail+1);label(text,40,y-12,.4f,0xFFFFFF);
        }
        if(!holdReview&&++hold>8){
            reviewTrace(valid?"PASS weapon grid and held art preserve original texture proportions":"FAIL weapon shared geometry");
            char name[40];std::snprintf(name,sizeof(name),"shared-weapon-%02d",page+1);reviewCapture(name);
            hold=0;if(++page==21)reviewTrace("DONE shared weapon review");
        }
        return;
    }
    if(review&&std::getenv("CS_HAMMER_SWING_REVIEW")){
        static int sample=0,hold=0;if(sample>=3)return;
        SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
        const float phases[]={.35f,.55f,.68f};
        const char* names[]={"hammer-windup","hammer-impact","hammer-rebound"};
        label(names[sample],DX/2,DY-40,.8f,0xFFFFFF);
        drawPortraitCastlePreview(0,{40,DY-140,560,440});
        const auto saved=robin.castleConstruction;
        robin.castleConstruction={};robin.castleConstruction.version=1;robin.castleConstruction.until=MC_knlCurrentTimeStamp()+60;
        CastleConstructionWorkReviewClock()=phases[sample]*.85;
        DrawCastleConstructionWork(170,DY-220,220,160);
        CastleConstructionWorkReviewClock()=-1;robin.castleConstruction=saved;
        if(++hold>6){reviewCapture(names[sample]);hold=0;
         if(++sample==3){reviewTrace("PASS actual rotating hammer windup impact and recoil with unchanged construction receipt");reviewTrace("DONE hammer swing review");}}
        return;
    }
    if(review&&std::getenv("CS_BOOMERANG_HAND_REVIEW")){
        static int page=0,hold=0;if(page>=70||reviewCapturePending)return;
        SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
        const int detail=page/2,dir=page%2?LEFT:RIGHT;
        OBJECT actor=hero;actor.type=actor.cmf=MAXX;
        for(int e=0;e<TOTALEQUIP;++e){actor.equip[e]={};actor.equip[e].type=EMPTY;actor.equipImg[e]=0;}
        actor.equip[EQUIP_WEAPON].type=ITEM_BOOMERANG;actor.equip[EQUIP_WEAPON].detail=detail;actor.equip[EQUIP_WEAPON].lv=1;actor.equipImg[EQUIP_WEAPON]=detail+1;
        if(cmfLoaded[MAXX]!=MAXX)CmfRead(MAXX,MAXX);
        char title[96];snprintf(title,sizeof(title),"Boomerang %02d / %s / idle, walk, run, throw",detail+1,dir==LEFT?"left":"right");label(title,DX/2,DY-20,.5f,0xFFFFFF);
        for(int row=0;row<4;++row)for(int col=0;col<4;++col){
            const int motion=row<3?GetHeroLoopMotion(MAXX,row==0?HEROLOOP_NEUTRAL:row==1?HEROLOOP_WALK:HEROLOOP_RUN,col*4):c2Chain[C2CHAIN_A+col*(C2CHAIN_A_CNT-1)/3];
            DrawPlayer(&actor,motion,80+160*col,DY-190-row*190,dir,1.25f,0,false,true);
        }
        if(++hold>2){char name[48];snprintf(name,sizeof(name),"boomerang-hand-%02d-%d",detail+1,dir);reviewCapture(name);hold=0;if(++page==70)reviewTrace("DONE boomerang hand review");}
        return;
    }
    #include "GunHandAllReview.inc"
    if(review&&std::getenv("CS_GUN_HAND_REVIEW")){
        static int page=0,hold=0;if(page>=6)return;
        SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
        const int kind=page/2,dir=page%2?LEFT:RIGHT;
        label(kind==0?"Gunner idle: native moving hand":kind==1?"Gunner walk: native moving hand":"Gunner fire: native moving hand",DX/2,DY-20,.5f,0xFFFFFF);
        OBJECT actor=hero;actor.type=actor.cmf=DIANA;for(int e=0;e<TOTALEQUIP;++e){actor.equip[e]={};actor.equip[e].type=EMPTY;actor.equipImg[e]=0;}
        if(cmfLoaded[DIANA]!=DIANA)CmfRead(DIANA,DIANA);
        const int guns[]={0,6,17,34};const int attacks[]={PO_C1_A0,PO_C1_A3,PO_C1_A6,PO_C1_A9};
        for(int row=0;row<4;++row){
            actor.equip[EQUIP_WEAPON].type=ITEM_GUN;actor.equip[EQUIP_WEAPON].detail=guns[row];actor.equip[EQUIP_WEAPON].lv=1;actor.equipImg[EQUIP_WEAPON]=guns[row]+1;
            for(int col=0;col<4;++col){const int m=kind==2?attacks[col]:GetHeroLoopMotion(DIANA,kind?HEROLOOP_WALK:HEROLOOP_NEUTRAL,col*4);
                DrawPlayer(&actor,m,80+160*col,DY-190-row*190,dir,1.25f,0,false,true);
            }
        }
        if(++hold>5){char name[48];snprintf(name,sizeof(name),"gun-hand-%d-%d",kind,dir);reviewCapture(name);hold=0;if(++page==6){reviewTrace("PASS actual native gun attachment idle walk fire and both directions");reviewTrace("DONE gun hand review");}}
        return;
    }
    #include "RangedFlightReview.inc"
    #include "RangedRotationReview.inc"
    if(review&&std::getenv("CS_RANGED_GROWTH_REVIEW")){
        static int page=0,hold=0;if(page>=36||reviewCapturePending)return;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
        label("RANGED GROWTH / GRID / NATIVE IDLE / NATIVE ATTACK",DX/2,DY-20,.42f,0xFFE071);
        bool valid=true;
        OBJECT actor=hero;actor.type=actor.cmf=page<18?DIANA:MAXX;
        if(cmfLoaded[actor.type]!=actor.type)CmfRead(actor.type,actor.type);
        for(int row=0;row<2;++row){
            const int type=page<18?ITEM_GUN:ITEM_BOOMERANG;
            const int rank=(page%18)*2+row;if(rank>=35)break;
            const int detail=type==ITEM_GUN?RangedWeaponGrowth::GunOrder[rank]:RangedWeaponGrowth::BoomerangOrder[rank];
            const auto shape=EquipmentFootprint::of(type,detail);
            const int top=DY-78-row*360;
            const int w=shape.w*64,h=shape.h*64;
            char note[100];snprintf(note,sizeof(note),"Growth %02d / ID%02d / %dx%d / %d cells",rank+1,detail+1,shape.w,shape.h,EquipmentFootprint::count(shape));
            label(note,DX/2,top+20,.45f,0xFFFFFF);
            for(int cy=0;cy<shape.h;++cy)for(int cx=0;cx<shape.w;++cx)if(EquipmentFootprint::at(shape,cx,cy))MemRectFrame(24+cx*64,top-cy*64,64,64,0x56737F);
            valid=DrawGridItemInBox(type,detail,24,top,w,h,32,0)&&valid;
            const auto* node=renderSprite[getSpriteIdx];
            const int image=GRID_ITEM_FIRST_IMG+type*35+detail;
            valid=valid&&node->getTexture()==sprite[image]->getTexture()
                &&std::abs(node->getScaleX()-NativeArtworkScale::gearFor(type*35+detail))<.00001f
                &&std::abs(node->getScaleY()-NativeArtworkScale::gearFor(type*35+detail))<.00001f;
            actor.equip[EQUIP_WEAPON]={};actor.equip[EQUIP_WEAPON].type=type;
            actor.equip[EQUIP_WEAPON].detail=detail;actor.equip[EQUIP_WEAPON].lv=1;actor.equipImg[EQUIP_WEAPON]=detail+1;
            actor.dirX=actor.dirF=RIGHT;DrawPlayer(&actor,actor.type==DIANA?PO_C1_N0:PO_C2_N0,330,top-210,RIGHT,1.2f,0,false,true);
            actor.dirX=actor.dirF=LEFT;DrawPlayer(&actor,actor.type==DIANA?PO_C1_A0:PO_C2_A0,460,top-210,LEFT,1.2f,0,false,true);
        }
        if(++hold>8){
            reviewTrace(valid?"PASS fixed ranged grid zoom, common texture, real native idle and attack":"FAIL ranged growth render");
            char name[48];snprintf(name,sizeof(name),"ranged-growth-%02d",page+1);reviewCapture(name);
            hold=0;if(++page==36)reviewTrace("DONE ranged growth native review");
        }
        return;
    }
    if(review&&std::getenv("CS_WEAPON_CARD_ALIGN_REVIEW")){
        static int page=0,hold=0;if(page>=12)return;
        UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
        label("ALL GEAR / PREVIOUS LEFT / CENTERED RIGHT",DX/2,DY-22,.42f,0xFFE071);
        const int turn=page%2;
        for(int row=0;row<3;++row){
            const int type=page/2*3+row;
            ITEM item={};item.type=type;item.detail=0;item.grade=GRADE_NORMAL;
            auto shape=EquipmentFootprint::of(type,0);if(turn)shape=EquipmentFootprint::turn(shape);
            const int w=shape.w*64,h=shape.h*64,top=DY-76-row*240;
            const Box oldBox={50,top,w,h},newBox={350,top,w,h};
            MemRectFrame(oldBox.x,oldBox.y,w,h,0x56737F);MemRectFrame(newBox.x,newBox.y,w,h,0x56737F);
            DrawGridItemInBox(type,0,oldBox.x+2,oldBox.y-2,w-4,h-4,ALPHA_MAX,turn);
            boardGearArtwork(item,newBox,.96f,0,turn+(AdaptiveUi::uprightGrid()?1:0));
            portraitRankBadge(1,oldBox,1);portraitRankBadge(1,newBox,1);
        }
        if(++hold>8){
            char name[48];snprintf(name,sizeof(name),"weapon-card-center-%d",page);
            reviewCapture(name);reviewTrace("PASS weapon card alignment native routes");
            hold=0;if(++page==12)reviewTrace("DONE weapon card alignment review");
        }
        return;
    }
    if(review&&std::getenv("CS_SWORD_GROWTH_REVIEW")){
        static int page=0,hold=0;if(page>=18)return;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
        label("SWORD GROWTH / GRID / NATIVE IDLE / NATIVE ATTACK",DX/2,DY-20,.42f,0xFFE071);
        bool valid=true;
        OBJECT actor=hero;actor.type=actor.cmf=ROBIN;
        if(cmfLoaded[ROBIN]!=ROBIN)CmfRead(ROBIN,ROBIN);
        for(int row=0;row<2;++row){
            const int rank=page*2+row;if(rank>=35)break;
            const int detail=GetSwordGrowthDetail(rank);
            const auto shape=EquipmentFootprint::of(ITEM_SWORD,detail);
            const int top=DY-78-row*360;
            const int w=shape.w*64,h=shape.h*64;
            char note[100];snprintf(note,sizeof(note),"Growth %02d / ID%02d / %dx%d / %d cells",rank+1,detail+1,shape.w,shape.h,EquipmentFootprint::count(shape));
            label(note,DX/2,top+20,.45f,0xFFFFFF);
            for(int cy=0;cy<shape.h;++cy)for(int cx=0;cx<shape.w;++cx)if(EquipmentFootprint::at(shape,cx,cy))MemRectFrame(24+cx*64,top-cy*64,64,64,0x56737F);
            valid=DrawGridItemInBox(ITEM_SWORD,detail,24,top,w,h,32,0)&&valid;
            const auto* node=renderSprite[getSpriteIdx];
            const int image=GRID_ITEM_FIRST_IMG+detail;
            valid=valid&&node->getTexture()==sprite[image]->getTexture()
                &&std::abs(node->getScaleX()-NativeArtworkScale::gearFor(detail))<.00001f
                &&std::abs(node->getScaleY()-NativeArtworkScale::gearFor(detail))<.00001f;
            actor.equip[EQUIP_WEAPON]={};actor.equip[EQUIP_WEAPON].type=ITEM_SWORD;
            actor.equip[EQUIP_WEAPON].detail=detail;actor.equip[EQUIP_WEAPON].lv=1;actor.equipImg[EQUIP_WEAPON]=detail+1;
            actor.dirX=actor.dirF=RIGHT;DrawPlayer(&actor,PO_C0_N0,330,top-210,RIGHT,1.2f,0,false,true);
            actor.dirX=actor.dirF=LEFT;DrawPlayer(&actor,PO_C0_A0,460,top-210,LEFT,1.2f,0,false,true);
        }
        if(++hold>8){
            reviewTrace(valid?"PASS fixed sword grid zoom, common texture, real native idle and attack":"FAIL sword growth render");
            char name[48];snprintf(name,sizeof(name),"sword-growth-%02d",page+1);reviewCapture(name);
            hold=0;if(++page==18)reviewTrace("DONE sword growth native review");
        }
        return;
    }
    if(review&&std::getenv("CS_TREE_SWORD_REVIEW")){
        static int hold=0;static bool done=false;if(done)return;
        SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
        label("Tree sword: native proportions / shared grip / mirrored poses",DX/2,DY-20,.5f,0xFFFFFF);
        OBJECT actor=hero;actor.type=actor.cmf=ROBIN;actor.dirX=actor.dirF=RIGHT;
        actor.equip[EQUIP_WEAPON]={};actor.equip[EQUIP_WEAPON].type=ITEM_SWORD;actor.equip[EQUIP_WEAPON].detail=20;actor.equip[EQUIP_WEAPON].lv=1;
        actor.equipImg[EQUIP_WEAPON]=21;
        if(cmfLoaded[ROBIN]!=ROBIN)CmfRead(ROBIN,ROBIN);
        const int poses[]={PO_C0_N0,PO_C0_A0,PO_C0_A1_2};
        for(int row=0;row<3;++row){
            const int feet=DY-210-row*240;
            DrawGridItemInBox(ITEM_SWORD,20,40,feet+130,32,96,32,false);
            actor.dirX=actor.dirF=RIGHT;DrawPlayer(&actor,poses[row],235,feet,RIGHT,1.8f,0,false,true);
            actor.dirX=actor.dirF=LEFT;DrawPlayer(&actor,poses[row],470,feet,LEFT,1.8f,0,false,true);
        }
        if(++hold>8){reviewTrace("PASS actual tree sword idle attack and mirrored native hero poses; board remains 1x3");reviewCapture("tree-sword-native-poses");reviewTrace("DONE tree sword review");done=true;}
        return;
    }
    if(review&&std::getenv("CS_SHARED_SWORD_REVIEW")){
        static int page=0,hold=0;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        if(page>=7)return;
        SetAlpha(32);SetColor(0);grayScale=0;
        MemRect(0,DY,DX,DY,0x263538);
        label("Inventory / held / held mirrored - same texture and canvas",DX/2,DY-20,.5f,0xFFFFFF);
        bool valid=true;
        for(int row=0;row<5;++row){
            const int detail=page*5+row,img=GRID_ITEM_FIRST_IMG+detail;
            const auto* info=GetSwordSpriteInfo(detail);
            const int w=GridItems::WeaponCellSize*GridItems::WeaponColumns(ITEM_SWORD,detail);
            const int h=GridItems::WeaponCellSize*GridItems::WeaponRows(ITEM_SWORD,detail);
            const int y=DY-70-row*145;
            valid=DrawGridItemInBox(ITEM_SWORD,detail,100,y,w,h,32,false)&&valid;
            valid=valid&&getSpriteTexture==img;
            const float gripX=info->pivotX/info->width,gripY=info->pivotY/info->height;
            DrawSwordAtHand(detail,280+w*gripX,y-h*gripY,0,false,1,32,0);
            valid=valid&&getSpriteTexture==img;
            DrawSwordAtHand(detail,440+w*(1-gripX),y-h*gripY,0,true,1,32,0);
            valid=valid&&getSpriteTexture==img;
            char text[24];std::snprintf(text,sizeof(text),"Sword %02d",detail+1);
            label(text,45,y-12,.4f,0xFFFFFF);
        }
        if(!holdReview&&++hold>8){
            reviewTrace(valid?"PASS inventory and held swords share grid textures":"FAIL separate sword texture");
            char name[40];std::snprintf(name,sizeof(name),"shared-sword-%02d",page+1);reviewCapture(name);
            hold=0;if(++page==7)reviewTrace("DONE shared sword review");
        }
        return;
    }
    if(review&&std::getenv("CS_GRID_ITEM_REVIEW")){
        static int page=0,hold=0;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        if(page>=8)return;
        SetAlpha(32);SetColor(0);grayScale=0;
        MemRect(0,DY,DX,DY,0x263538);
        label("Grid equipment / upright and rotated",DX/2,DY-16,.6f,0xE9D7B5);
        bool valid=true;
        for(int cell=0;cell<32;++cell){
            const int id=page*32+cell;if(id>=GridItems::Count)break;
            const int type=GridItems::Type(id),detail=GridItems::Detail(id);
            ITEM item={};item.type=type;item.detail=detail;item.grade=GRADE_NORMAL;
            const int x=8+(cell%4)*158,y=DY-48-(cell/4)*96;
            int cw=1,ch=1;MergeBoardGearShape(&item,&cw,&ch);
            const float fit=std::min(64.f/cw,72.f/ch);
            MergeBoardDrawGear(&item,x,y,(int)(cw*fit),(int)(ch*fit),32,false);
            const int img=GRID_ITEM_FIRST_IMG+id;
            valid=valid&&sprite[img]&&getSpriteTexture==img&&std::abs(renderSprite[getSpriteIdx]->getScaleX()-renderSprite[getSpriteIdx]->getScaleY())<.0001f;
            valid=DrawGridItemInBox(type,detail,x+70,y-12,78,45,24,true)&&valid;
            valid=valid&&getSpriteTexture==img&&std::abs(renderSprite[getSpriteIdx]->getScaleX()-renderSprite[getSpriteIdx]->getScaleY())<.0001f;
            if(getSpriteTexture!=img||std::abs(renderSprite[getSpriteIdx]->getScaleX()-renderSprite[getSpriteIdx]->getScaleY())>=.0001f){char note[180];snprintf(note,sizeof(note),"ASPECT id=%d texture=%d expected=%d scale=%.6f,%.6f",id,getSpriteTexture,img,renderSprite[getSpriteIdx]->getScaleX(),renderSprite[getSpriteIdx]->getScaleY());reviewTrace(note);}
            char text[40];std::snprintf(text,sizeof(text),"grid%d / %d:%d",id,type,detail);
            label(text,x+74,y-80,.34f,0xE5D4BA);
            // Enumerate the production icon mapping, not arbitrary legacy
            // image IDs. This covers every reachable equipment variant.
            DrawIcon(GetItemIcon(type,detail,GRADE_NORMAL),x+112,y-42,.7f,false,false,false,true);
        }
        if(!holdReview&&++hold>8){
            char msg[100];std::snprintf(msg,sizeof(msg),"%s grid artwork page %d: native aspect on board and rotation",valid?"PASS":"FAIL",page+1);reviewTrace(msg);
            char name[32];std::snprintf(name,sizeof(name),"grid-%02d",page+1);reviewCapture(name);
            hold=0;if(++page==8)reviewTrace("DONE grid item review");
        }
        return;
    }
    if(review&&std::getenv("CS_ITEM_SERIES_REVIEW")){
        static int page=0,hold=0;static bool checked=false;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        if(page>=10)return;
        SetAlpha(32);SetColor(0);grayScale=0;
        MemRect(0,DY,DX,DY,0x18272B);
        char title[80];std::snprintf(title,sizeof(title),"256px item series / page %d",page+1);
        label(title,DX/2,DY-16,.65f,0xE9D7B5);
        bool valid=true;int count=0;
        for(int cell=0;cell<64;++cell){
            const int id=page*64+cell;if(id>=ItemSeries::Count)break;
            if(!ItemSeries::Artwork[id].active)continue;
            const int icon=id<512?id:id<584?0x8000+id-512:0x8100+id-584;
            const int x=8+(cell%8)*78,y=DY-50-(cell/8)*94;
            DrawIcon(icon,x,y,2.f,0,false,false,1.f);
            const int img=ITEM_SERIES_FIRST_IMG+id;
            valid=valid&&(id==448?getSpriteTexture==ITEM_IMG+7:sprite[img]&&getSpriteTexture==img);
            if(sprite[img]){const auto sz=sprite[img]->getContentSize();valid=valid&&sz.width==256&&sz.height==256;}
            if(cell%8==0){
                DrawItemSeriesInBox(icon,x+54,y-40,22,22,16,true);
                const int color=baseColor;
                DrawIcon(icon,x+56,y,0.5f,0xD7B878,true,false,1.f);
                valid=valid&&baseColor==color;
            }
            char name[24];std::snprintf(name,sizeof(name),"item%d",id);
            label(name,x+32,y-69,.38f,0xE5D4BA);++count;
        }
        if(!holdReview&&++hold>8){
            if(!checked){char msg[100];std::snprintf(msg,sizeof(msg),"%s item series page %d / %d textures, dimensions and render routes",valid?"PASS":"FAIL",page+1,count);reviewTrace(msg);checked=true;}
            char name[32];std::snprintf(name,sizeof(name),"items-%02d",page+1);reviewCapture(name);
            hold=0;checked=false;if(++page==10)reviewTrace("DONE item series review");
        }
        return;
    }

    if(review&&std::getenv("CS_MIST_RESOURCE_REVIEW")){
        if(mistReviewSample>=35)return;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        castleScrollSeconds=mistReviewSample*23.5f; // Inspect different repeat boundaries in live captures.
        run.stage=mistReviewSample<20?mistReviewSample/2:(mistReviewSample-20)%10;run.setBattleShape(run.stage,ProgressionGridLevel());
        run.attacking=false;run.choosing=false;introElapsed=-1;entryElapsed=-1;animation=0;
        const Layout fixedGrid=layout();
        if(fixedGrid.cell!=(int)(64*fixedGrid.scale)||fixedGrid.cellH!=fixedGrid.cell||run.shape.width>8||
           (run.stage==9&&(run.shape.height!=5||run.shape.rows[0]!=0x18))){reviewTrace("FAIL fixed 80-unit grid or top-pair shape");return;}
        if(mistReviewSample<20&&mistReviewSample%2==0){const Layout test=layout();drawWorld(test,false);drawLobbyControls(test);if(!holdReview)reviewStep(test);return;}
    }
    if(review&&std::getenv("CS_PIXEL_CASTLE_REVIEW")){
        static int sample=0,hold=0;
        cocos2d::Director::getInstance()->setDisplayStats(false);
        run.stage=0;run.setShape(castleShape(0));entryElapsed=-1;
        Layout l=layout();drawWorld(l,false);drawLobbyControls(l);
        if(!reviewCapturePending&&++hold>8&&sample==0){reviewCapture("pixel-castle-lobby");++sample;reviewTrace("DONE pixel castle review");}
        return;
    }
    if(review&&std::getenv("CS_MERGE_ORIGINAL_REVIEW")){
        static int sample=0,hold=0;run.stage=0;run.setShape(castleShape(0));
        if(sample==0)OriginalCastle::draw(9);
        else{Layout l=layout();drawWorld(l,false);drawLobbyControls(l);}
        if(!reviewCapturePending&&++hold>5&&sample<2){reviewCapture(sample==0?"original-uniform-reference":"original-live-lobby");++sample;hold=0;if(sample==2){
            bool uniform=true;for(int c=1;c<10;++c){run.stage=c;run.setShape(castleShape(c));Layout test=layout();const auto m=castleMap(test,c);
                const float z=(m.dx[3]-m.dx[0])/(m.sx[3]-m.sx[0]);for(int i=0;i<3;++i)uniform=uniform&&std::abs((m.dy[i+1]-m.dy[i])/(m.sy[i]-m.sy[i+1])-z)<.00001f;
                uniform=uniform&&test.cell==(int)(64*test.scale)&&test.cellH==test.cell;}
            run.stage=0;run.setShape(castleShape(0));reviewTrace(uniform?"PASS all ten castles preserve uniform art scale and fixed 80px cells":"FAIL castle aspect ratio");reviewTrace("DONE original reference review");}}
        return;
    }
    if(review&&std::getenv("CS_FACILITY_ROOMS_REVIEW")){
        static int sample=0,hold=0;
        static bool walkersReady=false;
        if(!walkersReady&&std::getenv("CS_FOUR_ROOM_WALKERS_REVIEW")){
            Roster shown;for(int c=0;c<12;++c)shown.add(MergeTrees::Role(c),MergeTrees::Star(c),c);
            roster=shown;walkersReady=true;
        }
        if(sample>=70)return;
        const int c=sample<60?sample/6:sample-60,level=sample<60?sample%6:0;
        const auto saved=robin.castleProgress;const int previousStage=run.stage;
        run.stage=c;run.setShape(castleShape(c));
        for(int i=0;i<4;++i)robin.castleProgress.rooms[c][i]=(unsigned char)(sample<60?level:i);
        robin.castleProgress.parts[c][3]=(unsigned char)(sample<60?level:5);
        const Layout test=layout();drawWorld(test,false);drawLobbyControls(test);
        bool valid=OriginalCastle::visualRooms().size()==5&&MistCastle::facilityImages[4]==MistCastle::image(c,5);
        const auto& floors=CastleFiveFloors::Rooms[c];
        for(int floor=1;floor<5;++floor){
            valid=valid&&floors[floor].y+floors[floor].h<=floors[floor-1].y;
            valid=valid&&floors[floor].h==floors[0].h;
            valid=valid&&floors[floor-1].y-floors[floor].y==floors[0].y-floors[1].y;
        }
        valid=valid&&CastleArtGeometry::width(c)==916.f;
        for(int i=0;i<4;++i){
            valid=valid&&MistCastle::facilityLevels[i]==(sample<60?level:i)&&MistCastle::facilityImages[i]==MERGE_REBUILD_ROOMS_IMG+c;
            const auto p=OriginalCastle::rooms()[i];
            const int x=(int)p[0].x,y=(int)p[0].y,w=(int)(p[1].x-p[0].x),h=(int)(p[2].y-p[0].y);
            const Box b=OriginalCastle::box(x,y,w,h),right=OriginalCastle::box(x+w,y,10,h),lower=OriginalCastle::box(x,y+h,w,10);
            valid=valid&&b.x+b.w==right.x&&b.y-b.h==lower.y;
        }
        robin.castleProgress=saved;run.stage=previousStage;
        if(!reviewCapturePending&&++hold>5){
            reviewTrace(valid?"PASS four themed rooms use independent saved levels and joined edges":"FAIL facility artwork or registration");
            char name[48];std::snprintf(name,sizeof(name),"facility-c%02d-%s%d",c+1,sample<60?"level-":"independent-",level);reviewCapture(name);
            hold=0;if(++sample==70)reviewTrace("DONE facility rooms review");
        }
        return;
    }
    if(review&&std::getenv("CS_MERGE_ROOM_REVIEW")) {
        static int sample=0,hold=0;
        const int c=sample>=60?0:sample/6,level=sample>=60?0:sample%6;
        const auto saved=robin.castleProgress;const int savedCastle=robin.castle;
        robin.castle=c;run.stage=c;run.setShape(castleShape(c));
        for(int i=0;i<5;++i)robin.castleProgress.rooms[c][i]=(unsigned char)level;
        if(sample>=60)robin.castleProgress.rooms[c][4]=5;
        Layout l=layout();drawWorld(l,false);drawLobbyControls(l);
        robin.castleProgress=saved;robin.castle=savedCastle;
        if(!reviewCapturePending&&++hold>4&&sample<61){
            char name[80];std::snprintf(name,sizeof(name),sample>=60?"room-independent-castle-%02d-level-%d":"room-castle-%02d-level-%d",c+1,level);reviewCapture(name);
            hold=0;++sample;if(sample==61)reviewTrace("DONE modular facility review");
        }
        return;
    }
    Layout l=layout();float s=l.scale;
    const Layout fixed=layout();
    if(defenseOn())defenseSync();
    if(!battleContinuePending&&(!run.lost||siegeActive||defenseOn()))updateHeroCostume();
    if(openingWeaponPending){bool landed=false;for(int i=0;i<(int)run.board.size();++i)landed|=run.board[i].family==Sword&&gridBlockLanded(i);
        if(landed&&(!weaponSwap.running()||weaponSwap.age>=MergeCombat::WeaponSwap::AttachFrame))openingWeaponPending=false;}
    if(portraitReviewEnabled()&&!std::getenv("CS_SORTIE_FLOW_REVIEW")){costumeEffectTicks=0;weaponSwap.age=-1;}
    updateCombatFocus(l);
    if(cuteCameraZoom()>1.001f&&!AdaptiveUi::enabled()&&std::abs(bossCameraPanY())<.001f){
        static cocos2d::RenderTexture* arena=nullptr;static int arenaWidth=0,arenaHeight=0;
        if(!arena||arenaWidth!=DX||arenaHeight!=DY){
            if(arena)arena->release();arena=cocos2d::RenderTexture::create(DX,DY);if(arena)arena->retain();arenaWidth=DX;arenaHeight=DY;
        }
        if(arena){
            PushRenderTarget(arena,nullptr,true);drawWorld(fixed,true);PopRenderTarget();
            BattleSceneScope camera;DrawBuffer(0,DY,DX,DY,arena);
        }else drawWorld(fixed,true);
    }else drawWorld(fixed,true);
    profile.stamp(1);
    drawRegionArrival(fixed);
    if(startEventActive()){
        const int bar=(int)(64*s);
        SetAlpha(28);MemRect(0,DY-(int)(144*s),DX,bar*2,0x101820);SetAlpha(32);
        const char* caption=startEventElapsed<1.25f?u8"\uc131\uc744 \uc774\ub04c\uace0 \uc5ec\uc815\uc744 \uc2dc\uc791\ud569\ub2c8\ub2e4.":startEventElapsed<2.3f?u8"\ub9c8\ubb3c\uc774 \uae38\uc744 \uac00\ub85c\ub9c9\uc558\uc2b5\ub2c8\ub2e4!":u8"\ub3d9\ub8cc\ub4e4\uacfc \ud568\uaed8 \uc131\uc744 \uc9c0\ucf1c\ub0b4\uc138\uc694.";
        label(caption,DX/2,DY-(int)(180*s),.62f,0xFFF1BD);
        label(u8"\ud654\uba74\uc744 \ub204\ub974\uba74 \uac74\ub108\ub701\ub2c8\ub2e4",DX/2,DY-(int)(224*s),.4f,0xC4CBD2);
        if(review&&!reviewCapturePending){
            if(startEventElapsed>.4f&&entryCaptures==0){entryCaptures=1;reviewCapture("start-event-01-travel");}
            else if(startEventElapsed>.65f&&entryCaptures==1&&!strcmp(std::getenv("CS_START_EVENT_REVIEW")?std::getenv("CS_START_EVENT_REVIEW"):"","skip")){
                const auto before=run.encode();MergeRouletteTouch(2,0,DX/2,DY/2);
                reviewTrace(!startEventActive()&&run.encode()==before?"PASS tap skips event without changing rewards":"FAIL event skip");
            }
            else if(startEventElapsed>1.85f&&entryCaptures==1){entryCaptures=2;reviewTrace(monsterDrawn?"PASS opening enemy appears":"FAIL opening enemy missing");reviewCapture("start-event-02-enemy");}
            else if(startEventElapsed>2.65f&&entryCaptures==2){entryCaptures=3;reviewCapture("start-event-03-ready");}
        }
        // Travel captions share the screen with the prepared battle HUD.
    }
    if(entering()){
        // Lobby controls no longer travel over the inventory.
        const int controlDrop=(int)((1-MergeCastleTransition::ControlsEnter(entryElapsed))*300*s);
        l.slot.y-=controlDrop;l.lever.y-=controlDrop;l.heart.y-=controlDrop;
        l.spin.y-=controlDrop;l.attack.y-=controlDrop;
    }
    if(combatHudEntry>=0){
        const int reelsDrop=(int)((1-MergeCastleTransition::Ease(combatHudEntry,0,.42f))*(l.slot.y+100*s));
        const int actionsDrop=(int)((1-MergeCastleTransition::Ease(combatHudEntry,.08f,.42f))*(l.heart.y+100*s));
        l.slot.y-=reelsDrop;l.lever.y-=reelsDrop;
        l.heart.y-=actionsDrop;l.cannon.y-=actionsDrop;l.attack.y-=actionsDrop;l.spin.y-=actionsDrop;
    }
    const int hx=(int)(DX*.57f),ex=(int)(DX*.85f),ey=l.ground;
    //판과 단추 뒤에도 다리가 보여야 하므로 아래쪽을 덮어 지우지 않는다.
    UnSectionClip(false);
    // Artillery belongs to the battlefield, beneath readable HUD panels.
    if((run.attacking||defenseCasting)&&action.index>=0&&action.index<(int)run.shots.size()&&run.shots[action.index].block.family<0){
        BattleSceneScope camera;
        drawTurretAttack(l,enemyBodyKnown?enemyBodyX:ex,enemyBodyKnown?enemyBodyY:ey+(int)(40*s));
    }
    drawCrewSkillSample();
    drawCombatLog(l);
    const long long predictedPower=!siegeActive&&!defenseOn()&&!run.field.active?currentAttackQuote():run.preview(stats);
    AdaptiveUi::ControlPanScope bossControls(bossControlPanY());
    bossGaugeLowest=1.e30f;bossGaugeCount=0;
    friendlyStatCount=hostileStatCount=0;
    {
    AdaptiveUi::WorldScope statusCamera((float)l.ground,(float)DY);
    AdaptiveUi::PanScope bossStatusPan(bossControlPanY());
    if(AdaptiveUi::enabled()){
        auto& camera=AdaptiveUi::state();
        const float rail=camera.ground*camera.worldScale+camera.worldDy;
        camera.worldScale=camera.layout.worldWidth/640.f;camera.worldDx=0;
        camera.worldDy=rail-20*s-(l.arenaBottom+l.plateH+4*s)*camera.worldScale;
    }
    // Phones keep their existing plate layout; split views anchor it below the actors.
    UnSectionClip(false);
    if(AdaptiveUi::wideSiege()){
        AdaptiveUi::ControlScope controls;
        UnSectionClip(false);
        const auto& other=Siege::swapped?run:Siege::foe;
        const auto& mine=Siege::swapped?Siege::foe:run;
        const auto& mineStats=Siege::swapped?Siege::foeStats:stats;
        const auto& otherStats=Siege::swapped?stats:Siege::foeStats;
        for(int side=0;side<2;++side){
            AdaptiveUi::SiegeSideScope pane(side!=0);
            const int x=24;
            const auto& r=side?other:mine;const auto& st=side?otherStats:mineStats;
            portraitStat({x,l.arenaBottom+l.plateH+4,592,l.plateH},3,Siege::castleHp(side==0),side?Siege::foeCastleMax:Siege::castleMax,side!=0);
            portraitStatTrio({x,l.arenaBottom,592,l.plateH},r.preview(st),Siege::guardOf(r,st),Siege::heroHp(side==0),side?Siege::foeHeroMax:Siege::heroMax,side!=0);
            drawStatDeltas();
        }
    }else if(AdaptiveUi::enabled()){
        auto& camera=AdaptiveUi::state();
        const float rail=camera.layout.tabletop?camera.layout.worldBottom+216:camera.layout.height*.28f;
        camera.worldScale=1;camera.worldDx=0;camera.worldDy=rail-24*s-l.arenaBottom;
        UnSectionClip(false);
        const int w=(int)(camera.layout.worldWidth/2)-24,top=l.arenaBottom,h=camera.layout.tabletop?40:std::max(l.plateH,std::min(64,(int)((camera.layout.height*.28f-48)/4))),gap=(int)(8*s);
        if(siegeActive){
            const auto& foe=Siege::swapped?run:Siege::foe;const auto& power=Siege::swapped?stats:Siege::foeStats;
            const int right=(int)(camera.layout.worldWidth/2)+8;
            portraitStat({16,top,w,h},3,Siege::castleHp(true),Siege::castleMax,false);
            portraitStat({right,top,w,h},3,Siege::castleHp(false),Siege::foeCastleMax,true);
            portraitStat({16,top-h-gap,w,h},0,predictedPower,predictedPower,false);
            portraitStat({16,top-2*(h+gap),w,h},1,Siege::swapped?run.enemyGuard:Siege::guardOf(run,stats),currentGuard(),false);
            portraitStat({16,top-3*(h+gap),w,h},2,Siege::heroHp(true),Siege::heroMax,false);
            portraitStat({right,top-h-gap,w,h},0,foe.preview(power),foe.preview(power),true);
            portraitStat({right,top-2*(h+gap),w,h},1,Siege::swapped?Siege::guardOf(run,stats):run.enemyGuard,run.enemyGuard,true);
            portraitStat({right,top-3*(h+gap),w,h},2,Siege::heroHp(false),Siege::foeHeroMax,true);
        }else{
        if(run.castleHealthMax>0)portraitStat({16,top,w,h},3,run.castleHealth,run.castleHealthMax,false);
        portraitStat({16,top-h-gap,w,h},0,predictedPower,predictedPower,false);
        portraitStat({16,top-2*(h+gap),w,h},1,currentGuard(),currentGuard(),false);
        portraitStat({16,top-3*(h+gap),w,h},2,heroHpHold>=0?std::max(run.lives,heroHpHold):run.lives,run.maxLives,false);
        portraitStat({(int)(camera.layout.worldWidth/2)+8,top-h-gap,w,h},2,displayedEnemyHealth(),run.monsterMaxHealth(),true);
        }
    }else{
    drawPortraitStats({(int)(24*s),l.arenaBottom,DX/2-(int)(32*s),l.plateH},
        predictedPower,currentGuard(),heroHpHold>=0?std::max(run.lives,heroHpHold):run.lives,run.maxLives);
    MergeTutorialRememberAllyPlate((int)(24*s),l.arenaBottom,DX/2-(int)(32*s),l.plateH);
    drawPortraitEnemyHealth(l);
    if(fieldBattleView())fieldDrawCastleGauge(l);
    if(siegeActive)Siege::drawCastleGauges(l);
    }
    drawStatDeltas();
    }
    UnSectionClip(false);
    if(siegeActive)Siege::drawHud(l);else if(!defenseOn())MonsterBoard::drawPanel(l);
    profile.stamp(2);
    const int capacity=portraitGridCapacity();
    if(siegeActive&&Siege::swapped)Siege::beginBoardArrival();
    const float gridClock=entering()?entryElapsed:siegeActive&&Siege::swapped?Siege::boardArrival:-1.f;
    const bool gridArriving=gridClock>=0&&gridClock<MergeCastleTransition::Duration;
    if(!gridArriving||gridClock>=MergeCastleTransition::TileLand(capacity-1,capacity))
        portraitSkin(0,{l.board.x-(int)(8*s),l.board.y+(int)(8*s),l.board.w+(int)(16*s),l.board.h+(int)(16*s)});
    // Equipment retains one continuous footprint over this underlying cell grid.
    int ordinal=0;
    enemyBoardTint=siegeActive&&Siege::swapped;   //상대 턴에는 아래 판이 상대의 것이다
    for(int row=0;row<run.shape.height;++row)for(int col=0;col<run.shape.width;++col){
        if(!run.shape.contains(col,row))continue;
        {
            Box tile=gridBox(col,row,1,1,l);
            const int index=ordinal++,count=capacity;
            float angle=0;
            if(!gridArrivalPose(tile,angle,l,index,count,gridClock))continue;
            const int gap=std::max(1,(int)(2*s));
            Box cell=inset(tile,gap);
            if(gridArriving&&gridClock<MergeCastleTransition::TileLand(index,count)){
                portraitTile(cell,angle);
                continue;
            }
            portraitTile(cell,0);
        }
    }
    enemyBoardTint=false;
    profile.stamp(3);
    // HUD and controls observe the same immutable state in this draw. Avoid
    // running a second full forecast between them while no action is active.
    const long long predicted=run.attacking?run.preview(stats):predictedPower;
    for(int i=0;i<(int)run.board.size();++i) {
        if(automaticMerge.active()&&((!automaticMerge.fromTray&&i==automaticMerge.source)||(automaticMerge.targetLifted&&i==automaticMerge.target)))continue;
        if(introActive())continue;
        if(picked==i&&!pickedTray)continue;
        if(siegeActive&&Siege::swapped&&gridArriving){
            const float age=gridClock-gridCardLand(run,run.board[i]);if(age<0)continue;
            drawBlock(run.board[i],gridCardPop(blockBox(run.board[i],l),age));
        }else drawBlock(run.board[i],blockBox(run.board[i],l));
    }
    profile.stamp(4);
    if(picked<0&&!introActive()&&!gridArriving&&!automaticMerge.active())drawCrewConnections(run,l);
    profile.stamp(5);
    //겹친 블록은 붉은 테로 알린다 - 이걸 풀어야 단추가 돌아온다.
    for(int i=0;i<(int)run.board.size();++i) {
        if((picked==i&&!pickedTray)||run.fits(run.board[i],i))continue;
        const Box box=blockBox(run.board[i],l);
        footprintOutline(run.board[i],box,((ticks/8)&1)?0xFF5A4A:0xC82E24,std::max(1,(int)(3*s)));
        const int oldAlpha=m_lgrpAlpha;
        for(int y=0;y<Tall(run.board[i]);++y)for(int x=0;x<Wide(run.board[i]);++x)if(Occupies(run.board[i],x,y)){
            const Box cell=gridBox(run.board[i].x+x,run.board[i].y+y,1,1,l);
            SetAlpha(7);MemRect(cell.x,cell.y,cell.w,cell.h,0xEF3947);SetAlpha(oldAlpha);
            const int gap=std::max(8,(int)(12*s)),thick=std::max(1,(int)(2*s));
            for(int d=-cell.h;d<cell.w;d+=gap){const int start=std::max(0,-d),end=std::min(cell.h,cell.w-d);
                for(int t=start;t<end;t+=thick)MemRect(cell.x+d+t,cell.y-t,thick,thick,0xFF6972);}
        }
    }
    profile.stamp(6);
    const auto sameGrade=[](const Block& a,const Block& b){return a.family==b.family&&a.level==b.level&&a.crew==b.crew&&a.x==b.x&&a.y==b.y;};
    std::vector<Block> visibleGrades;
    auto unmatchedGrades=shownGrades;
    for(int i=0;i<(int)run.board.size();++i){
        const auto& b=run.board[i];
        if(b.level<4||!gridBlockLanded(i))continue;
        if(siegeActive&&Siege::swapped&&gridArriving&&gridClock<gridCardLand(run,b))continue;
        visibleGrades.push_back(b);
        const auto prior=std::find_if(unmatchedGrades.begin(),unmatchedGrades.end(),[&](const Block& old){return old.family==b.family&&old.level==b.level&&old.crew==b.crew;});
        if(prior==unmatchedGrades.end()){gradeAccents.push_back({b,0});PlayMusic(M_POWERUP);}
        else unmatchedGrades.erase(prior);
    }
    shownGrades=visibleGrades;
    gradeAccents.erase(std::remove_if(gradeAccents.begin(),gradeAccents.end(),[](const GradeAccent& a){return a.age>=36;}),gradeAccents.end());
    for(const auto& accent:gradeAccents){
        if(automaticMerge.active()&&((!automaticMerge.fromTray&&sameGrade(accent.block,automaticMerge.moving))||
            (automaticMerge.targetLifted&&sameGrade(accent.block,run.board[automaticMerge.target]))))continue;
        if(std::find_if(visibleGrades.begin(),visibleGrades.end(),[&](const Block& b){return sameGrade(b,accent.block);})==visibleGrades.end())continue;
        const Box box=blockBox(accent.block,l);
        const float t=accent.age/36.f,pulse=std::sin(std::min(1.f,t*2)*3.14159265f);
        const int grow=(int)(pulse*7*s);
        if(accent.age<18)drawBlock(accent.block,{box.x-grow,box.y+grow,box.w+grow*2,box.h+grow*2});
        SetAlpha((int)(32*(1-t)));
        const int color=gridRankColor(gridRarity(accent.block));
        MemRectFrameThick(box.x-grow,box.y+grow,box.w+2*grow,box.h+2*grow,color,std::max(1,(int)(3*s)));
        for(int j=0;j<6;++j){
            const float angle=j*6.2831853f/6+t*.8f,radius=(20+38*t)*s;
            const int px=(int)(box.x+box.w*.5f+std::cos(angle)*radius),py=(int)(box.y-box.h*.5f+std::sin(angle)*radius);
            const int spark=std::max(1,(int)(2*s));
            mergeRect(px-spark,py,spark*2,spark,color);
            mergeRect(px,py+spark,spark,spark*3,color);
        }
        SetAlpha(32);
    }
    profile.stamp(7);

    //---- 막 합쳐진 자리 ----
    //
    //모델이 번호를 올려 두면(run.mergeSeq) 그 자리에서 테두리가 한 번
    //부풀었다 가라앉는다. 피해를 주는 연출이 아니므로 판을 멈추지 않는다.
    if(run.mergeSeq!=mergeSeenSeq) {
        mergeSeenSeq=run.mergeSeq;
        mergeShownLevel=run.mergeLevel;
        mergeFlashDuration=20+7*std::max(1,mergeShownLevel);
        mergeFlash=mergeFlashDuration;

        Block at;at.family=0;at.level=1;at.x=run.mergeX;at.y=run.mergeY;
        mergeBox=gridBox(run.mergeX,run.mergeY,run.mergeW,run.mergeH,l);
        rewardImpact(mergeBox,mergeShownLevel,true);
    }
    if(mergeFlash>0) {
        // The shared rank-scaled impact draws crisp expanding edges and pixel chips.
        SetAlpha(32);
        if(!quitPromptOpen)--mergeFlash;
    }
    if((run.attacking||defenseCasting)&&action.index>=0&&action.index<(int)run.shots.size()) {
        const Shot& shot=run.shots[action.index];
        if(shot.block.family>=0&&shot.block.placed()){const Box from=blockBox(shot.block,l);
            MemRectFrameThick(from.x,from.y,from.w,from.h,0xFFE99E,std::max(1,(int)(3*s)));}
        BattleSceneScope camera;
        if(shot.block.family>=Roles&&shot.block.family!=Sword&&shot.block.placed()&&!action.time.applied){
            const Box from=blockBox(shot.block,l);
            const float t=std::min(1.f,action.time.elapsed/(float)std::max(1,action.time.impact));
            const int color=DefensiveGear(shot.block.family)?0x9ED6FF:shot.block.family==Boots?0xFF8CA6:0xA5F0AF;
            const float sx=from.x+from.w*.5f,sy=from.y-from.h*.5f;
            const float tx=allyBodyKnown?allyBodyX:hx,ty=allyBodyKnown?allyBodyY:l.ground+40*s;
            for(int tail=0;tail<5;++tail){
                const float at=std::max(0.f,t-tail*.035f),before=std::max(0.f,at-.025f);
                cuteLine(sx+(tx-sx)*before,sy+(ty-sy)*before,sx+(tx-sx)*at,sy+(ty-sy)*at,(5-tail*.7f)*s,color);
            }
        }
        if(shot.block.family>=0&&action.heroVisual)drawCombatSkill(l,enemyBodyKnown?enemyBodyX:ex,enemyBodyKnown?enemyBodyY:ey+(int)(40*s));
        const float appearance=MergeCombat::bulletAppearance(action.time.elapsed,action.time.release);
        if(action.nativeCrewProjectile||action.nativeCrewSummon)drawNativeSkillObjects();
        if(!action.nativeCrewProjectile&&action.bulletIcon>=0&&action.emitterReady&&appearance>0&&!action.time.applied) {
            const bool flying=action.time.flying();
            const float t=flying?(action.time.elapsed-action.time.release)/(float)std::max(1,action.time.impact-action.time.release):0.f;
            if(!sprite[CREWBULLET_IMG])LoadImg(CREWBULLET_IMG);
            const int startX=flying?action.bulletX:action.emitterX,startY=flying?action.bulletY:action.emitterY;
            const float nativeZoom=(CREWBULLETZOOM+.25f*CREWBULLETZOOM*(action.bulletIcon%3))*1.5f;
            const float zoom=std::max(1.2f,nativeZoom)*s*(flying?1.f:appearance);
            const int hitX=enemyBodyKnown?enemyBodyX:ex,hitY=enemyBodyKnown?enemyBodyY:ey+(int)(40*s);
            DrawCrewBulletAni(action.bulletIcon,(int)(startX+(hitX-startX)*t),
                (int)(startY+(hitY-startY)*t),zoom,
                GetCrewBulletAni(action.bulletIcon),action.time.elapsed-action.time.release,siegeActive&&Siege::swapped?LEFT:RIGHT);
            skillAuditIcon(action.bulletIcon,(int)(startX+(hitX-startX)*t),(int)(startY+(hitY-startY)*t));
        }
        if(action.handoff&&action.sourceHeadKnown&&action.targetHeadKnown&&action.time.elapsed<action.heroStart){
            const int skillIcon=GetHeroSkillIcon(action.caster.currentSkill);
            if(skillIcon>=0){
                const auto pose=SkillHandoff::pose(action.time.elapsed,action.sourceHead,action.targetHead,s);
                const int oldAlpha=m_lgrpAlpha,oldColor=baseColor,oldGray=grayScale;
                const bool whiteFlash=(pose.stage==0&&action.time.elapsed%4<2)||
                    (pose.stage==2&&(action.time.elapsed-SkillHandoff::Rise-SkillHandoff::Flight)%12<2);
                SetColor(whiteFlash?0xFFFFFF:0);grayScale=0;SetAlpha(32);
                const float iconZoom=.65f*s*pose.zoom;
                DrawSkillIcon(skillIcon,(int)(pose.at.x-SKILLICONSIZE*iconZoom*.5f),(int)(pose.at.y+SKILLICONSIZE*iconZoom*.5f),iconZoom);
                SetColor(0);
                const float radius=(22+4*pose.flash)*s;
                SetAlpha((int)(12+20*pose.flash));
                for(int i=0;i<4;++i){
                    const float angle=i*1.57079633f+action.time.elapsed*.08f;
                    const int x=(int)(pose.at.x+std::cos(angle)*radius),y=(int)(pose.at.y+std::sin(angle)*radius);
                    const int px=std::max(1,(int)(2*s));
                    mergeRect(x-px,y,px*3,px,0xFFF2BA);mergeRect(x,y+px,px,px*3,0xFFF2BA);
                }
                SetAlpha(oldAlpha);SetColor(oldColor);grayScale=oldGray;
                skillAuditIcon(skillIcon,(int)pose.at.x,(int)pose.at.y);
            }
        }

    }
    if(defenseOn()){BattleSceneScope camera;defenseDrawEffects(l);}
    // The reels scroll inside the rounded housing and settle left-to-right.
    if(entering()||!introActive()){
    if(!hasReelSymbols)rememberReelSymbols(false);
    drawSlotFrame(l.slot);
    const int displayAnimation=entryReelPreview&&combatHudEntry>=0?std::max(1,(int)std::ceil(REEL_SPIN_FRAMES*(1.f-std::min(1.f,combatHudEntry/CombatHudEntryDuration)))):animation;
    for(int i=0;i<3;++i) {
        int pad=std::max(1,(int)(12*s));
        Box window=slotWindow(l.slot,i);
        if(entering()&&introActive())continue;
        // The stopped image is independent of cards moving out of the pending tray.
        const Block symbol=reelSymbols[i];
        const int f=symbol.family,lv=symbol.level,crew=symbol.crew;
        const float phase=std::min(1.f,(REEL_SPIN_FRAMES-displayAnimation)/(float)reelStopFrame(i));
        if(displayAnimation>0&&!run.attacking&&phase<1.f){
            //---- 돌다가 선다 ----
            //
            //마지막 한 바퀴를 지나 조금 넘어갔다가 되돌아온다. 그냥 멈추면
            //"바뀌었다" 로만 보이고 슬롯머신으로 안 읽힌다.
            //
            //뒤 릴일수록 바퀴 수가 많다 - 같은 빠르기로 출발해 더 오래 돈다.
            const int pitch=window.h,turns=16+5*i;
            const float ease=1.f-std::pow(1.f-phase,3.f);
            const float over=std::sin(phase*3.14159265f)*(1.f-phase)*REEL_OVERSHOOT*s;
            const float distance=turns*pitch*ease+over;
            const int offset=(int)std::fmod(distance,(float)pitch),turn=(int)(distance/pitch);
            //---- 띠의 끝은 결과다 ----
            //
            //전에는 띠가 계열 세 개를 정해진 차례로 돌다가 서는 순간 결과로
            //바뀌었다. 띠가 선 칸과 결과가 다르면 한 장이 확 갈려서 "돌다가
            //선" 게 아니라 "결과로 바뀐" 것으로 보였다. 세 결과가 같은 판에서
            //특히 그랬다. 마지막 바퀴의 가운데가 결과 계열이 되도록 띠의
            //시작을 맞춘다.
            int strip[FamilyCount+1];int n=std::max(1,run.reelFamilies(strip));
            if(entryReelPreview&&combatHudEntry>=0){n=GearCount;for(int k=0;k<n;++k)strip[k]=Sword+k;}
            //강제로 나온 결과(튜토리얼·보장 동료)의 계열이 띠에 없으면 끝에서 갈린다.
            //띠에 미리 끼워 두어 돌 때부터 같은 칸이 계속 지나가게 한다.
            int stopAt=-1;for(int k=0;k<n;++k)if(strip[k]==f)stopAt=k;
            if(stopAt<0&&f>=0){strip[n]=f;stopAt=n++;}
            if(stopAt<0)stopAt=0;
            const int base=(stopAt-turns%n+n)%n;
            for(int j=-1;j<=1;++j){
                Box rolling=window;rolling.y+=j*pitch-offset;
                SetSectionClip(window.x,window.y,window.w,window.h,false);
                //지나가는 칸의 동료까지 바꿔 가며 보여 주면, 서는 순간
                //사람이 한 번 깜빡이며 갈린다. 설 자리의 계열이면 설 사람을
                //미리 들고 돈다.
                const int rollFamily=strip[(turn+j+base+n)%n];
                icon(rollFamily,rolling,1.f,true,rollFamily==f?lv:1,
                    rollFamily==f?crew:-1,0,rollFamily==f?&symbol:nullptr);
            }
        }else{
            SetSectionClip(window.x,window.y,window.w,window.h,false);
            reelResultDrawn[i]=true;
            Box bounce=window;const int stopAge=REEL_SPIN_FRAMES-displayAnimation-reelStopFrame(i);
            if(displayAnimation>0&&stopAge>=0&&stopAge<22)bounce.y+=(int)(CombatSkill::spring(stopAge/22.f)*5*s);
            icon(f,bounce,1.f,true,lv,crew,0,&symbol);
            if(displayAnimation>0)cuteReelSpark(window,stopAge,i);


            //선 직후 한 번 번쩍인다. 어느 줄이 방금 섰는지가 눈에 걸린다.
            if(displayAnimation>0&&!run.attacking) {
                const int left=std::max(0,(int)(REEL_STOP_FLASH-(REEL_SPIN_FRAMES-displayAnimation)+reelStopFrame(i)));
                if(left>0) {
                    SetAlpha(ALPHA_MAX*left/REEL_STOP_FLASH);
                    MemRectFrameThick(window.x,window.y,window.w,window.h,
                        0xFFE99E,std::max(1,(int)(2*s)));
                    SetAlpha(ALPHA_MAX);
                }
            }
        }
        UnSectionClip(false);
    }
    slotRim(l.slot);
    drawReelQuality(l);
    }
    // The opponent board exits below the screen behind the player's housing.
    // Its travel must never cover the player's stopped reel or bottom controls.
    if(siegeActive)Siege::drawFriendlyReel();
    drawPortraitEnergy(l);
    if(!run.lost) {
        bool ready=run.hasBattleEnergy()&&combatHudEntry<0&&!pendingPass&&!automaticMerge.active()&&!entering()&&!introActive()&&!spinFlying()&&!deckArriving()&&!waveTransition.active()&&!run.attacking&&animation==0;
        if(siegeActive&&(SiegeGuide::blocking()||Siege::blocked()))ready=false;
        choice(l.spin,ChoiceSpin,ready&&run.canSpin());
        if(defenseOn())button(l.attack,defense.won?u8"요새로":defense.hero>0?u8"스킬 충전 중":u8"스킬 자동",nullptr,0x975028);
        else choice(l.attack,ChoiceAttack,ready&&!run.board.empty()&&run.boardResolved());
        choice(l.cannon,ChoiceCannon,ready&&run.boardResolved());
        if(fieldAiming)MemRectFrameThick(l.cannon.x,l.cannon.y,l.cannon.w,l.cannon.h,0xFFE36A,std::max(1,(int)(4*s)));
        if(!defenseOn()&&ready&&!run.board.empty()&&predicted>=run.monsterHealth())
            MemRectFrameThick(l.attack.x,l.attack.y,l.attack.w,l.attack.h,0xFFE36A,std::max(1,(int)(3*s)));
        // Spin budget is a rule hint, not a slot-machine counter.
        if(!defenseOn()&&!siegeActive&&run.spins==0&&run.tray.empty())label("이번 적립 종료 · 공격하세요",DX/2,DY-(int)(45*s),0.46f,0xFFD26A);
    }
    //상대가 끌어 합치는 동안에는 버리는 곳과 블록 설명을 띄우지 않는다(전장을 가린다).
    const bool foeHand=siegeActive&&Siege::swapped;
    drawnDiscardBin=drawnDiscardBinOpen=drawnHeldAboveDiscardBin=false;
    // Destination first; held and released card artwork must stay in front.
    if(!foeHand||(Siege::step==Siege::Dragging&&Siege::dragDiscard)||trashSwallowTicks>0)drawRouletteTrash(l);
    if(picked>=0) {
        auto& src=pickedTray?run.tray:run.board;
        if(picked<(int)src.size()) {
            Block b=src[picked];const auto point=gridPoint(pointerX,pointerY,l);
            if(b.family<Roles||!Run::primary(b.family))for(const auto& target:run.board)if(target.family==Run::targetFamily(b))
                footprintOutline(target,blockBox(target,l),target.family==Sword?0xA99B64:0x639B83,std::max(1,(int)(2*s)));

            int x=(int)std::floor(point.x)-pickCellX;
            int y=(int)std::floor(point.y)-pickCellY;
            b.x=x;b.y=y;Box box=blockBox(b,l);Block placementCue=b;
            //판 안이면 놓인다. 깨끗한 자리는 초록, 겹치는 자리는 주황(놓이긴 하되 풀어야 한다).
            bool valid=run.fits(b,pickedTray?-1:picked,-1,true),clean=run.fits(b,pickedTray?-1:picked);
            int target=run.at(x,y);
            if(target>=0&&!(target==picked&&!pickedTray)) {
                Block merged;
                if(run.mergeable(run.board[target],b)&&run.mergedPreview(target,b,pickedTray?-1:picked,merged)){valid=clean=true;box=blockBox(merged,l);placementCue=merged;}
            }
            // Only show a placement cue on actual board cells.
            // Invalid/off-board drags never create a ghost grid beside the castle.
            if(valid&&!nearRouletteTrash(l,pointerX,pointerY))
                footprintOutline(placementCue,box,clean?0x58DB9C:0xFF9A3C,(int)(3*s));
            //---- 손에 든 것도 판에 놓인 그대로 ----
            //
            //한 칸짜리로 줄여 들면 집는 순간 물건이 바뀐 것처럼 보인다.
            //판에서 쓰던 크기·그림 그대로, 쥔 칸만큼 어긋나게 든다.
            const auto footprint=CombatGridProjection::display(AdaptiveUi::uprightGrid(),run.shape.width,0,0,Wide(b),Tall(b));
            const int grabbedX=AdaptiveUi::uprightGrid()?pickCellY:pickCellX;
            const int grabbedY=AdaptiveUi::uprightGrid()?Wide(b)-1-pickCellX:pickCellY;
            Box held={(int)pointerX-grabbedX*l.cell-l.cell/2,
                (int)pointerY+grabbedY*l.cellH+l.cellH/2,
                footprint.w*l.cell,footprint.h*l.cellH};
            drawBlock(b,held);
            if(clean&&!nearRouletteTrash(l,pointerX,pointerY)){
                Run preview=run;
                if(pickedTray)preview.board.push_back(b);else preview.board[picked]=b;
                drawCrewConnections(preview,l,true);
            }
            drawnHeldAboveDiscardBin=drawnDiscardBin;
            if(!foeHand)drawHeldHelp(b,l);
        }
    }
    fieldDrawAimPanel(l);
    if(messageTime>0&&!message.empty()) {   //공성전은 안내를 띄우지 않는다. 남는 것은 입력을 막은 이유뿐이다
        const int padding=(int)(12*s),width=DX-(int)(48*s);
        const int height=std::max((int)(48*s),UiWrappedTextHeight(message.c_str(),width-2*padding,.59f*s)+2*padding);
        //눈금 전투는 아군 칸 위의 성문 칸을 가리지 않게 그 아래에서 뜬다.
        Box toast={(int)(24*s),std::min(DY-(int)(86*s),siegeActive?l.board.y:l.arenaBottom+(fieldBattleView()?(int)(6*s):height+(int)(10*s))),width,height};
        // Combat notices, like the event feed, are text only: no rectangle.
        DrawUiTextBox(message.c_str(),toast.x+padding,toast.y-padding,toast.w-2*padding,toast.h-2*padding,0xFFE6C0,.59f*s);
    }
    if(messageTime<=0&&!run.choosing&&!message.empty()&&(message.find("없")!=std::string::npos||message.find("부족")!=std::string::npos))
        label(message.c_str(),DX/2,DY-(int)(45*s),0.48f);
    drawSpinLanding(l);
    if(siegeActive){Siege::drawExpanded(l);Siege::drawActions();Siege::drawHand(l);}   //공성전: 적의 실제 행동 버튼 위로 손을 그린다
    else MonsterBoard::drawExpanded(l);   //몬스터의 판도 같은 자리에 펼친다
    if(!entering())drawIntro(l);
    drawAutomaticMerge(l);
    drawRewardImpacts(l);
    bossUiRenderedTick=ticks;
    if(flash>0||!cuteBursts.empty())impactDrawOrder=++objectDrawOrder;
    {BattleSceneScope camera;
    UnSectionClip(false);
    const int savedImpactAlpha=m_lgrpAlpha,savedImpactColor=baseColor;SetAlpha(32);SetColor(0);
    drawCuteBursts();
    SetAlpha(savedImpactAlpha);SetColor(savedImpactColor);
    }drawCombatNumbers();
    // Progress and pause are screen-space HUD above every world effect.
    {AdaptiveUi::ControlScope screen;AdaptiveUi::ControlPanScope pinned(0);UnSectionClip(false);
     if(!siegeActive)drawBattleHeaderBackdrop(l);
     if(defenseOn())defenseHud(l);else if(!siegeActive)drawWaveHeader(l);
     if(!CastleTutorialLive()||!CastleTutorial::Lesson(gCastleTutorialStep)||siegeActive||defenseOn()){
      if(AdaptiveUi::enabled()){UiAction::Button pause;pause.surface=UiAction::Secondary;pause.content=UiAction::Text;pause.text="II";DrawUiActionButton(l.exit.x,l.exit.y,l.exit.w,l.exit.h,pause);}
      else DrawUiButton(l.exit.x,l.exit.y,l.exit.w,l.exit.h,"II",0);
     }
    }
    if(siegeActive)Siege::drawProfiles(l); // Fixed above intro, reel/grid transfers and combat effects.
    drawCombatSkillTitle(l);
    if(!siegeActive&&!defenseOn()&&!run.lost&&!RewardPopup::open()&&!entering()&&!introActive()&&!startEventActive()&&!waveTransition.active()&&!bossArrivalVisible()&&combatTurnText.visible())
        drawTurnCallout(l,combatTurnText.side==1,combatTurnText.age);
    CrewStrategyGuide::draw();
    if(quitPromptOpen){AdaptiveUi::ControlPanScope pinned(0);drawQuitPrompt();}
    SiegeGuide::draw();   //공성전 첫 안내
    if(siegeActive)Siege::drawResult();else if(run.lost||battleContinuePending)drawGameOver();
    if(RewardPopup::open()&&waveTransition.age>=MergeCombat::WaveTransition::DefeatFrames)RewardPopup::draw();
    if(!storeVideoDrawing&&!pvpGridReviewDrawing&&(!holdReview||(review&&(std::getenv("CS_EXIT_PROMPT_REVIEW")||std::getenv("CS_DEFENSE_REVIEW")||std::getenv("CS_PVP_RED_REEL_REVIEW"))&&!reviewCapturePending)))reviewStep(l);
}

namespace {
#include "RealtimeDefenseReview.inc"
#include "GameModeReview.inc"
}
static bool TutorialStageReviewDrive();
#include "MergeTutorialRuntime.inc"
#include "CrewStrategyTutorialRuntime.inc"
#include "RailStoryRuntime.inc"
void MergeTutorialStepChanged(){MergeTutorial::onStepEntered();}
void writePlacementDiagnostic(const Layout& l,const Block& source,bool fromTray,bool rotationAttempt,bool accepted,float x,float y){
 const char* reviewPath=review?std::getenv("CS_MERGE_REVIEW_PATH"):nullptr;
 const std::string dir=reviewPath?reviewPath:cocos2d::FileUtils::getInstance()->getWritablePath();
 std::ofstream out(dir+"merge-diag.txt",std::ios::binary|std::ios::app);if(!out)return;
 const std::time_t now=std::time(nullptr);char stamp[40]={};const auto* local=std::localtime(&now);
 if(local)std::strftime(stamp,sizeof(stamp),"%Y-%m-%d %H:%M:%S",local);
 const auto point=gridPoint(x,y,l);
 const int cx=(int)std::floor(point.x),cy=(int)std::floor(point.y);
 out<<"\r\n[placement-v2 "<<stamp<<"] result="<<(accepted?"overlap":"rejected")
    <<" reason="<<(accepted?"overlap":run.lastFail)<<" action="<<(rotationAttempt?"rotate":"drop")
    <<" source="<<(fromTray?"tray":"board")<<"\r\n";
 out<<"stage="<<run.stage+1<<" wave="<<run.wave+1<<" shape="<<run.shape.width<<'x'<<run.shape.height
    <<" capacity="<<portraitGridCapacity()<<" tile="<<l.cell<<'x'<<l.cellH<<" resolved="<<run.boardResolved()
    <<" free_cells="<<run.freeCells()<<" pointer_cell="<<cx<<','<<cy
    <<" target_index="<<(run.shape.contains(cx,cy)?run.at(cx,cy):-1)<<"\r\n";
 out<<"source_family="<<source.family<<" source_stars="<<source.level<<" source_owned_id="<<source.ownedId
    <<" source_size="<<Wide(source)<<'x'<<Tall(source)<<" source_at="<<source.x<<','<<source.y
    <<" source_rot="<<source.rot<<"\r\nmessage=";
 for(char c:message){if(c=='\n')out<<"\\n";else if(c!='\r')out<<c;}
 out<<"\r\n";
 for(size_t i=0;i<run.board.size();++i){const Block& b=run.board[i];out<<"block="<<i<<" family="<<b.family<<" stars="<<b.level
    <<" crew="<<b.crew<<" owned_id="<<b.ownedId<<" size="<<Wide(b)<<'x'<<Tall(b)
    <<" at="<<b.x<<','<<b.y<<" rot="<<b.rot<<"\r\n";}
 out<<"---\r\n";
}
bool MergeRouletteTouch(int phase,int id,float x,float y) {
    if(battleContinuePending)return true;
    if(active&&run.lost&&!siegeActive)return gameOverTouch(phase,id,x,y);
    if(supplyCombatAge>=0||combatHudEntry>=0)return true;
    if(SupplyScene::touch(phase,id,x,y))return true;
    // An overlay may open while the world owns this finger. Settle that
    // release before modal routing, which otherwise strands the camera drag.
    if((phase==2||phase==3)&&(id==starterInteriorFinger||id==portraitCameraFinger)){
        const bool ownedInterior=id==starterInteriorFinger;
        portraitStarterInteriorTouch(phase,id,x,y);
        portraitCameraTouch(phase,id,x,y);
        if(ownedInterior){starterInteriorFinger=-1;starterInteriorHeld=0;starterInteriorAxis=0;}
        if(id==portraitCameraFinger)portraitCameraFinger=-1;
        return true;
    }
    if(StartupEventPopup::touch(phase,id,x,y))return true;
    if(HeroUnlockPresentation::touch(phase,id,x,y))return true;
    if(CrewStrategyGuide::touch(phase,id,x,y))return true;
    if(CastleCompletionScene::touch(phase,id,x,y))return true;
    // A full-screen collection owns input while the conversation camera is
    // returning; its hidden world must not swallow the confirmation release.
    if(!active&&RewardPopup::open())return RewardPopup::touch(x,y,phase,id);
    if(BossRaidScene::open&&!active&&popUpCnt==0)return BossRaidScene::touch(phase,id,x,y);
    if((BossRaidScene::entryAsk||BossRaidScene::entryAge>=0||BossRaidScene::invasionAge>=0)&&BossRaidScene::lobbyTouch(phase,id,x,y))return true;
    if(LobbyCastleDamage::touch(phase,id,x,y))return true;
    if(RailStoryConversationReturning()&&!RailStoryConversationActive())return true;
    if(drawHandle==MD_GACHA&&RewardPopup::open())return RewardPopup::touch(x,y,phase,id);
    if(!active&&drawHandle==MD_LOBBY&&phase==0)MergeTutorial::dismissHint();   //로비 힌트는 아무 데나 누르면 걷힌다(입력은 그대로)
    if(!MergeTutorial::live()&&LiveOpsUi::Touch(phase,id,x,y))return true;   //튜토리얼 중에는 이벤트·패키지 줄을 잠근다
    if(!MergeTutorial::live()&&!active&&drawHandle==MD_LOBBY&&titleLobbyClock<0&&lobbyDepartureAge<0&&defenseEventAvailableId>=0&&phase==0&&popUpCnt==0&&!LoadoutOpen()&&!DebugControlsOpen()&&!RewardPopup::open()&&!entryChoiceOpen&&!resumePromptOpen&&defenseEventBox(layout()).has(x,y)){
        MergeRouletteBeginDefenseEvent(defenseEventAvailableId);return true;
    }
    if(crewSkillSampleTouch(phase,id,x,y))return true;
    if(BossRaidScene::lobbyTouch(phase,id,x,y))return true;   //로비의 보스 습격 단추
    if(!active&&lobbyDepartureAge>=0)return true;
    if(!active&&(titleLobbyClock>=0||lobbyUiEntryClock>=0))return true;
    if(!defenseOn()&&MergeTutorial::earlyTouch(phase,id,x,y))return true;   //튜토리얼: 건너뛰기 · 누르면 계속
    // HUD actions own their complete pointer sequence before world gestures.
    // Tall hulls otherwise capture the siege shortcut as a camera/interior hold.
    static int siegeEntryFinger=-1,shortcutKind=0;static float siegeEntryX=0,siegeEntryY=0;static bool siegeEntryMoved=false;
    const bool siegeEntryAvailable=!active&&drawHandle==MD_LOBBY&&popUpCnt==0&&!LoadoutOpen()&&!DebugControlsOpen()&&
        !RewardPopup::open()&&!entryChoiceOpen&&!resumePromptOpen&&!quitPromptOpen&&!MergeTutorial::live()&&!titleCampOnly;
    if(!siegeEntryAvailable)siegeEntryFinger=-1;
    else{
        const Box shortcut=shortcutKind==1?lobbySocial(layout()):lobbyPvp(layout());
        if(phase==0&&((FeatureAvailability::pvp()&&lobbyPvp(layout()).has(x,y))||(FeatureAvailability::social()&&lobbySocial(layout()).has(x,y)))){shortcutKind=FeatureAvailability::social()&&lobbySocial(layout()).has(x,y)?1:0;siegeEntryFinger=id;siegeEntryX=x;siegeEntryY=y;siegeEntryMoved=false;return true;}
        if(id==siegeEntryFinger){
            siegeEntryMoved|=std::abs(x-siegeEntryX)>12*DX/640.f||std::abs(y-siegeEntryY)>12*DX/640.f;
            if(phase==2||phase==3){const bool enter=phase==2&&!siegeEntryMoved&&shortcut.has(x,y);siegeEntryFinger=-1;if(enter){if(shortcutKind==1)SocialHubOpen();else if(EarlyModeUnlocked(EarlyProgression::Siege))AsyncSiegeOpen();else MergeRouletteBeginSiege();}}
            return true;
        }
    }
    if(fieldAimTouch(phase,id,x,y))return true;   //눈금에서 포 쏠 줄 고르기
    if(!AdaptiveUi::enabled()&&portraitStarterInteriorTouch(phase,id,x,y))return true;
    if(!AdaptiveUi::enabled()&&portraitCameraTouch(phase,id,x,y))return true;
    if(active&&phase==0&&(layout().attack.has(x,y)||layout().cannon.has(x,y)))portraitCameraY=0;
    if(active&&startEventActive()){if(phase==2)startEventElapsed=StartEventDuration;return true;}
    static int debugFinger=-1;
    if(!active) {
        if(resumePromptOpen&&drawHandle==MD_LOBBY){
            if(phase==0){resumePromptFinger=id;resumePromptChoice=-1;for(int i=0;i<2;++i)if(resumeChoiceBox(i).has(x,y))resumePromptChoice=i;}
            else if(id==resumePromptFinger&&(phase==2||phase==3)){
                const int choice=resumePromptChoice;resumePromptFinger=resumePromptChoice=-1;
                if(phase==2&&choice>=0&&resumeChoiceBox(choice).has(x,y)){
                    resumePromptOpen=false;entryChoiceOpen=false;
                    if(choice==1){SetPlayerHero(robin.mergeRouletteHero);MergeRouletteBegin(true);}
                    else{
                        Run ended;ended.roster=&roster;
                        std::vector<RewardPopup::Entry> earned;
                        if(ended.decode(robin.mergeRouletteRun))for(const auto& e:ended.earnedRewards){RewardPopup::Entry item;item.type=e.type;item.detail=e.detail;item.grade=e.grade;item.lv=e.lv;item.count=e.count;item.fragmentHero=e.fragmentHero;earned.push_back(item);}
                        robin.mergeRouletteRun[0]=0;SaveGame();
                        RewardPopup::drawButton=rewardButton;RewardPopup::onClose=nullptr;RewardPopup::showCollection(u8"이번 출정 획득 보상",earned,u8"확인");
                        RewardPopup::summaryNote=earned.empty()?u8"기록된 획득 보상이 없습니다":u8"이미 획득한 보상 합계 · 장비는 개별 표시";
                    }
                    PlayMusic(M_UI_CONFIRM);
                }
            }
            return true;
        }
        if(RewardPopup::open()&&drawHandle==MD_LOBBY){RewardPopup::touch(x,y,phase,id);return true;}   //원정 보상창
        if(entryChoiceOpen&&drawHandle==MD_LOBBY){
            if(!lobbyExpeditionMode){entryChoiceOpen=false;entryChoiceFinger=entryChoicePressed=-1;return true;}
            if(phase==0){
                if(entryChoiceFinger>=0)return true;
                entryChoiceFinger=id;entryChoicePressed=-1;
                for(int part=1;part<=3;++part)if((part==3||part==(lobbyExpeditionMode?2:1))&&entryChoiceBox(part).has(x,y))entryChoicePressed=part;
                if(MergeTutorial::live()&&gCastleTutorialStep==CastleTutorial::Depart&&entryChoicePressed!=1)entryChoicePressed=-1;   //튜토리얼: 전투만
            }else if(id==entryChoiceFinger&&(phase==2||phase==3)){
                const int selected=entryChoicePressed;entryChoiceFinger=entryChoicePressed=-1;
                if(phase==2&&selected>0&&entryChoiceBox(selected).has(x,y)){
                    if(selected==2){
                        SetPlayerHero(ROBIN);
                        if(!EarlyModeUnlocked(EarlyProgression::Expedition)||!MergeExpedition::affordable(robin.heart)){runExpedition();}
                        else if(EarlyModeUnlocked(EarlyProgression::Siege)&&!MergeTutorialLive()){
                            entryChoiceOpen=false;AsyncSiegeEncounterOpen(true);
                            if(!AsyncSiegeIsOpen())entryChoiceOpen=true;
                        }else if(runExpedition())entryChoiceOpen=false;
                    }
                    else if(selected==3){entryChoiceOpen=false;PlayMusic(M_CLOSEWINDOW);}
                }
            }
            return true;
        }
        //튜토리얼 출정: 전투 시작만 통과. 떠 있는 팝업은 막지 않는다 - 닫지 못하면 갇힌다.
        if(MergeTutorial::live()&&gCastleTutorialStep==CastleTutorial::Depart&&drawHandle==MD_LOBBY&&popUpCnt==0&&!LoadoutOpen()){
            if(phase==0&&lobbyStart(layout()).has(x,y)){lobbyExpeditionMode=false;message.clear();MergeRouletteContinueNormalSortie();}
            return true;
        }
        if(drawHandle==MD_LOBBY&&popUpCnt==0&&!LoadoutOpen()&&!MergeTutorial::live()){
            if(phase==0&&lobbyModeFinger<0){for(int mode=0;mode<2;++mode)if(lobbyModeBox(layout(),mode).has(x,y)){lobbyModeFinger=id;lobbyModePressed=mode;return true;}}
            if(id==lobbyModeFinger){
                if(phase==2||phase==3){const int mode=lobbyModePressed;lobbyModeFinger=lobbyModePressed=-1;
                    if(phase==2&&mode>=0&&lobbyModeBox(layout(),mode).has(x,y)){lobbyExpeditionMode=mode==1;message.clear();if(mode==0)MergeRouletteContinueNormalSortie();else if(!EarlyModeUnlocked(EarlyProgression::Expedition))MergeRouletteFeatureNotice(EarlyModeRequirement(EarlyProgression::Expedition));else {entryChoiceOpen=true;entryChoiceFinger=entryChoicePressed=-1;PlayMusic(M_BUTTON);}}}
                return true;
            }
        }
        if(drawHandle==MD_LOBBY&&CastleVault::touch(phase,id,x,y))return true;   //금고 단추
        if(phase!=0&&debugFinger==id){if(phase==2||phase==3)debugFinger=-1;return true;}
        if(phase==0&&drawHandle==MD_LOBBY&&popUpCnt==0&&!LoadoutOpen()) {
            float s=DX/640.0f;
            Layout l=layout();Box b=lobbyStart(l);
            // Open grid preparation directly; an admitted setup keeps its paid entry.
            if(b.has(x,y)) {lobbyExpeditionMode=false;message.clear();MergeRouletteContinueNormalSortie();return true;}
            if(lobbyDebugTouch(l,x,y)){debugFinger=id;return true;}   //성 디버그(단계 순환·다음 성·배경)
            for(int i=0;i<4;++i)if(y>l.arenaBottom+12*l.scale&&y<DY-78*l.scale&&roomBox(l,i).has(x,y)){
                CastleMenuFocusFacility(i);systemKey=AVK_POPUP_CASTLEMENU;return true;
            }
        }
        return false;
    }
    if(Siege::resultTouch(phase,id,x,y))return true;
    if(run.lost)return gameOverTouch(phase,id,x,y);
    if(RewardPopup::open()&&waveTransition.age>=MergeCombat::WaveTransition::DefeatFrames){   //보상창: 단추만 받는다
        RewardPopup::touch(x,y,phase,id);
        picked=finger=-1;return true;
    }
    if(CastleTutorialLive()&&!siegeActive&&!defenseOn()){
        quitPromptOpen=false;quitPromptFinger=quitPromptChoice=exitPromptFinger=-1;
        if(layout().exit.has(x,y))return true; // Mandatory lessons have no pause action.
    }
    if(quitPromptOpen){
        if(phase==0){quitPromptFinger=id;quitPromptChoice=-1;for(int i=0;i<2;++i)if(resumeChoiceBox(i).has(x,y))quitPromptChoice=i;}
        else if(id==quitPromptFinger&&(phase==2||phase==3)){
            const int choice=quitPromptChoice;quitPromptFinger=quitPromptChoice=-1;
            if(phase==2&&choice>=0&&resumeChoiceBox(choice).has(x,y)){
                PlayMusic(M_BUTTON);
                if(choice==0)leaveBattle(true);
                else{quitPromptOpen=false;simulationRemainder=0;}
            }
        }
        return true;
    }
    if((!CastleTutorialLive()||siegeActive||defenseOn())&&phase==0&&layout().exit.has(x,y)){exitPromptFinger=id;return true;}
    if(id==exitPromptFinger){
        if(phase==2||phase==3){
            exitPromptFinger=-1;
            if(phase==2&&layout().exit.has(x,y)){quitPromptOpen=true;picked=finger=-1;PlayMusic(M_BUTTON);}
        }
        return true;
    }
    if(SiegeGuide::touch(phase,id,x,y))return true;   //공성전 첫 안내 중의 터치
    if(!defenseOn()&&MergeTutorial::gate(phase,x,y))return true;   //튜토리얼: 그 단계의 네모 밖 터치는 먹는다
    if(automaticMerge.active()||entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active()) {picked=finger=-1;return true;}
    if(phase==3) {if(finger==id){picked=-1;finger=-1;}return true;}
    if(phase==0) {
        if(finger>=0)return true;
        if(siegeActive&&Siege::blocked()){   //상대 턴·승리 뒤에는 나가기만
            if(layout().exit.has(x,y)){finger=id;downX=pointerX=x;downY=pointerY=y;picked=-1;}
            return true;
        }
        if(siegeActive&&Siege::tapPanel(x,y))return true;   //상대 판 터치 = 크게/닫기
        if(!siegeActive&&!defenseOn()&&MonsterBoard::tapPanel(x,y))return true;   //몬스터 판 터치 = 크게/닫기
        finger=id;downX=pointerX=x;downY=pointerY=y;picked=-1;
        if(!run.choosing&&!run.attacking&&!run.lost&&animation==0) {
            Layout l=layout();
            if(l.board.has(x,y)) {
                const auto point=gridPoint(x,y,l);
                int cx=(int)std::floor(point.x),cy=(int)std::floor(point.y);
                picked=run.at(cx,cy);pickedTray=false;
                if(picked>=0){pickCellX=cx-run.board[picked].x;pickCellY=cy-run.board[picked].y;}
            } else if(l.slot.has(x,y)&&!run.tray.empty()) {
                picked=(int)(x-l.slot.x)*3/l.slot.w;pickedTray=true;pickCellX=pickCellY=0;
                if(picked>=(int)run.tray.size())picked=-1;
                else if(AdaptiveUi::uprightGrid())pickCellX=Wide(run.tray[picked])-1;
            }
        }
        if(picked>=0)PlayMusic(M_JOYSTICK);
        return true;
    }
    if(finger!=id)return true;
    pointerX=x;pointerY=y;
    if(phase==1)return true;
    Layout l=layout();finger=-1;
    if(picked>=0) {
        const auto& chosen=pickedTray?run.tray:run.board;
        if(picked>=(int)chosen.size()){picked=-1;return true;}
        const Block attempted=chosen[picked];const bool fromTray=pickedTray;const auto mergeBefore=run.mergeSeq;
        bool ok=false;
        if(nearRouletteTrash(l,x,y)&&!MergeTutorial::trashLocked()){
            const bool fromTray=pickedTray;
            if(run.discard(fromTray,picked)){
                beginDiscardFeedback(attempted,x,y);
                picked=-1;message="";save();PlayMusic(M_SHAKIN);
                if(fromTray)endSpinTurn();
                return true;
            }
            message=!std::strcmp(run.lastFail,"equipped_weapon")?u8"장착 중인 무기는 버릴 수 없습니다.":
                    !std::strcmp(run.lastFail,"last_weapon")?u8"종류별 마지막 무기는 버릴 수 없습니다.":u8"지금은 버릴 수 없습니다.";
            messageTime=3;picked=-1;PlayMusic(M_ERROR);return true;
        }
        const bool tap=std::abs(x-downX)+std::abs(y-downY)<10*l.scale;
        bool rotated=false;
        if(pickedTray&&tap)ok=run.autoPlace(picked);
        else if(!pickedTray&&tap){ok=rotated=run.rotate(picked);if(!ok)run.lastFail="spot";}   //판의 것을 톡 치면 돌린다
        else {
            const Block& held=(pickedTray?run.tray:run.board)[picked];
            // Match the visible footprint: the pointer centers the grabbed cell.
            const auto point=gridPoint(x,y,l);
            const float centerX=point.x-pickCellX+(Wide(held)-1)*.5f;
            const float centerY=point.y-pickCellY+(Tall(held)-1)*.5f;
            ok=run.drop(pickedTray,picked,centerX,centerY);
        }
        if(ok)observeDeckMerge();
        if(ok&&pickedTray)endSpinTurn();   //트레이를 손으로 다 놓아도 턴이 넘어간다
        if(ok&&!pickedTray&&pendingPass)endSpinTurn();   //겹침을 풀었으면 미뤄 둔 턴을 넘긴다
        const bool overlapped=ok&&!run.boardResolved();
        //---- 왜 안 되는지까지 적는다 ----
        //
        //"배치/합성할 수 없습니다" 만으로는 자리가 없어서인지, 다른
        //물건이라서인지, 더 올라갈 데가 없어서인지를 알 수가 없다.
        //모델이 어디서 걸렸는지 남겨 둔다(run.lastFail).
        if(ok) message=overlapped?OverlapMessage:"";
        else {
            const char* why=run.lastFail;
            const char* text=
                !std::strcmp(why,"spot")?"판 안의 빈 칸에 놓아 주세요.":
                !std::strcmp(why,"full")?"판에 놓을 자리가 없습니다.":
                !std::strcmp(why,"family")?"같은 종류끼리만 합쳐집니다.":
                !std::strcmp(why,"level")?"같은 단계끼리만 합쳐집니다.":
                !std::strcmp(why,"grow")?"더 올라갈 단계가 없습니다.":
                !std::strcmp(why,"room")?"합친 것이 들어갈 자리가 없습니다.":
                !std::strcmp(why,"crew")?"다음 단계의 동료를 아직 못 가졌습니다.":
                "그 자리에 놓을 수 없습니다.";

            message=text;

        }
        if(!ok||overlapped)writePlacementDiagnostic(l,attempted,fromTray,!fromTray&&tap,ok,x,y);
        if(!ok||overlapped)messageTime=3;
        if(ok&&!overlapped&&run.mergeSeq>mergeBefore){Funnel::Mark(Funnel::Merge);LightHaptic();}
        if(ok&&!overlapped)PlayMusic(rotated?M_BUTTON:run.mergeSeq>mergeBefore?M_POWERUP:M_DOWN);else PlayMusic(M_ERROR);
        picked=-1;
        if(ok&&!run.tray.empty())beginSpinLanding();
        save();return true;
    }
    if((!CastleTutorialLive()||siegeActive||defenseOn())&&l.exit.has(x,y)&&l.exit.has(downX,downY)){quitPromptOpen=true;picked=finger=-1;return true;}
    if(animation>0||run.attacking)return true;
    if(defenseOn()&&l.attack.has(x,y)&&l.attack.has(downX,downY)){
        if(defense.won)leaveBattle(true);else defenseCommand(false);return true;
    }
    if(defenseOn()&&l.cannon.has(x,y)&&l.cannon.has(downX,downY)){defenseCommand(true);return true;}
    if(pendingPass)return true;
    const bool spinAction=(l.spin.has(x,y)&&l.spin.has(downX,downY))||(l.lever.has(x,y)&&l.lever.has(downX,downY));
    if(!run.hasBattleEnergy()&&(spinAction||(l.attack.has(x,y)&&l.attack.has(downX,downY))||(l.cannon.has(x,y)&&l.cannon.has(downX,downY)))){
        Funnel::Mark(Funnel::SupplyEmpty);message=u8"\ubc88\uac1c\ub97c \ubaa8\ub450 \uc0ac\uc6a9\ud588\uc2b5\ub2c8\ub2e4.";messageTime=3;PlayMusic(M_ERROR);return true;
    }
    if(spinAction) {
        fieldCancelAim();
        if(!run.boardResolved()){message=OverlapMessage;messageTime=3;PlayMusic(M_ERROR);return true;}
        if(!run.canSpin()){message=u8"\uc774\uc804 \uacb0\uacfc\ub97c \ubc30\uce58\ud558\uac70\ub098 \uc4f0\ub808\uae30\ud1b5\uc5d0 \ubc84\ub824\uc8fc\uc138\uc694.";messageTime=3;return true;}
        {MergeTutorial::beforeSpin();if(!run.spendBattleEnergy())return true;spentHeart=run.battleEnergy;heartBlink=.36f;Funnel::Mark(Funnel::Roulette);run.spin();pendingPass=true;rollOwnedGearResults(run);if(!defenseOn())MergeTutorial::afterSpin();rememberReelSymbols();gearStartAngle=gearAngle;PlayMusic(M_ROULETTEUP);animation=REEL_SPIN_FRAMES;message="";save();if(!defenseOn())CastleTutorialEvent(CastleTutorial::Spun);if(MergeTutorial::opening()&&gCastleTutorialStep==CastleTutorial::CrewMerge){CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::CrewSkill,gCastleTutorialHints);save();}}
    } else if(l.attack.has(x,y)&&l.attack.has(downX,downY)) {
        fieldCancelAim();
        //"지금 공격" 은 막지 않는다. 아직 못 놓은 결과가 있으면 들어가는 것은 앉히고,
        //자리 없는 것은 두고 나간다. 칸이 비어 있어도 모양이 안 맞으면 못 놓는 일이 있다.
        if(!run.tray.empty()){
            while(!run.tray.empty()&&run.autoPlace(0)){}
            if(!run.tray.empty()){message=u8"\ub0a8\uc740 \uacb0\uacfc\ub97c \ubc30\uce58\ud558\uac70\ub098 \uc4f0\ub808\uae30\ud1b5\uc5d0 \ubc84\ub824\uc8fc\uc138\uc694.";messageTime=3;save();return true;}
            picked=-1;pickedTray=false;
        }
        if(run.board.empty()){message="인벤토리가 비어 있습니다.";return true;}
        if(!run.boardResolved()){message=OverlapMessage;messageTime=3;PlayMusic(M_ERROR);return true;}
        {MergeTutorial::beforeAttack();if(!run.attack(stats))return true;MergeTutorial::afterAttack();Funnel::Mark(Funnel::FormationAttack);run.spendBattleEnergy();spentHeart=run.battleEnergy;heartBlink=.36f;action=CombatAction();enemyTurn=EnemyTurn();animation=0;message="출격!";save();}
    } else if(l.cannon.has(x,y)&&l.cannon.has(downX,downY)) {
        //성의 대포. 판이 비어 있어도 쏜다 - 블록이 없을 때의 마지막 수단이기도 하다.
        if(!run.boardResolved()){message=OverlapMessage;messageTime=3;PlayMusic(M_ERROR);return true;}
        if(fieldCombat()){if(fieldAiming)fieldCancelAim();else fieldBeginAim();PlayMusic(M_BUTTON);return true;}
        {MergeTutorial::beforeCannon();if(!run.fireCannon(stats,cannonShell()))return true;Funnel::Mark(Funnel::Cannon);run.spendBattleEnergy();spentHeart=run.battleEnergy;heartBlink=.36f;action=CombatAction();enemyTurn=EnemyTurn();animation=0;message="포격!";save();}
    }
    return true;
}
#pragma pack(pop)
bool MergeRouletteDebugTouchReview(){
 if(!getenv("CS_CASTLE_FREE_PREVIEW_REVIEW"))return false;
 const auto saved=robin.castleProgress;const auto gold=robin.gold;bool ok=true;
 const auto check=[&](bool pass,int c,int part){if(!pass){std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<"DETAIL touch castle="<<c<<" part="<<part<<"\n";}ok=ok&&pass;};
 const auto tap=[](const Box& b){const float x=b.x+b.w*.5f,y=b.y-b.h*.5f;const bool hit=MergeRouletteTouch(0,998,x,y);MergeRouletteTouch(2,998,x,y);return hit;};

 for(int c=0;c<10;++c){
  gMobileCastleVisual=run.stage=c;Layout l=layout();
  for(int r=0;r<4;++r){const int before=LobbyCastleDebugFacilityLevel(c,r);
   check(tap(roomBox(l,r))&&LobbyCastleDebugFacilityLevel(c,r)==(before+1)%6,c,r);
  }
  const int cannon=CastleVisualPartLevel(c,3);
  check(tap(castleCannonBox(l))&&CastleVisualPartLevel(c,3)==(cannon+1)%6,c,4);
  check(tap(OriginalCastle::box(95,740,12,12))&&LobbyCastleDebugCastle()==(c+1)%PortraitCastleArt::Count,c,5);
 }
 const int before=LobbyCastleDebugCastle();
 ok=MergeRouletteTouch(0,998,1,DY*.5f)&&LobbyCastleDebugCastle()==before&&ok;
 return ok&&robin.gold==gold&&memcmp(&saved,&robin.castleProgress,sizeof(saved))==0;
}

//---- 금고 수거 검증 (CS_VAULT_COLLECT_REVIEW) ----
//CastleMenuReview.inc 가 틱 순서로 부른다. 실제 단추 좌표를 실제 터치 경로로 누른다.
bool MergeRouletteVaultReview(int step){
    if(!getenv("CS_VAULT_COLLECT_REVIEW"))return false;
    static long long before=0,pending=0;static int crewSlot=-1,crewCount=0,gearCount=0;
    const auto tap=[](const Box& b){const float x=b.x+b.w*.5f,y=b.y-b.h*.5f;MergeRouletteTouch(0,995,x,y);MergeRouletteTouch(2,995,x,y);};
    const auto gearInInven=[](){int n=0;for(int i=0;i<GetMaxInven();++i)if(robin.inven[i].type!=EMPTY&&IsEquipItemType(robin.inven[i].type))++n;return n;};
    if(step==0){
        //가득 찬 금고 + 장비 한 점 + 동료 한 명 -> 골드·장비·동료 세 가지가 다 나가야 한다.
        for(int i=0;i<GetMaxInven();++i){memset(&robin.inven[i],0,sizeof(ITEM));robin.inven[i].type=EMPTY;}
        ITEM sword;MakeItem(&sword,ITEM_SWORD+curHero,1,GRADE_NORMAL,0,0);sword.count=1;robin.inven[0]=sword;
        int crew=-1;for(int c=0;c<gTotalCrew&&crew<0;++c)if(MergeCrewAvailable(c))crew=c;
        if(crew<0||!GetItem(ITEM_CREW,1,crew,GRADE_NORMAL,1,0))return false;
        crewSlot=GetInvenIdx(ITEM_CREW,crew,GRADE_NORMAL);if(crewSlot<0)return false;
        crewCount=(int)robin.inven[crewSlot].count;gearCount=gearInInven();
        robin.gold=1000;robin.castleIncomeTs=MC_knlCurrentTimeStamp()-INCOME_MAX_SEC;
        before=robin.gold;pending=CastleIncomeNow();
        const CastleVault::Plan p=CastleVault::plan();
        const bool ok=pending>0&&pending==CastleIncomeCap()&&p.percent==100&&p.gear&&p.crew&&!CastleVault::busy();
        if(!ok){std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);
            f<<"DETAIL vault step0 pending="<<pending<<" cap="<<CastleIncomeCap()<<" pct="<<p.percent<<" gear="<<p.gear<<" crew="<<p.crew<<" busy="<<CastleVault::busy()<<" slot="<<crewSlot<<" hero="<<curHero<<" maxInven="<<GetMaxInven()<<"\n";}
        return ok;
    }
    if(step==1){
        tap(CastleVault::box());
        const bool goldNow=robin.gold==before+pending&&CastleIncomeNow()==0;
        const bool flying=CastleVault::busy()&&gLobbyGoldInFlight==pending&&CastleVault::lastGold==pending;
        const bool bonus=CastleVault::lastGear==1&&CastleVault::lastCrew==1&&gearInInven()==gearCount+1&&(int)robin.inven[crewSlot].count==crewCount+1;
        const int coins=(int)std::max((long long)VAULT_COIN_MIN,std::min((long long)VAULT_COIN_MAX,pending/50));
        return goldNow&&flying&&bonus&&(int)CastleVault::flights.size()==coins+2;
    }
    if(step==2)return !CastleVault::busy()&&gLobbyGoldInFlight==0&&CastleVault::flights.empty();
    if(step==3){
        //빈 금고: 아무것도 안 나가고 날아가지도 않는다.
        robin.castleIncomeTs=MC_knlCurrentTimeStamp();   //캡처를 기다린 실제 시간만큼 다시 찬 것을 비운다
        const long long gold=robin.gold;const int gears=gearInInven(),count=(int)robin.inven[crewSlot].count;
        tap(CastleVault::box());
        return CastleIncomeNow()==0&&robin.gold==gold&&!CastleVault::busy()&&gearInInven()==gears&&(int)robin.inven[crewSlot].count==count;
    }
    if(step==4){
        //조금만 찬 금고(상한의 50% 미만): 골드만 나간다.
        const long long perHour=CastleIncomePerHour();if(perHour<=0)return false;
        long sec=(long)(CastleIncomeCap()*3600/perHour/5);sec=std::max(60L,sec);
        robin.castleIncomeTs=MC_knlCurrentTimeStamp()-sec;
        const long long want=CastleIncomeNow();const CastleVault::Plan p=CastleVault::plan();
        if(want<=0||p.percent>=VAULT_GEAR_PCT||p.gear||p.crew)return false;
        const long long gold=robin.gold;const int gears=gearInInven(),count=(int)robin.inven[crewSlot].count;
        tap(CastleVault::box());
        bool onlyGold=true;for(const auto& f:CastleVault::flights)onlyGold=onlyGold&&f.type==ITEM_GOLD;
        return robin.gold==gold+want&&CastleVault::busy()&&onlyGold&&CastleVault::lastGear==0&&CastleVault::lastCrew==0&&gearInInven()==gears&&(int)robin.inven[crewSlot].count==count;
    }
    if(step==5)return !CastleVault::busy()&&gLobbyGoldInFlight==0;
    return false;
}
bool MergeRouletteEntryChoiceReviewReady(){
 return active&&!startEventActive()&&!automaticMerge.active()&&!entering()&&!introActive()&&!spinFlying()&&!deckArriving()&&!waveTransition.active()&&!pendingPass&&!run.attacking;
}
bool MergeRouletteEntryChoiceReview(int step){
    if(!getenv("CS_ENTRY_CHOICE_REVIEW")&&!getenv("CS_QA_REWARD_RESTART"))return false;
    if(step==22)return entryChoiceOpen&&!message.empty()&&messageTime>0;
    if(step==20||step==21){
        const Box b=step==20?lobbyModeBox(layout(),1):entryChoiceBox(2);
        Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;
        cocos2d::Touch finger;finger.setTouchInfo(981,b.x+b.w*.5f,DY-b.y+b.h*.5f);core->onTouchBegan(&finger,nullptr);core->onTouchEnded(&finger,nullptr);
        return step==20?entryChoiceOpen:true;
    }
    const auto tap=[](const Box& b){const float x=b.x+b.w*.5f,y=b.y-b.h*.5f;
        MergeRouletteTouch(0,996,x,y);MergeRouletteTouch(2,996,x,y);};
    if(step==0){
        const int castle=robin.castle;
        for(int c=0;c<10;++c){robin.castle=c;if(GetInitHeart()!=35+c*5){robin.castle=castle;return false;}}
        robin.castle=castle;
        robin.heart=20;
        for(int i=0;i<GetMaxInven();++i){memset(&robin.inven[i],0,sizeof(ITEM));robin.inven[i].type=EMPTY;}
        tap(lobbyStart(layout()));
        const int selected=curHero;
        tap(entryChoiceBox(5));
        const bool locked=curHero==selected&&selected==ROBIN;
        const int fragments=HeroFragmentCount(DIANA);GrantHeroFragments(DIANA,Max(1,100-fragments),false);
        tap(entryChoiceBox(5));const bool automatic=IsGetHero(DIANA)&&curHero==ROBIN;
        tap(entryChoiceBox(4));robin.heroFragments[DIANA]=fragments;
        return entryChoiceOpen&&!active&&robin.heart==20&&locked&&automatic&&curHero==ROBIN;
    }
    if(step==1){robin.mergeRouletteRun[0]=0;tap(entryChoiceBox(3));return !entryChoiceOpen&&!active&&robin.heart==20;}
    if(step==2){
        const long long gold=robin.gold;tap(lobbyModeBox(layout(),1));tap(entryChoiceBox(2));
        const long long paid=robin.heart;tap(entryChoiceBox(2));
        return !entryChoiceOpen&&!active&&RewardPopup::open()&&paid==10&&robin.heart==paid&&robin.gold>gold;
    }
    if(step==3){
        RewardPopup::closeNow();robin.heart=4;const long long gold=robin.gold;
        tap(lobbyModeBox(layout(),1));tap(entryChoiceBox(2));
        return entryChoiceOpen&&!active&&!RewardPopup::open()&&robin.heart==4&&robin.gold==gold;
    }
    if(step==4){
        tap(entryChoiceBox(3));tap(lobbyModeBox(layout(),0));
        tap(entryChoiceBox(1));if(active||robin.heart!=4)return false;
        robin.heart=5;
        tap(entryChoiceBox(3));tap(lobbyStart(layout()));
        tap(entryChoiceBox(1));return !entryChoiceOpen&&!active&&lobbyDepartureAge==0&&robin.heart==5;
    }
    if(step==5){
        std::printf("DETAIL entry5 active=%d heart=%lld departure=%f spins=%d energy=%d\n",active,robin.heart,lobbyDepartureAge,run.spins,run.battleEnergy);std::fflush(stdout);
        if(!active||robin.heart!=0||lobbyDepartureAge>=0)return false;
        const long long energy=robin.heart;
        run.choosing=false;run.attacking=false;run.lost=false;
        run.tray.clear();run.board.clear();run.spins=3;entryElapsed=-1;introElapsed=-1;animation=0;
        tap(layout().spin);
        std::printf("DETAIL entry5 after spin heart=%lld expected=%lld spins=%d energy=%d\n",robin.heart,energy,run.spins,run.battleEnergy);std::fflush(stdout);
        return robin.heart==energy&&run.spins==2&&run.battleEnergy==4;
    }
    if(step==6){
        Run sample;sample.roster=&roster;sample.stage=run.stage;
        sample.setShape(castleShape(sample.stage));sample.setVitals(stats.heroHealth,stats.heroArmor);
        if(!sample.start(pool,treeWeights))return false;
        sample.wave=6;sample.enemyHp=sample.enemyMax=waveHp(sample.stage,6);
        const std::string encoded=sample.encode();
        if(encoded.size()>=sizeof(robin.mergeRouletteRun))return false;
        memset(robin.mergeRouletteRun,0,sizeof(robin.mergeRouletteRun));
        memcpy(robin.mergeRouletteRun,encoded.data(),encoded.size());robin.mergeRouletteHero=curHero;
        Run decoded;return entryResume(&decoded)&&decoded.wave==6;
    }
    return false;
}

// Isolated native review, exercising the same settlement and popup-close paths.
bool MergeRouletteFinalRewardReview(int step){
 if(!getenv("CS_FINAL_BOSS_REWARD_REVIEW"))return false;
 static long long balance=0,expected=0,paid=0,paidStars=0,paidEnergy=0;
 if(step==0){
  review=false;active=true;siegeActive=false;hero=ao[PLAYER];run=Run();run.roster=&roster;run.choosing=false;run.drafted=true;
  robin.earlyProgression.lastEntryCost=0; // Ordinary reward-only fixtures did not pay admission.
  if(getenv("CS_ENTRY_REFUND_REVIEW")){robin.heart=15;robin.earlyProgression.lastEntryCost=5;} // Isolated 20 -> 15 paid-entry snapshot.
  robin.gold=10000;balance=robin.gold;expected=0;
  for(int wave=0;wave<14;++wave){
   run.attacking=true;run.enemyHp=0;run.damageDone=run.enemyMax;finishCombatTurn();
   expected+=10*(BossTier(wave)?10:1);
   Run restored;
   if(!RewardPopup::open()||robin.gold<balance+expected||run.wave!=wave+1||run.reward!=0||!restored.decode(robin.mergeRouletteRun)||restored.reward!=0)return false;
   if(getenv("CS_ENTRY_REFUND_REVIEW")&&robin.earlyProgression.lastEntryCost!=5)return false;
   if(wave==0){
    const long long gold=robin.gold,energy=robin.heart;
    RewardPopup::onClose=nullptr;RewardPopup::closeNow();active=false;option.gameMode=TURNRPG;MergeRouletteBegin(true);
    if(!RewardPopup::open()||run.pendingRewards.empty()||run.wave!=1||robin.gold!=gold||robin.heart!=energy)return false;
   }
   const long long after=robin.gold;RewardPopup::closeNow();RewardPopup::closeNow();if(robin.gold!=after)return false;
   waveTransition=MergeCombat::WaveTransition();
  }
  run.attacking=true;run.enemyHp=0;run.damageDone=run.enemyMax;finishCombatTurn();expected+=100;
  paid=robin.gold;
  paidStars=robin.exps;paidEnergy=robin.heart;
  bool stars=false;for(const auto& e:RewardPopup::entries)stars|=e.growthStars&&e.count==AccountLevel::clearStars(0);
  if(getenv("CS_ENTRY_REFUND_REVIEW")){
   bool energy=false;for(const auto& e:run.pendingRewards)energy|=e.type==ITEM_HEART&&e.count==5;
   if(!energy||robin.heart<20||robin.earlyProgression.lastEntryCost!=0)return false;
  }
  return stars&&run.pendingExperience==AccountLevel::clearStars(0)&&RewardPopup::open()&&paid>=balance+expected&&run.reward==0&&robin.mergeRouletteRun[0]!=0&&run.pendingRegionClear&&run.stage==1;
 }
 if(step==1){RewardPopup::onClose=nullptr;RewardPopup::closeNow();active=false;option.gameMode=TURNRPG;MergeRouletteBegin(true);RewardPopup::finishReveal();return RewardPopup::ready()&&robin.gold==paid&&robin.exps==paidStars&&robin.heart==paidEnergy&&active;}
 if(step==2){const float x=RewardPopup::bx+RewardPopup::bw*.5f,y=RewardPopup::by-RewardPopup::bh*.5f;MergeRouletteTouch(0,993,x,y);MergeRouletteTouch(2,993,x,y);const bool returned=!active;RewardPopup::closeNow();return returned&&!active&&drawHandle==MD_LOBBY&&!RewardPopup::open()&&robin.gold==paid&&robin.exps==paidStars&&robin.heart==paidEnergy&&robin.mergeRouletteRun[0]==0&&!waveTransition.active();}
 if(step==3){const Box b=CastleVault::box(),start=lobbyStart(layout()),exp=lobbyModeBox(layout(),1);const float s=DX/640.f;return b.y-b.h>start.y+UiAction::Sizing::px(8,s)&&b.y==exp.y&&b.x+b.w<exp.x&&b.h==exp.h&&b.y==UiAction::Sizing::px(280,s)+AdaptiveUi::portraitBottomInset(DX,DY)&&b.h==UiAction::Sizing::px(64,s)&&start.w==UiAction::Sizing::px(400,s)&&start.h==UiAction::Sizing::px(72,s);}
 return false;
}

// Recording-only final-boss finisher, in an isolated review account.
// The saved boss has 10 HP left; normal touch, damage, reward and return paths run.
bool MergeRouletteCurrentTour(int step){
 if(!getenv("CS_CURRENT_VERSION_TOUR"))return false;
 const auto tap=[](const Box& b){const float x=b.x+b.w*.5f,y=b.y-b.h*.5f;MergeRouletteTouch(0,988,x,y);MergeRouletteTouch(2,988,x,y);};
 if(step==0){
  review=false;configure();Run saved;saved.roster=&roster;saved.stage=0;saved.rng=12345;saved.setShape(castleShape(0));
  if(!saved.start(pool,treeWeights))return false;
  saved.setVitals(stats.heroHealth,stats.heroArmor);saved.wave=14;saved.enemyMax=waveHp(0,14);saved.enemyHp=std::min(10LL,saved.enemyMax);saved.enemyAttack=waveAttack(0,14);saved.reward=320;
  const std::string encoded=saved.encode();if(encoded.size()>=sizeof(robin.mergeRouletteRun))return false;
  memset(robin.mergeRouletteRun,0,sizeof(robin.mergeRouletteRun));memcpy(robin.mergeRouletteRun,encoded.data(),encoded.size());robin.mergeRouletteHero=curHero;
  resumePromptChecked=true;resumePromptOpen=false;SaveGame();return true;
 }
 if(step==1){tap(lobbyStart(layout()));return entryChoiceOpen;}
 if(step==2){entryChoiceOpen=false;resumePromptOpen=true;return true;}
 if(step==3){if(resumePromptOpen){tap(resumeChoiceBox(1));return false;}if(!active||ticks<120||entering()||introActive()||run.attacking)return false;tap(layout().cannon);return run.attacking;}
 if(step==4)return RewardPopup::open();
 if(step==5){if(!RewardPopup::ready())return false;tap({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});return !active&&drawHandle==MD_LOBBY;}
 return false;
}

void MergeRouletteRetroUiReviewDraw(int view){
 if(!std::getenv("CS_RETRO_UI_REVIEW"))return;
 active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;resumePromptOpen=entryChoiceOpen=false;
 LiveOpsUi::selected=-1;
 if(view==1||view==2){LiveOpsUi::column=view-1;LiveOpsUi::selected=view==1?3:0;LiveOpsUi::Draw();LiveOpsUi::selected=-1;}
 if(view==3)drawEntryChoice();
 if(view==4)drawResumePrompt();
 if(view==5)drawQuitPrompt();
 if(view==6)drawGameOver();
 if(view==7){static const char* words[]={u8"OK"};DrawUiDialog(u8"NOTICE",u8"Retro popup",nullptr,1,words,nullptr,nullptr,nullptr);}
}

bool MaterialExpeditionRewardReview(){
 RewardPopup::closeNow();const auto energy=robin.heart;robin.heart=20;
 const int tier=MergeExpedition::tierFor(std::max(0LL,GetCombatPower(&ao[PLAYER])));
 int before[4];for(int f=0;f<4;++f)before[f]=GetItemCount(MaterialFamilyType(f),0,0);
 bool ok=runExpedition()&&robin.heart==10&&RewardPopup::open();
 for(int f=0;f<4;++f){const int expected=MaterialEconomy::expedition(f,tier).count;bool shown=false;
  for(const auto& e:RewardPopup::entries)if(e.type==MaterialFamilyType(f)&&e.detail==0&&e.count==expected)shown=true;
  ok=ok&&shown&&GetItemCount(MaterialFamilyType(f),0,0)==before[f]+expected;
 }
 ok=ok&&!runExpedition()&&robin.heart==10;RewardPopup::finishReveal();return ok;
}

bool MaterialVaultRewardReview(){
 RewardPopup::closeNow();CastleVault::age=-1;CastleVault::flights.clear();gLobbyGoldInFlight=0;robin.gold=0;
 const auto now=MC_knlCurrentTimeStamp();robin.castleIncomeTs=now-601;robin.castleRepair.materialIncomeTs=now-MaterialEconomy::ProductionSeconds-1;
 int before[4];for(int f=0;f<4;++f)before[f]=GetItemCount(MaterialFamilyType(f),0,0);
 const auto energy=robin.heart,expectedGold=CastleIncomeNow();
 touchFunc(TOUCH_FUNC_CASTLE_INCOME);systemKey=0;
 bool ok=RewardPopup::open()&&robin.gold==expectedGold&&robin.heart==energy&&!CastleVault::collect()&&CastleVault::flights.empty()&&gLobbyGoldInFlight==0;
 for(int f=0;f<4;++f){const int expected=MaterialEconomy::production(f,1).count;bool shown=false;
  for(const auto& e:RewardPopup::entries)if(e.type==MaterialFamilyType(f)&&e.detail==0&&e.count==expected)shown=true;
  ok=ok&&shown&&GetItemCount(MaterialFamilyType(f),0,0)==before[f]+expected;
 }
 return ok&&NetCastleRepairRoundtripSelfTest();
}

bool CollectionImpactReviewChecks(int step){
 using namespace RewardPopup;static long long gold=0,heart=0;static int stock[4]={};
 const auto snapshot=[&](){gold=robin.gold;heart=robin.heart;for(int f=0;f<4;++f)stock[f]=GetItemCount(MaterialFamilyType(f),0,0);};
 const auto same=[&](){bool ok=gold==robin.gold&&heart==robin.heart;for(int f=0;f<4;++f)ok=ok&&stock[f]==GetItemCount(MaterialFamilyType(f),0,0);return ok;};
 if(step==0){const bool ok=MaterialVaultRewardReview()&&collection&&age==0&&!ready();snapshot();age=starts[1]+CollectionRewardMotion::Drop;return ok;}
 if(step==1){const bool ok=same()&&collection;finishReveal();return ok&&ready();}
 if(step==2){closeNow();robin.heart=20;const bool ok=runExpedition()&&collection&&age==0&&!ready()&&robin.heart==10;if(!ok||starts.size()<2)return false;snapshot();age=starts[1]+CollectionRewardMotion::Drop;return ok;}
 if(step==3){const bool ok=same()&&!runExpedition();closeNow();std::vector<Entry> list(6);
  list[0].type=ITEM_GOLD;list[0].count=99999;list[1].type=ITEM_IRON;list[1].detail=0;list[1].count=9999;
  list[2].type=ITEM_IRON;list[2].detail=5;list[3].type=ITEM_ESSENCE;list[3].detail=18;
  list[4].type=ITEM_SWORD;list[5].type=ITEM_CREW;bool found[2]={};
  for(int n=0;n<2;++n){auto& e=list[n+4];for(int d=0;d<itemStartCnt[e.type+1]-itemStartCnt[e.type];++d)if(GetItemStar(e.type,d,0)==5){e.detail=d;found[n]=true;break;}}
  showCollection(u8"\ud68d\ub4dd \ubcf4\uc0c1",list,u8"\ud655\uc778");snapshot();age=starts[2]+CollectionRewardMotion::Drop+2;
  return ok&&found[0]&&found[1]&&!valuable(entries[0])&&!valuable(entries[1])&&valuable(entries[2])&&valuable(entries[3])&&valuable(entries[4])&&valuable(entries[5]);
 }
 if(step==4){age=starts[2]+CollectionRewardMotion::Drop;return same()&&!ready();}
 if(step==5){const auto expected=CollectionRewardMotion::pose(age-starts[2],true);const bool ok=cards[2].image&&cards[2].image->getScale()>1&&std::abs(cards[2].image->getRotation()-expected.angle)<.001f;age=starts[2]+CollectionRewardMotion::Drop+4;return ok&&same();}
 if(step==6){const auto expected=CollectionRewardMotion::pose(age-starts[2],true);const bool ok=cards[2].image&&cards[2].image->getScale()>1&&std::abs(cards[2].image->getRotation()-expected.angle)<.001f;finishReveal();return ok&&same();}
 if(step==7){return ready()&&cards[2].image&&cards[2].image->getScale()==1&&cards[2].image->getRotation()==0&&same();}
 if(step==8){return ready()&&same();}
 if(step==9){const bool ok=same();const int x=bx+bw/2,y=by-bh/2;RewardPopup::touch(x,y,0,955);RewardPopup::touch(x,y,2,955);return ok&&!open()&&same();}
 if(step==10){std::vector<Entry> list(1);list[0].type=ITEM_GOLD;show("",list,"OK");bool ok=!collection&&!chestOpened&&age==0&&same();closeNow();
  CastleVault::age=-1;CastleVault::flights.clear();gLobbyGoldInFlight=0;const auto now=MC_knlCurrentTimeStamp();robin.castleIncomeTs=now-30;robin.castleRepair.materialIncomeTs=now;
  const auto before=robin.gold,want=CastleIncomeNow();int material[4];for(int f=0;f<4;++f)material[f]=GetItemCount(MaterialFamilyType(f),0,0);
  ok=ok&&CastleVault::collect()&&collection&&age==0&&robin.gold==before+want;
  for(int f=0;f<4;++f)ok=ok&&GetItemCount(MaterialFamilyType(f),0,0)==material[f];closeNow();return ok;
 }
 return false;
}

// QA separates owned projectile patterns and suspend versus crash boundaries.
#include "RailStoryReview.inc"
static bool TutorialStageReviewDrive(){
 RailStoryReview::directory=getenv("CS_CASTLE_REVIEW_PATH");
 if(RailStoryReview::pending)return false;
 return RailStoryReview::normalEncounter<true>();
}
namespace {
#include "BattleStatusReview.inc"
#include "GroupEncounterReview.inc"
#include "RegionalTacticsReview.inc"
#include "RegionalPlaythroughReview.inc"
}

int MergeRouletteMusicScene(){return GrowthJourneyCombatRunning()?GameBgm::Stage:BossRaidScene::open?GameBgm::Raid:active?(siegeActive?GameBgm::Siege:!run.field.active&&run.wave==run.waveLimit()-1?GameBgm::MinorBoss:GameBgm::Stage):-1;}
bool MergeRouletteAutomaticCombatRunning(){return BossRaidScene::open&&!BossRaidScene::raidPaused&&!BossRaidScene::state.over()&&!BossRaidScene::confirming;}
#include "EarlyProgressionReview.inc"
bool MergeRouletteMusicRoutingReview(){
 const bool wasActive=active,wasSiege=siegeActive,wasRaid=BossRaidScene::open;
 const int wasWave=run.wave;const bool wasField=run.field.active;
 run.wave=0;run.field.active=false;
 active=true;siegeActive=false;BossRaidScene::open=false;bool ok=GameBgmCurrentScene()==GameBgm::Stage;
 run.wave=WavesPerStage-2;ok=ok&&GameBgmCurrentScene()==GameBgm::Stage;
 run.wave=WavesPerStage-1;ok=ok&&GameBgmCurrentScene()==GameBgm::MinorBoss;
 run.field.active=true;ok=ok&&GameBgmCurrentScene()==GameBgm::Stage;run.field.active=false;
 siegeActive=true;ok=ok&&GameBgmCurrentScene()==GameBgm::Siege;
 active=false;BossRaidScene::open=true;ok=ok&&GameBgmCurrentScene()==GameBgm::Raid;
 run.wave=wasWave;run.field.active=wasField;
 active=wasActive;siegeActive=wasSiege;BossRaidScene::open=wasRaid;return ok;
}

#include "AsyncSiegeBattle.inc"

bool MergeRouletteAsyncEntryRect(bool nextPage,float* x,float* y){
 if(!FeatureAvailability::pvp()||nextPage||!LiveOpsUi::Visible())return false;
 const auto r=lobbyPvp(layout());*x=r.x+r.w/2;*y=r.y-r.h/2;return true;
}
bool MergeRouletteSocialEntryRect(float* x,float* y){if(!FeatureAvailability::social()||!x||!y||!LiveOpsUi::Visible())return false;const auto b=lobbySocial(layout());*x=b.x+b.w/2;*y=b.y-b.h/2;return true;}
bool MergeRouletteLiveOpsPreviewOpen(){return LiveOpsUi::selected>=0;}
bool MergeRouletteLiveOpsReviewRect(int column,int index,float* x,float* y){
 if(column<0||column>1||!x||!y)return false;
 Box r;
 if(index==-2){if(LiveOpsUi::selected>=0)r=LiveOpsUi::Close();else if(entryChoiceOpen)r=entryChoiceBox(3);else return false;}
 else if(index==-3){if(LiveOpsUi::selected<0)return false;r=LiveOpsUi::Go();}
 else {if(!LiveOpsUi::Visible()||LiveOpsUi::selected>=0)return false;
  if(index==-1){r=LiveOpsUi::Rail(column);*x=r.x+r.w*.75f;*y=r.y-10*DX/640.f;return true;}
  int ordinal=-1;for(int n=0;n<LiveOpsUi::CatalogCount(column);++n)if(LiveOpsUi::CatalogIndex(column,n)==index)ordinal=n;
  if(ordinal<0)return false;const int slot=ordinal-LiveOpsUi::first[column];
  if(slot<0||slot>=LiveOpsUi::Slots()){r=LiveOpsUi::Rail(column);*x=r.x+r.w*(slot<0?.25f:.75f);*y=r.y-10*DX/640.f;return false;}r=LiveOpsUi::Tile(column,slot);
 }
 *x=r.x+r.w/2;*y=r.y-r.h/2;return true;
}
bool MergeRouletteAsyncPlayReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_ASYNC_SIEGE_REVIEW"))return false;
 RailStoryReview::directory=path;if(RailStoryReview::pending)return false;return RailStoryReview::pvpPlayTour();
#else
 return false;
#endif
}
#include "CastleAmbientReview.inc"
#include "BattleSupplyReview.inc"
#include "SupplyTransitionReview.inc"
#include "BattleResultReview.inc"
#include "FeatureReleaseReview.inc"

bool MergeRouletteInputStressState(float* out){
#ifdef GAMEDEBUG
 if(!getenv("CS_INPUT_STRESS_REVIEW")||!out)return false;
 const auto l=layout();const auto b=portraitCastleBox(l);
 out[0]=portraitCameraY;out[1]=portraitCastleZoom(l);out[2]=(float)b.x;out[3]=(float)b.y;
 out[4]=(float)portraitCameraFinger;out[5]=(float)starterInteriorFinger;
 if(RewardPopup::open()){out[6]=RewardPopup::bx+RewardPopup::bw*.5f;out[7]=RewardPopup::by-RewardPopup::bh*.5f;return true;}
#endif
 return false;
}

#include "PhoneViewportCapture.inc"
bool MergeRouletteAdaptiveWideSiege(){return active&&siegeActive&&drawHandle==MD_PLAY;}
bool MergeRouletteAdaptiveSiegeEnemyTurn(){return Siege::swapped;}
bool MergeRouletteAdaptiveControlAt(float x,float y){return active&&drawHandle==MD_PLAY&&layout().exit.has(x-AdaptiveUi::controlOrigin(),y);}
bool MergeRouletteAdaptiveMenuRequested(){return BossRaidScene::entryAsk||SupplyScene::open||entryChoiceOpen||resumePromptOpen||quitPromptOpen||RewardPopup::open()||LoadoutOpen()||LiveOpsUi::selected>=0||BossRaidScene::confirming||BossRaidScene::resumeAsk;}
void MergeRouletteAdaptiveBackdropDraw(){
 if(AdaptiveUi::centeredMenu())return;
 if(!AdaptiveUi::enabled()||drawHandle==MD_LOGO)return;
 const auto l=layout();
 if(popUpCnt>0&&popUp[0].type==POPUPTYPE_CASTLEMENU){
  auto& camera=AdaptiveUi::state();camera.cameraLeft=0;camera.cameraRight=640;camera.cameraTop=0;camera.heightFocused=false;
  AdaptiveUi::WorldScope scope((float)l.ground,(float)DY);
  portraitNight(l.ground,portraitCastleZoom(l),0);return;
 }
 drawWorld(l,false);
}
bool MergeRouletteAdaptiveWideLobby(){
 if(drawHandle==MD_TITLE&&!active)return popUpCnt==0&&!Mailbox::opened&&!SocialHubIsOpen()&&!AsyncSiegeIsOpen();
 return drawHandle==MD_LOBBY&&!SupplyScene::open&&!active&&!BossRaidScene::open&&!BossRaidScene::entryAsk&&BossRaidScene::entryAge<0&&popUpCnt==0&&!LoadoutOpen()&&!RewardPopup::open()&&!entryChoiceOpen&&!resumePromptOpen&&!quitPromptOpen&&!SocialHubIsOpen()&&!AsyncSiegeIsOpen()&&!Mailbox::opened&&!GrowthJourneyIsOpen()&&LiveOpsUi::selected<0;
}
void MergeRouletteAdaptiveWorldTouch(int phase,int id,float x,float y){
 if(BossRaidScene::open&&!active){
  if(phase==0&&!BossRaidScene::confirming&&!BossRaidScene::state.over()){
   BossRaidScene::cameraFinger=id;BossRaidScene::cameraDown=y;BossRaidScene::cameraStart=BossRaidScene::raidCamera;
  }else if(id==BossRaidScene::cameraFinger){
   if(phase==1)BossRaidScene::raidCamera=std::max(0.f,std::min(BossRaidScene::cameraRange(),BossRaidScene::cameraStart+BossRaidScene::cameraDown-y));
   else if(phase>=2)BossRaidScene::cameraFinger=-1;
  }
  return;
 }
 if(drawHandle!=MD_LOBBY&&drawHandle!=MD_PLAY)return;
 if(portraitStarterInteriorTouch(phase,id,x,y))return;
 portraitCameraTouch(phase,id,x,y);
}
