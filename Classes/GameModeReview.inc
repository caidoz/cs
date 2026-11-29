// Exercise production mode APIs without using defense-specific environment flags.
void gameModeReview(const Layout& l){
 static int phase=0,frames=0;static float defenseClock=0;
 static std::string turnSave;static int tutorial=0;static unsigned hints=0;
 if(reviewCapturePending||phase==9)return;
 if(phase==0){
  reviewTrace(option.gameMode==TURNRPG&&!defenseOn()?"PASS ordinary entry selects TURNRPG":"FAIL ordinary battle mode");
  reviewTrace(defenseEventAvailableId<0?"PASS defense event hidden by default":"FAIL event available without activation");
  turnSave=robin.mergeRouletteRun;tutorial=gCastleTutorialStep;hints=gCastleTutorialHints;
  reviewCapture("mode-00-turn");phase=1;return;
 }
 if(phase==1){
  leaveBattle(false);option.gameMode=ACTIONRPG;
  MergeRouletteSetDefenseEventAvailable(77,false);
  reviewTrace(!MergeRouletteBeginDefenseEvent(77)?"PASS inactive event cannot start DEFENSERPG":"FAIL inactive event gate");
  MergeRouletteSetDefenseEventAvailable(77,true);
  reviewTrace(!MergeRouletteBeginDefenseEvent(76)?"PASS event ID must match active event":"FAIL event identity gate");
  titleLobbyClock=-1;reviewTap(defenseEventBox(layout()));
  reviewTrace(active&&option.gameMode==DEFENSERPG&&defenseOn()&&MergeRouletteDefenseEventId()==77?"PASS active event selects DEFENSERPG through gameMode":"FAIL event mode entry");
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;run.choosing=false;
  reviewTrace(!MergeRouletteBeginMode(TURNRPG)&&option.gameMode==DEFENSERPG?"PASS mode cannot change underneath active battle":"FAIL active mode change");
  phase=2;return;
 }
 if(phase==2&&defense.time>1.2f){
  reviewTrace(!defense.enemies.empty()?"PASS DEFENSERPG advances realtime enemies":"FAIL defense mode dispatch");
  const bool oldReview=review;review=false;save();review=oldReview;
  reviewTrace(turnSave==robin.mergeRouletteRun?"PASS defense save guard preserves turn state outside review shortcut":"FAIL defense overwrote turn run");
  reviewCapture("mode-01-defense-event");phase=3;return;
 }
 if(phase==3){
  defenseClock=defense.time;defenseCommand(false);leaveBattle(true);
  reviewTrace(!defenseCasting&&defenseBullets.empty()?"PASS pending defense actions cleared on mode exit":"FAIL defense action leaked into turn mode");
  reviewTrace(option.gameMode==TURNRPG&&turnSave==robin.mergeRouletteRun?"PASS event exit restores TURNRPG without clearing turn save":"FAIL event exit isolation");
  reviewTrace(tutorial==gCastleTutorialStep&&hints==gCastleTutorialHints?"PASS defense event does not advance turn tutorial":"FAIL shared tutorial state");
  MergeRouletteSetDefenseEventAvailable(77,false);
  reviewTrace(!MergeRouletteBeginDefenseEvent(77)?"PASS expired event cannot restart":"FAIL expired event gate");
  reviewTrace(MergeRouletteBeginMode(TURNRPG)&&!defenseOn()?"PASS return to normal turn battle":"FAIL return to turn");
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;frames=0;phase=4;return;
 }
 if(phase==4&&++frames>30){
  reviewTrace(option.gameMode==TURNRPG&&defense.time==defenseClock?"PASS TURNRPG never advances defense clock":"FAIL mode clocks mixed");
  reviewCapture("mode-02-turn-again");phase=5;return;
 }
 if(phase==5){reviewTrace("DONE integrated game modes review");phase=9;}
}
