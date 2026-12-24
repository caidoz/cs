#include "MenuVisualStyle.h"
// Actual menu renderer coverage: every companion and the largest weapon/body families.
static bool MenuDetailGalleryNativeReview(const char* directory){
 if(!getenv("CS_MENU_DETAIL_GALLERY"))return false;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(!getenv("CS_DEBUG_LOCAL_SAVE")||!account||std::string(account).find("menu-gallery-account")==std::string::npos)return true;
 static bool initialized=false,pending=false,done=false;static int sample=0,phase=0,wait=0;
 static std::string before;
 if(done||pending)return true;
 mustRefresh=true;if(wait-->0)return true;
 if(!initialized){
  initialized=true;NewGame();robin.railStory=18;robin.mergeStageCleared=1;robin.heroUnlockSeen=6;
  robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);robin.earlyProgression.legacy=1;
  GrantHeroFragments(DIANA,100,false);GrantHeroFragments(MAXX,100,false);
 for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type==ITEM_CREW)robin.inven[n]=ITEM{}; // One prepared instance per identity.
  for(int c=0;c<64;++c){ITEM it={};it.type=ITEM_CREW;it.detail=c;it.lv=1;it.count=1;it.id=881000+c;robin.inven[100+c]=it;}
  const int body[]={ITEM_HELM,ITEM_ARMOR,ITEM_GUNTLET,ITEM_KILT,ITEM_GREAVES};
  for(int n=0;n<18;++n){ITEM it;const int type=n<3?ITEM_SWORD+n:body[(n-3)/3]+(n-3)%3;
   MakeItem(&it,type,1,GRADE_NORMAL,n<3?34:7,0);it.count=1;it.id=882000+n;robin.inven[20+n]=it;}
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);wait=30;
  CastleReviewTrace("INFO all-companion/gear detail gallery uses isolated prepared stock; no acquisition or purchase");return true;
 }
 const bool crew=sample<64;const int target=crew?MENU_CREW:MENU_COLLECTIONS,index=crew?100+sample:20+sample-64;
 if(phase==0){
  if(curMenu!=target||popUpCnt!=1){while(popUpCnt)ClosePopUp();touchFunc(crew?TOUCH_FUNC_POPUP_CREWLIST:TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;wait=30;return true;}
  menuDepth=1;menuItem=index;before=QAAccountSnapshot();phase=1;wait=16;return true;
 }
 CastleReviewTrace(before==QAAccountSnapshot()?"PASS detail gallery drawing preserves the owned instance":"FAIL gallery render mutated inventory");
 const auto r=MenuUi::detailRect();bool bounded=true,close=false,action=false;
 CastleReviewTrace(r.h*100<=r.w*133?"PASS detail aspect does not exceed 1:1.33":"FAIL detail exceeds requested 1:1.33 aspect");
 for(int n=0;n<touchIndex;++n){const int command=touchRect[n][4];
  if(command==TOUCH_FUNC_CLOSEALERT||command==TOUCH_FUNC_CREW_LEVELUP||command==TOUCH_FUNC_ITEM_UPGRADE||command==TOUCH_FUNC_ITEM_LOCK||command==TOUCH_FUNC_EQUIP_INVENTORY+index){
   bounded&=touchRect[n][0]>=r.x&&touchRect[n][0]+touchRect[n][2]<=r.x+r.w&&touchRect[n][1]<=r.top&&touchRect[n][1]-touchRect[n][3]>=r.top-r.h;
   close|=command==TOUCH_FUNC_CLOSEALERT;action|=command!=TOUCH_FUNC_CLOSEALERT;
  }
 }
 CastleReviewTrace(bounded&&close&&(crew||action)?"PASS detail gallery action bounds":"FAIL gallery action bounds");
 char name[80];snprintf(name,sizeof(name),crew?"crew-%02d.png":"gear-family-%02d.png",crew?sample:sample-64);
 pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS detail gallery capture":"FAIL detail gallery capture");},std::string(directory)+name);
 ++sample;phase=0;wait=12;
 if(sample==82){done=true;CastleReviewTrace("DONE all-companion and gear detail gallery");}
 return true;
}
