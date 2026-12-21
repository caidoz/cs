// Isolated native fixtures; no attack damage or account writes.
void enemyApproachReviewStep(const Layout& l){
 static int sample=0,probe=-1;static std::string account,model;
 const bool returning=std::getenv("CS_MONSTER_RETURN_REVIEW")!=nullptr;
 const int samples=returning?8:4;
 if(reviewCapturePending||sample>=samples)return;
 const int waves[]={0,1,8,3};
 const int stages[]={0,0,0,0};
 if(probe>=0){
  // The shared target probe ends at the last drawn living escort, not leader.
  float leaderX=(float)renderedEnemyX;
  if(run.groupCount>1)for(const auto& unit:run.monsterObjects)if(unit.hp>0){leaderX+=MergeCombat::EnemyFormationSpacing*unit.steps*l.scale;break;}
  float front=leaderX;
  const auto check=[&](int npc,int seat,bool leader){
   const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
   const int m=NativeRig::idle(npc,crewPos[npc*5]);const auto* b=cmfMotionImgSize[cmf]+m*4;
   const float reach=std::max(0,(int)b[0]+b[2])*monsterZoom(l,npc,cmf,leader);
   front=std::min(front,leaderX-MergeCombat::EnemyFormationSpacing*seat*l.scale-reach);
  };
  check(combatEnemyNpc(),0,true);
  for(const auto& unit:run.monsterObjects)if(unit.hp>0)check(run.memberNpc(unit.steps),unit.steps,false);
  char geometry[200];snprintf(geometry,sizeof(geometry),"GEOMETRY sample=%d probe=%d count=%d rendered=%d stop=%.1f home=%.1f front=%.1f hero=%d",sample,probe,run.groupCount,renderedEnemyX,enemyTurn.attackX,enemyTurn.homeX,front,monsterHeroX(l));reviewTrace(geometry);
  reviewTrace(front>=monsterHeroX(l)+23*l.scale?"PASS nearest monster body stays in front of hero":"FAIL monster passed hero");
  reviewTrace(model==run.encode()&&account==QAAccountSnapshot()?"PASS approach presentation preserves model and account":"FAIL approach changed state");
  if(returning&&probe==2){
   const auto& parts=NativeRig::treeBackReviewParts;
   const bool back=renderedEnemyDir==RIGHT&&NativeRig::treeBackReviewDraws>0&&std::count(parts.begin(),parts.end(),IMG_C4_10)==2&&std::count(parts.begin(),parts.end(),IMG_C4_11)==0&&std::count(parts.begin(),parts.end(),IMG_C4_12)==0&&std::count(parts.begin(),parts.end(),IMG_C4_13)==0;
   reviewTrace(back?"PASS returning tree shows native bark back without eyes or mouth":"FAIL tree return still shows face");
  }
  char name[64];snprintf(name,sizeof(name),"enemy-front-%d-%d",sample,probe);reviewCapture(name);
  if(++probe>=3){probe=-1;if(++sample==samples){reviewTrace("DONE enemy approach review");return;}}
 }
 if(probe<0){
  run=Run();run.roster=&roster;run.stage=returning?0:stages[sample];run.wave=returning?(sample==7?3:0):waves[sample];run.choosing=false;
  run.lives=run.maxLives=10000;run.enemyHp=run.enemyMax=100000;run.livingHeroMask=7;
  run.setShape(castleShape(0));reviewEnemyNpc=returning?ENEMY_TREE+(sample<7?sample*51:0):RegionalEncounter::npc(run.stage,run.wave);
  run.configureGroup(reviewEnemyNpc,RegionalEncounter::count(run.stage,run.wave));
  entryElapsed=introElapsed=startEventElapsed=-1;animation=0;spinFlightFrame=-1;
  partySortieAge=heroSortieAge=-1;waveTransition=MergeCombat::WaveTransition();action=CombatAction();
  cuteImpactPower=0;holdVitals=true;NativeRig::treeBackReviewDraws=0;NativeRig::treeBackReviewParts.clear();beginEnemyTurn();
  const int npc=combatEnemyNpc(),cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
  const float home=run.groupCount>1?(int)(DX*.85f)+(int)(MergeCombat::BattleStartRetreat*l.scale):enemyTurn.homeX;
  const bool canMove=!enemyTurn.walkDistance.empty()&&enemyTurn.walkDistance.back()>0;
  const bool movedBefore=MergeCombat::enemyAttackPosition(home,(float)monsterHeroX(l),enemyTurn.pattern.range,monsterZoom(l,npc,cmf),canMove)<home;
  const int approach=movedBefore||enemyTurn.prepares?(int)enemyTurn.walk.size():0;
  const int back=movedBefore&&enemyTurn.back.empty()?approach:(int)enemyTurn.back.size();
  reviewTrace(enemyTurn.phases.approach==approach&&enemyTurn.phases.returnFrames==back?"PASS native approach and return timing preserved":"FAIL approach timing changed");
  model=run.encode();account=QAAccountSnapshot();probe=0;
 }
 const auto& p=enemyTurn.phases;const int times[]={p.approach/2,p.approach+p.attack/2,p.returnStart()+p.returnFrames/2};
 enemyTurn.time.elapsed=times[probe];
}
