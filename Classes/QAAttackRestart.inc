// Fill the owned board using real paid spins, then resolve its actual overlap.
static bool spinOverlapRestartTour(){
 static int phase=0,age=0,turnBefore=0;
 const std::string mode=getenv("CS_QA_ATTACK_RESTART");
 const bool lastEnergy=getenv("CS_QA_ATTACK_BOUNDARY")&&std::string(getenv("CS_QA_ATTACK_BOUNDARY"))=="spin-last";
 const auto checkpoint=[](){MergeRouletteSuspend();NetSuspend();trace("OBS attack restart called production NetSuspend hook");trace("OBS attack restart uses the same live-state and cache hooks as AppDelegate");};
 if(stepVisibleDrag())return false;
 if(phase==0){
  if(resumePromptOpen){tapBox(resumeChoiceBox(1));return false;}
  if(!active){if(entryChoiceOpen)tapBox(entryChoiceBox(1));else tapBox(lobbyStart(layout()));return false;}
  if(mode=="resume"){turnBefore=run.monsterActionTurn;phase=2;return false;}
  phase=1;
 }
 const bool idle=!entering()&&!introActive()&&!run.attacking&&!animation&&!spinFlying()&&!deckArriving()&&!automaticMerge.active();
 if(!idle)return false;
 if(phase==1){
  if(!run.boardResolved()&&run.tray.empty()){
   if(lastEnergy&&run.battleEnergy>0){phase=4;age=0;}
   else if(mode=="checkpoint"){
    trace(pendingPass?"OBS paid spin awaits overlap resolution":"FAIL overlap has no pending turn before interruption");
    tapBox(layout().exit);checkpoint();trace(("OBS interrupted attack "+run.encode()).c_str());capture("qa-spin-overlap-interrupted");return true;
   }
   else{phase=2;age=0;}
  }else{
   if(pendingPass)return false; // The landed spin still owes its native counter.
   if(!run.canSpin()||run.battleEnergy<=0){trace("FAIL real spins cannot reach an overlap in this account");return true;}
   turnBefore=run.monsterActionTurn;const int energy=run.battleEnergy;
   tapBox(layout().spin);if(run.battleEnergy!=energy-1){trace("FAIL overlap preparation spin rejected");return true;}
   trace(("OBS quoted attack "+run.encode()).c_str());return false;
  }
 }
 if(phase==2||phase==4){
  if(!run.boardResolved()){
   const auto l=layout();
   for(int i=(int)run.board.size()-1;i>=0;--i)if(!run.fits(run.board[i],i)){
    const Box cell=visibleCell(i,l);if(!cell.w)continue;
    queueVisibleDrag(cell,rouletteTrash(l),[](){trace("OBS overlap probe discards one actual visible card through Core");},true);return false;
   }
   trace("FAIL actual overlap has no draggable visible card");return true;
  }
  // Native crew arrivals can outlast a fixed number of QA update frames.
  // Compare actual completed paid turns, never a still-pending counter.
  if(run.monsterActionTurn<=turnBefore||pendingPass)return false;
  if(run.monsterActionTurn!=turnBefore+1){trace("FAIL paid spin counter must complete exactly once");return true;}
  if(phase==4){
   if(run.monsterActionTurn!=turnBefore+1){trace("FAIL paid preparation spin did not counter once");return true;}
   phase=1;age=0;return false;
  }
  if(lastEnergy){
   if(!run.lost||run.battleEnergy!=0||run.monsterActionTurn!=turnBefore+1){trace("FAIL final paid spin must counter once then lose on empty supply");return true;}
   trace("PASS last paid spin counters exactly once before empty-supply defeat");
  }
  tapBox(layout().exit);checkpoint();trace(("OBS settled attack "+run.encode()).c_str());capture("qa-spin-overlap-settled");return true;
 }
 return false;
}
// No battle/model injection: compare an actual paid spin with a cold restart.
static bool spinRestartTour(){
 static int phase=0,age=0,turnBefore=0;
 const std::string mode=getenv("CS_QA_ATTACK_RESTART");
 const auto suspendCheckpoint=[](){MergeRouletteSuspend();NetSuspend();trace("OBS attack restart called production NetSuspend hook");trace("OBS attack restart uses the same live-state and cache hooks as AppDelegate");};
 if(phase==0){
  if(resumePromptOpen){tapBox(resumeChoiceBox(1));return false;}
  if(!active){if(entryChoiceOpen)tapBox(entryChoiceBox(1));else tapBox(lobbyStart(layout()));return false;}
  if(mode=="resume"){turnBefore=run.monsterActionTurn;phase=3;return false;}
  if(entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active()||run.attacking||animation||automaticMerge.active()||!run.boardResolved()||!run.tray.empty())return false;
  if(!run.canSpin()){trace("FAIL actual spin restart needs an available real spin");return true;}
  turnBefore=run.monsterActionTurn;const int energy=run.battleEnergy,spins=run.spins;
  tapBox(layout().spin);
  if(run.battleEnergy!=energy-1||run.spins!=spins-1||animation<=0){trace("FAIL Core spin not accepted exactly once");return true;}
  trace(("OBS quoted attack "+run.encode()).c_str());phase=2;return false;
 }
 ++age;
 if(phase==2&&mode=="checkpoint"&&animation>0&&age>=8){
  tapBox(layout().exit);if(!quitPromptOpen){trace("FAIL spin restart pause absent");return true;}
  suspendCheckpoint();trace(("OBS interrupted attack "+run.encode()).c_str());capture("qa-spin-interrupted");return true;
 }
 const bool idle=!entering()&&!introActive()&&!run.attacking&&!animation&&!spinFlying()&&!deckArriving()&&!automaticMerge.active();
 if(idle&&run.monsterActionTurn>turnBefore&&run.tray.empty()&&!pendingPass){
  if(run.monsterActionTurn!=turnBefore+1){trace("FAIL paid spin counter must complete exactly once");return true;}
  tapBox(layout().exit);suspendCheckpoint();trace(("OBS settled attack "+run.encode()).c_str());
  trace(quitPromptOpen?"PASS actual spin restart boundary paused through Core":"FAIL settled spin pause");capture("qa-spin-settled");return true;
 }
 return false;
}
// No battle/model injection: compare one actual turn with a cold restart mid-hit.
static bool attackRestartTour(){
 static int phase=0;
 const std::string mode=getenv("CS_QA_ATTACK_RESTART");
 const std::string boundary=getenv("CS_QA_ATTACK_BOUNDARY")?getenv("CS_QA_ATTACK_BOUNDARY"):"gunner";
 if(boundary=="spin")return spinRestartTour();
 if(boundary=="spin-overlap"||boundary=="spin-last")return spinOverlapRestartTour();
 // Exercise the production background-save hook before terminating the native
 // process. A fixed wall-clock grace period cannot certify a deferred write.
 const auto suspendCheckpoint=[](){MergeRouletteSuspend();NetSuspend();trace("OBS attack restart called production NetSuspend hook");trace("OBS attack restart uses the same live-state and cache hooks as AppDelegate");};
 if(phase==0){
  if(resumePromptOpen){tapBox(resumeChoiceBox(1));return false;}
  if(!active){if(entryChoiceOpen)tapBox(entryChoiceBox(1));else tapBox(lobbyStart(layout()));return false;}
  if(mode=="resume"){phase=3;return false;}
  if(mode=="recheckpoint"){phase=2;return false;}
  if(entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active()||run.attacking||animation||!run.boardResolved()||run.tray.size())return false;
  if(mode=="prepare"){
   tapBox(layout().exit);trace(quitPromptOpen?"PASS actual attack restart preparation pauses through Core":"FAIL attack preparation pause");
   suspendCheckpoint();
   trace(("OBS prepared attack "+run.encode()).c_str());capture("qa-attack-prepared");return true;
  }
  if(boundary=="cannon"){
   Run forecast=run;const bool legal=forecast.fireCannon(stats,cannonShell());while(forecast.step()){}
   if(!legal||forecast.enemyHp<=0){trace("FAIL cannon restart requires a legal nonlethal real target");return true;}
  }
  tapBox(boundary=="cannon"?layout().cannon:layout().attack);phase=1;return false;
 }
 if(phase==1){
  if(!run.attacking)return false;
  trace(("OBS quoted attack "+run.encode()).c_str());phase=2;return false;
 }
 const bool partial=action.heroVisual&&action.planned&&action.contactIndex>0&&action.contactIndex<(int)action.contacts.size();
 const bool cannonAction=run.attacking&&action.index>=0&&action.index<(int)run.shots.size()&&run.shots[action.index].block.family<0;
 // Starter turrets have one shell, so a partial-volley boundary cannot occur.
 // Interrupt their actual flight after release and before the only impact.
 const bool cannonBoundary=cannonAction&&(action.contacts.size()==1?
  action.contactIndex==0&&action.time.elapsed>turretFire.release&&action.time.elapsed<action.contacts.front():
  action.planned&&action.contactIndex>0&&action.contactIndex<(int)action.contacts.size());
 const bool atBoundary=boundary=="first"?run.attacking&&run.nextShot==0:
  boundary=="counter"?enemyTurn.started&&enemyTurn.time.applied&&!enemyTurn.complete:
  boundary=="cannon"?cannonBoundary:
  partial&&action.caster.type==(boundary=="boomerang"?MAXX:DIANA);
 if(phase==2&&(mode=="checkpoint"||mode=="recheckpoint")&&atBoundary){
  tapBox(layout().exit);
  trace(quitPromptOpen?"PASS actual in-flight attack pauses through Core":"FAIL in-flight attack pause");
  if(boundary=="cannon"&&action.contacts.size()==1)trace("OBS cannon restart uses single-shell flight, not partial-volley coverage");
  suspendCheckpoint();
  char out[200];snprintf(out,sizeof(out),"OBS attack boundary=%s contacts=%d/%d next_shot=%d/%d hp=%lld counter=%d",boundary.c_str(),action.contactIndex,(int)action.contacts.size(),run.nextShot,(int)run.shots.size(),run.enemyHp,run.counterResolved);trace(out);
  trace(("OBS interrupted attack "+run.encode()).c_str());capture("qa-attack-interrupted");return true;
 }
 if((phase==2||phase==3)&&!run.attacking&&!animation&&!entering()&&!introActive()){
  if(mode=="checkpoint"||mode=="recheckpoint"){trace("FAIL turn settled before requested attack checkpoint");return true;}
  tapBox(layout().exit);suspendCheckpoint();trace(("OBS settled attack "+run.encode()).c_str());
  trace(quitPromptOpen?"PASS actual attack restart turn settled and paused through Core":"FAIL settled turn pause");capture("qa-attack-settled");return true;
 }
 return false;
}
