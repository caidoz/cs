// Included by Func_Menu.cpp.
#include "CastleArtilleryModel.h"
#include "Data/CastleFacilities.h"
#include "Data/InventoryCannonSprites.h"
#include "Data/CastleUpgradeBlocks.h"
#include "CastleRoomGrowth.h"
#include "SavedDefenseContext.h"
namespace {
int castleBrowse=0,castlePage=0,castleCategory=0,castleRow=0,castleModal=0;
bool castleUpgradeIsRoom=false;
int castleUpgradeCastle=0,castleUpgradePart=0,castleUpgradeLevel=0,castleUpgradePrice=0;
int castleMessageUntil=0; float castlePanY=0;
const char* castleMessage="";
int CastleInventoryUsed() { int n=0; for(int i=0;i<GetMaxInven();++i) if(robin.inven[i].type!=EMPTY&&robin.inven[i].count>0) ++n; return n; }
void CastleLabel(const char* s,int x,int y,int width,float z=0.7f) {
    SetFontColor(COLOR_WHITE);
    FittedTextStrSolid(s,x,y,width,22,z,CENTER);
}
void CastlePanel(int x,int y,int w,int h) { MemRect(x,y,w,h,0x111F33); MemRectFrame(x,y,w,h,0xB99343); }
void CastleSaveChanges() {
    gMobileCastleVisual=robin.castle;
    robin.maxInven=(unsigned short)GetMaxInven();
    for(int i=ROBIN;i<TOTALPLAYER;++i) RefreshStat(&ao[i]);
    UiAttentionInvalidate();
    SaveGame(); PlayMusic(M_COIN);
}
}
void CastleProgressEnsure() {
    CastleMenuModel::Migrate(robin.castleProgress,robin.castle,robin.castlePartLv);
    robin.castle=CastleMenuModel::ClampVisual(robin.castle);
    auto& p=robin.castleProgress;
    p.owned=(p.owned&((1u<<CastleMenuModel::VisualCount)-1))|1u;
    for(int c=0;c<10;++c) for(int i=0;i<5;++i) {
        p.parts[c][i]=(unsigned char)Min(5,(int)p.parts[c][i]);
        p.rooms[c][i]=(unsigned char)Min(5,(int)p.rooms[c][i]);
    }
    robin.castle=CastleMenuModel::Current(p);
}
int CastleInventoryCapacity(int c) { return InventorySlots(); }
int CastleEquipmentCapacity(int c) { CastleProgressEnsure(); return CastleMenuModel::Equipment(robin.castleProgress,c,GridTestCellCnt(c)); }
int CastleCannonDamagePercent(int c) {
    CastleProgressEnsure(); c=CastleMenuModel::ClampVisual(c);
    const int intact=c==robin.castle?CastleRepair::effect(robin.castleRepair,CastleRepair::Turret,100):100;
    if(GameModePolicy::merge(option.gameMode))return CastleMenuModel::CannonTurnPercent(c,CastleMenuModel::TurretLevel(robin.castleProgress,c))*(100+CastleEffectiveRoomBonus(robin.castleProgress,robin.castle,CastleRoomGrowth::TurretDamage))/100*intact/100;
    return CastleArtillery::Of(c).damagePercent*CastleMenuModel::CannonDamageMultiplier(robin.castleProgress,c)/100*(100+CastleEffectiveRoomBonus(robin.castleProgress,robin.castle,CastleRoomGrowth::TurretDamage))/100*intact/100;
}
int CastleCannonCooldown(int c) {
    CastleProgressEnsure(); c=CastleMenuModel::ClampVisual(c);
    return CastleArtillery::Of(c).cooldown*CastleMenuModel::CannonCooldownMultiplier(robin.castleProgress,c)/100;
}
int CastleVisualPartLevel(int c,int i) {
 const int preview=LobbyCastleDebugLevel(c,i);if(preview>=0)return preview;
 CastleProgressEnsure();return c>=0&&c<CastleMenuModel::VisualCount&&i>=0&&i<5?(i==3?CastleMenuModel::TurretLevel(robin.castleProgress,c):robin.castleProgress.parts[CastleMenuModel::Clamp(c)][i]):0;
}
int CastleTeamBonus(int kind) {
    if(gSavedDefenseContext)return gSavedDefenseContext->team(kind);
    CastleProgressEnsure(); const auto& p=robin.castleProgress; int c=CastleMenuModel::Clamp(robin.castle);
    const int rooms=CastleEffectiveRoomBonus(p,robin.castle,kind==0?CastleRoomGrowth::HeroAttack:kind==1?CastleRoomGrowth::HeroHealth:CastleRoomGrowth::HeroDefense);
    return rooms+(kind==0?CastleMenuModel::Attack(p,c)+CastleMenuModel::All(p,c):
        kind==1?CastleMenuModel::Health(p,c)+CastleMenuModel::All(p,c):
        CastleMenuModel::Defense(p,c)+CastleMenuModel::All(p,c));
}
static int actualRoomPreview[19][CastleMenuModel::ActualRoomCapacity]={};
static bool actualRoomPreviewSet[19]={};
static int CastleMenuActualRoomLevel(int c,int r,bool preview){
 if(!preview)return CastleMenuModel::ActualRoomLevel(robin.castleProgress,c,r);
 if(!actualRoomPreviewSet[c]){for(int i=0;i<CastleRoomGrowth::Count(c);++i)actualRoomPreview[c][i]=CastleMenuModel::ActualRoomLevel(robin.castleProgress,c,i);actualRoomPreviewSet[c]=true;}
 return actualRoomPreview[c][r];
}
static int castlePendingFacility=-1;
static bool gCastleFacilityTab=true;
void CastleMenuFocusFacility(int room){castlePendingFacility=Max(0,Min(3,room));}
void CastleMenuOpen() { CastleProgressEnsure();
    if(DebugControlsOpen()&&!LobbyCastleDebugActive())LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_DEBUG);
    if(DebugControlsOpen())LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_HIDE);
    castleBrowse=robin.castle;castlePage=castleModal=castleCategory=0;castleRow=3;castleMessage="";castlePanY=0;scY[MENU_CASTLE]=0;scAccelY=0;
    if(castlePendingFacility>=0){
        const int effect=castlePendingFacility==0?CastleRoomGrowth::Income:castlePendingFacility==1?CastleRoomGrowth::HeroAttack:castlePendingFacility==2?CastleRoomGrowth::HeroHealth:CastleRoomGrowth::HeroDefense;
        int row=0;for(int r=0;r<CastleRoomGrowth::Count(castleBrowse);++r)if(CastleRoomGrowth::Room(castleBrowse,r).effect==effect){row=r;break;}
        gCastleFacilityTab=true;scY[MENU_CASTLE]=320+12+60+34+154+row*154;castlePendingFacility=-1;
    }
}
bool CastleSelectDeparture(int c){
 CastleProgressEnsure();return c==robin.castle; // A grown castle cannot be switched back to a prior stage.
}

#include "CastleConstructionRuntime.inc"

bool CastleMenuCommand(int func) {
    struct DecisionSound {
        int command;long long gold;
        ~DecisionSound(){if(command==TOUCH_FUNC_CASTLE_NEW_CONFIRM)PlayMusic(robin.gold<gold?M_UI_CONFIRM:M_ERROR);else if(command==TOUCH_FUNC_CASTLE_NEW_CANCEL)PlayMusic(M_CLOSEWINDOW);}
    } feedback{func,robin.gold};
    if(CastleConstructionBusy()&&((func==TOUCH_FUNC_CASTLE_NEW_CONFIRM&&castleModal!=5)||func==TOUCH_FUNC_CASTLE_NEW_UPGRADE||func==TOUCH_FUNC_CASTLE_NEW_SELECT||func==TOUCH_FUNC_CASTLE_NEW_BUY||func==TOUCH_FUNC_CASTLE_NEW_BUY_GOLD||(func>=TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE&&func<TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE_END)))return true;
    if(func>=1900000200&&func<1900000225){
        if(castleModal||castleBrowse!=robin.castle)return true;
        const int part=func-1900000200;const int level=part==CastleRepair::Turret?CastleMenuModel::TurretLevel(robin.castleProgress,robin.castle):CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,part);
        if(CastleRepair::damaged(robin.castleRepair,part)&&!CastleRepairBusy()){
            castleUpgradeCastle=robin.castle;castleUpgradePart=part;castleUpgradeLevel=level;castleUpgradePrice=CastleRepair::price(robin.castleRepair,part,level);castleModal=5;
        }return true;
    }
    if(func>=TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE&&func<TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE_END){
        if(castleModal)return true;
        CastleProgressEnsure();const int c=castleBrowse,r=func-TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE;
        if(r>=CastleRoomGrowth::Count(c))return true;
        if(DebugControlsOpen()&&LobbyCastleDebugActive()){
            actualRoomPreview[c][r]=(CastleMenuActualRoomLevel(c,r,true)+1)%6;return true;
        }
        const int lv=CastleMenuModel::ActualRoomLevel(robin.castleProgress,c,r);
        if(c==robin.castle&&!CastleRepair::damaged(robin.castleRepair,r)&&CastleMenuModel::Owned(robin.castleProgress,c)&&lv<5&&!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT)){
            castleUpgradeIsRoom=true;castleUpgradeCastle=c;castleUpgradePart=r;castleUpgradeLevel=lv;
            castleUpgradePrice=CastleMenuModel::ActualRoomCost(c,lv);castleModal=4;Funnel::Mark(Funnel::ConstructionQuote);
        }return true;
    }
    if(DebugControlsOpen() && LobbyCastleDebugActive()){
        const bool room=func>=TOUCH_FUNC_CASTLE_FACILITY_UPGRADE&&func<TOUCH_FUNC_CASTLE_FACILITY_UPGRADE+4;
        if(room || func==TOUCH_FUNC_CASTLE_NEW_UPGRADE){
            castleModal=0;LobbyCastleDebugCycle(castleBrowse,room?func-TOUCH_FUNC_CASTLE_FACILITY_UPGRADE:-1);return true;
        }
        if(func==TOUCH_FUNC_CASTLE_NEW_CONFIRM){castleModal=0;return true;}
    }
    if(func>=TOUCH_FUNC_CASTLE_BROWSE_PICK && func<TOUCH_FUNC_CASTLE_BROWSE_PICK_END){
        if(!castleModal){castleBrowse=Min(Min(CastleMenuModel::VisualCount-1,(int)robin.castle+1),Max((int)robin.castle,func-TOUCH_FUNC_CASTLE_BROWSE_PICK));scY[MENU_CASTLE]=0;scAccelY=0;}return true;
    }
    if(func==TOUCH_FUNC_RENEW_CASTLE_PARTS||func==TOUCH_FUNC_RENEW_CASTLE_FACILITIES){
        if(!castleModal){gCastleFacilityTab=func==TOUCH_FUNC_RENEW_CASTLE_FACILITIES;scY[MENU_CASTLE]=0;scAccelY=0;}return true;
    }
    if(func>=TOUCH_FUNC_CASTLE_FACILITY_UPGRADE && func<=TOUCH_FUNC_CASTLE_FACILITY_UPGRADE_END){
        if(castleModal)return true;
        CastleProgressEnsure();const int c=castleBrowse,i=func-TOUCH_FUNC_CASTLE_FACILITY_UPGRADE;if(c!=robin.castle)return true;
        if(robin.castleProgress.version>=4){
            const int effect=i==0?CastleRoomGrowth::Income:i==1?CastleRoomGrowth::HeroAttack:i==2?CastleRoomGrowth::HeroHealth:CastleRoomGrowth::HeroDefense;
            for(int r=0;r<CastleRoomGrowth::Count(c);++r)if(CastleRoomGrowth::Room(c,r).effect==effect)return CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE+r);
            return true;
        }
        const int lv=CastleMenuModel::RoomLevel(robin.castleProgress,c,i);
        if(i<CastleFacilities::RoomCount && CastleMenuModel::Owned(robin.castleProgress,c) && lv<5 && CastleUpgradeMaterialsReady(c,i,lv) && robin.gold>=CastleMenuModel::UpgradeCost(c,lv,true) && !(NetLastRequest()==NETREQ_SAVE && NetLastResult()==NETRESULT_ERR_CONFLICT)){
            castleUpgradeIsRoom=true;castleUpgradeCastle=c;castleUpgradePart=i;castleUpgradeLevel=lv;
            castleUpgradePrice=CastleMenuModel::UpgradeCost(c,lv,true);castleModal=2;Funnel::Mark(Funnel::ConstructionQuote);
        }return true;
    }
    if(func>=TOUCH_FUNC_CASTLE_NEW_ROW&&func<TOUCH_FUNC_CASTLE_NEW_ROW_END&&func!=TOUCH_FUNC_CASTLE_NEW_ROW+3)return true;
    if(func<TOUCH_FUNC_CASTLE_NEW_PREV||func>=TOUCH_FUNC_CASTLE_NEW_ROW_END) return false;
    CastleProgressEnsure(); auto& p=robin.castleProgress; int c=castleBrowse;
    if(castleModal&&func!=TOUCH_FUNC_CASTLE_NEW_CANCEL&&func!=TOUCH_FUNC_CASTLE_NEW_CONFIRM&&func!=TOUCH_FUNC_CASTLE_NEW_CONDITION) return true;
    castleMessage="";
    switch(func) {
    case TOUCH_FUNC_CASTLE_NEW_PREV: castleBrowse=Max((int)robin.castle,c-1); castlePanY=0;scY[MENU_CASTLE]=0; break;
    case TOUCH_FUNC_CASTLE_NEW_NEXT: castleBrowse=Min(Min(CastleMenuModel::VisualCount-1,(int)robin.castle+1),c+1); castlePanY=0;scY[MENU_CASTLE]=0; break;
    case TOUCH_FUNC_CASTLE_NEW_DETAIL: castlePage=1; break;
    case TOUCH_FUNC_CASTLE_NEW_BACK: castlePage=castlePage==2?1:0; break;
    case TOUCH_FUNC_CASTLE_NEW_ROOMS: break;
    case TOUCH_FUNC_CASTLE_NEW_PARTS: castleCategory=1; break;
    case TOUCH_FUNC_CASTLE_NEW_SELECT:
    case TOUCH_FUNC_CASTLE_NEW_BUY:
    case TOUCH_FUNC_CASTLE_NEW_BUY_GOLD:
        if(robin.castle+1<CastleMenuModel::VisualCount && (c==robin.castle||c==robin.castle+1)){
            castleUpgradeCastle=robin.castle;castleUpgradePrice=CastleMenuModel::GoldPrice(robin.castle+1);castleModal=3;Funnel::Mark(Funnel::ConstructionQuote);
        }
        break;
    case TOUCH_FUNC_CASTLE_NEW_CONFIRM:
        if(castleModal==5){
            castleModal=0;const int level=castleUpgradePart==CastleRepair::Turret?CastleMenuModel::TurretLevel(robin.castleProgress,robin.castle):CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,castleUpgradePart);
            if(castleUpgradeCastle==robin.castle&&level==castleUpgradeLevel&&castleUpgradePrice==CastleRepair::price(robin.castleRepair,castleUpgradePart,level))CastleStartRepair(castleUpgradePart);
        }
        else if(castleModal==4){
            castleModal=0;
            if(!CastleRepair::damaged(robin.castleRepair,castleUpgradePart)&&!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT)&&c==castleUpgradeCastle&&c==robin.castle&&
                CastleMenuModel::ActualRoomLevel(p,c,castleUpgradePart)==castleUpgradeLevel&&
                CastleMenuModel::ActualRoomCost(c,castleUpgradeLevel)==castleUpgradePrice&&
                CastleUpgradeMaterialsReady(c,castleUpgradePart,castleUpgradeLevel)&&CastleConstructionStart(CastleConstruction::Room,c,castleUpgradePart,castleUpgradeLevel,castleUpgradePrice)){
                castleMessage=u8"방 강화 공사를 시작했습니다.";
            }else castleMessage=u8"\ub808\ubca8\uacfc \uc794\uc561\uc744 \ub2e4\uc2dc \ud655\uc778\ud574\uc8fc\uc138\uc694.";
        }
        else if(castleModal==2) {
            castleModal=0; // Consume this confirmation before charging or saving.
            if(!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT)&&!CastleRepair::damaged(robin.castleRepair,CastleRepair::Turret)&&c==castleUpgradeCastle && (castleUpgradeIsRoom || castleRow==castleUpgradePart) &&
               (castleUpgradeIsRoom?CastleMenuModel::RoomLevel(p,c,castleUpgradePart):CastleMenuModel::TurretLevel(p,c))==castleUpgradeLevel &&
               CastleMenuModel::UpgradeCost(c,castleUpgradeLevel,castleUpgradeIsRoom)==castleUpgradePrice &&
               CastleUpgradeMaterialsReady(c,castleUpgradeIsRoom?castleUpgradePart:CastleRepair::Turret,castleUpgradeLevel)&&CastleConstructionStart(castleUpgradeIsRoom?CastleConstruction::Room:CastleConstruction::Turret,c,castleUpgradeIsRoom?castleUpgradePart:CastleRepair::Turret,castleUpgradeLevel,castleUpgradePrice)) {
                castleMessage="포탑 강화 공사를 시작했습니다.";
            } else castleMessage="레벨 또는 골드가 변경되었습니다. 다시 확인해주세요.";
        }
        else if(castleModal==3) {
            const bool bought=CastleRepair::healthy(robin.castleRepair)&&!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT)&&robin.castle==castleUpgradeCastle&&castleUpgradePrice==CastleMenuModel::GoldPrice(robin.castle+1)&&CastleConstructionStart(CastleConstruction::Expansion,robin.castle,0,0,castleUpgradePrice);
            if(bought) { robin.castle=CastleMenuModel::Current(p);castleBrowse=robin.castle;castlePanY=0;scY[MENU_CASTLE]=0;gMobileCastleVisual=robin.castle;CastleSaveChanges(); castlePage=1; }
            else castleMessage="이전 성 보유 여부와 잔액을 확인해주세요.";
            castleModal=0;
        }
        break;
    case TOUCH_FUNC_CASTLE_NEW_CANCEL: castleModal=0; break;
    case TOUCH_FUNC_CASTLE_NEW_CONDITION:
        castleModal=0; castleMessage="모든 방과 포탑을 Lv.6까지 업그레이드해 주세요."; break;
    case TOUCH_FUNC_CASTLE_NEW_UPGRADE:
        if(c!=robin.castle)return true;
        if(CastleRepair::damaged(robin.castleRepair,CastleRepair::Turret))return true;
        if(NetLastRequest()==NETREQ_SAVE && NetLastResult()==NETRESULT_ERR_CONFLICT) {castleMessage="저장 충돌 해결 후 다시 시도해주세요.";break;}
        if(CastleMenuModel::Owned(p,c) && CastleMenuModel::TurretLevel(p,c)<CastleMenuModel::MaxLevel) {
            castleUpgradeIsRoom=false;castleUpgradeCastle=c;castleUpgradePart=castleRow;castleUpgradeLevel=CastleMenuModel::TurretLevel(p,c);
            castleUpgradePrice=CastleMenuModel::UpgradeCost(c,castleUpgradeLevel,false);castleModal=2;Funnel::Mark(Funnel::ConstructionQuote);
        } else castleMessage="최대 단계이거나 골드가 부족합니다.";
        break;
    case TOUCH_FUNC_CASTLE_NEW_PAID_UPGRADE:
        castleMessage="성 업그레이드는 골드만 사용합니다.";
        break;
    default: castleRow=func-TOUCH_FUNC_CASTLE_NEW_ROW;castleCategory=1;break;
    }
    if(*castleMessage) castleMessageUntil=frame+FPS*3;
    return true;
}
bool CastleMenuSwipe(float,float,float,float) { return false; }

namespace {
void CastleMenuToast(float u) {
    if(!*castleMessage||frame>=castleMessageUntil) return;
    const int width=DX-32*u,top=DY/2+24*u;
    SetAlpha(28); CastlePanel(16*u,top,width,48*u); SetAlpha(ALPHA_MAX);
    CastleLabel(castleMessage,DX/2,top-19*u,width-16*u,.60f*u);
}
}
#include "CastleMenuFinal.inc"
#include "CastleConstructionReview.inc"
#include "CastleMenuComparisonReview.inc"
void CastleConstructionDrawCompletedPart(int x,int top,int width,int height){
 if(!CastleConstructionBusy())return;const auto& j=robin.castleConstruction;
 DrawUiPopupFrame(x,top,width,height);
 if(j.kind==CastleConstruction::Room)CastleFinal::InteriorPartImage(CastleInteriorParts::Begin(j.castle)+j.part,x+16,top-14,width-32,height-70);
 else MergeRouletteCastleTurretPreview(j.castle,x+16,top-14,width-32,height-70);
 char text[120];snprintf(text,sizeof(text),u8"Lv.%d → Lv.%d · 업그레이드 완료",CastleRoomGrowth::DisplayLevel(j.level),CastleRoomGrowth::DisplayLevel(j.level+1));CastleLabel(text,x+width/2,top-height+40,width-24,.72f*DX/640.f);
}
