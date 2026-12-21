void combatTextReview(const Layout& l){
 static int phase=0,warmup=0;static std::string model,account;
 if(reviewCapturePending||phase>=14)return;
 if(phase==0){
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;
  waveTransition=MergeCombat::WaveTransition();run.choosing=false;run.attacking=false;
  if(++warmup<120)return; // Let the real boarding/costume/vitals synchronization settle first.
  combatNumbers.clear();combatNotices.clear();combatLog.clear();combatTurnText.reset();
  model=run.encode();account=QAAccountSnapshot();++damageNumberGroup;
  const bool zero=std::getenv("CS_COMBAT_ZERO_REVIEW")!=nullptr;
  combatLog.push(CombatLog::Healing,2,zero?0:122,damageNumberGroup);
  combatLog.push(CombatLog::StrengthUp,2,37,damageNumberGroup);
  combatLog.push(CombatLog::ShieldRestored,2,zero?0:64,damageNumberGroup);
  combatLog.advance(.12f);
  reviewTrace(model==run.encode()&&account==QAAccountSnapshot()?"PASS stat sprite feed preserves combat model and ownership":"FAIL stat sprite model changed");
  phase=1;return;
 }
 if(phase==1){reviewCapture("combat-text-stats");phase=2;return;}
 const int step=(phase-2)/2;
 if(phase%2==0){
  combatLog.clear();combatTurnText.reset();combatTurnText.show(step>=3);
  combatTurnText.age=step%3==0?.055f:step%3==1?.24f:.435f;
  ++phase;return;
 }
 static const char* names[]={"player-turn-in","player-turn-hold","player-turn-out","enemy-turn-in","enemy-turn-hold","enemy-turn-out"};
 reviewCapture(names[step]);++phase;
 if(phase==14){
  if(model!=run.encode()){reviewTrace(("MODEL before "+model).c_str());reviewTrace(("MODEL after "+run.encode()).c_str());}
  reviewTrace(model==run.encode()&&account==QAAccountSnapshot()?"PASS turn sprite motion preserves combat model and ownership":"FAIL turn sprite model changed");
  reviewTrace("DONE combat text sprite review");
 }
}
