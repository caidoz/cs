#include "RailStoryModel.h"
namespace RailStory {
using namespace RailStoryModel;
static int shown=-1,finger=-1,held=0;static bool passing=false;
static std::chrono::steady_clock::time_point entered,lastGuideDraw;
static std::string shownCopy;
static bool guideReady(){const auto now=std::chrono::steady_clock::now();return shown==robin.railStory&&TutorialPointer::ready(std::chrono::duration<float>(now-entered).count(),!touchDisable&&!IsTurnPhaseAnnouncementActive()&&titleLobbyClock<0&&lobbyUiEntryClock<0&&lobbyDepartureAge<0)&&std::chrono::duration<float>(now-lastGuideDraw).count()<.25f;}
static std::chrono::steady_clock::time_point openingEntered;
static bool openingStarted=false;
static int reaction=0;
static int shopTour=0,shopReturn=-1,shopTourTab=0,shopFirstBottom=0;
static float shopOffset=0,shopHold=0;
static std::chrono::steady_clock::time_point shopTick;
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
static bool live(){return enabled()&&RailStoryModel::active(robin.railStory)&&!extraLesson(robin.railStory)&&!camp(robin.railStory);}
static bool overlay(){return live()&&robin.railStory!=Battle&&drawHandle==MD_LOBBY&&!titleCampOnly&&lobbyDepartureAge<0;}
static int gear(){for(int i=0;i<GetMaxInven();++i)if(robin.inven[i].type!=EMPTY&&robin.inven[i].id==robin.railStoryGear)return i;return -1;}
static bool worn(){if(!robin.railStoryGear)return false;for(int s=0;s<TOTALEQUIP;++s)if(ao[PLAYER].equip[s].id==robin.railStoryGear)return true;return false;}
static void set(int step){
 if(robin.railStory==step)return;
 if(step==Ruins)openingStarted=false;
 if(step==Battle&&gCastleTutorialStep>=CastleTutorial::Done)step=Complete;
 if(step==Ruins)Funnel::Mark(Funnel::PrologueBegin);if(step==Warning)Funnel::Mark(Funnel::PrologueEnd);
 if(step==Complete){Funnel::Mark(Funnel::OnboardingComplete);StartupEventPopup::account=gNetUserId;StartupEventPopup::prepared=true;}
 robin.railStory=step;shown=-1;reaction=0;SaveGame();if(step==EquipmentCard)EquipmentMenuFocusItem(robin.railStoryGear);if(step==Camp){titleLobbyClock=-1;campGatherAge=0;}
 if(step==FreeChest){shopTour=0;shopReturn=-1;shopTourTab=shopFirstBottom=0;}
}
static void closeMenu(){while(popUpCnt)ClosePopUp();menuDepth=0;}
static bool find(int command,Box* box){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command&&touchRect[i][2]>0&&touchRect[i][3]>0){*box={touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]};return true;}return false;}
// Presentation time only: browse each real category before enabling the free draw.
static bool shopTourActive(){return robin.railStory==FreeChest&&popUpCnt>0&&curMenu==MENU_SHOP&&shopTour<4;}
static bool drawShopTour(){
 if(!shopTourActive())return false;
 const auto now=std::chrono::steady_clock::now();
 if(shopTour==0){scY[MENU_SHOP]=0;shopOffset=shopHold=0;shopReturn=-1;shopTourTab=shopFirstBottom=0;shopTick=now;shopTour=1;return true;}
 const float dt=std::min(.1f,std::max(0.f,std::chrono::duration<float>(now-shopTick).count()));shopTick=now;
 const float speed=std::max(900.f,scT[MENU_SHOP]/.8f);
 Box chest;
 if(shopTour==1&&shopHold>=.2f&&shopReturn<0&&find(TOUCH_FUNC_PROGRESSION+120,&chest)&&chest.y>120&&chest.y<DY-200){
  shopReturn=std::max(0,std::min(scT[MENU_SHOP],scY[MENU_SHOP]+(int)(DY*.32f)-chest.y));
 }
 scDir=SCROLL_NOTHING;scAccelY=0;
 if(shopTour==1){
  shopHold+=dt;if(shopHold<.2f)return true;
  shopOffset=std::min((float)scT[MENU_SHOP],shopOffset+speed*dt);scY[MENU_SHOP]=(int)shopOffset;
  if(scY[MENU_SHOP]>=scT[MENU_SHOP]){shopTour=2;shopHold=0;if(shopTourTab==0)shopFirstBottom=scT[MENU_SHOP];}
 }else if(shopTour==2){
  shopHold+=dt;if(shopHold>=.35f){
   if(shopTourTab<2){
    // Stable category IDs are treasure=0, packages=1, currency=2.
    const int order[]={0,2,1};++shopTourTab;
    ShopCatalogTouch(TOUCH_FUNC_SHOP_MAIN_TAB+order[shopTourTab]);
    shopOffset=shopHold=0;shopTour=1;
   }else{
    ShopCatalogTouch(TOUCH_FUNC_SHOP_MAIN_TAB);
    shopOffset=(float)shopFirstBottom;scY[MENU_SHOP]=shopFirstBottom;shopTour=3;
   }
  }
 }
 else if(shopTour==3){
  // Record the actual action on the return pass as well if a short viewport clipped it outbound.
  if(shopReturn<0&&find(TOUCH_FUNC_PROGRESSION+120,&chest)&&chest.y>120&&chest.y<DY-200)shopReturn=std::max(0,std::min(scT[MENU_SHOP],scY[MENU_SHOP]+(int)(DY*.32f)-chest.y));
  const int destination=shopReturn<0?0:shopReturn;
  const float returnSpeed=std::max(1400.f,(scT[MENU_SHOP]-destination)/1.2f);
  shopOffset=std::max((float)destination,shopOffset-returnSpeed*dt);scY[MENU_SHOP]=(int)shopOffset;
  if(shopOffset<=destination){shopTour=4;shown=-1;}
 }
 mustRefresh=true;return true;
}
static bool ownedCrew(int c){for(int n=0;n<GetMaxInven();++n){const auto& item=robin.inven[n];if(item.type==ITEM_CREW&&item.detail==c&&item.lv>0&&item.count>0&&IsGetHero(MergeTrees::OwnerHero(c)))return true;}return false;}
static bool crewAssigned(){
 for(int seat=0;seat<CrewPreset::slots(CrewPresetCollectedCount());++seat){const int c=CrewPreset::get(robin.progression[CrewPreset::StateIndex],seat);if(c>=0&&c<64&&ownedCrew(c))return true;}
 return false;
}
static int crewCard(){
 int first=-1;
 for(int n=0;n<GetMaxInven();++n){const auto& item=robin.inven[n];if(item.type!=ITEM_CREW||item.detail<0||item.detail>=64||item.lv<=0||item.count<=0||!IsGetHero(MergeTrees::OwnerHero(item.detail)))continue;if(item.detail==CREW_UNCLE)return n;if(first<0)first=n;}
 return first;
}
static int target(){
 const int step=robin.railStory;
 if(step==AfterBattle){
  if(popUpCnt==0||curMenu!=MENU_CREW)return TOUCH_FUNC_POPUP_CREWLIST;
  if(menuDepth>0)return TOUCH_FUNC_CLOSEALERT;
  const int n=crewCard();if(crewAssigned()||n<0)return TOUCH_FUNC_POPUP_CLOSE;
  return CrewPresetSelectedSlot()==0?TOUCH_FUNC_ITEMDETAIL+n:TOUCH_FUNC_CREW_PRESET;
 }
 if(step==Equip&&worn()){if(!reaction&&(popUpCnt==0||curMenu!=MENU_COLLECTIONS))return TOUCH_FUNC_COLLECTIONS;return reaction>=2?TOUCH_FUNC_POPUP_CLOSE:0;}
 if(step==Castle&&popUpCnt>0&&curMenu==MENU_CASTLE&&reaction==0)return 0;
 if(step==CastlePart&&popUpCnt>0&&curMenu==MENU_CASTLE&&(shown!=step||std::chrono::duration<float>(std::chrono::steady_clock::now()-entered).count()<.7f))return 0;
 if(step==CastleConfirm&&completeRoom())return popUpCnt?TOUCH_FUNC_POPUP_CLOSE:0;
 if(step==CastleConfirm&&CastleConstructionBusy())return 0;
 if(shopTourActive())return 0;
 if(step==FreeChest&&reaction)return reaction>=2?TOUCH_FUNC_POPUP_CLOSE:0;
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
 case AfterBattle:
  *title=u8"동료 배치";
  if(popUpCnt==0||curMenu!=MENU_CREW)*text=u8"동료 메뉴를 열어\n새로 합류한 동료를 배치하세요.";
  else if(crewAssigned()||crewCard()<0)*text=u8"출전 동료를 확인했습니다.\n뒤로가기를 눌러 로비로 돌아가세요.";
  else if(menuDepth>0)*text=u8"상세 창을 닫고\n출전 동료를 배치하세요.";
  else *text=CrewPresetSelectedSlot()==0?u8"아래의 동료 카드를 눌러\n선택한 출전 슬롯에 넣으세요.":u8"위쪽의 첫 출전 슬롯을\n먼저 눌러 주세요.";
  break;
 case Equipment:case EquipmentCard:*title=u8"장비 확인";*text=u8"장비 메뉴에서 새 장갑을\n선택해 주십시오.";break;
 case Equip:if(worn()){*title=u8"장갑 장착 완료";*text=reaction<2?u8"장갑을 장착해 공격력이 올랐습니다!\n위쪽의 히어로 수치를 확인해 보십시오.":u8"이제 뒤로가기를 눌러\n장비 메뉴에서 나가 보십시오.";break;}*title=u8"직접 장착";*text=u8"「장착하기」를 눌러 주십시오.\n장비 능력이 전투에 반영됩니다.";break;
 case Castle:{static char heading[160],description[384];const auto& room=CastleRoomGrowth::Room(robin.castle,0);
  if(popUpCnt&&curMenu==MENU_CASTLE){std::snprintf(heading,sizeof(heading),u8"%s 업그레이드",room.name);std::snprintf(description,sizeof(description),u8"%s%s %s",room.name,CastleRoomGrowth::Topic(room.name),CastleRoomGrowth::Description(room.effect));}
  else{std::snprintf(heading,sizeof(heading),u8"성 업그레이드");std::snprintf(description,sizeof(description),u8"「%s」 업그레이드를 위해\n성 메뉴를 열어 주세요.",room.name);}
  *title=heading;*text=description;break;}
 case CastlePart:{static char heading[160],description[320];const char* name=CastleRoomGrowth::Room(robin.castle,0).name;
  std::snprintf(heading,sizeof(heading),u8"%s 업그레이드",name);std::snprintf(description,sizeof(description),u8"「%s」의 업그레이드 버튼을\n눌러 주세요.",name);*title=heading;*text=description;break;}
 case CastleConfirm:{static char heading[160],description[320];const char* name=CastleRoomGrowth::Room(robin.castle,0).name;
  if(completeRoom()){const auto& room=CastleRoomGrowth::Room(robin.castle,0);const int level=CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0);
   const auto& job=robin.castleConstruction;const bool receipt=CastleConstructionBusy()&&job.committed&&job.kind==CastleConstruction::Room&&job.castle==robin.castle&&job.part==0;
   const int prior=receipt?job.level:std::max(0,level-1);const char* unit=CastleRoomGrowth::Unit(room.effect);
   std::snprintf(heading,sizeof(heading),u8"%s 업그레이드 완료",name);std::snprintf(description,sizeof(description),u8"%s +%d%s → +%d%s\n뒤로가기를 눌러 주세요.",CastleRoomGrowth::Names[room.effect],CastleRoomGrowth::Value(robin.castle,0,prior),unit,CastleRoomGrowth::Value(robin.castle,0,level),unit);}
  else if(CastleConstructionBusy()){std::snprintf(heading,sizeof(heading),u8"%s 업그레이드 중",name);std::snprintf(description,sizeof(description),u8"공사가 끝나면 효과가 높아집니다.\n남은 시간을 확인해 주세요.");}
  else{std::snprintf(heading,sizeof(heading),u8"%s 업그레이드",name);std::snprintf(description,sizeof(description),u8"비용과 효과를 확인한 뒤\n「업그레이드 시작」을 눌러 주세요.");}
  *title=heading;*text=description;break;}
 case Shop:*title=u8"상점 둘러보기";*text=u8"상점으로 들어가세요.";break;
 case FreeChest:
  *title=u8"브론즈 보물상자";
  *text=reaction>=2?u8"이제 상점에서 나가보세요.\n왼쪽 위 뒤로가기를 눌러 주세요.":reaction==1?u8"무료 뽑기는 매일 갱신됩니다.\n매일 접속해서 보상을 받아가세요.":u8"무료 뽑기를 열어보세요.\n하루에 한 번 무료 혜택이 주어집니다.";break;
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
 // Retire extra action lessons without equipping, spending, claiming shop stock or changing clocks.
 if(enabled()&&extraLesson(robin.railStory)&&!MergeRouletteActive()&&!RewardPopup::open()){
  if(CastleTutorialLive()&&MergeTutorialResumable()){set(Battle);return;}
  if(robin.railStoryDeferredSupplies||(CrewFeatureUnlocked()&&!(gCastleTutorialHints&CastleTutorial::HintCrewReward))){
   robin.railStory=AfterBattle;std::vector<RewardPopup::Entry> gifts;
   if(!RailStoryGrantGuidedSupplies(CrewFeatureUnlocked(),gifts))return;
   SaveGame();NetCheckpoint();
   if(!gifts.empty()){RewardPopup::drawButton=rewardButton;RewardPopup::onClose=nullptr;RewardPopup::showCollection(u8"획득 보상",gifts,u8"확인");return;}
  }
  set(Complete);return;
 }
 if(enabled()&&camp(robin.railStory)){set(Battle);return;}
 if(enabled()&&RailStoryModel::beginOnLobby(robin.railStory,drawHandle==MD_LOBBY,MergeRouletteActive())&&lobbyDepartureAge<0&&!RewardPopup::open()){
  closeMenu();LoadoutSetOpen(false);set(Ruins);return;
 }
 if(!live())return;const int s=robin.railStory;
 if(s==Finish){set(Complete);return;} // Honor saved final guidance without another button.
 // Resume legacy conversations at the first real lobby action, without replay.
 if(RailStoryModel::resumeStep(s)!=s){set(RailStoryModel::resumeStep(s));return;}
 if(intro(s)&&shown==s&&std::chrono::duration<float>(std::chrono::steady_clock::now()-entered).count()>=5.f){
  if(s!=Evening||std::chrono::duration<float>(std::chrono::steady_clock::now()-openingEntered).count()>=OpeningCamp)set(next(s));return;
 }
 if(s==Battle){if(gCastleTutorialStep>=CastleTutorial::Done&&!MergeRouletteActive()&&!RewardPopup::open())set(AfterBattle);return;}
 if(RewardPopup::open())return;
 // Older saves may already be inside the facility lesson. Settle their pending
 // clear reward before presenting the guide, with its explicit earned source.
 if(s==Castle&&robin.railStoryDeferredSupplies){
  std::vector<RewardPopup::Entry> gifts;if(!RailStoryGrantGuidedSupplies(false,gifts))return;
  SaveGame();NetCheckpoint();
  if(!gifts.empty()){RewardPopup::drawButton=rewardButton;RewardPopup::onClose=nullptr;RewardPopup::showCollection(u8"스테이지 클리어 보상",gifts,u8"확인");return;}
 }
 if(s==AfterBattle){
  if(reaction==0){
   const bool pendingClear=robin.railStoryDeferredSupplies;
   std::vector<RewardPopup::Entry> gifts;if(!RailStoryGrantGuidedSupplies(CrewFeatureUnlocked(),gifts))return;
   reaction=1;SaveGame();NetCheckpoint();
   if(!gifts.empty()){RewardPopup::drawButton=rewardButton;RewardPopup::onClose=nullptr;RewardPopup::showCollection(pendingClear?u8"스테이지 클리어 보상":u8"동료 합류",gifts,u8"확인");}
   return;
  }
  if(!CrewFeatureUnlocked()){closeMenu();set(Equipment);return;}
  if(popUpCnt>0&&curMenu==MENU_CREW&&(crewAssigned()||crewCard()<0))reaction=2;
  else if(reaction>=2&&popUpCnt==0){gCastleTutorialHints|=CastleTutorial::HintCrewMenu;set(completeRoom()?Complete:Equipment);}
  return;
 }
 if(s==Equipment&&popUpCnt>0&&curMenu==MENU_COLLECTIONS)set(EquipmentCard);
 else if(s==EquipmentCard&&popUpCnt>0&&curMenu==MENU_COLLECTIONS&&menuDepth==1&&menuItem==gear()){beforeDamage=ao[PLAYER].ps[PS_DMG];beforePower=GetCombatPower(&ao[PLAYER]);set(Equip);}
 else if(s==Equip&&worn()){
  if(!reaction&&(popUpCnt==0||curMenu!=MENU_COLLECTIONS))return;
  if(!reaction){if(beforePower==0){beforeDamage=ao[PLAYER].ps[PS_DMG];beforePower=GetCombatPower(&ao[PLAYER]);}menuDepth=0;reaction=1;reacted=std::chrono::steady_clock::now();PlayMusic(M_POWERUP);}
  if(reaction==1&&reactionAge()>=2.8f){reaction=2;shown=-1;}
  EquipmentTutorialReaction(reactionAge(),beforeDamage,beforePower,reaction>=2);
  if(reaction>=2&&popUpCnt==0)set(CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)>=5?Shop:Castle);
 }
 else if(s==Castle&&popUpCnt>0&&curMenu==MENU_CASTLE&&reaction){
  CastleMenuFocusRoom(0);set(CastlePart);NetCheckpoint();
 }
 else if(s==CastlePart){Box box;if(find(TOUCH_FUNC_CASTLE_NEW_CONFIRM,&box))set(CastleConfirm);}
 else if(s==CastleConfirm&&completeRoom()){
  if(!reaction&&popUpCnt>0&&curMenu==MENU_CASTLE){CastleMenuFocusRoom(0);reaction=1;}
  if(popUpCnt==0&&!CastleConstructionBusy()&&!CastleConstructionPresentationActive())set(Shop);
 }
 else if(s==Shop&&popUpCnt>0&&curMenu==MENU_SHOP)set(FreeChest);
 else if(s==FreeChest&&robin.progression[Progression::ChestDay]==Progression::day(MC_knlCurrentTimeStamp())&&!RewardPopup::open()){
  if(!reaction){reaction=1;shopTour=4;shown=-1;finger=-1;held=0;passing=false;}
  if(reaction>=2&&popUpCnt==0)set(Complete);
 }
}
static void draw(){
 nextBox=skipBox={0,0,0,0};if(!overlay()||RewardPopup::open()||AccountUpgradeActive()||robin.railStory==Finish){shown=-1;return;}
 if(drawShopTour())return;
 if(robin.railStory==CastleConfirm&&completeRoom()&&popUpCnt==0)return;
 const bool equipReaction=robin.railStory==Equip&&worn()&&reaction==1;
 const bool castleIntro=robin.railStory==Castle&&popUpCnt>0&&curMenu==MENU_CASTLE&&reaction==0;
 const bool shopReminder=robin.railStory==FreeChest&&reaction==1;
 if(shown!=robin.railStory){shown=robin.railStory;entered=std::chrono::steady_clock::now();}
 // Let the actual equipped hero and counting stat rows remain unobstructed.
 if(equipReaction)return;
 const float scale=DX/640.f;

 const char *title="",*text="";words(&title,&text);
 const std::string copy=std::string(title)+"\n"+text;if(copy!=shownCopy){shownCopy=copy;entered=std::chrono::steady_clock::now();}
 lastGuideDraw=std::chrono::steady_clock::now();
 const float age=std::chrono::duration<float>(lastGuideDraw-entered).count();
 if(intro(robin.railStory)){
  const int top=DY-AdaptiveUi::portraitTopInset(DX,DY)-(int)(24*scale),left=(int)(32*scale),width=DX-2*left;
  DrawUiOutlinedText(title,left,top,width,(int)(48*scale),28,0xFFE1A0);
  DrawUiTextBox(text,left,top-(int)(68*scale),width,(int)(100*scale),0xF4F0DF,1.2f*scale);
 }else{
  if(robin.railStory==Warning){
   const int npc=kRegionRoster[combatRegion()].normal[0],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
   if(cmf>=0&&cmf<MAXCMF){if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);const int a=m_lgrpAlpha;SetAlpha(16);
    for(int n=0;n<2;++n)DrawCmfDetailShadow(cmf,crewPos[npc*5],DX-(int)((24+n*54)*scale),layout().ground+(int)(24*scale),LEFT,.55f*scale);SetAlpha(a);}
  }
  Box focus={0,0,0,0},actionBox={0,0,0,0};bool located=false;
  {const int command=target();located=command&&find(command,&focus);if(robin.railStory==Warning){focus=lobbyStart(layout());located=true;}if(!located&&robin.railStory>=EquipmentCard&&robin.railStory<=Equip&&popUpCnt>0&&curMenu==MENU_COLLECTIONS&&menuDepth==0)EquipmentMenuFocusItem(robin.railStoryGear);
   if(!located&&robin.railStory==AfterBattle&&popUpCnt>0&&curMenu==MENU_CREW&&menuDepth==0&&CrewPresetSelectedSlot()==0&&!crewAssigned())CrewMenuFocusItem(crewCard());
   // The single-page shop may place the required free chest below the viewport.
   // Reveal its actual button before the mandatory guide owns pointer input.
   if(!located&&robin.railStory==FreeChest&&!reaction&&popUpCnt>0&&curMenu==MENU_SHOP&&scY[MENU_SHOP]<scT[MENU_SHOP]){scY[MENU_SHOP]=Min(scT[MENU_SHOP],scY[MENU_SHOP]+48);scAccelY=0;}
   if(!located&&!CastleConstructionBusy()&&robin.railStory>=CastlePart&&robin.railStory<=CastleConfirm&&popUpCnt>0&&curMenu==MENU_CASTLE)CastleMenuFocusRoom(0);
  }
  actionBox=focus;
  bool roomVisible=false;
  if((robin.railStory==CastlePart||robin.railStory==CastleConfirm)&&popUpCnt>0&&curMenu==MENU_CASTLE){int bounds[4];if(CastleMenuRoomBounds(0,bounds)){focus={bounds[0],bounds[1],bounds[2],bounds[3]};roomVisible=true;}}
  if(robin.railStory==CastleConfirm&&CastleConstructionBusy()&&!completeRoom()&&!roomVisible){const int* b=CastleConstructionWorkBounds();focus={b[0],b[1],b[2],b[3]};}
  int rects[2][4]={{focus.x,focus.y,focus.w,focus.h},{}};const int hand[]={actionBox.x+actionBox.w/2,actionBox.y-actionBox.h/2};
  int count=focus.w>0?1:0;
  if(robin.railStory==CastleConfirm&&completeRoom()&&roomVisible&&located){rects[1][0]=actionBox.x;rects[1][1]=actionBox.y;rects[1][2]=actionBox.w;rects[1][3]=actionBox.h;count=2;}
  CastleModeGuideDraw(rects,count,title,text,0,1,false,age,located&&guideReady()?hand:nullptr,nullptr);
 }
 const bool controls=ShowOpeningControls||!intro(robin.railStory);
 if(controls&&(RailStoryModel::notice(robin.railStory)||equipReaction||castleIntro||shopReminder)){
  nextBox={DX/2-(int)(152*scale),(int)(184*scale)+AdaptiveUi::portraitBottomInset(DX,DY),(int)(304*scale),(int)(72*scale)};
  UiAction::Button action;action.text=u8"확인";action.command=1900000600;action.selected=true;
  action.sizeRole=UiAction::BattleActionSize; // Preserve this authored large face and its exact input bounds.
  DrawUiActionButton(nextBox.x,nextBox.y,nextBox.w,nextBox.h,action);
 }

}
static bool command(int command){
 if(command>=1900000700&&command<=1900000702){if(DebugControlsOpen())RailDayPreview(command-1900000700);return true;}
 if(command!=1900000600&&command!=1900000601)return false;
 if(!live())return true;
 if(command==1900000601)return true; // Opening lessons are mandatory; stale skip commands are inert.
 if(shown!=robin.railStory||std::chrono::duration<float>(std::chrono::steady_clock::now()-entered).count()<.7f)return true;
 if(robin.railStory==Equip&&worn())return true; // Only the real back action completes this practice.
 if(robin.railStory==Castle&&popUpCnt>0&&reaction==0){reaction=1;return true;}
 if(robin.railStory==FreeChest&&reaction==1){reaction=2;shown=-1;return true;}
 set(RailStoryModel::next(robin.railStory));return true;
}
static bool touch(int phase,int id,float x,float y){
 if(!overlay()||RewardPopup::open()||AccountUpgradeActive())return false;
 if(phase==0&&!intro(robin.railStory)&&!guideReady())return true;
 if(robin.railStory==Warning&&phase==0&&lobbyStart(layout()).has(x,y)){set(Battle);return false;}
 if(phase==0){if(finger>=0)return true;finger=id;held=nextBox.has(x,y)?1:skipBox.has(x,y)?2:0;Box targetBox;
  passing=!dialogue(robin.railStory)&&!(robin.railStory==Equip&&worn()&&reaction==1&&reactionAge()<2.5f)&&target()!=0&&find(target(),&targetBox)&&targetBox.has(x,y)&&!held;return !passing;}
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
