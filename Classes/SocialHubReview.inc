// Explicit loopback SQL accounts only. Exercise real Core pointer callbacks.
static void SocialHubReviewStep(){
#ifdef GAMEDEBUG
 const char* mode=getenv("CS_SOCIAL_HUB_REVIEW"),*path=getenv("CS_CASTLE_REVIEW_PATH"),*account=getenv("CS_QA_ACCOUNT_PATH");
 if(!mode||!path||!account||std::string(account).find("/output/social-hub/")==std::string::npos||!GrowthJourneyAccountReady())return;
 static int phase=0,frames=0,wait=0;static bool done=false,capturing=false;static long long gold=0,energy=0,revision=0;static std::string assets;
 static int queuedCommand=-1,queuedPhase=0,queuedWait=0;
 static long long clockBoundary=0;static double clockWaitUntil=0;
 static std::string searchCode;
 static std::vector<long long> pagerExpected;static std::vector<int> pagerVisited;static int pagerFirst=0;static bool pagerGifts=false;
 const auto trace=[&](const std::string& v){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<v<<'\n';};
 const auto check=[&](bool ok,const char* message){trace(std::string(ok?"PASS ":"FAIL ")+message);if(!ok)done=true;return ok;};
 const auto capture=[&](const char* name){capturing=true;cocos2d::utils::captureScreen([](bool,const std::string&){capturing=false;},std::string(path)+name+".png");};
 const auto tapAt=[](float x,float y){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;cocos2d::Touch t;t.setTouchInfo(962,x,DY-y);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);return true;};
 const auto tap=[&](int command){for(const auto& r:SocialHubUi::targets)if(r.command==command)return tapAt(r.x+r.w/2,r.top-r.h/2);return false;};
 const auto qaClock=[](){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();};
 const auto captureThenTap=[&](const char* name,int command,int nextPhase,int delay){capture(name);queuedCommand=command;queuedPhase=nextPhase;queuedWait=delay;};
 if(done||capturing||wait-->0)return;if(++frames>12000){check(false,"social native timeout");return;}
 if(queuedCommand>=0){if(tap(queuedCommand)){phase=queuedPhase;wait=queuedWait;queuedCommand=-1;}return;}
 if(phase==0){if(const char* language=getenv("CS_SOCIAL_REVIEW_LANGUAGE"))option.language=std::max(0,std::min(11,atoi(language)));GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);gTutorialTouchFunc=TUTORIAL_TOUCH_FREE;phase=1;wait=30;return;}
 if(phase==1){float x,y;if(!MergeRouletteSocialEntryRect(&x,&y))return;capture("00-lobby-social-icon");phase=14;return;}
 if(phase==14){float x,y;if(!MergeRouletteSocialEntryRect(&x,&y))return;tapAt(x,y);if(!check(SocialHubIsOpen(),"Core release opens social shortcut without changing bottom navigation"))return;phase=2;wait=20;return;}
 // HTTP callbacks run before this update; Draw applies the response and rebuilds
 // its input targets afterwards. Drive Core only once that visible state exists.
 if(SocialHub::busy||SocialHub::holding()||SocialHub::result!=0||SocialHubUi::returnPage>=0)return;
 if(phase==2){if(SocialHub::people.empty()||SocialHub::code.empty())return;
  const auto r=RetroUi::Dialog(DX,DY);bool fit=true;for(const auto& t:SocialHubUi::targets)fit&=t.x>=r.x&&t.x+t.w<=r.x+r.w&&t.top<=r.top&&t.top-t.h>=r.top-r.h;
  if(!check(fit&&SocialHub::friendCount>0,"server friend list and every menu target fit fixed dialog"))return;
  if(std::string(mode)=="pagination"){
   std::ifstream f(std::string(account)+"pager-expected.txt");long long id;while(f>>id)pagerExpected.push_back(id);
   if(!check(pagerExpected.size()==51&&SocialHub::friendCount==51,"explicit 51-friend pagination fixture is loaded"))return;
   assets=QAAccountSnapshot();pagerVisited.push_back(0);phase=50;return;
  }
  if(std::string(mode)=="cap"){if(!check(SocialHub::pendingFriends==0&&SocialHub::pendingGifts>0&&SocialHub::received==10&&!SocialHub::unread(),"unavailable capped gifts do not show an actionable lobby badge"))return;gold=robin.gold;energy=robin.heart;assets=QAAccountSnapshot();if(tap(13)){phase=40;wait=15;}return;}
  if(std::string(mode)=="clock"){if(tap(12)){phase=30;wait=15;}return;}
  if(std::string(mode)=="restart"){
   std::ifstream f(std::string(account)+"social-expected.txt");std::string expected;f>>gold>>energy>>revision;f.ignore();std::getline(f,expected);
   if(!check(f.good()&&!expected.empty()&&robin.gold==gold&&robin.heart==energy&&gNetRevision>=revision&&QAAccountSnapshot()==expected,"cold restart preserves the committed wallet and every owned asset"))return;
   if(!check(SocialHub::guild.id>0&&SocialHub::received==1&&SocialHub::sent==2,"cold restart reloads guild and shared daily receipts"))return;
   if(tap(13)){phase=20;wait=15;}return;
  }
  gold=robin.gold;energy=robin.heart;assets=QAAccountSnapshot();capture("01-friends");phase=21;wait=10;return;
 }
 if(phase==3){if(tap(100))phase=4;return;}
 if(phase==4){if(!SocialHubUi::selected.id)return;captureThenTap("02-friend-profile",503,5,15);return;}
 if(phase==5){if(SocialHub::sent<1||SocialHubUi::selected.id)return;if(!check(robin.gold==gold&&robin.heart==energy&&QAAccountSnapshot()==assets,"sending free help preserves sender wallet and owned inventory"))return;if(tap(11)){phase=6;wait=15;}return;}
 if(phase==6){if(SocialHubUi::tab!=1||SocialHub::people.size()<2)return;captureThenTap("03-leaderboard",12,7,15);return;}
 if(phase==7){if(!SocialHub::guild.id||SocialHub::members.size()<2)return;if(!check(SocialHub::guild.leader==gNetUserId,"server guild exposes actual leader and member roster"))return;captureThenTap("04-guild-members",101,8,8);return;}
 if(phase==8){if(!SocialHubUi::selected.id)return;bool transfer=false,kick=false;for(const auto& t:SocialHubUi::targets){transfer|=t.command==506;kick|=t.command==507;}if(!check(transfer&&kick,"leader profile has transfer and removal controls"))return;captureThenTap("05-guild-leader-actions",510,9,8);return;}
 if(phase==9){if(tap(66)){phase=10;wait=8;}return;}
 if(phase==10){if(SocialHub::help.empty())return;captureThenTap("06-guild-help",400,11,15);return;}
 if(phase==11){if(SocialHub::help.empty()||!SocialHub::help[0].helped)return;if(!check(SocialHub::sent==2,"guild help shares the daily send budget with friend gifts"))return;if(tap(13)){phase=12;wait=15;}return;}
 if(phase==12){if(SocialHub::gifts.empty())return;gold=robin.gold;energy=robin.heart;revision=gNetRevision;captureThenTap("07-help-inbox",200,13,15);return;}
 if(phase==13){if(SocialHub::received<1){if(const char* fault=getenv("CS_SOCIAL_CLAIM_FAULT"))if(std::string(fault)=="drop-before"&&SocialHub::lastAction=="status"&&!SocialHub::gifts.empty()){if(!check(robin.gold==gold&&robin.heart==energy,"uncommitted lost request reloads without inventing a grant"))return;if(tap(200))wait=15;}return;}if(!check(robin.gold==gold+50&&robin.heart==energy+1&&gNetRevision>revision,"real claim applies one authoritative gold and overflow-energy grant"))return;std::ofstream f(std::string(account)+"social-expected.txt");f<<robin.gold<<' '<<robin.heart<<' '<<gNetRevision<<'\n'<<QAAccountSnapshot()<<'\n';f.close();capture("08-claimed");trace("DONE social hub review");done=true;}
 if(phase==20){if(SocialHubUi::tab!=3||SocialHub::lastAction!="status")return;if(!check(SocialHub::gifts.empty()&&robin.gold==gold&&robin.heart==energy,"claimed gift stays absent after restart without granting again"))return;capture("09-restart-inbox");trace("DONE social hub review");done=true;}
 if(phase==21){if(SocialHub::people.empty())return;searchCode=SocialHub::people.front().code;if(tap(23)){phase=22;wait=10;}return;}
 if(phase==22){if(!SocialHubUi::editor)return;if(!check(std::string(SocialHubUi::editor->getPlaceHolder())==GameLocalization::render(u8"닉네임 / 친구 코드"),"native search editor uses the selected locale placeholder"))return;capture("01a-friend-search-empty");phase=24;wait=5;return;}
 if(phase==24){if(!SocialHubUi::editor)return;SocialHubUi::editor->setText(searchCode.c_str());if(tap(40)){phase=23;wait=15;}return;}
 if(phase==23){if(SocialHub::lastAction!="search"||SocialHub::people.empty())return;if(!check(SocialHub::people.size()==1&&SocialHub::people[0].code==searchCode,"Core search release finds the exact server friend code"))return;captureThenTap("01b-friend-search-result",100,4,10);return;}
 if(phase==30){if(!SocialHub::guild.id||SocialHub::nextHelp<=0)return;clockBoundary=SocialHub::nextHelp;bool ready=false;for(const auto& t:SocialHubUi::targets)ready|=t.command==42;if(!check(clockBoundary>SocialHub::serverNow&&!ready,"shortened request receipt initially disables the real help control"))return;clockWaitUntil=qaClock()+(clockBoundary-SocialHub::serverNow)+2;gold=robin.gold;energy=robin.heart;assets=QAAccountSnapshot();captureThenTap("10-help-cooldown-wait",66,33,8);return;}
 if(phase==33){bool canGive=false;for(const auto& t:SocialHubUi::targets)canGive|=t.command>=400&&t.command<403;if(!check(canGive,"unexpired cached request initially permits actual help input"))return;capture("10b-help-before-expiry");phase=31;return;}
 if(phase==31){if(qaClock()<clockWaitUntil)return;bool ready=false,expiredEnabled=false;for(const auto& t:SocialHubUi::targets){ready|=t.command==42;expiredEnabled|=t.command>=400&&t.command<403;}if(!check(ready&&SocialHub::serverNow<clockBoundary,"open menu reenables the real help control after deadline without refresh"))return;if(!check(!expiredEnabled,"expired cached help requests stop accepting Core input without refresh"))return;captureThenTap("11-help-cooldown-ready",42,32,15);return;}
 if(phase==32){if(SocialHub::nextHelp<clockBoundary+28800)return;if(!check(robin.gold==gold&&robin.heart==energy&&QAAccountSnapshot()==assets,"actual post-deadline guild request preserves the wallet and owned assets"))return;capture("12-help-clock-renewed");trace("DONE social hub review");done=true;}
 if(phase==40){if(SocialHubUi::tab!=3||SocialHub::gifts.empty())return;bool canClaim=false;for(const auto& t:SocialHubUi::targets)canClaim|=t.command>=200&&t.command<202;if(!check(!canClaim&&robin.gold==gold&&robin.heart==energy&&QAAccountSnapshot()==assets,"daily cap disables actual claim input while retaining the pending gift"))return;captureThenTap("13-inbox-daily-cap",1,41,10);return;}
 if(phase==41){if(!check(!SocialHubIsOpen()&&!SocialHub::unread(),"returning to the lobby preserves the capped-gift badge state"))return;capture("14-lobby-cap-badge");trace("DONE social hub review");done=true;}
 if(phase==50||phase==51){
  const int count=pagerGifts?2:3;const int offset=SocialHubUi::page*count;
  const int size=pagerGifts?(int)SocialHub::gifts.size():(int)SocialHub::people.size();
  if(offset>=size)return;
  const int visible=std::min(count,size-offset);
  bool match=true;for(int row=0;row<visible;++row)match&=pagerFirst+row<(int)pagerExpected.size()&&(pagerGifts?SocialHub::gifts[offset+row].id:SocialHub::people[offset+row].id)==pagerExpected[pagerFirst+row];
  trace("OBS pagination expected_first="+std::to_string(pagerFirst)+" page="+std::to_string(SocialHubUi::page)+" cursor="+std::to_string(SocialHubUi::cursor));
  if(!check(match,"Core next and previous pages preserve contiguous server friend order")){capture("15-pagination-order-failed");return;}
  if(phase==50){
   if(pagerFirst+visible==(int)pagerExpected.size()){bool nextEnabled=false;for(const auto& t:SocialHubUi::targets)nextEnabled|=t.command==31;if(!check(!nextEnabled,"last friend page disables next input"))return;phase=51;}
   else{pagerFirst+=visible;pagerVisited.push_back(pagerFirst);if(!check(tap(31),"actual Core next pagination target exists"))return;wait=15;return;}
  }
  if(pagerVisited.size()>1){pagerVisited.pop_back();pagerFirst=pagerVisited.back();if(!check(tap(32),"actual Core previous pagination target exists"))return;wait=15;return;}
  bool previousEnabled=false;for(const auto& t:SocialHubUi::targets)previousEnabled|=t.command==32;
  if(!check(!previousEnabled&&QAAccountSnapshot()==assets,"all 51 friends round trip without changing wallet or owned assets"))return;
  if(!pagerGifts){captureThenTap("16-friends-pagination-round-trip",13,52,15);return;}
  capture("17-inbox-pagination-round-trip");trace("DONE social hub review");done=true;return;
 }
 if(phase==52){
  if(SocialHubUi::tab!=3||SocialHub::gifts.empty())return;
  pagerExpected.clear();pagerVisited.clear();pagerVisited.push_back(0);pagerFirst=0;pagerGifts=true;
  std::ifstream f(std::string(account)+"pager-gifts-expected.txt");long long id;while(f>>id)pagerExpected.push_back(id);
  if(!check(pagerExpected.size()==51,"explicit 51 pending gifts use the same Core pagination round trip"))return;phase=50;return;
 }
#endif
}
