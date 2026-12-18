// Isolated native claim/restart checks. Page navigation is setup; claims use Core.
#include "SeasonPass.h"
#include "AttendanceCalendar.h"
#include "CastleRoomGrowth.h"
#include "NativeSkillObjects.h"
#include "MergeExpeditionModel.h"
#include "MaterialEconomy.h"
#include "QAAccountSnapshot.h"
#include <fstream>
static bool QARewardRestart(const char* path){
 const char* source=getenv("CS_QA_REWARD_RESTART");if(!source)return false;
 static int step=0;static bool done=false;static long long gold=0,coin=0,energy=0;
 if(done)return true;++step;const std::string kind=source;const bool reload=getenv("CS_QA_REWARD_RELOAD")!=nullptr;
 if(step==1){const char* account=getenv("CS_QA_ACCOUNT_PATH");if(!account||std::string(account).find("/output/reward-restart/")==std::string::npos||std::string(account).find("/account-")==std::string::npos){CastleReviewTrace("FAIL reward QA requires a named isolated output account");done=true;return true;}}
 const auto check=[&](bool ok,const char* name){CastleReviewTrace(((ok?"PASS ":"FAIL ")+std::string(name)).c_str());};
 const auto snapshot=[](){return QAAccountSnapshot();};
 if(step==20&&reload){std::ofstream f(std::string(path)+"actual-reload.txt");f<<snapshot()<<'\n';}
 const auto tap=[&](int command){float x=0,y=0;bool found=false;
  for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){x=touchRect[i][0]+touchRect[i][2]/2;y=touchRect[i][1]-touchRect[i][3]/2;found=true;break;}
  if(!reload&&found){std::ofstream f(std::string(path)+"claim-target.txt");f<<x<<' '<<y;}
  if(reload&&!found){std::ifstream f(std::string(path)+"claim-target.txt");found=bool(f>>x>>y);}
  if(found){
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;
  cocos2d::Touch t;t.setTouchInfo(979,x,DY-y);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);return true;}return false;};
 if(step==1){
  const bool replay=nativeSkillObjectReplay;nativeSkillObjectReplay=true;
  const bool blocked=!GameSaveAllowed()&&!NetCheckpoint()&&!NetRequest(NETREQ_SAVE);nativeSkillObjectReplay=replay;
  check(blocked,"temporary presentation cannot checkpoint account state");
  if(!reload){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);robin.gold=10000;robin.coin=100;robin.heart=GetInitHeart()+20;
   const auto now=MC_knlCurrentTimeStamp();robin.heartTimeStamp=now+3600;robin.castleIncomeTs=now+3600;robin.castleRepair.materialIncomeTs=now+3600;
   SeasonPass::sync(robin.progression,now);robin.progression[SeasonPass::AdventureBase]=0;robin.progression[Progression::WaveWins]=Progression::threshold(0,0);robin.progression[Progression::Adventure]=Progression::threshold(0,0);}
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
 }
 if(kind=="server-maintenance"){
  if(step==30){std::ifstream f(getenv("CS_QA_EXPECT_ACCOUNT"));std::string expected;std::getline(f,expected);
   check(reload&&!Mailbox::maintenance()&&!NetLoginUsesLocalData()&&gNetUserId>0,"actual maintenance end restarts authenticated online bootstrap");
   check(!expected.empty()&&snapshot()==expected,"maintenance bootstrap recovery preserves complete account assets");
   cocos2d::utils::captureScreen([](bool ok,const std::string&){CastleReviewTrace(ok?"PASS maintenance recovery capture":"FAIL maintenance recovery capture");},std::string(path)+"maintenance-recovered.png");
   CastleReviewTrace("DONE reward cold restart");done=true;
  }
  return true;
 }
 if(kind=="server-mail"){
  static int phase=0,wait=0;static bool sawReveal=false,retried=false;static long long beforeHammer=0;static std::string expected,baseline;
  sawReveal|=SharedRewardOpen();
  if(step%300==0)CastleReviewTrace(("OBS server mail phase="+std::to_string(phase)+" user="+std::to_string(gNetUserId)+" loaded="+std::to_string(Mailbox::loaded)+" working="+std::to_string(Mailbox::working)+" statusBusy="+std::to_string(Mailbox::statusBusy())+" netBusy="+std::to_string(NetIsBusy())+" local="+std::to_string(NetLoginUsesLocalData())+" letters="+std::to_string(Mailbox::letters.size())+" notice="+Mailbox::notice).c_str());
  const auto exists=[&](const char* name){std::ifstream f(std::string(path)+name);return f.good();};
  const auto capture=[&](const char* name){cocos2d::utils::captureScreen([](bool ok,const std::string&){CastleReviewTrace(ok?"PASS real server mail capture":"FAIL real server mail capture");},std::string(path)+name);};
  if(step==10){
   if(reload){std::ifstream f(std::string(path)+"mail-expected.txt");std::getline(f,expected);Mailbox::refresh();phase=7;}
   else{gold=robin.gold;coin=robin.coin;energy=robin.heart;beforeHammer=robin.hammer;baseline=snapshot();SaveGame();NetCheckpoint();phase=1;}
  }
  if(phase==1&&!NetIsBusy()&&gNetRevision>0){std::ofstream f(std::string(path)+"mail-owner.txt");f<<gNetUserId;phase=2;}
  if(phase==2&&exists("mail-ready.txt")){Mailbox::refresh();phase=3;}
  if(phase==3&&Mailbox::loaded&&Mailbox::letters.size()==1&&!Mailbox::working){
   check(Mailbox::claimable()&&Mailbox::unread(),"real SQL delivery appears as claimable unread mail");
   if(tap(1900000800)){check(Mailbox::opened,"Core opens real server inbox");phase=4;wait=0;}
  }
  if(phase==4&&++wait>12){if(tap(1900000820)){check(Mailbox::selected==0&&robin.gold==gold,"Core reads real mail without granting attachments");phase=5;wait=0;}}
  if(phase==5&&++wait>15&&!Mailbox::working){capture("server-mail-detail.png");if(tap(1900000804)){check(Mailbox::claimPending(),"Core queues authoritative mail claim after save flush");phase=6;}}
  if(phase==6&&getenv("CS_QA_MAIL_UNCOMMITTED")&&!retried&&exists("claim-reconciliation-list.txt")&&!Mailbox::claimPending()&&!Mailbox::working&&Mailbox::letters.size()==1){
   check(!Mailbox::letters[0].claimed&&snapshot()==baseline&&!sawReveal,"undelivered claim reconciles without granting or inventing reward presentation");
   if(tap(1900000804)){check(Mailbox::claimPending(),"Core retries uncommitted real mail claim");retried=true;}
  }
  if(phase==6&&!Mailbox::claimPending()&&!Mailbox::working&&Mailbox::letters.size()==1&&Mailbox::letters[0].claimed){
   check(robin.gold==gold+1200&&robin.coin==coin+30&&robin.heart==energy+100&&robin.hammer==beforeHammer+7,"real server claim grants all four exact attachments once");
   expected=snapshot();std::ofstream f(std::string(path)+"mail-expected.txt");f<<expected<<'\n';phase=8;wait=0;
  }
  if(phase==8&&++wait>150){
   if(SharedRewardOpen()){
    Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
    if(core){cocos2d::Touch t;t.setTouchInfo(980,DX/2,DY-44*DX/640.f);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);}
   }else{check(sawReveal&&snapshot()==expected,"actual mail reward reveal and Core confirmation preserve exact grant without duplication");capture("server-mail-claimed.png");CastleReviewTrace("DONE reward claim checkpoint");done=true;}
  }
  if(phase==7&&Mailbox::loaded&&!Mailbox::working&&Mailbox::letters.size()==1){
   check(!expected.empty()&&snapshot()==expected&&Mailbox::letters[0].claimed&&!Mailbox::claimable(),"new native process restores complete SQL mail grant and claimed receipt");
   if(tap(1900000800)){phase=9;wait=0;}
  }
  if(phase==9&&++wait>12){if(tap(1900000820)){phase=10;wait=0;}}
  if(phase==10&&++wait>20){tap(1900000804);phase=11;wait=0;}
  if(phase==11&&++wait>20){check(snapshot()==expected&&!Mailbox::claimPending()&&Mailbox::letters[0].claimed,"Core tap on claimed mail cannot queue or grant attachments after restart");capture("server-mail-reloaded.png");CastleReviewTrace("DONE reward cold restart");done=true;}
  return true;
 }
 if(kind=="iap-rewrite"){
  static int phase=0;static std::string expected;
  if(step==10){
   if(reload){std::ifstream f(std::string(path)+"iap-expected.txt");std::getline(f,expected);phase=3;}
   else{SaveGame();NetCheckpoint();phase=1;}
  }
  if(phase==1&&!NetIsBusy()&&gNetRevision>0){std::ofstream f(std::string(path)+"iap-owner.txt");f<<gNetUserId<<'\n'<<NetPlatformName();phase=2;}
  if(phase==2){std::ifstream ready(std::string(path)+"iap-ready.txt");if(ready.good()){
   std::ofstream journal(cocos2d::FileUtils::getInstance()->getWritablePath()+IAP_JOURNALFILE);
   journal<<"#iap\t1\n";
   for(const char* prefix:{"qa-rejected-","qa-unconfigured-"})journal<<IAPSTATE_BOUGHT<<'\t'<<IAP_GRID_32<<'\t'<<MC_knlCurrentTimeStamp()<<'\t'<<prefix<<gNetUserId<<"\tnot-a-store-receipt\n";
   journal.close();expected=snapshot();std::ofstream f(std::string(path)+"iap-expected.txt");f<<expected<<'\n';IapInit();
   check(IapPendingCount()==2,"two synthetic receipts load before real terminal rejection");phase=4;
  }}
  if(phase==3&&!NetIsBusy()&&NetLastRequest()==NETREQ_PURCHASE&&NetLastResult()==NETRESULT_ERR_NETWORK){
   check(IapPendingCount()==1&&!expected.empty()&&snapshot()==expected,"cold retry rewrites only acknowledged rejected receipt and preserves unrelated pending receipt and all assets");
   CastleReviewTrace("DONE reward cold restart");done=true;
  }
  return true;
 }
 if(kind=="iap-pending"){
  static int phase=0,attempts=0;static bool observed=false;static std::string expected;
  if(step==10){
   if(!reload){SaveGame();NetCheckpoint();std::ofstream journal(cocos2d::FileUtils::getInstance()->getWritablePath()+IAP_JOURNALFILE);
    journal<<"#iappending\t1\n"<<IAPSTATE_BOUGHT<<'\t'<<IAP_GRID_32<<'\t'<<MC_knlCurrentTimeStamp()<<"\tqa-unconfigured-"<<gNetUserId<<"\tnot-a-store-receipt\n";journal.close();IapInit();
    expected=snapshot();std::ofstream f(std::string(path)+"iap-expected.txt");f<<expected<<'\n';
   }else{std::ifstream f(std::string(path)+"iap-expected.txt");std::getline(f,expected);}
   check(IapPendingCount()==1&&!IapCanPurchase(IAP_GRID_32),"existing IAP journal loads while new unconfigured cash sales remain disabled");
   check(!expected.empty()&&snapshot()==expected,"pending receipt bootstrap preserves exact account assets");phase=1;
  }
  if(phase==1){
   if(NetIsBusy())observed=false;
   if(!NetIsBusy()&&NetLastRequest()==NETREQ_PURCHASE&&NetLastResult()==NETRESULT_ERR_NETWORK&&!observed){observed=true;++attempts;
    check(IapPendingCount()==1&&snapshot()==expected,"actual server HTTP503 retains pending store receipt without granting or consuming assets");
   }
   if(attempts>=(reload?1:2)){CastleReviewTrace(reload?"DONE reward cold restart":"DONE reward claim checkpoint");done=true;}
  }
  return true;
 }
 if(kind=="profile-roundtrip"){
  if(step==20){
   check(reload,"profile audit loads a real isolated save without NewGame");
   SaveGame();NetCheckpoint();std::string value=snapshot()+"|worn=";
   for(int h=0;h<TOTALCHAR;++h)for(int slot=0;slot<TOTALEQUIP;++slot){const auto& it=robin.charData[h].equip[slot];value+=";"+std::to_string(h)+":"+std::to_string(slot)+":";
    if(it.type==EMPTY||it.lv<=0){value+="empty";continue;}
    value+=std::to_string(it.type)+","+std::to_string(it.detail)+","+std::to_string(it.grade)+","+std::to_string(it.lv)+","+std::to_string(it.cooldown)+","+std::to_string(it.id);
    for(int o=0;o<12;++o)if(it.option[o][0]!=EMPTYINT)value+=",o"+std::to_string(o)+":"+std::to_string(it.option[o][0])+":"+std::to_string(it.option[o][1]);
    for(int o=0;o<MAXSOCKET;++o)if(it.socket[o]!=EMPTYINT)value+=",s"+std::to_string(o)+":"+std::to_string(it.socket[o]);
   }
   std::ofstream f(std::string(path)+"full-profile.txt");f<<value<<'\n';
   std::ofstream receipt(std::string(path)+"raid-proof.txt");receipt<<robin.castleRepair.raidProofDay;
   std::ofstream weapon(std::string(path)+"worn-weapon.txt");weapon<<ao[PLAYER].equip[EQUIP_WEAPON].id<<','<<ao[PLAYER].equip[EQUIP_WEAPON].cooldown;
   if(const char* expectedPath=getenv("CS_QA_EXPECT_ACCOUNT")){std::ifstream before(expectedPath);std::string expected;std::getline(before,expected);check(!expected.empty()&&value==expected,"real SQL roundtrip preserves complete owned inventory and worn identities stats options and enhancement");}
   else CastleReviewTrace("PASS captured complete local profile and worn identities for SQL roundtrip");
   CastleReviewTrace("DONE reward cold restart");done=true;
  }
  return true;
 }
 if(kind=="save-ack-loss"){
  static int phase=0,wait=0;static std::string expected,externalExpected;
  const auto signal=[&](const char* name){std::ofstream f(std::string(path)+name);f<<1;};
  const auto exists=[&](const char* name){std::ifstream f(std::string(path)+name);return f.good();};
  if(!gNetUserId&&!NetIsBusy()){NetRequest(NETREQ_LOGIN);return true;}
  const bool foreign=getenv("CS_QA_SAVE_FAULT")&&std::string(getenv("CS_QA_SAVE_FAULT")).find("foreign-")==0;
  const bool firstJob=getenv("CS_QA_SAVE_TRANSACTION")&&std::string(getenv("CS_QA_SAVE_TRANSACTION"))=="first-construction";
  const auto transportState=[&](){auto value=snapshot();if(firstJob){const auto& j=robin.castleConstruction;value+="|room="+std::to_string(CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0))+","+std::to_string(j.started)+","+std::to_string(j.until)+","+std::to_string(j.committed);}return value;};
  const auto preserved=[&](){return firstJob?transportState()==expected&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==(foreign?0:1):foreign?robin.gold==10007&&robin.heart==GetInitHeart()+20&&ShopHasClaimableSupply():snapshot()==expected&&!ShopHasClaimableSupply();};
  if(step==10){
   if(firstJob){if(!reload){robin.castle=0;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=1;robin.castleConstruction={};for(int t:{ITEM_IRON,ITEM_LEATHER,ITEM_CLOTH,ITEM_WOOD})GetItem(t,1,0,0,1000,false);CastleReviewTrace("FIXTURE isolated online account receives construction materials; real first-job duration remains three seconds");}
    touchFunc(TOUCH_FUNC_POPUP_CASTLEMENU);PlayKey(PLAYER);systemKey=0;if(!reload)CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE);
   }else{touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;ProgressionOpen(10);}
  }
  if(reload){
   if(step==20){std::ifstream f(std::string(path)+"live-reward-account.txt");std::getline(f,expected);check(!expected.empty()&&preserved(),foreign?"cold transport recovery preserves authoritative external revision":"cold transport recovery preserves newer local reward after unknown save acknowledgement");}
   if(step>=90&&!NetIsBusy()&&(exists("reward-saved.txt")||exists("authority-loaded.txt"))){check(preserved(),foreign?"external grant cannot be overwritten by older unsent local cache":"cold recovered Core reward and receipt reach cloud without duplicate claim");CastleReviewTrace("DONE reward claim checkpoint");done=true;}
   return true;
  }
  if(phase==0&&step>=30&&!NetIsBusy()&&gNetRevision>=1){long long owner=111;std::ifstream ownerFile(std::string(path)+"expected-user.txt");if(ownerFile)ownerFile>>owner;check(owner>0&&gNetUserId==owner,"transport fixture saves only its authenticated isolated account");gold=robin.gold;energy=robin.heart;externalExpected=transportState();externalExpected.replace(0,externalExpected.find(','),"10007");signal("armed.txt");SaveGame();NetFlush();phase=1;}
  else if(phase==1&&exists("request-held.txt")){
   if(firstJob){check(tap(TOUCH_FUNC_CASTLE_NEW_CONFIRM),"Core starts first construction while older real HTTP save is held");check(CastleConstructionBusy()&&robin.gold==gold-120&&robin.castleConstruction.until-robin.castleConstruction.started==3,"real three-second construction starts with exactly one quoted charge");phase=3;}
   else{check(tap(TOUCH_FUNC_SHOP_MONTHLY_CLAIM),"Core claims daily free supply while earlier real HTTP save is held");
    check(robin.gold==gold+300&&robin.heart==energy+5&&!ShopHasClaimableSupply(),"reward and claim receipt commit while save acknowledgement is unknown");
    expected=snapshot();std::ofstream f(std::string(path)+"live-reward-account.txt");f<<expected<<'\n';signal("release-response.txt");phase=2;wait=0;}
  }else if(phase==3&&firstJob&&robin.castleConstruction.committed){
   check(robin.gold==gold-120&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==1,"first construction finishes before held HTTP acknowledgement without second charge");
   expected=foreign?externalExpected:transportState();std::ofstream f(std::string(path)+"live-reward-account.txt");f<<expected<<'\n';signal("release-response.txt");phase=2;wait=0;
  }else if(phase==2){++wait;
   if(wait>120&&!NetIsBusy()&&(exists("reward-saved.txt")||exists("conflict-loaded.txt")||exists("authority-loaded.txt"))){
    check(preserved(),foreign?"uncertain save cannot overwrite a newer external grant":"lost HTTP save acknowledgement preserves newer Core reward and claim receipt");
    signal("native-finished.txt");CastleReviewTrace("DONE reward claim checkpoint");done=true;
   }else if(wait>2400){check(false,"HTTP save fault resolves within forty seconds");signal("native-finished.txt");done=true;}
  }
  return true;
 }
 if(kind=="income-job"){
  static long long bank=0;static std::string expected;
  const auto state=[&](){return snapshot()+"|income-room="+std::to_string(CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0))+","+std::to_string(robin.castleGoldCarry);};
  if(step==5&&!reload){robin.castle=0;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=1;robin.castleConstruction={};robin.castleRepair={};CastleRepairUpdate();robin.gold=GOLD_MAX;
   for(int type:{ITEM_IRON,ITEM_LEATHER,ITEM_CLOTH,ITEM_WOOD})GetItem(type,1,0,0,1000,false);
   robin.castleIncomeTs=MC_knlCurrentTimeStamp()-INCOME_MAX_SEC;robin.castleRepair.materialIncomeTs=MC_knlCurrentTimeStamp()+3600;bank=CastleIncomeNow();SaveGame();NetCheckpoint();}
  if(step==20){if(reload){std::ifstream f(std::string(path)+"income-job-expected.txt");std::getline(f,expected);check(!expected.empty()&&state()==expected,"real income construction completion survives immediate kill with exact assets and bank balance");CastleReviewTrace("DONE reward cold restart");done=true;}
   else{touchFunc(TOUCH_FUNC_POPUP_CASTLEMENU);PlayKey(PLAYER);systemKey=0;}}
  if(step==35&&!reload)CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE);
  if(step==50&&!reload){check(tap(TOUCH_FUNC_CASTLE_NEW_CONFIRM),"Core starts real timed income facility upgrade at full wallet");check(CastleConstructionBusy()&&!robin.castleConstruction.committed&&robin.gold==GOLD_MAX-120&&robin.castleConstruction.until-robin.castleConstruction.started==3,"income construction charges quote once before real first three-second timer");}
  if(step>50&&!reload&&robin.castleConstruction.committed){check(CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==1&&robin.castleGoldCarry>=bank&&robin.gold==GOLD_MAX-120,"actual timed upgrade retains eight-hour bank without hidden wallet payout");
   CastleReviewTrace(("OBS real timer started="+std::to_string(robin.castleConstruction.started)+" until="+std::to_string(robin.castleConstruction.until)+" now="+std::to_string(MC_knlCurrentTimeStamp())+" bank="+std::to_string(bank)).c_str());
   std::ofstream f(std::string(path)+"income-job-expected.txt");f<<state()<<'\n';CastleReviewTrace("DONE reward claim checkpoint");done=true;}
  return true;
 }
 if(kind=="room-job"||kind=="turret-job"||kind=="expansion-job"){
  const int jobKind=kind=="room-job"?CastleConstruction::Room:kind=="turret-job"?CastleConstruction::Turret:CastleConstruction::Expansion;
  const auto state=[&](){const auto& j=robin.castleConstruction;std::string value=snapshot()+"|castle="+std::to_string(robin.castle)+","+std::to_string(robin.castleProgress.owned);
   for(int r=0;r<CastleMenuModel::ActualRoomCount(robin.castle);++r)value+=","+std::to_string(CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,r));
   value+="|turret="+std::to_string(CastleMenuModel::TurretLevel(robin.castleProgress,robin.castle));
   return value+"|job="+std::to_string(j.kind)+","+std::to_string(j.castle)+","+std::to_string(j.part)+","+std::to_string(j.level)+","+std::to_string(j.paidGold)+","+std::to_string(j.started)+","+std::to_string(j.until)+","+std::to_string(j.committed);};
  if(step==5&&!reload){robin.castle=6;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=127;robin.gold=10000000;
   robin.castleConstruction={};robin.castleRepair={};CastleRepairUpdate();robin.castleIncomeTs=robin.castleRepair.materialIncomeTs=MC_knlCurrentTimeStamp()+3600;
   for(int type:{ITEM_IRON,ITEM_LEATHER,ITEM_CLOTH,ITEM_WOOD})GetItem(type,1,0,0,1000,false);
   if(jobKind==CastleConstruction::Expansion){for(int r=0;r<CastleMenuModel::ActualRoomCount(6);++r)CastleMenuModel::ActualRoomSlot(robin.castleProgress,r)=5;CastleMenuModel::Turret(robin.castleProgress,6)=5;}
   SaveGame();NetSuspend();CastleReviewTrace("PASS synthetic construction baseline persisted before spending");
  }
  if(step==20){if(reload){std::ofstream actual(std::string(path)+"construction-actual.txt");actual<<state()<<'\n';std::ifstream f(std::string(path)+"construction-expected.txt");std::string expected;std::getline(f,expected);check(!expected.empty()&&state()==expected,"construction gold materials levels and paid receipt survive immediate termination");CastleReviewTrace("DONE reward cold restart");done=true;}
   else{touchFunc(TOUCH_FUNC_POPUP_CASTLEMENU);PlayKey(PLAYER);systemKey=0;}}
  if(step==35&&!reload)CastleMenuCommand(jobKind==CastleConstruction::Room?TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE:jobKind==CastleConstruction::Turret?TOUCH_FUNC_CASTLE_NEW_UPGRADE:TOUCH_FUNC_CASTLE_NEW_SELECT);
  if(step==50&&!reload){check(tap(TOUCH_FUNC_CASTLE_NEW_CONFIRM),"Core confirms real construction quote");check(robin.castleConstruction.kind==jobKind&&CastleConstructionBusy()&&!robin.castleConstruction.committed,"construction charges now and defers actual upgrade");std::ofstream f(std::string(path)+"construction-expected.txt");f<<state()<<'\n';CastleReviewTrace("DONE reward claim checkpoint");done=true;}
  return true;
 }
 if(kind=="rebase-cap"){
  if(step==20&&!reload){
   robin.castle=1;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=3;robin.castleRepair={};CastleRepairUpdate();
   robin.gold=GOLD_MAX;robin.castleIncomeTs=MC_knlCurrentTimeStamp()-INCOME_MAX_SEC;
   const auto pending=CastleIncomeNow(),rate=CastleIncomePerHour(),cap=CastleIncomeCap();const int interval=CastleEnergyRecoverySeconds();
   int part=-1;for(int r=0;r<CastleRoomGrowth::Count(1);++r)if(CastleRoomGrowth::Room(1,r).effect==CastleRoomGrowth::Income){part=r;break;}
   check(part>=0&&pending>0,"synthetic capacity fixture locates actual income facility and banked production");
   if(part>=0)CastleMenuModel::ActualRoomSlot(robin.castleProgress,part)=1;
   CastleProductionRebase(rate,interval,cap);
   CastleReviewTrace(("OBS income rebase pending="+std::to_string(pending)+" retained="+std::to_string(CastleIncomeNow())+" wallet="+std::to_string(robin.gold)).c_str());
   check(robin.gold==GOLD_MAX&&CastleIncomeNow()>=pending,"income rate change preserves earned gold when wallet is full");
   const auto bank=CastleIncomeNow();for(int i=0;i<20;++i)CastleProductionRebase(CastleIncomePerHour(),CastleEnergyRecoverySeconds(),CastleIncomeCap());
   check(CastleIncomeNow()==bank&&robin.gold==GOLD_MAX,"repeated rate checks do not mint income or credit full wallet");
   const auto grownRate=CastleIncomePerHour(),grownCap=CastleIncomeCap();if(part>=0)CastleMenuModel::ActualRoomSlot(robin.castleProgress,part)=0;
   CastleProductionRebase(grownRate,interval,grownCap);check(CastleIncomeNow()>=pending,"rate reduction retains already earned production");
   {
    std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const auto now=MC_knlCurrentTimeStamp();
    robin.castleGoldCarry=100;robin.castleIncomeTs=now-650;if(part>=0){CastleMenuModel::ActualRoomSlot(robin.castleProgress,part)=1;robin.castleRepair.damage[part]=50;robin.castleRepair.until[part]=now-100;}
    const auto damagedRate=CastleIncomePerHour(),damagedCap=CastleIncomeCap();
    CastleRepairUpdate();const auto restoredRate=CastleIncomePerHour(),restoredCap=CastleIncomeCap();
    const auto earnedBefore=100+Min(Max(0LL,damagedCap-100),damagedRate*550/3600);
    const auto expected=earnedBefore+Min(Max(0LL,restoredCap-earnedBefore),restoredRate*100/3600);
    check(robin.gold==GOLD_MAX&&robin.castleGoldCarry==expected&&damagedRate!=restoredRate,"elapsed income repair retains split-rate earnings without capped-wallet payout");
    robin.castleIncomeTs=now-INCOME_MAX_SEC*2;check(CastleIncomeNow()==Max(robin.castleGoldCarry,CastleIncomeCap()),"retained balance counts toward eight-hour bank capacity");
    robin.castleGoldCarry=CastleIncomeCap()+123;check(CastleIncomeNow()==robin.castleGoldCarry,"reduced capacity retains old earnings while pausing new accrual");
    robin=*saved;
   }
   SaveGame();NetCheckpoint();std::ofstream f(std::string(path)+"production-expected.txt");f<<snapshot()<<'|'<<robin.castleGoldCarry<<'\n';CastleReviewTrace("DONE reward claim checkpoint");done=true;
  }
  if(step==20&&reload){std::ifstream f(std::string(path)+"production-expected.txt");std::string expected;std::getline(f,expected);check(snapshot()+"|"+std::to_string(robin.castleGoldCarry)==expected,"banked production survives cold restart after rate change");}
  if(step==35&&reload){const auto before=robin.castleGoldCarry;check(tap(TOUCH_FUNC_CASTLE_INCOME),"Core attempts collection with full gold wallet");check(robin.castleGoldCarry==before&&robin.gold==GOLD_MAX,"full-wallet collection preserves banked earnings");}
  if(step==49&&reload){gold=robin.gold=GOLD_MAX-CastleIncomeNow()-100;energy=CastleIncomeNow();}
  if(step==50&&reload)check(tap(TOUCH_FUNC_CASTLE_INCOME),"Core collects retained earnings after wallet has room");
  if(step==51&&reload){check(robin.gold==gold+energy&&robin.castleGoldCarry==0&&CastleIncomeNow()==0&&SharedRewardOpen(),"retained banked gold grants once through shared collection only");CastleReviewTrace("DONE reward cold restart");done=true;}
  return true;
 }
 if(kind=="production"||kind=="production-cap"){
  static std::string before;static long long goldStamp=0,materialStamp=0;const bool capped=kind=="production-cap";
  const auto state=[&](){return snapshot()+"|production="+std::to_string(robin.castleIncomeTs)+","+std::to_string(robin.castleRepair.materialIncomeTs);};
  if(step==5&&!reload){check(NetDailySupplySelfTest(),"native protocol restores independent gold clock and preserves legacy clock when flags are absent");for(int type:{ITEM_IRON,ITEM_LEATHER,ITEM_CLOTH,ITEM_WOOD})GetItem(type,1,0,0,100,false);
   if(capped)for(int i=0;i<GetMaxInven();++i)if(robin.inven[i].type==ITEM_WOOD&&robin.inven[i].detail==0)robin.inven[i].count=MAXNUM-1;
   robin.castleIncomeTs=MC_knlCurrentTimeStamp()-650;robin.castleRepair.materialIncomeTs=MC_knlCurrentTimeStamp()-MaterialEconomy::ProductionSeconds-50;SaveGame();NetSuspend();}
  if(step==20&&reload){std::ofstream actual(std::string(path)+"production-actual.txt");actual<<state()<<'\n';std::ifstream f(std::string(path)+"production-expected.txt");std::string expected;std::getline(f,expected);check(!expected.empty()&&state()==expected,"production balances materials and both clocks survive immediate termination");CastleReviewTrace("DONE reward cold restart");done=true;}
  if(step==49&&!reload){before=state();gold=robin.gold;goldStamp=robin.castleIncomeTs;materialStamp=robin.castleRepair.materialIncomeTs;}
  if(step==50&&!reload)check(tap(TOUCH_FUNC_CASTLE_INCOME),"Core attempts actual mixed castle production collection");
  if(step==51&&!reload){
   if(capped)check(state()==before&&!SharedRewardOpen(),"last material stack capacity rejects entire production and preserves both clocks");
   else{check(robin.gold==gold+CastleIncomePerHour()*(robin.castleIncomeTs-goldStamp)/3600&&GetItemCount(ITEM_IRON,0,0)==102&&GetItemCount(ITEM_WOOD,0,0)==102&&GetItemCount(ITEM_LEATHER,0,0)==101&&GetItemCount(ITEM_CLOTH,0,0)==101,"actual collection grants exact gold and all four real materials");
    check(robin.castleRepair.materialIncomeTs==materialStamp+MaterialEconomy::ProductionSeconds&&SharedRewardOpen(),"production retains partial progress and opens one shared reward reveal");}
   std::ofstream f(std::string(path)+"production-expected.txt");f<<state()<<'\n';CastleReviewTrace("DONE reward claim checkpoint");done=true;
  }
  return true;
 }
 if(kind=="expedition"||kind=="expedition-cap"||kind=="expedition-gold-cap"){
  static std::string before;static int gear=0;const bool capped=kind!="expedition";
  const auto gearCount=[](){int count=0;for(int i=0;i<GetMaxInven();++i)if(IsEquipItemType(robin.inven[i].type)&&robin.inven[i].count>0)count+=robin.inven[i].count;return count;};
  if(step==5&&!reload){for(int type:{ITEM_IRON,ITEM_LEATHER,ITEM_CLOTH,ITEM_WOOD})GetItem(type,1,0,0,100,false);
   if(kind=="expedition-cap")for(int i=0;i<GetMaxInven();++i)if(robin.inven[i].type==ITEM_WOOD&&robin.inven[i].detail==0)robin.inven[i].count=MAXNUM-1;
   if(kind=="expedition-gold-cap")robin.gold=GOLD_MAX;
   SaveGame();NetSuspend();}
  if(step==20&&reload){std::ifstream f(std::string(path)+"expedition-expected.txt");std::string expected;std::getline(f,expected);check(!expected.empty()&&snapshot()==expected,"expedition wallet energy gear and materials survive immediate termination");CastleReviewTrace("DONE reward cold restart");done=true;}
  if(step==35&&!reload){gold=robin.gold;energy=robin.heart;gear=gearCount();check(MergeRouletteEntryChoiceReview(20)&&robin.gold==gold&&robin.heart==energy,"Core opens expedition preparation without spending");}
  if(step==50&&!reload){before=snapshot();check(MergeRouletteEntryChoiceReview(21),"Core confirms actual expedition");}
  if(step==51&&!reload){if(capped){check(before==snapshot()&&!SharedRewardOpen(),"full final material rejects expedition and restores energy gold earlier materials and random gear");check(MergeRouletteEntryChoiceReview(22),"rejected expedition keeps preparation open and shows a timed failure reason");}
   else{const auto power=std::max(0LL,GetCombatPower(&ao[PLAYER]));const auto& row=MergeExpedition::rowFor(power);bool materials=true;for(int f=0;f<4;++f)materials=materials&&GetItemCount(MaterialFamilyType(f),0,0)==100+MaterialEconomy::expedition(f,MergeExpedition::tierFor(power)).count;
    check(robin.gold==gold+row.gold&&robin.heart==energy-MergeExpedition::Cost&&gearCount()==gear+row.cards&&materials&&SharedRewardOpen(),"expedition charges ten energy once and grants quoted gold gear and four materials");}
   std::ofstream f(std::string(path)+"expedition-expected.txt");f<<snapshot()<<'\n';CastleReviewTrace("DONE reward claim checkpoint");done=true;}
  return true;
 }
 if(kind=="hero-seen"){
  if(step==5&&!reload){check(GrantHeroFragments(DIANA,100,false)&&IsGetHero(DIANA),"fixture unlocks gunner through real fragment transaction");SaveGame();NetSuspend();}
  if(step==20&&reload){std::ifstream f(std::string(path)+"hero-seen-expected.txt");std::string expected;std::getline(f,expected);check(robin.heroUnlockSeen==2&&!expected.empty()&&snapshot()==expected,"acknowledged hero presentation and owned gear survive immediate termination");CastleReviewTrace("DONE reward cold restart");done=true;}
  if(step==100&&!reload)check(tap(1900000820),"Core acknowledges actual hero acquisition presentation");
  if(step==101&&!reload){check(robin.heroUnlockSeen==2,"hero presentation marks only acknowledged hero as seen");std::ofstream f(std::string(path)+"hero-seen-expected.txt");f<<snapshot()<<'\n';CastleReviewTrace("DONE reward claim checkpoint");done=true;}
  return true;
 }
 if(kind=="battle-reward"){
  if(step==20){const char* expectedPath=getenv("CS_QA_EXPECT_ACCOUNT");std::ifstream f(expectedPath?expectedPath:"");std::string expected;std::getline(f,expected);check(reload&&!expected.empty()&&snapshot()==expected,"actual battle reward assets survive immediate termination before chest opening");CastleReviewTrace("DONE reward cold restart");done=true;}
  return true;
 }
 if(kind=="repair"){
  if(step==20){
   if(!reload){robin.castle=1;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=3;robin.castleRepair={};CastleRepairUpdate();
    int part=-1;for(int r=0;r<CastleRoomGrowth::Count(1);++r)if(CastleRoomGrowth::Room(1,r).effect==CastleRoomGrowth::EnergyCapacity){part=r;break;}
    check(part>=0,"fixture locates actual energy capacity room");if(part<0){done=true;return true;}
    CastleMenuModel::ActualRoomSlot(robin.castleProgress,part)=5;const auto now=MC_knlCurrentTimeStamp();
    robin.castleRepair.damage[part]=50;robin.castleRepair.until[part]=now-100;robin.heartTimeStamp=now-1100;robin.heart=GetInitHeart()+100;energy=robin.heart;
    const int before=CastleEnergyRecoverySeconds(),capacityBefore=GetInitHeart();CastleRepairUpdate();
    CastleReviewTrace(("OBS repair energy before="+std::to_string(energy)+" after="+std::to_string(robin.heart)+" interval="+std::to_string(before)+"->"+std::to_string(CastleEnergyRecoverySeconds())).c_str());
    check(before==CastleEnergyRecoverySeconds()&&GetInitHeart()>capacityBefore,"elapsed repair restores energy capacity with fixed recovery speed");check(robin.heart==energy,"repair completion preserves banked reward energy");
    robin.castleRepair.damage[part]=50;robin.castleRepair.until[part]=now-100;robin.heartTimeStamp=now-1100;robin.heart=3;
    const long long expected=Min((long long)GetInitHeart(),3LL+GetHeartAmount()*(1000/before));CastleRepairUpdate();
    check(robin.heart==expected&&robin.heart<GetInitHeart(),"below cap repair preserves earned recovery and fractional time");
    robin.heart=energy;robin.heartTimeStamp=now+3600;
   }else{std::ifstream f(std::string(path)+"expected.txt");std::string expected;std::getline(f,expected);check(!expected.empty()&&snapshot()==expected,"cold repair restart preserves rewards and receipt");}
  }
  if(step==70){if(!reload){SaveGame();NetSuspend();std::ofstream f(std::string(path)+"expected.txt");f<<snapshot()<<'\n';}CastleReviewTrace(reload?"DONE reward cold restart":"DONE reward claim checkpoint");done=true;}
  return true;
 }
 if(kind=="inventory"){
  static long long sale=0;static int sold=-1,kept=-1,material=-1;
  if(step==20){
   if(reload){std::ifstream f(std::string(path)+"expected.txt");std::string expected;std::getline(f,expected);check(!expected.empty()&&snapshot()==expected,"cold restart preserves overflow inventory and material boundary");}
   else {
    // Synthetic capacity fixture only; no claim about acquiring this inventory normally.
    GetItem(ITEM_IRON,1,0,0,1,false);material=itemObj;robin.inven[material].count=MAXNUM-2;
    check(GetItem(ITEM_IRON,1,0,0,1,false)&&robin.inven[material].count==MAXNUM-1,"material stack accepts last representable gameplay quantity");
    const auto before=snapshot();check(!GetItem(ITEM_IRON,1,0,0,1,false)&&snapshot()==before,"full material stack rejects whole grant without changing assets");
    for(int i=0;i<TOTALINVENTORY;++i)if(robin.inven[i].type==EMPTY){MakeItem(&robin.inven[i],ITEM_SWORD,1,0,0,0);robin.inven[i].count=1;robin.inven[i].id=800000+i;robin.inven[i].locked=true;++robin.count;}
    const int slots=GetMaxInven();check(GetItem(ITEM_SWORD,1,0,0,1,false)&&GetMaxInven()==slots+1,"full legacy bag allocates new owned equipment overflow slot");sold=itemObj;robin.inven[sold].cooldown=6;
    check(GetItem(ITEM_SWORD,1,0,0,1,false)&&GetMaxInven()==slots+2,"consecutive overflow rewards remain separate owned items");kept=itemObj;robin.inven[kept].locked=true;
    long long quantity=0;sale=EquipmentSaleQuote(&quantity);gold=robin.gold;check(quantity==1&&sale>0&&EquipmentCanSell(sold)&&!EquipmentCanSell(kept),"sale quote includes enhanced unworn overflow gear and excludes locked gear");
    touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;
   }
  }
  if(!reload&&step==40)check(tap(TOUCH_FUNC_EQUIPTAB_SELL),"Core opens overflow equipment sale preview");
  if(!reload&&step==55)check(tap(TOUCH_ALERT_ITEMSELL),"Core confirms quoted enhanced overflow gear sale");
  if(step==70){if(!reload){check(robin.gold==gold+sale&&robin.inven[sold].type==EMPTY&&robin.inven[kept].count==1&&robin.inven[kept].locked&&robin.inven[material].count==MAXNUM-1,"overflow sale pays exact quote and preserves locked gear and capped materials");SaveGame();NetSuspend();std::ofstream f(std::string(path)+"expected.txt");f<<snapshot()<<'\n';}CastleReviewTrace(reload?"DONE reward cold restart":"DONE reward claim checkpoint");done=true;}
  return true;
 }
 const bool paidPass=kind=="pass-paid"||kind=="collection-paid"||kind=="boss-paid",growth=kind=="hero-growth";
 const int paidIndex=kind=="collection-paid"?1:kind=="boss-paid"?2:0;
 const int view=paidPass?paidIndex:growth?3:kind=="supply"?10:kind=="attendance"?7:kind=="pass"?0:8;
 const int command=kind=="supply"?TOUCH_FUNC_SHOP_MONTHLY_CLAIM:TOUCH_FUNC_PROGRESSION+(paidPass?60:growth?90:kind=="attendance"?159+AttendanceCalendar::current(robin.progression,MC_knlCurrentTimeStamp()):kind=="pass"?40:120);
 if(step==5&&!reload){
  // Explicit paid-entitlement fixture; not a real store payment.
  if(paidPass){robin.progressionOwned[paidIndex]=SeasonPass::id(MC_knlCurrentTimeStamp());robin.progression[SeasonPass::baseIndex(paidIndex)]=0;
   robin.progression[paidIndex==1?SeasonPass::CollectionCards:paidIndex==2?Progression::BossWins:Progression::WaveWins]=Progression::threshold(paidIndex,0);}
  if(growth)robin.progressionOwned[3]=1;
 }
 if(step==10){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;}
 if(step==20){
  if(reload){std::ifstream f(std::string(path)+"expected.txt");std::string expected;std::getline(f,expected);check(!expected.empty()&&snapshot()==expected,"cold restart preserves complete reward balances inventory fragments and claim marks");}
  gold=robin.gold;coin=robin.coin;energy=robin.heart;ProgressionOpen(view);
  if(!reload&&getenv("CS_QA_REWARD_CRASH")){SaveGame();NetSuspend();CastleReviewTrace("PASS crash fixture persisted before claiming reward");}
 }
 if(step==50){const auto before=snapshot();const bool hit=tap(command);
  if(reload)check(hit&&snapshot()==before,"Core retry after restart cannot grant twice");else check(hit,"Core release reaches real reward claim");
 }
 if(step==70){
  if(!reload){
   const auto now=MC_knlCurrentTimeStamp();bool claimed=false;
   if(kind=="supply")claimed=!ShopHasClaimableSupply()&&robin.gold==gold+300&&robin.heart==energy+5;
   else if(kind=="attendance"){const int date=AttendanceCalendar::current(robin.progression,now);const auto r=AttendanceCalendar::reward(date,30);claimed=!ProgressionHasClaimable(7)&&robin.gold==gold+r.gold&&robin.coin==coin+r.gems&&robin.heart==energy+r.energy;}
   else if(kind=="pass"||paidPass||growth){const auto r=growth?Progression::heroReward(0):Progression::reward(paidIndex,0,paidPass);const int receipt=growth?Progression::HeroClaims:(paidPass?Progression::PaidClaims:Progression::FreeClaims)+paidIndex;claimed=(robin.progression[receipt]&1)&&robin.gold==gold+r.gold&&robin.coin==coin+r.gems&&robin.heart==energy+r.energy;}
   else claimed=!ProgressionHasClaimable(8)&&robin.progression[Progression::ChestDay]==Progression::day(now)&&robin.heroFragments[1]==HeroFragmentPacing::dailyChest(DIANA)&&robin.heroFragments[2]==0;
   check(claimed,"real claim commits exact reward and corresponding receipt");SaveGame();if(!getenv("CS_QA_REWARD_CRASH"))NetSuspend();
   std::ofstream f(std::string(path)+"expected.txt");f<<snapshot()<<'\n';
  }else check(robin.gold==gold&&robin.coin==coin&&robin.heart==energy,"duplicate retry leaves all currencies unchanged");
  CastleReviewTrace(reload?"DONE reward cold restart":"DONE reward claim checkpoint");done=true;
 }
 return true;
}
