#include "RailStoryModel.h"
namespace RailStory {
using namespace RailStoryModel;
static int shown=-1,finger=-1,held=0;static bool passing=false;
static std::chrono::steady_clock::time_point entered;
static std::chrono::steady_clock::time_point openingEntered;
static bool openingStarted=false;
static bool openingFromTitle=false;
static int openingTicks=0;
static constexpr float OpeningArrival=14.f,OpeningCamp=19.5f;
static constexpr bool ShowOpeningControls=false;
static Box nextBox={0,0,0,0},skipBox={0,0,0,0};
static bool enabled(){return getenv("CS_RAIL_STORY_REVIEW")||(!getenv("CS_CASTLE_REVIEW_PATH")&&!getenv("CS_MERGE_REVIEW")&&!getenv("CS_TUTORIAL_REVIEW"));}
static bool live(){return enabled()&&RailStoryModel::active(robin.railStory);}
static bool overlay(){return live()&&robin.railStory!=Battle&&drawHandle==MD_LOBBY&&lobbyDepartureAge<0;}
static int gear(){for(int i=0;i<GetMaxInven();++i)if(robin.inven[i].type!=EMPTY&&robin.inven[i].id==robin.railStoryGear)return i;return -1;}
static bool worn(){if(!robin.railStoryGear)return false;for(int s=0;s<TOTALEQUIP;++s)if(ao[PLAYER].equip[s].id==robin.railStoryGear)return true;return false;}
static void set(int step){
 if(robin.railStory==step)return;
 if(step==Ruins)openingStarted=false;
 if(step==Battle&&gCastleTutorialStep>=CastleTutorial::Done){
  // A returning player's unfinished run takes priority over replaying a lesson.
  Run saved;const bool pending=saved.decode(robin.mergeRouletteRun)&&!saved.lost&&!saved.choosing;
  if(pending)step=Complete;
  else {CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::Depart,gCastleTutorialHints&~CastleTutorial::HintSebastianRecap);pendingBattleMode=TURNRPG;}
 }
 robin.railStory=step;shown=-1;SaveGame();if(step==EquipmentCard)EquipmentMenuFocusItem(robin.railStoryGear);if(step==Camp){titleLobbyClock=-1;campGatherAge=0;}
}
static void closeMenu(){while(popUpCnt)ClosePopUp();menuDepth=0;}
static bool find(int command,Box* box){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command&&touchRect[i][2]>0&&touchRect[i][3]>0){*box={touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]};return true;}return false;}
static int target(){
 const int step=robin.railStory;
 if(step>=Equipment&&step<=Equip){if(popUpCnt==0||curMenu!=MENU_COLLECTIONS)return TOUCH_FUNC_COLLECTIONS;
  const int i=gear();if(i<0)return 0;
  if(menuDepth==0)return TOUCH_FUNC_ITEMDETAIL+i;return TOUCH_FUNC_EQUIP_INVENTORY+i;
 }
 if(step>=Castle&&step<=CastleConfirm){if(popUpCnt==0||curMenu!=MENU_CASTLE)return TOUCH_FUNC_POPUP_CASTLEMENU;
  Box box;if(find(TOUCH_FUNC_CASTLE_NEW_CONFIRM,&box))return TOUCH_FUNC_CASTLE_NEW_CONFIRM;
  return TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE;
 }
 if(step==Shop||step==FreeChest){if(popUpCnt==0||curMenu!=MENU_SHOP)return TOUCH_FUNC_SHOP;return TOUCH_FUNC_PROGRESSION+120;}
 return 0;
}
static void words(const char** title,const char** text){
 switch(robin.railStory){
 case Ruins:*title=u8"레일 위의 무법자들";*text=u8"왕국은 무너졌다. 마왕군은\n그 폐허에 보급품을 쌓아 올렸다.";break;
 case Rails:*title=u8"마왕군의 보급로";*text=u8"대륙을 가로지르는 철도에는\n아직 빼앗을 보물이 남아 있다.";break;
 case Evening:*title=u8"어느 저녁";*text=u8"작은 성 하나, 대포 한 문.\n오늘 밤의 표적은 늪지대 보급대다.";break;
 case Camp:*title=u8"세바스찬";*text=u8"성주님, 앞쪽에 보급대가 있습니다.\n잠시 쉬었다가 털고 가시지요.";break;
 case CampReply:*title=u8"모닥불 곁에서";*text=u8"마왕군의 창고는 가득하답니다.\n저희 요새에 조금 옮겨 담으시지요.";break;
 case Warning:*title=u8"오늘 밤의 표적";*text=u8"보급대를 지키는 경비병입니다.\n상자부터 확보하시지요, 성주님.";break;
 case AfterBattle:*title=u8"첫 약탈의 수확";*text=u8"제법 챙기셨습니다, 성주님.\n전리품으로 요새를 손보시지요.";break;
 case Equipment:case EquipmentCard:*title=u8"장비 확인";*text=u8"장비 메뉴에서 새 장갑을\n선택해 주십시오.";break;
 case Equip:*title=u8"직접 장착";*text=u8"「장착하기」를 눌러 주십시오.\n장비 능력이 전투에 반영됩니다.";break;
 case Castle:case CastlePart:*title=u8"달리는 약탈 요새";*text=u8"성 메뉴의 첫 방을 강화하십시오.\n빼앗은 골드와 재료를 쓰십시오.";break;
 case CastleConfirm:*title=CastleConstructionBusy()?u8"첫 공사가 진행 중입니다":u8"강화 확정";*text=CastleConstructionBusy()?u8"완공되면 방의 효과가 높아집니다.\n잠시만 기다려 주십시오, 성주님.":u8"비용과 변화를 확인하신 뒤\n「강화 확정」을 눌러 주십시오.";break;
 case Shop:case FreeChest:*title=u8"매일의 무료 보급";*text=u8"「무료 열기」를 눌러 주십시오.\n하루 한 번, 광고 없이 받습니다.";break;
 default:*title=u8"다음 역을 향해";*text=u8"준비가 되셨습니다, 성주님.\n다음 보급대로 출발하시지요.";break;
 }
}
static void disembark(const Layout& l,float age){
 const float s=l.scale,foot=l.ground+20*s,fireX=campFirePosition(l);
 const Box gate=campGateBox(l);const float doorX=gate.x+gate.w*.5f,doorFoot=gate.y-gate.h;
 const float open=BaseCamp::ease(age,14.f,14.65f)*(1.f-BaseCamp::ease(age,18.5f,19.2f));
 const int img=PORTRAIT_CAMPFIRE_IMG;if(!sprite[img])LoadImg(img);const float z=63*s/64.f;
 turretPart(img,0,41,64,23,{(int)(fireX-32*z),(int)(foot-10*s+23*z),(int)(64*z),(int)(23*z)});
 DrawLobbyCampFire(fireX,foot-10*s,s,ticks/60.f,true);
 drawCampGateBack(gate,1);
 const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
 for(int actor=0;actor<2;++actor){
  const float start=14.65f+actor*.8f,p=std::max(0.f,std::min(1.f,(age-start)/2.9f));
  if(p<=0)continue;
  const float destination=actor?fireX+64*s:campOutsidePositionAt(l,0,0);
  const CampBoard b=campBoard(1.f-p,destination,foot,doorX,doorFoot,s);
  if(b.gate){clipX=std::max(cx,gate.x);clipX2=std::min(cx2,gate.x+gate.w);clipY=std::min(cy,gate.y);clipY2=std::max(cy2,gate.y-gate.h);}
  SetAlpha((int)(32*b.alpha));
  if(!actor)campHeroSprite(b.x,b.y,88*s*b.size,false,p<1?RIGHT:(b.x<fireX?RIGHT:LEFT),b.ground,p<1);
  else {
   const int cmf=CMF_NPC_SEBASTIAN;if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
   const auto* bounds=cmfMotionImgSize[cmf]+SEBASTIAN_NEUTRAL*4;
   DrawCmfDetailShadow(cmf,SEBASTIAN_NEUTRAL,(int)b.x,(int)b.y,p<1?RIGHT:LEFT,63*s*b.size/std::max(1,(int)bounds[3]));
  }
  clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;SetAlpha(32);
 }
 drawCampGateDoors(gate,1,open);
}
static bool introDraw(){
 if(!live()||!intro(robin.railStory)||drawHandle!=MD_LOBBY)return false;
 if(!openingStarted){openingStarted=true;openingTicks=ticks;openingFromTitle=titleLobbyClock>=0;titleLobbyClock=-1;openingEntered=std::chrono::steady_clock::now();configure();portraitCameraY=0;starterInteriorReveal=0;}
 const float age=std::chrono::duration<float>(std::chrono::steady_clock::now()-openingEntered).count();
 ticks=openingTicks+(int)(age*60.f);
 const float t=std::min(1.f,age/OpeningArrival),arrival=1.f-std::pow(1.f-t,1.4f);
 run.stage=std::max(0,std::min(18,(int)robin.castle));
 castleScrollSeconds=arrival*140.f/110.f;
 ResetRectPoint();SetAlpha(32);SetColor(0);
 const Layout l=layout();portraitNight(l.ground,portraitCastleZoom(l),0);
 const Box hull=portraitCastleBox(l);const float previousX=uiSceneMotionX;
 // Use the campsite renderer and its exact parked bounds, rather than a thumbnail.
 uiSceneMotionX=-(hull.x+hull.w+24*l.scale)*(1.f-arrival);
 drawCastleHull(l,false);drawCastleCannon(l,run.stage,false);uiSceneMotionX=previousX;
 if(age>=OpeningArrival)disembark(l,age);
 UnSectionClip(false);
 if(age<.7f){SetAlpha((int)(32*(1.f-age/.7f)));MemRect(0,DY,DX,DY,0);SetAlpha(32);}
 if(openingFromTitle&&age<.6f){titleLobbyClock=age;DrawTitleLobbyDeparture();titleLobbyClock=-1;}
 return true;
}
static void update(){
 if(enabled()&&RailStoryModel::beginOnLobby(robin.railStory,drawHandle==MD_LOBBY,MergeRouletteActive())&&lobbyDepartureAge<0&&!RewardPopup::open()){
  closeMenu();LoadoutSetOpen(false);set(Ruins);return;
 }
 if(!live())return;const int s=robin.railStory;
 if(intro(s)&&shown==s&&std::chrono::duration<float>(std::chrono::steady_clock::now()-entered).count()>=5.f){
  if(s!=Evening||std::chrono::duration<float>(std::chrono::steady_clock::now()-openingEntered).count()>=OpeningCamp)set(next(s));return;
 }
 if(s==Battle){if(gCastleTutorialStep>=CastleTutorial::Done&&!MergeRouletteActive()&&!RewardPopup::open())set(AfterBattle);return;}
 if(s==Equipment&&popUpCnt>0&&curMenu==MENU_COLLECTIONS)set(EquipmentCard);
 else if(s==EquipmentCard&&popUpCnt>0&&curMenu==MENU_COLLECTIONS&&menuDepth==1&&menuItem==gear())set(Equip);
 else if(s==Equip&&worn()){closeMenu();set(CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)>=5?Shop:Castle);}
 else if(s==Castle&&popUpCnt>0&&curMenu==MENU_CASTLE){CastleMenuFocusFacility(0);CastleMenuOpen();set(CastlePart);}
 else if(s==CastlePart){Box box;if(find(TOUCH_FUNC_CASTLE_NEW_CONFIRM,&box))set(CastleConfirm);}
 else if(s==CastleConfirm&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)>=std::max(1,robin.railStoryRoomLevel)){closeMenu();set(Shop);}
 else if(s==Shop&&popUpCnt>0&&curMenu==MENU_SHOP)set(FreeChest);
 else if(s==FreeChest&&robin.progression[Progression::ChestDay]==Progression::day(MC_knlCurrentTimeStamp())&&!RewardPopup::open()){closeMenu();set(Finish);}
}
static void draw(){
 nextBox=skipBox={0,0,0,0};if(!overlay()||RewardPopup::open())return;
 const float scale=DX/640.f;
 if(shown!=robin.railStory){shown=robin.railStory;entered=std::chrono::steady_clock::now();}
 const float age=std::chrono::duration<float>(std::chrono::steady_clock::now()-entered).count();
 const char *title="",*text="";words(&title,&text);
 skipBox={DX-(int)(136*scale),DY-(int)(24*scale),(int)(112*scale),(int)(40*scale)};
 if(intro(robin.railStory)){
  const int top=(int)(DY*.96f),left=(int)(32*scale),width=DX-2*left;
  DrawUiOutlinedText(title,left,top,width,(int)(48*scale),28,0xFFE1A0);
  DrawUiTextBox(text,left,top-(int)(68*scale),width,(int)(100*scale),0xF4F0DF,1.2f*scale);
 }else{
  if(robin.railStory==Warning){
   const int npc=kRegionRoster[combatRegion()].normal[0],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
   if(cmf>=0&&cmf<MAXCMF){if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);const int a=m_lgrpAlpha;SetAlpha(16);
    for(int n=0;n<2;++n)DrawCmfDetailShadow(cmf,crewPos[npc*5],DX-(int)((24+n*54)*scale),layout().ground+(int)(24*scale),LEFT,.55f*scale);SetAlpha(a);}
  }
  Box focus={0,0,0,0};const bool conversation=dialogue(robin.railStory);bool located=false;
  if(!conversation){located=find(target(),&focus);if(!located&&robin.railStory>=EquipmentCard&&robin.railStory<=Equip&&popUpCnt>0&&curMenu==MENU_COLLECTIONS&&menuDepth==0)EquipmentMenuFocusItem(robin.railStoryGear);
   if(!located&&robin.railStory>=CastlePart&&robin.railStory<=CastleConfirm&&popUpCnt>0&&curMenu==MENU_CASTLE){CastleMenuFocusFacility(0);CastleMenuOpen();}
  }
  int rects[2][4]={{focus.x,focus.y,focus.w,focus.h},{}};const int hand[]={focus.x+focus.w/2,focus.y-focus.h/2};
  if(conversation){int speaker[4];RailConversationCamera::focus(speaker);CastleConversationGuideDraw(speaker,title,text);}
  else CastleModeGuideDraw(rects,focus.w>0?1:0,title,text,camp(robin.railStory)?robin.railStory-Camp:robin.railStory-AfterBattle,camp(robin.railStory)?3:Complete-AfterBattle,false,age,located?hand:nullptr,nullptr);
 }
 const bool controls=ShowOpeningControls||!intro(robin.railStory);
 if(controls&&dialogue(robin.railStory)){nextBox={DX/2-(int)(100*scale),(int)(140*scale),(int)(200*scale),(int)(48*scale)};DrawUiButton(nextBox.x,nextBox.y,nextBox.w,nextBox.h,robin.railStory==Warning?u8"출정 준비":robin.railStory==Finish?u8"출발하겠습니다":u8"계속",1900000600,true,true);}
 if(controls)DrawUiButton(skipBox.x,skipBox.y,skipBox.w,skipBox.h,intro(robin.railStory)||camp(robin.railStory)?u8"건너뛰기":u8"나중에",1900000601);
 else skipBox={0,0,0,0};
}
static bool command(int command){
 if(command>=1900000700&&command<=1900000702){if(DebugControlsOpen())RailDayPreview(command-1900000700);return true;}
 if(command!=1900000600&&command!=1900000601)return false;
 if(!live())return true;
 if(command==1900000601){set(robin.railStory<=Warning?Battle:Complete);return true;}
 set(RailStoryModel::next(robin.railStory));return true;
}
static bool touch(int phase,int id,float x,float y){
 if(!overlay()||RewardPopup::open())return false;
 if(phase==0){if(finger>=0)return true;finger=id;held=nextBox.has(x,y)?1:skipBox.has(x,y)?2:0;Box targetBox;
  passing=!dialogue(robin.railStory)&&find(target(),&targetBox)&&targetBox.has(x,y)&&!held;return !passing;}
 if(finger!=id)return true;
 const bool pass=passing;
 if(phase==2||phase==3){const int action=held;finger=-1;held=0;passing=false;
  if(phase==2&&!pass){if(action==1&&nextBox.has(x,y))command(1900000600);else if(action==2&&skipBox.has(x,y))command(1900000601);}}
 return !pass;
}
}
bool RailStoryActive(){return RailStory::live();}
bool RailStoryOverlayActive(){return RailStory::overlay();}
bool RailStoryCampActive(){return RailStory::live()&&RailStoryModel::camp(robin.railStory);}
bool RailStoryConversationActive(){return RailStory::overlay()&&RailStoryModel::dialogue(robin.railStory)&&!RailStoryModel::intro(robin.railStory);}
bool RailStoryConversationReturning(){return RailConversationCamera::visible();}
bool RailStoryOpeningCast(){return RailStory::live()&&robin.railStory>=RailStoryModel::Ruins&&robin.railStory<=RailStoryModel::Battle;}
bool RailStoryIntroDraw(){return RailStory::introDraw();}
void RailStoryUpdate(){RailStory::update();}
void RailStoryDraw(){RailStory::draw();}
bool RailStoryTouch(int phase,int id,float x,float y){return RailStory::touch(phase,id,x,y);}
bool RailStoryCommand(int command){return RailStory::command(command);}
