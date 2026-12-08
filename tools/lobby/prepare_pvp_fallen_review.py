"""Promote the archived decoder into a narrowly scoped fallen-castle regression."""
from pathlib import Path
root=Path(__file__).resolve().parents[2]
text=(root/'output/qa-autonomous-5h-20261207/incomplete-public-replay/QAPvpRebuildReplay.inc').read_text(encoding='utf8')
text=text.replace('pvpRebuildReplayTour','pvpFallenReplayTour').replace('CS_QA_PVP_REBUILD_PROFILE','CS_QA_PVP_FALLEN_PROFILE')
text=text.replace('static std::string assets;','static std::string assets;static long long initialHp=0,shell=0;static bool cannonShot=false;')
start=text.index('  run.enemyGuard=')
end=text.index('\n return false;\n}',start)
text=text[:start]+'''  // Resting is session-only and is absent from normal Run save strings.
  // Derive it from the captured public HP and the unchanged actual entry pool.
  Siege::markFallen();
  if(!check(run.resting&&Siege::foe.resting,"PASS both captured heroes are fallen with surviving castle pools","FAIL captured HP does not reproduce fallen heroes"))return true;
  run.enemyGuard=run.enemyGuardMax=Siege::guardOf(Siege::foe,Siege::foeStats);
  Siege::foe.enemyGuard=Siege::foe.enemyGuardMax=Siege::guardOf(run,stats);
  initialHp=run.lives;shell=Siege::foeCannonDamage;
  const auto forecast=SiegeOpponent::forecast(Siege::foe,Siege::foeStats,shell,true);
  if(!check(run.enemyGuard==0&&Siege::foe.enemyGuard==0&&forecast.health==shell,"PASS fallen equipment no longer renews either castle guard; exact cannon forecast","FAIL fallen castle still blocks cannon"))return true;
  trace("FIXTURE actual captured stalled board and public HP; resting derived from real entry pool, no owned assets or powers granted");
  capture("qa-fallen-castle-start");Siege::startFoeTurn();phase=3;wait=0;return false;
 }
 if(phase==3){
  if(Siege::swapped&&Siege::step==Siege::Attacking&&Siege::selectedAction==ChoiceCannon&&!cannonShot){
   cannonShot=true;capture("qa-fallen-castle-cannon");return false;
  }
  if(Siege::swapped||Siege::phase!=0)return false;
  const bool valid=cannonShot&&run.lives==initialHp-shell&&Siege::foe.battleEnergy==4&&unchanged()==assets;
  if(!check(valid,"PASS actual native cannon removes exact castle HP with one action and owned assets intact","FAIL actual fallen-castle recovery contract"))return true;
  capture("qa-fallen-castle-recovered");phase=4;return false;
 }
 if(phase==4){trace("PASS fallen-castle public-state recovery");trace("DONE fallen-castle public-state recovery");return true;}
''' + text[end:]
text=text.replace('public-board rebuild replay timed out','fallen-castle public-state recovery timed out')
(root/'Classes/QAPvpFallenReplay.inc').write_text(text,encoding='utf8')
source=root/'output/qa-autonomous-5h-20261207/incomplete-public-replay/verify_pvp_rebuild.py'
script=source.read_text(encoding='utf8').replace("default='cs.qa5h.rebuild.exe'","default='cs.qa5h.fallen.exe'").replace('CS_QA_PVP_REBUILD_PROFILE','CS_QA_PVP_FALLEN_PROFILE').replace('pvp-public-rebuild-','pvp-fallen-recovery-').replace('DONE public-board rebuild replay','DONE fallen-castle public-state recovery').replace("('qa-public-rebuild-start.png','qa-public-rebuild-action.png')","('qa-fallen-castle-start.png','qa-fallen-castle-cannon.png','qa-fallen-castle-recovered.png')").replace('normal_acquisition=False,one_paid_action=True','normal_acquisition=False,exact_native_cannon_hp=True,one_paid_action=True').replace('PASS native public-board rebuild','PASS native fallen-castle recovery')
(root/'tools/lobby/verify_pvp_fallen.py').write_text(script,encoding='utf8')
print('Prepared review sources; these are explicit public-state fixtures, not natural acquisition or full-match claims')
