void combatLogReview(const Layout& l){
 static int phase=0,wait=0;static float oldSlot=0;
 if(reviewCapturePending||phase>=4)return;
 if(phase==0){
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;
  waveTransition=MergeCombat::WaveTransition();run.choosing=false;run.attacking=false;
  combatLog.clear();combatNumbers.clear();combatNotices.clear();++damageNumberGroup;
  const auto before=run.encode();const auto owned=QAAccountSnapshot();
  accumulateCombatDamage(7,1,DX*.85f,l.ground+80*l.scale,0xFFE29B);
  accumulateCombatDamage(9,1,DX*.85f,l.ground+80*l.scale,0xFFE29B);
  combatLog.push(CombatLog::Absorbed,3,12,damageNumberGroup);
  combatLog.push(CombatLog::Healing,2,9,damageNumberGroup);
  combatStatusNotice(3,DX*.85f,l.ground+100*l.scale,true);
  const bool valid=before==run.encode()&&owned==QAAccountSnapshot()&&combatLog.entries.size()==4&&combatLog.entries[0].amount==16&&combatLog.entries[0].hits==2;
  reviewTrace(valid?"PASS event feed coalesces delivered hits and leaves combat and ownership unchanged":"FAIL combat feed event bridge");
  combatLog.advance(.5f);phase=1;return;
 }
 if(phase==1){reviewCapture("combat-log-results");oldSlot=combatLog.entries.back().slot;combatLog.push(CombatLog::Healing,1,18,damageNumberGroup);phase=2;return;}
 if(phase==2){if(++wait<15)return;
  reviewTrace(combatLog.entries[combatLog.entries.size()-2].slot>oldSlot?"PASS new result moves previous log lines upward":"FAIL combat feed scroll direction");
  reviewCapture("combat-log-scroll");phase=3;return;
 }
 if(phase==3){reviewTrace("DONE combat log presentation review");phase=4;}
}
