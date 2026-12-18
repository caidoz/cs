// Isolated actual native spawner/trajectory audit; never grants campaign assets.
if(review&&getenv("CS_ENEMY_PROJECTILE_REVIEW")){
 static int npc=3,pattern=0,checked=0,shooters=0,problems=0,sample=-1,hold=0;
 static bool done=false;static unsigned long long families=0;
 const auto prepare=[&](int who,int turn){
  reviewEnemyNpc=who;holdVitals=true;active=true;run=Run();run.roster=&roster;
  run.choosing=false;run.stage=0;run.wave=0;run.monsterNpc=who;run.monsterStage=0;run.monsterWave=0;run.monsterActionTurn=turn;
  run.setBattleShape(0);run.setVitals(1000000,0);run.enemyHp=run.enemyMax=1000000000;
  run.enemyAttack=100;run.groupCount=1;run.attacking=false;run.passing=false;
  entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;spinFlightFrame=-1;heroSortieAge=partySortieAge=-1;animation=0;
  waveTransition=MergeCombat::WaveTransition();enemyTurn=EnemyTurn();action=CombatAction();
  const int cmf=enemyData[who*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmfLoaded[cmf]!=cmf)CmfRead(who<0?0:cmf,cmf);
  beginEnemyTurn();
 };
 if(done)return;
 if(sample<0){
  if(npc>=std::min(gTotalEnemy,360)){
   reviewTrace("PASS native enemy projectile roster and palette audit completed");
   char report[180];snprintf(report,sizeof(report),"PROJECTILE_AUDIT cases=%d projectile_patterns=%d families=%llu",checked,shooters,families);reviewTrace(report);
   if(!(families&(1ULL<<ENEMY_SPACE2))){reviewTrace("FAIL space robot never spawns native bullets");done=true;return;}
   prepare(ENEMY_SPACE2,0);sample=0;hold=0;return;
  }
  prepare(npc,pattern);++checked;
  if(NativeEnemyProjectiles::enabled){
   ++shooters;families|=1ULL<<NativeRig::species(npc);
   char report[200];snprintf(report,sizeof(report),"PROJECTILE_AUDIT npc=%d pattern=%d spawned=%d moved=%d contacts=%d unsupported=%d",npc,pattern,NativeEnemyProjectiles::spawned,NativeEnemyProjectiles::moved,(int)NativeEnemyProjectiles::contacts.size(),NativeEnemyProjectiles::unsupported);reviewTrace(report);
   if(NativeEnemyProjectiles::unsupported||(!NativeEnemyProjectiles::moved&&!NativeEnemyProjectiles::animated)){++problems;reviewTrace("OBS native stationary or unsupported projectile source");}
  }
  if(++pattern==3){pattern=0;++npc;}return;
 }
 if(hold++==0){
  prepare(ENEMY_SPACE2,0);
  int release=0;for(int f=0;f<(int)NativeEnemyProjectiles::frames.size();++f)if(NativeEnemyProjectiles::frames[f].spawned){release=f;break;}
  const int contact=NativeEnemyProjectiles::contacts.front();
  const int frames[]={release,(release+contact)/2,contact};enemyTurn.time.elapsed=frames[sample];return;
 }
 if(hold<3)return;
 const char* names[]={"robot-bullet-launch","robot-bullet-flight","robot-bullet-impact"};reviewCapture(names[sample]);
 if(++sample<3){hold=0;return;}
 // A ranged escort must spawn from its own formation seat, and dead/stunned
 // escorts must not emit. Use an authored normal encounter, never foreign saves.
 bool groupFound=false,groupOk=false;
 for(int stage=0;stage<19&&!groupFound;++stage)for(int wave=0;wave<15&&!groupFound;++wave){
  if(RegionalEncounter::count(stage,wave)<2||RegionalEncounter::npc(stage,wave,1)!=ENEMY_SLING||RegionalEncounter::npc(stage,wave)==ENEMY_SLING)continue;
  const int leader=RegionalEncounter::npc(stage,wave);prepare(leader,0);run.encounterRules=1;run.stage=stage;run.wave=wave;run.monsterNpc=leader;run.monsterStage=stage;run.monsterWave=wave;run.groupCount=2;
  Run::DurableEnemy rangedEscort;rangedEscort.hp=rangedEscort.maxHp=1000000;rangedEscort.steps=1;run.monsterObjects={rangedEscort};beginEnemyTurn();
  bool visible=false;for(const auto& v:NativeEnemyProjectiles::visuals)visible|=NativeRig::species(v.npc)==ENEMY_SLING;
  groupOk=visible&&!run.monsterObjects.empty();if(run.monsterObjects.empty()){groupFound=true;break;}run.monsterObjects[0].hp=0;beginEnemyTurn();visible=false;
  for(const auto& v:NativeEnemyProjectiles::visuals)visible|=NativeRig::species(v.npc)==ENEMY_SLING;
  groupOk&=!visible;
  run.monsterObjects[0].hp=1000000;run.monsterObjects[0].debuff[3]=1;beginEnemyTurn();visible=false;
  for(const auto& v:NativeEnemyProjectiles::visuals)visible|=NativeRig::species(v.npc)==ENEMY_SLING;
  groupOk&=!visible;groupFound=true;
 }
 reviewTrace(groupFound&&groupOk?"PASS ranged escorts spawn native projectiles and dead escorts never shoot":"FAIL ranged escort native projectile coverage");
 // Exact physical-contact debit with the real model, and cold-save metadata.
 prepare(ENEMY_SPACE2,0);run.guard=0;run.attacking=true;run.passing=true;run.counterResolved=false;
 const long long hp=run.lives;const int turn=run.monsterActionTurn,first=enemyTurn.impacts.front();
 while(enemyTurn.time.elapsed<first-1)advanceEnemyContactBudget();
 bool ok=run.lives==hp;
 advanceEnemyContactBudget();const auto wire=run.encode();Run restored;restored.roster=&roster;
 ok=ok&&restored.decode(wire)&&restored.encode()==wire;
 while(enemyTurn.time.elapsed<enemyTurn.time.end)advanceEnemyContactBudget();
 ok=ok&&run.lives<hp&&run.monsterActionTurn==turn+1;
 reviewTrace(ok?"PASS physical robot bullets apply HP only at contacts, one counter turn and pending-save roundtrip":"FAIL projectile damage or pending persistence");
 if(problems)reviewTrace("FAIL native projectile audit has stationary or unsupported sources");
 reviewTrace("DONE enemy projectile review");done=true;return;
}
