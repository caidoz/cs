namespace Mailbox {
static bool energyReloadReview(const char* path){
 static int step=0;static bool done=false;if(done)return true;++step;
 const auto trace=[&](const std::string& s){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<s<<'\n';};
 if(step==1){GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;refresh();}
 NetUpdate();tick();SetAlpha(32);SetColor(0);SetSectionClip(0,DY,DX,DY,true);ResetRectPoint();mustRefresh=true;
 LobbyDraw();MergeRouletteLobbyDraw();
 if(step==60){
  const long long expected=std::atoll(getenv("CS_MAILBOX_EXPECT_ENERGY"));
  trace("OBS cold mailbox energy="+std::to_string(robin.heart)+" expected="+std::to_string(expected)+" recovery_cap="+std::to_string(GetInitHeart()));
  trace(robin.heart==expected?"PASS cold mailbox reload preserves all granted energy above recovery cap":"FAIL cold mailbox reload loses granted energy above recovery cap");
  bool claimed=false;for(const auto& mail:letters)if(mail.key=="energy-test")claimed=mail.claimed>0;
  trace(claimed?"PASS cold mailbox reload preserves claimed receipt":"FAIL cold mailbox reload loses claim receipt");
  trace("DONE mailbox energy reload");done=true;
 }return true;
}
bool review(int){
 static int step=0;static bool capture=false,done=false;static long long gold=0,coin=0,energy=0;
 const char* path=getenv("CS_CASTLE_REVIEW_PATH");if(!path)return false;
 if(getenv("CS_MAILBOX_RELOAD_REVIEW"))return energyReloadReview(path);
 if(capture||done)return true;++step;
 const auto trace=[&](const char* line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* name){trace(((ok?"PASS ":"FAIL ")+std::string(name)).c_str());};
 const auto tap=[&](int command,bool drag=false){
  Box b{0,0,0,0};for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==command)b={touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]};if(!b.w)return false;
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;
  cocos2d::Touch t;const float x=b.x+b.w/2,y=b.y-b.h/2;t.setTouchInfo(976,x,DY-y);core->onTouchBegan(&t,nullptr);if(drag){t.setTouchInfo(976,x+30,DY-y);core->onTouchMoved(&t,nullptr);t.setTouchInfo(976,x,DY-y);core->onTouchMoved(&t,nullptr);}core->onTouchEnded(&t,nullptr);return true;
 };
 if(step==1){
  const char* account=getenv("CS_MAILBOX_ACCOUNT_PATH");if(!account)return false;cocos2d::FileUtils::getInstance()->setWritablePath(account);NetInit();NewGame();gNetUserId=987654321;gNetRevision=0;
  robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);robin.demoSeen[DEMO_TUTORIAL_END]=true;GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  active=false;drawHandle=MD_LOBBY;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;
  robin.castleConstruction={};robin.castleRepair={};robin.gold=gold=10000;robin.coin=coin=100;energy=robin.heart;robin.castleIncomeTs=MC_knlCurrentTimeStamp()+3600;CastleRepairUpdate();robin.castleRepair.materialIncomeTs=robin.castleIncomeTs;configure();NetMarkDirty();NetFlush();
 }
 NetUpdate();tick();SetAlpha(32);SetColor(0);SetSectionClip(0,DY,DX,DY,true);ResetRectPoint();mustRefresh=true;
 if(modal())draw();else {LobbyDraw();MergeRouletteLobbyDraw();}
 if(step==70){check(letters.size()==3&&claimable()&&unread(),"inbox loads live attachments and unread states");check(tap(Open,true)&&!opened,"Core drag does not open inbox");}
 if(step==75){check(tap(Open)&&opened,"Core release opens mailbox beside settings");}
 if(step==85){check(tap(Row)&&selected==0&&robin.gold==gold,"reading mail never grants attachments");}
 if(step==100){check(tap(Claim,true)&&!claimPending()&&robin.gold==gold,"dragging claim never grants");}
 if(step==110){check(tap(Claim),"Core release starts authoritative claim");}
 if(step==185){check(robin.gold==gold+1200&&robin.coin==coin+30&&letters[0].claimed>0,"atomic claim grants exact rewards once");RewardPopup::closeNow();}
 if(step==195){claim(0);check(!claimPending()&&robin.gold==gold+1200,"duplicate claim blocked after settlement");NetRequest(NETREQ_LOAD);}
 if(step==250){refresh();}
 if(step==270){check(letters[0].claimed>0&&robin.gold==gold+1200&&robin.coin==coin+30,"saved claim receipt survives authoritative reload");selected=1;robin.gold=GOLD_MAX;NetMarkDirty();NetFlush();}
 if(step==330){claim(1);}
 if(step==400){check(!letters[1].claimed&&robin.gold==GOLD_MAX,"capacity failure preserves full mail attachment");selected=0;}
 if(step==410){service.enabled=true;service.starts=now()-60;service.ends=now()+3600;service.title=u8"정기 서버 점검";service.message=u8"서버 안정화 작업을 진행하고 있습니다.\n점검이 끝나면 정상적으로 접속할 수 있습니다.\n점검 보상은 종료 후 우편함으로 안내해 드립니다.";}
 if(step==425){check(maintenance()&&modal(),"maintenance gates gameplay and mail claims");const auto before=robin.gold;claim(1);check(robin.gold==before&&!claimPending(),"maintenance prevents reward claim");check(touchIndex==1&&touchRect[0][4]==Retry,"maintenance screen exposes only connection retry");check(maintenanceDate(0)==u8"추후 안내"&&maintenanceDate(1)=="1970.01.01 09:00","maintenance schedule handles unknown end and fixed KST");}
 if(step==440){service.enabled=false;opened=false;}
 if(step==450){check(!modal(),"maintenance end restores lobby without discarding account");if(!getenv("CS_MAILBOX_ENERGY_BOUNDARY")){trace("DONE mailbox review");done=true;}}
 if(getenv("CS_MAILBOX_ENERGY_BOUNDARY")){
  if(step==460)check(tap(Open),"Core opens mailbox for overflow energy claim");
  if(step==470)check(tap(Row+2)&&selected==2,"Core opens real energy attachment");
  if(step==480)check(tap(Claim),"Core claims energy above natural recovery cap");
  if(step>=500&&step<550&&RewardPopup::open()&&RewardPopup::ready()){
   Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
   if(core){cocos2d::Touch t;t.setTouchInfo(977,RewardPopup::bx+RewardPopup::bw*.5f,DY-RewardPopup::by+RewardPopup::bh*.5f);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);}
  }
  if(step==550){check(letters[2].claimed&&robin.heart==energy+100&&!RewardPopup::open(),"actual energy attachment grants exactly one hundred before restart");trace(("OBS mailbox energy_expected="+std::to_string(energy+100)).c_str());}
  if(step==560)check(tap(Back),"Core returns from claimed energy detail");
  if(step==570)check(tap(Row+1)&&selected==1,"Core opens unclaimed mail before expiry");
  // Simulate a server-clock correction, without changing the machine clock or save timers.
  if(step==580)acceptStatus("{\"now\":"+std::to_string(now()+4*86400)+"}");
  if(step==590){check(!tap(Claim)&&!claimPending()&&robin.gold==GOLD_MAX,"open detail loses claim target immediately after expiry");refresh();}
  if(step==650){check(letters.size()==2&&!claimable()&&!unread(),"refresh removes expired unclaimed mail and retains claimed history");check(robin.heart==energy+100&&robin.gold==GOLD_MAX,"expiry and refresh never change owned balances");service.enabled=true;service.starts=now();service.ends=now()+2;check(maintenance(),"maintenance starts at inclusive start boundary");acceptStatus("{\"now\":"+std::to_string(now()+2)+"}");check(!maintenance(),"maintenance ends at exclusive end boundary");service.enabled=false;acceptStatus("{\"now\":"+std::to_string((long long)time(nullptr))+"}");trace("DONE mailbox review");done=true;}
 }
 const char* shot=step==65?"mailbox-lobby.png":step==80?"mailbox-list.png":step==95?"mailbox-detail.png":step==175?"mailbox-reward.png":step==405?"mailbox-received.png":step==430?"maintenance.png":step==535&&getenv("CS_MAILBOX_ENERGY_BOUNDARY")?"mailbox-energy-over-cap.png":nullptr;
 if(shot){capture=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){capture=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS capture":"FAIL capture")<<'\n';},std::string(path)+shot);}
 return true;
}
}
