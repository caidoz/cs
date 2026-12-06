bool CastleDamageNativeReview(const char* path){
 if(!getenv("CS_CASTLE_DAMAGE_REVIEW"))return false;
 static int tick=0;static bool pending=false,done=false;static long long gold=0,charged=0;
 if(pending||done)return true;++tick;
 const auto trace=[&](const char* text){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<text<<'\n';};
 const auto target=[](int part){for(const auto& t:LobbyCastleDamage::targets)if(t.part==part)return t.bounds;return Box{0,0,0,0};};
 const auto touch=[](const Box& b,bool drag=false){
  if(b.w<=0)return false;Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core)return false;const float x=b.x+b.w*.5f,y=b.y-b.h*.5f;cocos2d::Touch finger;finger.setTouchInfo(978,x,DY-y);core->onTouchBegan(&finger,nullptr);
  if(drag){finger.setTouchInfo(978,x+28,DY-y);core->onTouchMoved(&finger,nullptr);finger.setTouchInfo(978,x,DY-y);core->onTouchMoved(&finger,nullptr);}
  core->onTouchEnded(&finger,nullptr);return true;
 };
 const auto commandBox=[](int command){for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==command)return Box{touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]};return Box{0,0,0,0};};
 if(getenv("CS_REPAIR_RELOAD")){
  if(tick==1){GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);active=false;drawHandle=MD_LOBBY;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;configure();starterInteriorReveal=1;}
  if(tick==30){std::ifstream f(std::string(path)+"repair-checkpoint.txt");long long expectedGold=0,deadline=0;f>>expectedGold>>deadline;
   const auto values="OBS repair reload gold="+std::to_string(robin.gold)+" expected="+std::to_string(expectedGold)+" deadline="+std::to_string(robin.castleRepair.until[0])+" expected="+std::to_string(deadline);trace(values.c_str());
   trace(robin.gold==expectedGold&&robin.castleRepair.until[0]==deadline&&deadline>MC_knlCurrentTimeStamp()&&robin.castleRepair.damage[0]==75?"PASS repair cost timer and damage survive immediate process kill":"FAIL repair cost timer or damage lost after immediate process kill");
   trace("DONE repair restart review");done=true;}
  return true;
 }
 if(tick==1){
  NewGame();robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);robin.demoSeen[DEMO_TUTORIAL_END]=true;GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  active=false;drawHandle=MD_LOBBY;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;
  robin.castle=4;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=31;CastleMenuModel::ActualRoomSlot(robin.castleProgress,0)=5;
  robin.castleConstruction={};robin.castleRepair={};CastleRepairUpdate();robin.castleRepair.damage[0]=50;robin.castleRepair.damage[2]=25;
  robin.gold=gold=100000;robin.castleIncomeTs=MC_knlCurrentTimeStamp()+3600;robin.castleRepair.materialIncomeTs=robin.castleIncomeTs;
  configure();run.stage=4;starterInteriorReveal=1;LobbyCastleDamage::selected=-1;
 }
 if(tick==20)trace(LobbyCastleDamage::targets.size()==2&&target(0).w>0?"PASS saved damage attaches repair buttons to actual interior rooms including max level":"FAIL damaged room anchors");
 if(tick==25){const bool hit=touch(target(0),true);trace(hit&&!LobbyCastleDamage::popupOpen()&&robin.gold==gold?"PASS real Core drag never opens repair or spends gold":"FAIL repair drag");}
 if(tick==30){const bool hit=touch(target(0));trace(hit&&LobbyCastleDamage::selected==0&&robin.gold==gold?"PASS real Core release opens exact room without spending":"FAIL repair entry");}
 if(tick==40){touch(commandBox(1900000431));trace(!LobbyCastleDamage::popupOpen()&&robin.gold==gold?"PASS popup X closes without spending":"FAIL repair cancel");}
 if(tick==45){robin.gold=0;touch(target(0));}
 if(tick==55){touch(commandBox(1900000430));trace(robin.gold==0&&robin.castleRepair.until[0]==0&&LobbyCastleDamage::popupOpen()?"PASS unaffordable repair remains inspectable without mutation":"FAIL repair shortage");touch(commandBox(1900000431));robin.gold=gold;}
 if(tick==60)touch(target(0));
 if(tick==65){robin.castleRepair.damage[0]=75;touch(commandBox(1900000430));trace(robin.gold==gold&&robin.castleRepair.until[0]==0&&LobbyCastleDamage::quotedDamage==75?"PASS changed damage requotes before spending":"FAIL repair requote");}
 if(tick==66&&getenv("CS_REPAIR_CRASH")){SaveGame();NetSuspend();trace("PASS repair baseline persisted before spending");}
 if(tick==70){const int cost=CastleRepair::price(robin.castleRepair,0,5);touch(commandBox(1900000430));charged=robin.gold;trace(charged==gold-cost&&robin.castleRepair.until[0]>MC_knlCurrentTimeStamp()&&NetCastleRepairRoundtripSelfTest()?"PASS repair charges once starts real timer and survives save transport":"FAIL repair confirm");}
 if(tick==71&&getenv("CS_REPAIR_CRASH")){std::ofstream f(std::string(path)+"repair-checkpoint.txt");f<<robin.gold<<' '<<robin.castleRepair.until[0]<<'\n';trace("DONE repair claim checkpoint");done=true;return true;}
 if(tick==80){touch(commandBox(1900000430));trace(robin.gold==charged?"PASS repeated repair release cannot charge twice":"FAIL repeated repair charge");}
 if(tick==85)touch(commandBox(1900000431));
 if(tick==100){robin.castleRepair.until[0]=MC_knlCurrentTimeStamp()-1;CastleRepairUpdate();
  trace(CastleRepair::completed(robin.castleRepair,0)?"PASS completed repair keeps a durable lobby notice":"FAIL missing repair completion notice");
  // This input test checks the post-presentation lobby. The queue review drives
  // the actual completion camera and acknowledgement sequence separately.
  CastleRepairAcknowledgeCompletion(0,robin.castleRepair.until[0]);
 }
 if(tick==105){trace(!CastleRepair::damaged(robin.castleRepair,0)&&target(0).w==0&&target(2).w>0?"PASS completion clears only repaired room smoke and button":"FAIL repair completion scope");robin.castleRepair.damage[2]=0;}
 const char* shot=tick==20?"damaged-lobby.png":tick==35?"repair-popup.png":tick==50?"repair-shortage.png":tick==75?"repair-progress.png":tick==90?"repair-lobby-progress.png":tick==115?"repaired-lobby.png":nullptr;
 if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS damage capture":"FAIL damage capture")<<'\n';},std::string(path)+shot);}
 if(tick==120){trace(LobbyCastleDamage::targets.empty()?"PASS healthy castle has no repair targets":"FAIL stale repair target");trace("DONE castle damage review");done=true;}
 return true;
}
