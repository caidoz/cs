bool RailDayReviewAt(int sample);
extern float titleEntranceClock;
static bool RailDayNativeReview(const char* path){
 if(!getenv("CS_RAIL_DAY_REVIEW"))return false;
 static int tick=0;static bool pending=false;if(pending)return true;++tick;
 if(tick==1){NewGame();robin.railStory=18;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);}
 const int sample=tick==15?0:tick==35?1:tick==55?2:tick==75?3:tick==95?4:-1;
 if(sample>=0)CastleReviewTrace(RailDayReviewAt(sample)?"PASS visual time leaves game clocks and rewards intact":"FAIL day clock");
 if(tick==95&&!DebugControlsOpen())DebugControlsToggle();
 if(tick==115){if(DebugControlsOpen())DebugControlsToggle();TitleLoginReset();drawHandle=MD_TITLE;titleEntranceClock=5;CastleReviewTrace(RailDayReviewAt(1)?"PASS title uses the same visual clock":"FAIL title day clock");}
 if(tick==135)CastleReviewTrace(RailDayReviewAt(3)?"PASS title uses the same visual clock":"FAIL title night clock");
 const char* name=tick==25?"dawn.png":tick==45?"day.png":tick==65?"evening.png":tick==85?"night.png":tick==105?"clock-controls.png":tick==125?"title-day.png":tick==145?"title-night.png":nullptr;
 if(name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS day cycle capture":"FAIL day capture");},std::string(path)+name);}
 if(tick==155)CastleReviewTrace("DONE rail day review");return true;
}
