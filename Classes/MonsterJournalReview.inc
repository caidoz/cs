static bool MonsterJournalNativeReview(const char* path){
 if(!getenv("CS_MONSTER_JOURNAL_REVIEW"))return false;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(!getenv("CS_DEBUG_LOCAL_SAVE")||!account||std::string(account).find("/output/monster-journal-native-")==std::string::npos){CastleReviewTrace("FAIL journal requires isolated account");return true;}
 static int tick=0;static bool pending=false;static long long gold=0,gems=0;
 if(pending)return true;++tick;
 const auto check=[](bool ok,const char* name){CastleReviewTrace((std::string(ok?"PASS ":"FAIL ")+name).c_str());};
 const auto click=[](int command){
  for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){
   Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
   if(!core){CastleReviewTrace("FAIL journal Core missing");return;}
   cocos2d::Touch touch;touch.setTouchInfo(986,touchRect[i][0]+touchRect[i][2]/2,DY-(touchRect[i][1]-touchRect[i][3]/2));
   core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);return;
  }
  CastleReviewTrace("FAIL journal pointer target missing");
 };
 if(tick==1){
  NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);robin.railStory=RailStoryModel::Finish;
  GotoLobby();while(popUpCnt>0)ClosePopUp();robin.gold=10000;robin.coin=1000;robin.monsterJournal={};
 }
 if(tick==30){MonsterJournalOpen();check(ProgressionActiveView()==12,"separate monster journal navigation");}
 if(tick==45){check(robin.monsterJournal.kills[0]==0&&!MonsterJournal::claimable(robin.monsterJournal),"old account starts without invented kills or rewards");}
 if(tick==46)check(NetMonsterJournalRoundtripSelfTest(),"network flag23 roundtrip and old account migration");
 if(tick==50){robin.monsterJournal.kills[0]=10;gold=robin.gold;gems=robin.coin;}
 if(tick==60)click(TOUCH_FUNC_MONSTER_CLAIM);
 if(tick==65){check(robin.gold==gold+500&&robin.coin==gems+5&&robin.monsterJournal.claims[0]==1,"actual pointer grants threshold reward and receipt together");MonsterJournalCommand(TOUCH_FUNC_MONSTER_CLAIM);check(robin.gold==gold+500&&robin.coin==gems+5,"repeated claim cannot pay twice");}
 if(tick==75){
  for(int i=0;i<51;++i)robin.monsterJournal.kills[i]=Max(10,i*10);
  SaveGame();pending=true;
  cocos2d::utils::captureScreen([](bool ok,const std::string&){CastleReviewTrace(ok?"PASS journal native capture":"FAIL journal native capture");pending=false;},std::string(path)+"monster-journal.png");
 }
 if(tick==90){click(TOUCH_FUNC_MONSTER_PICK+1);check(ProgressionActiveView()==12,"monster card pointer selection");}
 if(tick==96)click(TOUCH_FUNC_POPUP_CLOSE);
 if(tick==99)check(popUpCnt==0&&ProgressionActiveView()<0,"journal back returns directly to lobby");
 if(tick==100){CastleReviewTrace("DONE monster journal native review");tick=101;}
 return true;
}
