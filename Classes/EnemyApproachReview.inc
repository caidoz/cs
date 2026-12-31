// Isolated native fixtures; no attack damage or account writes.
void enemyAllAttackReviewStep(){
 static int npc=getenv("CS_MONSTER_AUDIT_BEGIN")?atoi(getenv("CS_MONSTER_AUDIT_BEGIN")):TOTALCHAR,turn=0,power=100,phase=0,cases=0,issues=0;static long long hp=0,guard=0,quote=0;static int hits=0;
 const int last=getenv("CS_MONSTER_AUDIT_END")?atoi(getenv("CS_MONSTER_AUDIT_END")):NPC_CAPTAIN;
 if(reviewCapturePending||npc>=last)return;
 if(phase==0){
  run=Run();run.roster=&roster;run.stage=0;run.wave=getenv("CS_MONSTER_AUDIT_WAVE")?atoi(getenv("CS_MONSTER_AUDIT_WAVE")):14;run.choosing=false;run.drafted=true;run.setBattleShape(0,0);run.enemyHp=run.enemyMax=1000000;run.enemyAttack=power;run.setVitals(100000,0);run.guard=0;run.setCastleHealth(100000);run.monsterActionTurn=turn;run.attacking=true;
  HeroFragmentsEnsure();robin.heroFragments[DIANA]=robin.heroFragments[MAXX]=100;
  run.attacking=false;reviewEnemyNpc=npc;run.configureGroup(npc,getenv("CS_ENEMY_SEQUENCE_REVIEW")?3:1);run.monsterActionTurn=turn;run.attacking=true;
  if(run.ship.active){const int broken=turn>=2?4:turn==1?2:0;for(int part=0;part<broken;++part)run.ship.hitPart(part,run.ship.cannon[part]);run.enemyHp=run.ship.health();}
  if(run.broodBoss()&&run.groupCount==1){run.completeCounterEffects();run.monsterActionTurn=turn;}
  if(getenv("CS_ENEMY_SEQUENCE_DEAD_MIDDLE"))for(auto& unit:run.monsterObjects)if(unit.steps==1)unit.hp=0;
  entryElapsed=introElapsed=startEventElapsed=-1;spinFlightFrame=-1;heroSortieAge=partySortieAge=-1;waveTransition=MergeCombat::WaveTransition();action=CombatAction();holdVitals=true;animation=0;
  combatNumbers.clear();cuteBursts.clear();cuteHitStop=0;heroHpHold=-1;
  beginEnemyTurn();hp=run.lives;guard=run.guard;quote=run.counterDamage();hits=0;phase=1;return;
 }
 if(phase==1){
  if(enemyTurn.time.elapsed==0){char row[220];snprintf(row,sizeof(row),"REAR_PARTY x=%.1f/%.1f/%.1f visible=%d/%d/%d",drawnPartyX[0],drawnPartyX[1],drawnPartyX[2],drawnPartyVisible[0],drawnPartyVisible[1],drawnPartyVisible[2]);reviewTrace(row);}
  // Advance the actual native contact delivery to its next contact, then let
  // the simulator draw that exact frame before continuing the same action.
  const int before=enemyTurn.hitsShown;
  while(!enemyTurn.time.finished()&&enemyTurn.hitsShown==before){
   if(enemyTurn.contactDriven)advanceEnemyContactBudget();
   else {enemyTurn.time.advance();if(enemyTurn.time.applied&&!run.counterResolved){run.counterattack();enemyTurn.hitsShown=1;}}
   if(!getenv("CS_MONSTER_AUDIT_FAST")&&BossAttack::species(npc)==ENEMY_CASTLE_BOSS1&&enemyTurn.time.elapsed%32==1&&enemyTurn.time.elapsed<=305){char name[96];snprintf(name,sizeof(name),"debrion-pattern-%d-power-%d-frame-%03d",turn,power,enemyTurn.time.elapsed);reviewCapture(name);break;}
  }
  hits+=enemyTurn.hitsShown-before;
  if(enemyTurn.time.finished())phase=2;
  if(!getenv("CS_MONSTER_AUDIT_FAST")&&npc<TOTALCHAR+51&&before==0){char name[80];snprintf(name,sizeof(name),"monster-%03d-pattern-%d-power-%d-contact",npc,turn,power);reviewCapture(name);}
  return;
 }
 const long long damage=hp-run.lives,absorbed=guard-run.guard;
 const bool contact=FograCombat::enabled?FograCombat::hitMask!=0:std::find(NativeEnemyProjectiles::landed.begin(),NativeEnemyProjectiles::landed.end(),true)!=NativeEnemyProjectiles::landed.end();
 bool ordered=true;int end=0;
 if((run.groupCount>1||run.broodBoss())&&!FograCombat::enabled)for(int seat=2;seat>=0;--seat){const auto& w=enemyTurn.walkers[seat];if(w.start<0)continue;ordered=ordered&&w.start>=end;end=w.start+w.phases.end();}
 const bool ok=(contact||quote==0)&&hits>0&&damage==quote&&run.counterResolved&&ordered;
 if(!ok)++issues;
 char row[400];snprintf(row,sizeof(row),"MONSTER_ALL npc=%d turn=%d power=%d pattern=%d range=%d home=%.3f cast=%.3f contacts=%d hit=%d quote=%lld damage=%lld guard=%lld resolved=%d pass=%d",npc,turn,power,enemyTurn.pattern.index,enemyTurn.pattern.range,enemyTurn.homeX,enemyTurn.attackX,hits,contact,quote,damage,absorbed,run.counterResolved,ok);reviewTrace(row);++cases;
 if(power==100)power=300;else {power=100;if(++turn==(BossAttack::species(npc)==ENEMY_SHIP?4:3)){turn=0;++npc;}}
 phase=0;
 if(npc>=last){snprintf(row,sizeof(row),"MONSTER_ALL_DONE cases=%d issues=%d",cases,issues);reviewTrace(row);reviewTrace(issues?"FAIL exhaustive native monster attacks":"DONE exhaustive native monster attacks");}
}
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
  int approach=enemyTurn.prepares?(int)enemyTurn.walk.size():0,back=0;bool strideOk=true;
  for(int seat=0;seat<3;++seat){const auto& actor=enemyTurn.walkers[seat];approach=std::max(approach,actor.inbound.ticks());back=std::max(back,actor.outbound.ticks());
   const int actorNpc=seat?run.memberNpc(seat):npc,actorCmf=enemyData[actorNpc*ENEMYDATASIZE+ENEMYDATA_CMF];
   const auto pattern=seat?nativeEnemyPattern(actorNpc,actorCmf,0):enemyTurn.pattern;
   for(int outward=0;outward<2;++outward){const auto& path=outward?actor.outbound:actor.inbound;const int status=outward?pattern.back:pattern.approach;
    if(!path.ticks())continue;const auto* clip=cmf_status_data[actorCmf][status];const int count=clip[0];float distance=0;
    for(int tick=0;tick<path.ticks();++tick){const int frame=tick%count,raw=clip[2+count+frame];const float step=(raw>=120?(raw-120)*_2X:raw>=100?(raw-100)*_2X:std::abs(raw))*l.scale;
     distance=std::min(outward?std::abs(actor.home-actor.returnFrom):std::abs(actor.home-actor.target),distance+step);
     strideOk=strideOk&&std::abs(path.at(tick+1)-distance)<.001f&&path.pose(tick+1,-1)==clip[2+frame];
    }
   }
  }
  reviewTrace(strideOk?"PASS every native status stride and pose preserved":"FAIL native stride or pose mismatch");
  reviewTrace(enemyTurn.phases.approach==approach&&enemyTurn.phases.returnFrames==back?"PASS native approach and return timing preserved":"FAIL approach timing changed");
  model=run.encode();account=QAAccountSnapshot();probe=0;
 }
 const auto& p=enemyTurn.phases;const int times[]={p.approach/2,p.approach+p.attack/2,p.returnStart()+p.returnFrames/2};
 enemyTurn.time.elapsed=times[probe];
}
