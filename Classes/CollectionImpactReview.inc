bool CollectionImpactReviewChecks(int step);
static bool CollectionImpactReview(const char* path){
 if(!getenv("CS_COLLECTION_IMPACT_REVIEW"))return false;
 static int tick=0;static bool pending=false;if(pending)return true;++tick;
 if(tick==1){NewGame();robin.railStory=18;robin.progression[Progression::WaveWins]=15;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);}
 const int step=tick==10?0:tick==25?1:tick==40?2:tick==55?3:tick==65?4:tick==67?5:tick==69?6:tick==78?7:tick==83?8:tick==90?9:tick==96?10:-1;
 if(step>=0){char note[64];snprintf(note,sizeof(note),"OBS collection fixture step=%d",step);CastleReviewTrace(note);CastleReviewTrace(CollectionImpactReviewChecks(step)?"PASS collection motion state and grant guards":"FAIL collection motion state");}
 const char* shot=tick==16?"vault-impact.png":tick==30?"vault-settled.png":tick==46?"expedition-impact.png":tick==66?"rare-right.png":tick==68?"rare-left.png":tick==80?"rare-settled.png":tick==85?"rare-idle.png":nullptr;
 if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS collection impact capture":"FAIL collection capture");},std::string(path)+shot);}
 if(tick==100)CastleReviewTrace("DONE collection impact review");
 return true;
}
