// Isolated native presentation fixture. No provider session is invented.
bool TitleBrandReviewDraw(){
#ifdef GAMEDEBUG
 const char* directory=getenv("CS_TITLE_BRAND_REVIEW_PATH");
 if(!directory||!getenv("CS_DEBUG_LOCAL_SAVE")||!getenv("CS_QA_ACCOUNT_PATH")||drawHandle==MD_LOGO)return false;
 static int sample=0;static bool initialized=false,pending=false,done=false;
 static long long gold=0,coins=0;
 if(std::string(getenv("CS_QA_ACCOUNT_PATH")).find("/output/title-brand-20261221/")==std::string::npos)return false;
 const auto log=[&](const std::string& line){std::ofstream file(std::string(directory)+"checks.log",std::ios::app);file<<line<<'\n';};
 if(done)return true;
 if(!initialized){
  NewGame();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  gNetUserId=123456789;TitleLogin::requested=TitleLogin::resetPending=false;
  titleLobbyClock=-1;titleEntranceClock=3;gold=robin.gold;coins=robin.coin;initialized=true;
  cocos2d::Director::getInstance()->setDisplayStats(false);
 }
 drawHandle=MD_TITLE;keyHandle=MK_TITLE;curMenu=MENU_LOGIN;touchDisable=false;
 if(getenv("CS_TITLE_FOOTER_REVIEW")){
  TitleLogin::requested=sample>0;TitleLogin::resetPending=false;TitleLogin::elapsed=sample==2?12.:1.5;
  TitleLogin::process=sample==2?2:3;TitleLogin::processStarted=0;TitleLogin::railProgress=.5f;
  titleLobbyClock=-1;titleEntranceClock=3;option.language=0;
  DrawCastleSurvivorTitleArt();TitleLogin::Draw();VersionDraw();mustRefresh=true;++frame;
  if(pending)return true;
  const char* names[]={"login","loading","loading-delayed"};
  const std::string file=std::string(directory)+names[sample]+".png";pending=true;
  cocos2d::utils::captureScreen([file,directory](bool ok,const std::string&){
   std::ofstream out(std::string(directory)+"checks.log",std::ios::app);out<<(ok?"PASS capture ":"FAIL capture ")<<file<<'\n';
   pending=false;if(++sample==3){out<<"DONE title footer review\n";done=true;}
  },file);return true;
 }

 option.language=sample%TOTALLANGUAGE;titleEntranceClock=sample<TOTALLANGUAGE?3.f:13.f;
 const bool entrance=getenv("CS_TITLE_SETTINGS_ENTRANCE_REVIEW")!=nullptr;
 if(entrance){const float ages[]={.45f,1.50f,1.65f,1.75f,3.f};titleEntranceClock=ages[std::min(sample,4)];}
 DrawCastleSurvivorTitleArt();TitleLogin::Draw();VersionDraw();
 mustRefresh=true;++frame;
 if(pending)return true;
 if(entrance){
  bool settings=false;for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==TOUCH_FUNC_TITLE_OPTION)settings=true;
  if(settings!=(sample==4)){log("FAIL settings entrance input gating");done=true;return true;}
  const std::string file=std::string(directory)+"settings-entrance-"+std::to_string(sample)+".png";pending=true;
  cocos2d::utils::captureScreen([file,directory](bool ok,const std::string&){
   std::ofstream out(std::string(directory)+"checks.log",std::ios::app);out<<(ok?"PASS capture ":"FAIL capture ")<<file<<'\n';
   pending=false;if(++sample==5){out<<"DONE settings entrance review\n";done=true;}
  },file);return true;
 }
 if(robin.gold!=gold||robin.coin!=coins){log("FAIL title presentation changed currencies");done=true;return true;}
 bool guest=false;
 for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==TOUCH_FUNC_TITLE_LOGIN_GUEST){
  guest=true;const float dp=AdaptiveUi::state().dpPerLogical;
  if(touchRect[i][2]*dp<47.9f||touchRect[i][3]*dp<47.9f){log("FAIL guest target smaller than 48dp");done=true;return true;}
 }
 int legal=0;
 for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==TOUCH_FUNC_TITLE_TERMS_SERVICE||touchRect[i][4]==TOUCH_FUNC_TITLE_TERMS_PRIVACY){
  ++legal;if(touchRect[i][3]*AdaptiveUi::state().dpPerLogical<47.9f){log("FAIL policy target smaller than 48dp");done=true;return true;}
 }
 if(sample==0){TitleTermsCommand(TOUCH_FUNC_TITLE_TERMS_SERVICE);TitleTermsCommand(TOUCH_FUNC_TITLE_TERMS_PRIVACY);}
 if(legal!=2){log("FAIL missing direct policy links");done=true;return true;}
 if(!guest){log("FAIL guest login has no real input target");done=true;return true;}
 char name[64];snprintf(name,sizeof(name),"title-%02d-%s.png",sample%TOTALLANGUAGE,sample<TOTALLANGUAGE?"arrival":"cruise");
 const std::string file=std::string(directory)+name;pending=true;
 cocos2d::utils::captureScreen([file,directory](bool ok,const std::string&){
  std::ofstream out(std::string(directory)+"checks.log",std::ios::app);out<<(ok?"PASS capture ":"FAIL capture ")<<file<<'\n';
  pending=false;if(++sample==2*TOTALLANGUAGE){out<<"PASS title languages and cruise preserve currencies and real input targets\nDONE title brand review\n";done=true;}
 },file);
 return true;
#else
 return false;
#endif
}
