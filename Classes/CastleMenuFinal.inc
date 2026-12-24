#include "Data/CastleRoomAtlas.h"
// Single scrolling body. Part indices retain the existing save/model ordering.
#include <chrono>
#include "Data/CastleRoomUpgrades.h"
#include "Data/MergeCastleRebuild.h"
#include "Func_MergeRoulette.h"
#include "MergeCastleTransition.h"
#include "Data/MountedCannonSprites.h"
#include "Data/SoftCastleSectors.h"
#include "Data/IndividualCastleV4.h"
#include "Data/CastleUpgradeCosmetics.h"
#include "Data/HybridSd3d.h"
#include "Data/HybridCastleFleet.h"
#include "Data/CastleUpgradeBlocks.h"
#include "Data/CastleInteriorParts.h"
namespace CastleFinal {
static const int Order[5]={0,3,1,2,4};
static void GoldPair(long long needed,long long owned,int left,int top,int width){
 SetFontColor(0xBCD6DF);DrawTextStrSystem("필요",left,top-4,.62f,LEFT,false);
 DrawGoldAmount(needed,left+46,top,width/2-58,LEFT);
 DrawTextStrSystem("보유",left+width/2,top-4,.62f,LEFT,false);
 DrawGoldAmount(owned,left+width/2+46,top,width/2-58,LEFT);
}
static int HeaderTop(){return DY-std::max(AdaptiveUi::portraitTopInset(DX,DY),GNBHEIGHT-GNB_INIT_HEIGHT)-LOBBY_BAR_H-6;}
static int BodyTop(){return HeaderTop()-54;}
static int BodyBottom(){return drawHandle==MD_LOBBY?MergeRouletteBottomNavHeight()+10:16;}
static int PreviewHeight(){return AdaptiveUi::splitControls()?128:320;}
static int InteriorGalleryOffset(){return PreviewHeight()+12+34+154;}
static int InteriorGalleryHeight(){return CastleRoomGrowth::Count(castleBrowse)*154;}
static int ContentHeight(){return castleBrowse>robin.castle?PreviewHeight()+16:InteriorGalleryOffset()+InteriorGalleryHeight()+16;}
static int ScrollMax(){return Max(0,ContentHeight()-(BodyTop()-BodyBottom()));}
static int panelDrawSlot=0;
// The rounded panel shader is expensive on large overlapping menu surfaces.
// Rasterize each static style once; scrolling changes only its clipped quad.
static void Panel(int x,int top,int w,int h,int fill,int edge){
 DrawMenuReferencePanel(x,top,w,h,0,fill,edge);
}

static void Button(const char* text,int x,int y,int w,int h,int command,bool enabled=true,bool selected=false){
 UiButtonStyle style;style.fill=selected?0x246873:0x17444A;
 DrawUiButton(x,y,w,h,text,command,selected,enabled,style);
}
static void FacilityPreview(int c,int room,int lv,int x,int top,int width,int height){
 const int img=MERGE_REBUILD_ROOMS_IMG+Min(9,Max(0,c/2));if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();const auto f=MergeCastleTransition::RoomFrame(room,lv,(int)size.width,(int)size.height);
 const int cropW=Min(f.w,Max(1,(int)(f.h*width/(float)height)));const float z=Min(width/(float)cropW,height/(float)f.h);
 DrawMenuBackdropCrop(sprite[img]->getTexture(),f.x+(f.w-cropW)/2,f.y,cropW,f.h,x+(int)((width-cropW*z)/2),top,(int)(cropW*z),(int)(f.h*z));
}
static void FacilityIcon(int c,int room,int lv,int x,int top,int size){FacilityPreview(c,room,lv,x,top,size,size);}

}

namespace CastleFinal {
#include "MergeCastleMenuArt.inc"
}
bool CastleMenuFinalDrag(int startX,int startY,int x,int y,int previousY){
 if(curMenu!=MENU_CASTLE || !popUpCnt || popUp[popUpCnt-1].type!=POPUPTYPE_CASTLEMENU || castleModal || gTouchRectLocked) return false;
 if(Abs(startX-x)<8 && Abs(startY-y)<8 && scDir==SCROLL_NOTHING) return true;
 scDir=SCROLL_VERTICAL;isTouchKey=TOUCH_DRAG;scAccelY=0;
 if(startY<=CastleFinal::BodyTop() && startY>=CastleFinal::BodyBottom())
  scY[MENU_CASTLE]=Min(CastleFinal::ScrollMax(),Max(0,scY[MENU_CASTLE]+y-previousY));
 return true;
}

namespace CastleFinal {
static void Text(const char* s,int x,int y,int width,float z=.7f,int color=COLOR_WHITE){
 SetFontColor(color);FittedTextStrSolid(s,x,y,width,22,z,LEFT);
}
static bool SaveConflict(){return NetLastRequest()==NETREQ_SAVE && NetLastResult()==NETRESULT_ERR_CONFLICT;}
}
#include "CastleInteriorPartsMenu.inc"
#include "CastleFourFacilityMenu.inc"
void CastleMenuFocusRoom(int room){
 if(curMenu!=MENU_CASTLE||!popUpCnt||castleModal)return;
 room=Max(0,Min(CastleRoomGrowth::Count(castleBrowse)-1,room));
 scY[MENU_CASTLE]=Min(CastleFinal::ScrollMax(),Max(0,CastleFinal::InteriorGalleryOffset()+room*154-16));scAccelY=0;
}
bool CastleMenuRoomBounds(int room,int* bounds){
 if(curMenu!=MENU_CASTLE||!popUpCnt||castleModal||room<0||room>=CastleRoomGrowth::Count(castleBrowse))return false;
 const int top=CastleFinal::BodyTop()+scY[MENU_CASTLE]-CastleFinal::InteriorGalleryOffset()-room*154;
 const int visibleTop=Min(top,CastleFinal::BodyTop()),bottom=Max(top-142,CastleFinal::BodyBottom());
 if(visibleTop<=bottom)return false;
 int left=AdaptiveUi::menuLeft()+16,right=left+AdaptiveUi::menuWidth()-48;
 // Shared resource buttons can be wider than the panel's requested button slot.
 // Include their measured touch face in the room spotlight without changing it.
 for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE+room){left=Min(left,touchRect[i][0]);right=Max(right,touchRect[i][0]+touchRect[i][2]);}
 left=Max(0,left);right=Min(DX,right);
 bounds[0]=left;bounds[1]=visibleTop;bounds[2]=right-left;bounds[3]=visibleTop-bottom;return true;
}
// Capture the whole gesture before legacy press dispatch: a scroll must never
// open a facility confirmation on pointer-down. Release requires the same hit.
bool CastleMenuTouch(int phase,int id,float x,float y){
 static int finger=-1,command=0;static float downX=0,downY=0,lastY=0;static bool dragged=false;
 const bool visible=curMenu==MENU_CASTLE&&popUpCnt&&popUp[popUpCnt-1].type==POPUPTYPE_CASTLEMENU;
 if(!visible){finger=-1;return false;}
 if(phase==0){finger=id;downX=x;downY=lastY=y;dragged=false;command=GetTouchFunc(x,y);scAccelY=0;return true;}
 if(finger!=id)return false;
 if(Abs((int)(x-downX))>=8||Abs((int)(y-downY))>=8)dragged=true;
 if(phase==1){
  if(dragged&&!castleModal&&downY<=CastleFinal::BodyTop()&&downY>=CastleFinal::BodyBottom())
   scY[MENU_CASTLE]=Min(CastleFinal::ScrollMax(),Max(0,scY[MENU_CASTLE]+(int)(y-lastY)));
  lastY=y;return true;
 }
 finger=-1;
 if(phase==2&&!dragged&&command&&GetTouchFunc(x,y)==command){
  // This menu consumes the release; dispatch queued navigation exactly once.
  systemKey=0;startTouchCheck=true;ExecTouchFunc((int)x,(int)y);startTouchCheck=false;
  if(systemKey)PlayKey(PLAYER);
  systemKey=0;
 }
 is_key_pressed=is_touchkey_pressed=is_key_released=false;
 is_press_finished=is_release_finished=true;scDir=SCROLL_NOTHING;return true;
}
void CastleMenuTurretReviewPosition(int c,bool focus){
 castleBrowse=Min(18,Max(0,c));castleModal=0;
 scY[MENU_CASTLE]=focus?Min(CastleFinal::ScrollMax(),CastleFinal::PreviewHeight()+12):0;
}
bool CastleMenuRatioScrollReview(){
 const int saved=scY[MENU_CASTLE],dir=scDir,key=isTouchKey;const bool locked=gTouchRectLocked;
 gTouchRectLocked=false;scDir=SCROLL_NOTHING;scY[MENU_CASTLE]=0;
 const int top=CastleFinal::BodyTop(),bottom=CastleFinal::BodyBottom(),middle=(top+bottom)/2;
 bool ok=CastleMenuFinalDrag(DX/2,middle,DX/2,middle+20000,middle)&&scY[MENU_CASTLE]==CastleFinal::ScrollMax();
 // The final structure/room row and its footer are reachable above the dock.
 const int end=top+scY[MENU_CASTLE]-CastleFinal::ContentHeight()+16;
 ok=ok&&end>=bottom&&(CastleFinal::ScrollMax()==0||end<=bottom+16);
 CastleMenuFinalDrag(DX/2,middle,DX/2,middle-20000,middle);
 ok=ok&&scY[MENU_CASTLE]==0;
 CastleMenuFinalDrag(DX/2,top+20,DX/2,top+220,top+20);
 ok=ok&&scY[MENU_CASTLE]==0;
 scY[MENU_CASTLE]=saved;scDir=dir;isTouchKey=key;gTouchRectLocked=locked;return ok;
}

bool CastleMenuBlockPending(int room){
 return (castleModal==2||castleModal==4)&&castleUpgradeIsRoom==(room>=0)&&castleUpgradePart==(room<0?3:room);
}
bool CastleMenuActualRoomReviewChecks(){
 const auto saved=robin.castleProgress;const auto gold=robin.gold;const int castle=robin.castle,browse=castleBrowse;
 const long income=robin.castleIncomeTs;bool ok=true;
 robin.castle=castleBrowse=18;robin.castleIncomeTs=MC_knlCurrentTimeStamp();robin.gold=1000000;
 robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=(1u<<19)-1;
 for(int r=0;r<CastleRoomGrowth::Count(18);++r){
  const auto before=robin.gold;CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE+r);
  ok=ok&&castleModal==4&&castleUpgradePart==r&&castleUpgradePrice==CastleMenuModel::ActualRoomCost(18,0);
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CANCEL);ok=ok&&robin.gold==before&&castleModal==0;
  CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE+r);CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  const auto charged=robin.gold;CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  ok=ok&&CastleConstructionBusy()&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,18,r)==0;{auto& job=robin.castleConstruction;job.until=MC_knlCurrentTimeStamp();job.started=job.until-CastleConstruction::seconds(job.kind,job.castle,job.level);CastleConstructionUpdate();CastleConstructionAcknowledge();}
  ok=ok&&charged==before-CastleMenuModel::ActualRoomCost(18,0)&&robin.gold==charged&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,18,r)==1;
 }
 const auto before=robin.gold;
 CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE);CastleMenuModel::ActualRoomSlot(robin.castleProgress,0)=2;
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);ok=ok&&robin.gold==before;
 castleBrowse=0;CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE);ok=ok&&castleModal==0&&robin.gold==before;
 robin.castleProgress=saved;robin.gold=gold;robin.castle=castle;castleBrowse=browse;robin.castleIncomeTs=income;castleModal=0;castleMessage="";castleMessageUntil=0;
 return ok;
}

bool CastleMenuFinalReviewChecks(){
 const auto saved=robin.castleProgress;const long long gold=robin.gold,coin=robin.coin;
 bool ok=true;
 for(int c=0;c<10;++c)for(int room=0;room<CastleFacilities::Counts[c];++room){
  auto p=saved;p.owned=1023u;p.rooms[c][room]=0;
  for(int lv=0;lv<5;++lv){
   long long funds=CastleMenuModel::UpgradeCost(c,lv,true)-1;
   ok=ok&&!CastleMenuModel::Upgrade(p,c,room,true,funds)&&p.rooms[c][room]==lv;
   funds=CastleMenuModel::UpgradeCost(c,lv,true);
   ok=ok&&CastleMenuModel::Upgrade(p,c,room,true,funds)&&funds==0&&p.rooms[c][room]==lv+1;
   ok=ok&&CastleFacilities::Output(c,room,lv+1)>CastleFacilities::Output(c,room,lv);
  }
  long long funds=1000000;ok=ok&&!CastleMenuModel::Upgrade(p,c,room,true,funds)&&funds==1000000;
 }
 for(int c=0;c<10;++c)for(int part=3;part<4;++part){
  auto p=saved;p.owned=1023u;p.parts[c][part]=0;
  for(int lv=0;lv<5;++lv){
   long long funds=CastleMenuModel::UpgradeCost(c,lv,false)-1;
   ok=ok && !CastleMenuModel::Upgrade(p,c,part,false,funds) && p.parts[c][part]==lv;
   funds=CastleMenuModel::UpgradeCost(c,lv,false);
   ok=ok && CastleMenuModel::Upgrade(p,c,part,false,funds) && funds==0 && p.parts[c][part]==lv+1;
  }
  long long funds=1000000;
  ok=ok && !CastleMenuModel::Upgrade(p,c,part,false,funds) && funds==1000000;
 }
 const int savedRow=castleRow,savedCategory=castleCategory,savedScroll=scY[MENU_CASTLE];
 castleModal=0;
 for(int i=3;i<4;++i){
  robin.castleProgress.parts[castleBrowse][i]=0;robin.gold=0;
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_ROW+i);
  ok=ok && castleRow==i && robin.castleProgress.parts[castleBrowse][i]==0 && scY[MENU_CASTLE]==savedScroll;
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_UPGRADE);
  ok=ok && castleModal==2 && robin.gold==0 && robin.castleProgress.parts[castleBrowse][i]==0;
  robin.gold=1000000;
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_UPGRADE);
  ok=ok && castleModal==2 && robin.gold==1000000 && robin.castleProgress.parts[castleBrowse][i]==0;
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  const long long charged=robin.gold;
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  ok=ok&&CastleConstructionBusy()&&CastleVisualPartLevel(castleBrowse,i)==0;{auto& job=robin.castleConstruction;job.until=MC_knlCurrentTimeStamp();job.started=job.until-CastleConstruction::seconds(job.kind,job.castle,job.level);CastleConstructionUpdate();CastleConstructionAcknowledge();}
  ok=ok && robin.gold==charged && charged==1000000-CastleMenuModel::UpgradeCost(castleBrowse,0,false)
   && CastleVisualPartLevel(castleBrowse,i)==1 && robin.coin==coin && scY[MENU_CASTLE]==savedScroll;
 }
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_UPGRADE);const long long cancelledGold=robin.gold;
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CANCEL);
 ok=ok && robin.gold==cancelledGold && castleModal==0;
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_UPGRADE);
 ++robin.castleProgress.parts[castleBrowse][castleRow];
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
 ok=ok && robin.gold==cancelledGold && castleModal==0;
 for(int c=0;c<10;++c)for(int i=0;i<5;++i)ok=ok && robin.castleProgress.rooms[c][i]==saved.rooms[c][i];
 robin.castleProgress=saved;robin.gold=gold;robin.coin=coin;castleRow=savedRow;castleCategory=savedCategory;
 CastleSaveChanges();castleMessage="";
 return ok;
}

void CastleMenuModuleReviewSet(int castle,int variant){
 castleBrowse=robin.castle=castle;gMobileCastleVisual=castle;castleRow=3;castleModal=0;
 robin.castleProgress.version=2;robin.castleProgress.owned=1023u;
 for(int i=0;i<5;++i)robin.castleProgress.parts[castle][i]=variant<6?variant:0;
 if(variant>=6 && variant<11)robin.castleProgress.parts[castle][variant-6]=5;
 if(variant==11){const int mixed[5]={1,5,2,4,3};for(int i=0;i<5;++i)robin.castleProgress.parts[castle][i]=mixed[i];}
 scY[MENU_CASTLE]=0;
}

int CastleMenuGrowthBrowse(){return castleBrowse;}
bool CastleMenuGrowthPending(){return castleModal==3;}
