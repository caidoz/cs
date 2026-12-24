// Isolated Core input driver. Does not buy products or claim rewards.
static bool ShopSinglePageReview(const char* path){
 if(!getenv("CS_SHOP_SINGLE_REVIEW"))return false;
 static int phase=0,sample=0,wait=0;static bool pending=false,done=false;static std::string assets;
 const bool before=getenv("CS_SHOP_SINGLE_BEFORE")!=nullptr;
 const auto trace=[&](const std::string& text){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<text<<'\n';};
 const auto check=[&](bool ok,const char* text){trace(std::string(ok?"PASS ":"FAIL ")+text);if(!ok)done=true;return ok;};
 const auto point=[](float x,float y){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return;
  cocos2d::Touch touch;touch.setTouchInfo(963,x,DY-y);core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);};
 const auto tap=[&](int command){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){point(touchRect[i][0]+touchRect[i][2]/2,touchRect[i][1]-touchRect[i][3]/2);return true;}return false;};
 const auto capture=[&](const std::string& name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;},std::string(path)+name+".png");};
 const int columns[]={1,0,0,0,1,1},entries[]={0,1,2,3,3,4},views[]={9,0,1,2,10,11};
 if(done||pending||wait-->0)return true;wait=15;
 if(phase==0){
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  robin.growthPassTs=robin.heartPassTs=MC_knlCurrentTimeStamp()+30LL*86400;
  GotoLobby();while(popUpCnt)ClosePopUp();ProgressionOpen(-1);LoadoutSetOpen(false);active=false;titleLobbyClock=-1;
  resumePromptChecked=true;entryChoiceOpen=resumePromptOpen=false;
  for(int view=0;view<10;++view)ProgressionHasClaimable(view);
  cocos2d::Director::getInstance()->setDisplayStats(false);assets=QAAccountSnapshot();phase=1;wait=45;return true;
 }
 if(phase==1){
  const int col=columns[sample],entry=entries[sample];int ordinal=-1;
  for(int i=0;i<LiveOpsUi::CatalogCount(col);++i)if(LiveOpsUi::CatalogIndex(col,i)==entry)ordinal=i;
  if(!check(ordinal>=0,"requested offer is visible"))return true;
  LiveOpsUi::first[col]=std::min(ordinal,std::max(0,LiveOpsUi::CatalogCount(col)-LiveOpsUi::Slots()));
  phase=2;return true;
 }
 if(phase==2){
  const int col=columns[sample];int ordinal=-1;for(int i=0;i<LiveOpsUi::CatalogCount(col);++i)if(LiveOpsUi::CatalogIndex(col,i)==entries[sample])ordinal=i;
  const auto b=LiveOpsUi::Tile(col,ordinal-LiveOpsUi::first[col]);point(b.x+b.w/2,b.y-b.h/2);phase=3;return true;
 }
 if(phase==3){
  if(!check(popUpCnt==1&&ProgressionActiveView()==views[sample]&&!MergeRouletteLiveOpsPreviewOpen(),"one lobby release opens one live detail"))return true;
  int backs=0,inner=0;for(int i=0;i<touchIndex;++i){backs+=touchRect[i][4]==TOUCH_FUNC_POPUP_CLOSE;inner+=touchRect[i][4]==TOUCH_FUNC_PROGRESSION;}
  trace("OBS view="+std::to_string(views[sample])+" pages="+std::to_string(popUpCnt)+" back="+std::to_string(backs)+" inner="+std::to_string(inner));
  if(!check(backs==1&&inner==(before?1:0),before?"old nested back reproduced":"only one back action is registered"))return true;
  if(sample>=4&&!before)if(!check(ShopSpec::monthlyFirstVisibleDay==1&&scT[MENU_SHOP]>0,"monthly starts at day one with full scroll range"))return true;
  capture("detail-"+std::to_string(views[sample])+"-start");
  if(before){trace("DONE shop single page review");done=true;return true;}
  phase=4;return true;
 }
 if(phase==4){
  if(sample>=1){scY[MENU_SHOP]=scT[MENU_SHOP];phase=5;return true;}
  phase=6;return true;
 }
 if(phase==5){
  if(sample>=4){if(!check(ShopSpec::monthlyLastVisibleDay==30,"monthly scroll reaches day thirty"))return true;}
  else if(!check(ProgressionUi::lastVisibleTier==Progression::Tiers-1,"pass scroll reaches its final authored reward tier"))return true;
  capture("detail-"+std::to_string(views[sample])+"-end");phase=6;return true;
 }
 if(phase==6){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"single back is reachable through Core"))return true;phase=7;return true;}
 if(phase==7){
  if(!check(popUpCnt==0&&curMenu==MENU_PLAY&&ProgressionActiveView()<0,"one back returns directly to lobby"))return true;
  if(!check(QAAccountSnapshot()==assets,"preview and scrolling preserve owned assets and receipts"))return true;
  titleLobbyClock=-1;if(++sample==6)phase=8;else phase=1;
 }else if(phase==8){
  touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;ShopOpenPackageTab(0);scY[MENU_SHOP]=80;phase=9;
 }else if(phase==9){
  if(!check(tap(TOUCH_FUNC_PROGRESSION+10),"catalog reward track opens through its actual Core target"))return true;phase=10;
 }else if(phase==10){
  if(!check(ProgressionActiveView()==0&&popUpCnt==1,"catalog detail reuses the same page"))return true;
  if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"catalog detail uses its single header back"))return true;phase=11;
 }else if(phase==11){
  if(!check(curMenu==MENU_SHOP&&ProgressionActiveView()<0&&popUpCnt==1&&scY[MENU_SHOP]==80,"catalog back restores product list and scroll"))return true;
  capture("catalog-restored");phase=12;
 }else if(phase==12){
  if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"catalog has one reachable exit"))return true;phase=13;
 }else if(phase==13){
  if(!check(popUpCnt==0&&curMenu==MENU_PLAY&&QAAccountSnapshot()==assets,"catalog exit preserves account and returns to lobby"))return true;
  trace("DONE shop single page review");done=true;
 }
 return true;
}
