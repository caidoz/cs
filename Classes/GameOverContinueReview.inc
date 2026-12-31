// Isolated native callback/input review; never entered by the running account.
void gameOverContinueReview(){
 static int phase=0,wait=0;static std::string before,expected;
 static long long gold=0,gems=0,energy=0;
 if(reviewCapturePending)return;
 if(phase==0){
  if(++wait<100||entering()||introActive()||startEventActive()||deckArriving()||weaponSwap.running())return;
  introElapsed=startEventElapsed=-1;animation=0;pendingPass=false;spinFlightFrame=-1;
  run.clearContacts();run.counterContacts=EnemyStrike::Budget();run.shots.clear();run.attacking=run.choosing=false;
  run.castleHealth=0;run.lives=run.guard=0;run.battleEnergy=0;run.lost=true;
  action=CombatAction();enemyTurn=EnemyTurn();entryChoiceOpen=resumePromptOpen=false;
  before=run.encode();std::ofstream(std::string(getenv("CS_MERGE_REVIEW_PATH"))+"lost-run.txt")<<before;Run healed=run;healed.continueAfterRewardedAd();expected=healed.encode();
  gold=robin.gold;gems=robin.coin;energy=robin.heart;
  phase=1;wait=0;return;
 }
 if(++wait<4)return;wait=0;
 if(phase==1){reviewCapture("continue-01-loss");phase=2;return;}
 if(phase==2){reviewTap(gameOverChoice(1));ProgressionContinueAdReviewEvent(1,true);
  {char info[240];snprintf(info,sizeof(info),"OBS pending=%d lost=%d eligible=%d mode=%d active=%d exact=%d",battleContinuePending,run.lost,run.canRewardedContinue(),option.gameMode,active,run.encode()==before);reviewTrace(info);std::ofstream(std::string(getenv("CS_MERGE_REVIEW_PATH"))+"pending-run.txt")<<run.encode();}

  reviewTrace(battleContinuePending&&run.encode()==before&&!entryChoiceOpen?"PASS actual continue input and stale reward rejected":"FAIL continue input/stale reward");
  reviewCapture("continue-02-ad-pending");phase=3;return;}
 if(phase==3){ProgressionContinueAdReviewEvent(2);reviewTrace(!battleContinuePending&&run.encode()==before?"PASS ad cancellation grants nothing":"FAIL ad cancellation");reviewCapture("continue-03-cancelled");phase=4;return;}
 if(phase==4){reviewTap(gameOverChoice(1));ProgressionContinueAdReviewEvent(3);reviewTrace(!battleContinuePending&&run.encode()==before?"PASS failed ad grants nothing":"FAIL failed ad");reviewCapture("continue-04-failed");phase=5;return;}
 if(phase==5){reviewTap(gameOverChoice(1));ProgressionContinueAdReviewEvent(1);ProgressionContinueAdReviewEvent(1);
  reviewTrace(battleContinuePending&&battleContinueGranted&&run.encode()==expected?"PASS earned callback heals exactly once and preserves encounter/deck":"FAIL earned callback");
  reviewCapture("continue-05-earned-await-dismiss");phase=6;return;}
 if(phase==6){ProgressionContinueAdReviewEvent(2);
  const bool ok=!battleContinuePending&&!run.lost&&!entryChoiceOpen&&run.encode()==expected&&robin.gold==gold&&robin.coin==gems&&robin.heart==energy;
  reviewTrace(ok?"PASS same paid run continues without admission or currency change":"FAIL continue settlement");phase=7;return;}
 if(phase==7){reviewCapture("continue-06-resumed");reviewTrace("DONE rewarded continuation review");phase=8;}
}
