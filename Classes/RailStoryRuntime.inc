#include "RailStoryModel.h"
#include "AtmosphereSample.h"
namespace RailStory {
using namespace RailStoryModel;
static int shown=-1,finger=-1,held=0;static bool passing=false;
static std::chrono::steady_clock::time_point entered;
static std::chrono::steady_clock::time_point openingEntered;
static bool openingStarted=false;
static int reaction=0;
static long long beforeDamage=0,beforePower=0;
static std::chrono::steady_clock::time_point reacted;
static float reactionAge(){return std::chrono::duration<float>(std::chrono::steady_clock::now()-reacted).count();}
static bool completeRoom(){return CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)>=std::max(1,robin.railStoryRoomLevel);}
static bool openingFromTitle=false;
static int openingTicks=0;
static constexpr float OpeningArrival=14.f,OpeningCamp=19.5f;
static constexpr bool ShowOpeningControls=false;
static Box nextBox={0,0,0,0},skipBox={0,0,0,0};
static bool enabled(){return getenv("CS_RAIL_STORY_REVIEW")||(!getenv("CS_CASTLE_REVIEW_PATH")&&!getenv("CS_MERGE_REVIEW")&&!getenv("CS_TUTORIAL_REVIEW"));}
static bool live(){return AtmosphereSampleMusicScene()<0&&enabled()&&RailStoryModel::active(robin.railStory);}
static bool overlay(){return live()&&robin.railStory!=Battle&&drawHandle==MD_LOBBY&&!titleCampOnly&&lobbyDepartureAge<0;}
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
 if(step==Ruins)Funnel::Mark(Funnel::PrologueBegin);if(step==Warning)Funnel::Mark(Funnel::PrologueEnd);if(step==Complete)Funnel::Mark(Funnel::OnboardingComplete);
 robin.railStory=step;shown=-1;reaction=0;SaveGame();if(step==EquipmentCard)EquipmentMenuFocusItem(robin.railStoryGear);if(step==Camp){titleLobbyClock=-1;campGatherAge=0;}
}
static void closeMenu(){while(popUpCnt)ClosePopUp();menuDepth=0;}
static bool find(int command,Box* box){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command&&touchRect[i][2]>0&&touchRect[i][3]>0){*box={touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]};return true;}return false;}
static int target(){
 const int step=robin.railStory;
 if(step==Equip&&worn()){if(!reaction&&(popUpCnt==0||curMenu!=MENU_COLLECTIONS))return TOUCH_FUNC_COLLECTIONS;return reaction>=2?TOUCH_FUNC_POPUP_CLOSE:0;}
 if(step==Castle&&popUpCnt>0&&curMenu==MENU_CASTLE&&reaction==0)return 0;
 if(step==CastleConfirm&&completeRoom())return popUpCnt?TOUCH_FUNC_POPUP_CLOSE:0;
 if(step==CastleConfirm&&CastleConstructionBusy())return 0;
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
 case Ruins:*title=u8"숨을 죽인 밤";*text=u8"밤이 되면 놈들이 우릴 찾아낸다.\n작은 성 안에서 숨조차 죽였다.";break;
 case Rails:*title=u8"멈추면 끝이다";*text=u8"낡은 바퀴가 비명을 질렀다.\n이 성마저 멈추면, 숨을 곳도 없다.";break;
 case Evening:*title=u8"오늘 밤만이라도";*text=u8"보급품이 바닥을 드러냈다.\n무섭다. 그래도 밖으로 나가야 한다.";break;
 case Camp:case CampReply:case Warning:*title=u8"살아남기 위한 첫걸음";*text=u8"「전투 시작」에서 보급품을 준비해요.\n준비를 마치면 몬스터와 싸웁니다.";break;
 case AfterBattle:*title=u8"함께 버틸 동료들";*text=u8"홀로 버틸 필요는 없어요.\n동료와 보급품을 확인하세요.";break;
 case Equipment:case EquipmentCard:*title=u8"장비 확인";*text=u8"장비 메뉴에서 새 장갑을\n선택해 주십시오.";break;
 case Equip:if(worn()){*title=u8"장갑 장착 완료";*text=reaction<2?u8"장갑을 장착해 공격력이 올랐습니다!\n위쪽의 히어로 수치를 확인해 보십시오.":u8"이제 뒤로가기를 눌러\n장비 메뉴에서 나가 보십시오.";break;}*title=u8"직접 장착";*text=u8"「장착하기」를 눌러 주십시오.\n장비 능력이 전투에 반영됩니다.";break;
 case Castle:*title=u8"달리는 성의 시설";*text=popUpCnt?u8"각 방은 전투와 보급을 돕습니다.\n첫 방의 효과를 살펴보십시오.":u8"성 메뉴를 열어 주십시오.\n방을 강화하면 시설 효과가 높아집니다.";break;
 case CastlePart:{static char room[320];const auto& r=CastleRoomGrowth::Room(robin.castle,0);std::snprintf(room,sizeof(room),u8"%s · %s 효과\n방을 눌러 강화 내용을 확인하십시오.",r.name,CastleRoomGrowth::Names[r.effect]);*title=u8"첫 번째 시설";*text=room;break;}
 case CastleConfirm:if(completeRoom()){*title=u8"시설 강화 완료!";*text=u8"뒤로가기를 눌러 성 밖으로 나가세요.\n강화된 방과 효과를 확인할 수 있어요.";break;}*title=CastleConstructionBusy()?u8"첫 공사가 진행 중입니다":u8"강화 확정";*text=CastleConstructionBusy()?u8"완공되면 방의 효과가 높아집니다.\n남은 시간과 공사 진행을 확인하세요.":u8"비용과 변화를 확인한 뒤\n「강화 확정」을 눌러 주세요.";break;
 case Shop:case FreeChest:*title=u8"매일의 무료 보급";*text=u8"「무료 열기」를 눌러 주십시오.\n하루 한 번, 광고 없이 받습니다.";break;
 default:*title=u8"오늘을 버틸 준비";*text=u8"장비와 성의 시설을 갖췄습니다.\n다음 여정에서도 살아남으세요.";break;
 }
}
static void disembark(const Layout& l,float age){
 CampfireWorldScope campfireWorld;
 const float s=l.scale,foot=l.ground+20*s,fireX=campFirePosition(l);
 const Box gate=campGateBox(l);const float doorX=gate.x+gate.w*.5f,doorFoot=gate.y-gate.h;
 const float open=BaseCamp::ease(age,14.f,14.65f)*(1.f-BaseCamp::ease(age,18.5f,19.2f));
 campfire.draw(fireX,foot-10*s,s);
 drawCampGateBack(gate,1);
 const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
 for(int actor=0;actor<1;++actor){
  const float start=14.65f+actor*.8f,p=std::max(0.f,std::min(1.f,(age-start)/2.9f));
  if(p<=0)continue;
  const float destination=actor?fireX+64*s:campOutsidePositionAt(l,0,0);
  const CampBoard b=campBoard(1.f-p,destination,foot,doorX,doorFoot,s);
  if(b.gate){clipX=std::max(cx,gate.x);clipX2=std::min(cx2,gate.x+gate.w);clipY=std::min(cy,gate.y);clipY2=std::max(cy2,gate.y-gate.h);}
  SetAlpha((int)(32*b.alpha));
  // A frightened survivor, not a victorious raider. The foot/rail plane stays
  // fixed, and this deterministic one-pixel tremble never touches combat RNG.
  const float tremble=std::sin(age*38.f)*s;
  campHeroSprite(b.x+tremble,b.y,88*s*b.size,false,p<1?RIGHT:(b.x<fireX?RIGHT:LEFT),b.ground,p<1);
  clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;SetAlpha(32);
 }
 drawCampGateDoors(gate,1,open);
}
static bool introDraw(){
 if(!live()||!intro(robin.railStory)||drawHandle!=MD_LOBBY)return false;
 if(!openingStarted){openingStarted=true;openingTicks=ticks;openingFromTitle=titleLobbyClock>=0;titleLobbyClock=-1;openingEntered=std::chrono::steady_clock::now();configure();portraitCameraY=0;starterInteriorReveal=0;}
 const float age=std::chrono::duration<float>(std::chrono::steady_clock::now()-openingEntered).count();
 ticks=openingTicks+(int)(age*60.f);
 const float t=std::min(1.f,age/OpeningArrival),arrival=BaseCamp::arrivalProgress(t,robin.castle);
 run.stage=std::max(0,std::min(18,(int)robin.castle));
 castleScrollSeconds=arrival*140.f/110.f;
 if(age<OpeningArrival)MarkCastleTravelAudio();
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
 // Resume legacy conversations at the first real lobby action, without replay.
 if(RailStoryModel::resumeStep(s)!=s){set(RailStoryModel::resumeStep(s));return;}
 if(intro(s)&&shown==s&&std::chrono::duration<float>(std::chrono::steady_clock::now()-entered).count()>=5.f){
  if(s!=Evening||std::chrono::duration<float>(std::chrono::steady_clock::now()-openingEntered).count()>=OpeningCamp)set(next(s));return;
 }
 if(s==Battle){if(gCastleTutorialStep>=CastleTutorial::Done&&!MergeRouletteActive()&&!RewardPopup::open())set(AfterBattle);return;}
 if(RewardPopup::open())return;
 if(s==Equipment&&popUpCnt>0&&curMenu==MENU_COLLECTIONS)set(EquipmentCard);
 else if(s==EquipmentCard&&popUpCnt>0&&curMenu==MENU_COLLECTIONS&&menuDepth==1&&menuItem==gear()){beforeDamage=ao[PLAYER].ps[PS_DMG];beforePower=GetCombatPower(&ao[PLAYER]);set(Equip);}
 else if(s==Equip&&worn()){
  if(!reaction&&(popUpCnt==0||curMenu!=MENU_COLLECTIONS))return;
  if(!reaction){if(beforePower==0){beforeDamage=ao[PLAYER].ps[PS_DMG];beforePower=GetCombatPower(&ao[PLAYER]);}menuDepth=0;reaction=1;reacted=std::chrono::steady_clock::now();PlayMusic(M_POWERUP);}
  if(reaction>=2&&popUpCnt==0)set(CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)>=5?Shop:Castle);
 }
 else if(s==Castle&&popUpCnt>0&&curMenu==MENU_CASTLE&&reaction){
  std::vector<RewardPopup::Entry> gifts;if(!RailStoryGrantGuidedSupplies(false,gifts))return;
  CastleMenuFocusFacility(0);CastleMenuOpen();set(CastlePart);NetCheckpoint();
  if(!gifts.empty()){RewardPopup::drawButton=rewardButton;RewardPopup::onClose=nullptr;RewardPopup::showCollection(u8"첫 건설 지원",gifts,u8"확인");}
 }
 else if(s==CastlePart){Box box;if(find(TOUCH_FUNC_CASTLE_NEW_CONFIRM,&box))set(CastleConfirm);}
 else if(s==CastleConfirm&&completeRoom()&&popUpCnt==0&&!CastleConstructionBusy()&&!CastleConstructionPresentationActive())set(Shop);
 else if(s==Shop&&popUpCnt>0&&curMenu==MENU_SHOP)set(FreeChest);
 else if(s==FreeChest&&robin.progression[Progression::ChestDay]==Progression::day(MC_knlCurrentTimeStamp())&&!RewardPopup::open()){closeMenu();set(Finish);}
}
static void draw(){
 nextBox=skipBox={0,0,0,0};if(!overlay()||RewardPopup::open())return;
 if(robin.railStory==CastleConfirm&&completeRoom()&&popUpCnt==0)return;
 const bool equipReaction=robin.railStory==Equip&&worn()&&reaction==1;
 const bool castleIntro=robin.railStory==Castle&&popUpCnt>0&&curMenu==MENU_CASTLE&&reaction==0;
 if(equipReaction&&reactionAge()<1.8f){EquipmentTutorialReaction(reactionAge(),beforeDamage,beforePower);return;}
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
  Box focus={0,0,0,0};bool located=false;
  {located=find(target(),&focus);if(robin.railStory==Warning){focus=lobbyStart(layout());located=true;}if(!located&&robin.railStory>=EquipmentCard&&robin.railStory<=Equip&&popUpCnt>0&&curMenu==MENU_COLLECTIONS&&menuDepth==0)EquipmentMenuFocusItem(robin.railStoryGear);
   if(!located&&!CastleConstructionBusy()&&robin.railStory>=CastlePart&&robin.railStory<=CastleConfirm&&popUpCnt>0&&curMenu==MENU_CASTLE){CastleMenuFocusFacility(0);CastleMenuOpen();}
  }
  if(robin.railStory==CastleConfirm&&CastleConstructionBusy()&&!completeRoom()){const int* b=CastleConstructionWorkBounds();focus={b[0],b[1],b[2],b[3]};}
  int rects[2][4]={{focus.x,focus.y,focus.w,focus.h},{}};const int hand[]={focus.x+focus.w/2,focus.y-focus.h/2};
  CastleModeGuideDraw(rects,focus.w>0?1:0,title,text,0,1,false,age,located?hand:nullptr,nullptr);
 }
 if(equipReaction)EquipmentTutorialReaction(reactionAge(),beforeDamage,beforePower);
 const bool controls=ShowOpeningControls||!intro(robin.railStory);
 if(controls&&(RailStoryModel::notice(robin.railStory)||equipReaction||castleIntro)){nextBox={DX/2-(int)(100*scale),(int)(140*scale),(int)(200*scale),(int)(48*scale)};DrawUiButton(nextBox.x,nextBox.y,nextBox.w,nextBox.h,robin.railStory==AfterBattle?u8"보급품 확인":robin.railStory==Finish?u8"모험 계속":castleIntro?u8"시설 살펴보기":u8"수치 확인",1900000600,true,true);}
 if(controls)DrawUiButton(skipBox.x,skipBox.y,skipBox.w,skipBox.h,intro(robin.railStory)||camp(robin.railStory)?u8"건너뛰기":u8"나중에",1900000601);
 else skipBox={0,0,0,0};
}
static bool command(int command){
 if(command>=1900000700&&command<=1900000702){if(DebugControlsOpen())RailDayPreview(command-1900000700);return true;}
 if(command!=1900000600&&command!=1900000601)return false;
 if(!live())return true;
 if(command==1900000601){set(robin.railStory<=Warning?Battle:Complete);return true;}
 if(shown!=robin.railStory||std::chrono::duration<float>(std::chrono::steady_clock::now()-entered).count()<.7f)return true;
 if(robin.railStory==AfterBattle){
  std::vector<RewardPopup::Entry> gifts;if(!RailStoryGrantGuidedSupplies(true,gifts))return true;
  set(Equipment);NetCheckpoint();
  if(!gifts.empty()){RewardPopup::drawButton=rewardButton;RewardPopup::onClose=nullptr;RewardPopup::showCollection(u8"합류한 동료",gifts,u8"확인");}
  return true;
 }
 if(robin.railStory==Equip&&worn()&&reaction==1){if(reactionAge()>=2.5f)reaction=2;return true;}
 if(robin.railStory==Castle&&popUpCnt>0&&reaction==0){reaction=1;return true;}
 set(RailStoryModel::next(robin.railStory));return true;
}
static bool touch(int phase,int id,float x,float y){
 if(!overlay()||RewardPopup::open())return false;
 if(robin.railStory==Warning&&phase==0&&lobbyStart(layout()).has(x,y)){set(Battle);return false;}
 if(phase==0){if(finger>=0)return true;finger=id;held=nextBox.has(x,y)?1:skipBox.has(x,y)?2:0;Box targetBox;
  passing=!dialogue(robin.railStory)&&!(robin.railStory==Equip&&worn()&&reaction==1&&reactionAge()<2.5f)&&find(target(),&targetBox)&&targetBox.has(x,y)&&!held;return !passing;}
 if(finger!=id)return true;
 const bool pass=passing;
 if(phase==2||phase==3){const int action=held;finger=-1;held=0;passing=false;
  if(phase==2&&!pass){if(action==1&&nextBox.has(x,y))command(1900000600);else if(action==2&&skipBox.has(x,y))command(1900000601);}}
 return !pass;
}
}
bool RailStoryActive(){return RailStory::live();}
bool RailStoryOverlayActive(){return RailStory::overlay();}
bool RailStoryCampActive(){return false;}
bool RailStoryConversationActive(){return false;}
bool RailStoryConversationReturning(){return false;}
bool RailStoryOpeningCast(){return RailStory::live()&&robin.railStory>=RailStoryModel::Ruins&&robin.railStory<=RailStoryModel::Battle;}
bool RailStoryIntroDraw(){return RailStory::introDraw();}
void RailStoryUpdate(){RailStory::update();}
void RailStoryDraw(){RailStory::draw();}
bool RailStoryTouch(int phase,int id,float x,float y){return RailStory::touch(phase,id,x,y);}
bool RailStoryCommand(int command){return RailStory::command(command);}
