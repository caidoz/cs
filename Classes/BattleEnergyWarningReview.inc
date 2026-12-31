// Bounded presentation-only energy warnings; isolated review account required by caller.
if(review&&getenv("CS_ENERGY_WARNING_REVIEW")){
 static int sample=0,hold=0;static bool prepared=false;static std::string frozen;
 if(sample>=3||reviewCapturePending)return;
 if(!prepared){
  entryElapsed=introElapsed=startEventElapsed=-1;combatHudEntry=-1;animation=0;spinFlightFrame=-1;
  waveTransition=MergeCombat::WaveTransition();refillPending=false;refillElapsed=-1;pendingPass=false;
  heroSortieAge=partySortieAge=-1;combatNumbers.clear();combatNotices.clear();
  run=Run();run.roster=&roster;run.setShape(castleShape(1));
  run.choosing=false;run.attacking=false;run.unlimitedActions=false;run.lost=sample==2;
  run.setVitals(100,10);run.lives=100;run.enemyHp=run.enemyMax=1000;run.stage=1;run.wave=0;
  run.configureGroup(RegionalEncounter::npc(1,0),RegionalEncounter::count(1,0));
  run.board.clear();run.tray.clear();Block sword;sword.family=Sword;sword.x=sword.y=0;run.board.push_back(sword);
  run.battleEnergy=sample==0?5:sample==1?1:0;heartDisplay=run.battleEnergy;
  frozen=run.encode();hold=0;prepared=true;return;
 }
 if(++hold<120||combatTurnText.visible())return;
 reviewTrace(run.encode()==frozen?"PASS warning presentation preserves energy/health/board/RNG":"FAIL energy warning changed run");
 const char* names[]={"energy-full","energy-last-warning","energy-zero-game-over"};reviewCapture(names[sample]);
 prepared=false;if(++sample==3)reviewTrace("DONE energy warning review");return;
}
