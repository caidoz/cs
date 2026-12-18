// Real Core navigation over every authored rail entry; never claims or buys.
#include "Data/LobbyLiveOps.h"
#include "Text.h"
#include <fstream>
static void LiveOpsReadonlyReviewStep(Core* core){
#ifdef GAMEDEBUG
 if(!getenv("CS_QA_LIVEOPS_READONLY"))return;
 const char* path=getenv("CS_CASTLE_REVIEW_PATH"),*account=getenv("CS_QA_ACCOUNT_PATH");
 if(!path||!account||std::string(account).find("/output/rail-story/qa10h-liveops-")==std::string::npos||!GrowthJourneyAccountReady())return;
 static int phase=0,column=0,index=0,delay=0,frames=0;static bool done=false,pending=false;static std::string assets;
 const auto trace=[&](const std::string& value){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<value<<'\n';};
 const auto check=[&](bool ok,const char* value){trace(std::string(ok?"PASS ":"FAIL ")+value);if(!ok)done=true;return ok;};
 const auto point=[&](float x,float y){cocos2d::Touch t;t.setTouchInfo(965,x,DY-y);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);};
 const auto tap=[&](int cmd){for(int n=touchIndex-1;n>=0;--n)if(touchRect[n][4]==cmd){const auto& r=touchRect[n];point(r[0]+r[2]/2,r[1]-r[3]/2);return true;}return false;};
 const auto rect=[&](int command){float x,y;if(!MergeRouletteLiveOpsReviewRect(column,command,&x,&y))return false;point(x,y);return true;};
 if(done||pending||delay-->0)return;
 if(++frames>18000){check(false,"read-only rail navigation timeout");return;}
 if(phase==0){
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);gTutorialTouchFunc=TUTORIAL_TOUCH_FREE;
  if(const char* version=getenv("CS_QA_EXPECTED_VERSION"))if(!check(std::string(textId[TEXT_VERSION])==std::string("ver ")+version,"native display label matches the configured Android release version"))return;
  for(int v=0;v<10;++v)ProgressionHasClaimable(v);assets=QAAccountSnapshot();
  bool unique=true;for(int i=0;i<LobbyLiveOps::Count(0);++i)unique&=std::string(LobbyLiveOps::At(0,i).id)!="siege";
  if(!check(unique,"event rail excludes the duplicate siege entry"))return;
  phase=1;delay=40;return;
 }
 if(phase==1){
  if(getenv("CS_QA_RETAIL_CATALOG"))while(index<LobbyLiveOps::Count(column)){
   bool exposed=false;for(int n=0;n<LobbyLiveOps::DisplayCount(column,true);++n)exposed|=LobbyLiveOps::DisplayIndex(column,n,true)==index;
   if(exposed)break;++index;
  }
  if(index>=LobbyLiveOps::Count(column)){if(column==0){column=1;index=0;}else {check(QAAccountSnapshot()==assets,"all rail previews preserve wallet owned items fragments and claim receipts");trace("DONE read-only rail review");done=true;return;}}
  if(!rect(index)){rect(-1);delay=12;return;}phase=2;delay=16;return;
 }
 const auto& entry=LobbyLiveOps::At(column,index);
 const bool liveEvent=column==0&&(index<=4||entry.route==LobbyLiveOps::Monsters);
 const bool liveProduct=column==1&&LobbyLiveOps::ActualProduct(index);
 const bool monthly=column==1&&(index==3||index==4);
 if(phase==2){
  bool correct=true;
  if(liveEvent)correct=index==4?JourneyUi::open:popUpCnt>0&&ProgressionActiveView()==(entry.route==LobbyLiveOps::Monsters?12:index==0?7:index-1);
  else if(liveProduct)correct=popUpCnt>0&&((index==12||index==13)?ProgressionActiveView()<0:ProgressionActiveView()==(index==0?9:index==5?0:3));
  else correct=MergeRouletteLiveOpsPreviewOpen();
  trace("OBS rail entry "+std::to_string(column)+":"+std::to_string(index)+" id="+entry.id+" progression="+std::to_string(ProgressionActiveView()));
  if(!check(correct,"rail icon opens its actual live view or authored proposal"))return;
  pending=true;char name[80];std::snprintf(name,sizeof(name),"rail-%d-%02d.png",column,index);
  cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+name);
  phase=3;delay=8;return;
 }
 if(phase==3){if(!liveEvent&&!liveProduct&&!monthly){if(!check(rect(-3),"proposal navigation uses its drawn Core release target"))return;phase=4;delay=15;return;}phase=5;return;}
 if(phase==4){float x,y;const bool destination=entry.route==LobbyLiveOps::Expedition&&column==0?MergeRouletteLiveOpsReviewRect(column,-2,&x,&y):popUpCnt>0;
  if(!check(destination&&!MergeRouletteLiveOpsPreviewOpen(),"proposal opens the existing related menu without a reward"))return;phase=5;return;
 }
 if(phase==5){
  if(JourneyUi::open){for(const auto& r:JourneyUi::targets)if(r.cmd==1){point(r.x+r.w/2,r.top-r.h/2);delay=12;return;}return;}
  if(rect(-2)){delay=12;return;}
  if(popUpCnt||ProgressionActiveView()>=0){if(tap(TOUCH_FUNC_POPUP_CLOSE)){delay=12;return;}return;}
  if(!check(QAAccountSnapshot()==assets,"closing this rail destination preserves all owned assets and receipts"))return;
  ++index;phase=1;delay=12;return;
 }
#endif
}
