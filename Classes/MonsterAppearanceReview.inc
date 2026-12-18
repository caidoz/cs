// Isolated actual renderer probe: every base species must stand still throughout its fade.
void monsterAppearanceReview(){
 static int species=3,phase=0,age=0,x=0,y=0,motion=0,alpha=0;static float zoom=0;
 if(phase==3)return;
 if(phase==0){
  bool native=true;
  for(int slot:{SOLDIER,ENEMY}){
   const OBJECT saved=ao[slot];ao[slot]=OBJECT();auto& actor=ao[slot];
   actor.type=ENEMY_SNAIL;actor.active=true;actor.x=actor.nx=100;actor.y=actor.ny=200;actor.zoom=actor.defaultZoom=1.2f;actor.dirX=actor.dirF=LEFT;
   const int end=slot==SOLDIER?Max(2,FPS*9/20+8):FPS/2;
   for(int f=1;f<end;++f){RegenMove(&actor);native=native&&actor.x==100&&actor.y==200&&actor.zoom==actor.defaultZoom;}
   ao[slot]=saved;
  }
  reviewTrace(native?"PASS native enemy and summoned monster regeneration has no hop":"FAIL native monster regeneration hop");
  if(!native){phase=3;return;}phase=1;
 }
 if(phase==1){
  run=Run();run.roster=&roster;run.choosing=false;run.stage=0;run.wave=RegionalEncounter::bossOnly(species)?14:0;
  run.enemyHp=run.enemyMax=1000000;run.setVitals(1000000,0);run.configureMonster(species);run.setBattleShape(0);
  reviewEnemyNpc=species;debugFirstBoss=false;entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;
  enemyTurn=EnemyTurn();action=CombatAction();animation=0;pendingPass=false;holdVitals=true;
  waveTransition.age=MergeCombat::WaveTransition::EnterStart;age=0;alpha=0;
  cuteRecoilAge=100;weaponSwap=MergeCombat::WeaponSwap();phase=2;return;
 }
 if(reviewCapturePending){waveTransition.age=MergeCombat::WaveTransition::EnterStart+age;return;}
 ++age;
 if(age==1){x=renderedEnemyX;y=renderedEnemyY;motion=renderedEnemyMotion;zoom=renderedEnemyZoom;}
 if(!monsterDrawn||renderedEnemyX!=x||renderedEnemyY!=y||renderedEnemyMotion!=motion||renderedEnemyZoom!=zoom||renderedEnemyAlpha<alpha){
  char line[220];snprintf(line,sizeof(line),"FAIL fade moved npc=%d age=%d origin=%d,%d actual=%d,%d motion=%d/%d alpha=%d/%d",species,age,x,y,renderedEnemyX,renderedEnemyY,motion,renderedEnemyMotion,alpha,renderedEnemyAlpha);reviewTrace(line);phase=3;return;
 }
 alpha=renderedEnemyAlpha;
 if((species==ENEMY_SNAIL||species==ENEMY_FOGRA)&&(age==1||age==24)){
  char name[80];snprintf(name,sizeof(name),"monster-fade-%d-%s",species,age==1?"translucent":"color");reviewCapture(name);
 }
 if(age>=MergeCombat::WaveTransition::EnterFrames-1){
  char line[180];snprintf(line,sizeof(line),"PASS stationary fade npc=%d frames=%d x=%d y=%d zoom=%.4f alpha=%d",species,age,x,y,zoom,alpha);reviewTrace(line);
  if(++species>53){reviewTrace("DONE 51 species stationary fade native review");phase=3;return;}
  phase=1;return;
 }
 waveTransition.age=MergeCombat::WaveTransition::EnterStart+age;
}
