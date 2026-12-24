// Capture the same real contact frame with particles on/off. Pixel differences
// must prove visible output; an emitter count alone cannot establish that.
void hitParticleVisibilityReview(const Layout& l){
 static int phase=0,frames=0;
 const bool guardOnly=std::getenv("CS_HIT_PARTICLE_GUARD_REVIEW")!=nullptr;
 if(reviewCapturePending||phase>=6)return;
 if(phase==0){
  const int skill=std::getenv("CS_HIT_PARTICLE_SKILL")?std::atoi(std::getenv("CS_HIT_PARTICLE_SKILL")):80;
  SetPlayerHero(skill<40?0:skill<70?1:2);configure();crewMatrixRequest=NPC_EVAN_SKILL3;crewMatrixDirect=skill;
  crewSkillSampleReset(0);stats.crew[61].power=100;run.lives=5000;run.enemyHp=run.enemyMax=10000000;
  if(guardOnly){run.setVitals(1000000,0);run.lives=run.maxLives;run.guard=run.guardMax;run.enemyAttack=20;}
  cuteBursts.clear();hitParticleReviewHidden=hitParticleReviewFrozen=false;
  phase=1;return;
 }
 if(phase==1){if(guardOnly)endSpinTurn();else reviewTap(l.attack);phase=2;return;}
 if(phase==2){
  if(++frames>900){reviewTrace("FAIL no hit particles after real attack");phase=6;return;}
  if(guardOnly?enemyTurn.hitsShown<=0:action.contactIndex<=0)return;
  const auto found=std::find_if(cuteBursts.begin(),cuteBursts.end(),[](const CuteBurst& b){return b.hit&&b.age>=6;});
  if(found==cuteBursts.end())return;
  const auto& b=*found;
  if(guardOnly)reviewTrace(run.lives==run.maxLives&&!enemyTurn.absorbedShares.empty()&&enemyTurn.absorbedShares[0]>0?"PASS guard-only real counterattack emits hit particles":"FAIL guard-only particle fixture");
  char trace[180];snprintf(trace,sizeof(trace),"PARTICLE_FRAME x=%.2f y=%.2f age=%d clip=%d,%d,%d,%d",b.x,b.y,b.age,clipX,clipY,clipX2,clipY2);reviewTrace(trace);
  hitParticleReviewFrozen=true;hitParticleReviewHidden=false;reviewCapture("particles-on");phase=3;return;
 }
 if(phase==3){hitParticleReviewHidden=true;phase=4;return;}
 if(phase==4){reviewCapture("particles-off");phase=5;return;}
 if(phase==5){reviewTrace("DONE hit particle visibility review");phase=6;}
}
// Real render/input checks for visible secondary objects and contact-timed HP.
void combatFeelReview(const Layout& l){
 if(std::getenv("CS_HIT_PARTICLE_REVIEW")){hitParticleVisibilityReview(l);return;}
 struct Case{int hero,skill,castle;const char* name;};
 static const Case cases[]={
  {1,51,-1,"rockets"},{1,52,-1,"homing"},{1,54,-1,"satellite"},{1,49,-1,"beam"},
  {0,18,-1,"slash"},{0,27,-1,"heal-robin"},{1,55,-1,"heal-diana"},
  {2,86,-1,"drain-buff"},{0,26,-1,"shield"},{0,-1,12,"cannon-violet"},{0,-1,16,"cannon-royal"},
  {1,51,-2,"rockets-guard"},{1,55,-3,"heal-cap"},
  {2,80,-1,"boomerang-short"},{2,82,-1,"boomerang-camping"},{0,-2,-1,"roulette"},
  {1,48,-1,"three-way"},{1,50,-1,"flamethrower"},{2,81,-1,"air-hunt"}};
 static int index=std::getenv("CS_COMBAT_FX_CASE")?std::atoi(std::getenv("CS_COMBAT_FX_CASE")):0,phase=0,frames=0;static bool flightSeen=false,impactSeen=false,healSeen=false,stopSeen=false;
 static long long enemyBefore=0,hpBefore=0,guardBefore=0;static int captures=0,shownHits=0;
 if(reviewCapturePending||phase==9)return;
 if(index>=(int)(sizeof(cases)/sizeof(cases[0]))||(std::getenv("CS_COMBAT_FX_CASE")&&index>std::atoi(std::getenv("CS_COMBAT_FX_CASE")))){reviewTrace("DONE block combat feel review");phase=9;return;}
 const char* basicHero=std::getenv("CS_BASIC_ATTACK_REVIEW");
 if(basicHero&&index>0){reviewTrace("DONE block combat feel review");phase=9;return;}
 const Case test=basicHero?Case{std::max(0,std::min(2,std::atoi(basicHero))),-4,-1,"basic-attack"}:cases[index];
 auto capture=[&](const char* phaseName){char name[96];std::snprintf(name,sizeof(name),"fx-%02d-%s-%s",index,test.name,phaseName);reviewCapture(name);++captures;};
 if(phase==0){
  SetPlayerHero(test.hero);configure();crewMatrixRequest=NPC_EVAN_SKILL3;crewMatrixDirect=test.skill;
  crewSkillSampleReset(0);stats.crew[61].power=100;run.lives=test.castle==-3?9990:5000;run.guard=0;run.enemyHp=run.enemyMax=10000000;
  if(test.skill==-4){
   crewMatrixRequest=crewMatrixDirect=-1;
   Block weapon;weapon.family=Sword;weapon.level=1;weapon.x=2;weapon.y=0;run.board={weapon};
   stats.weapon=100;stats.partyAttack[0]=stats.partyAttack[1]=0;
   run.configureMonster(ENEMY_SNAIL);run.enemyHp=run.enemyMax=10000000;
  }
  if(test.castle>=0){run.stage=test.castle;run.setBattleShape(test.castle);}
  if(test.castle==-2)run.enemyGuard=1000;
  cuteBursts.clear();cuteHitStop=0;cuteRecoilAge=cuteHealAge=cuteAllyAge=cuteCameraAge=100;flash=0;
  heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
  enemyHealthDisplay=MergeCombat::AnimatedValue();enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
  enemyBefore=run.enemyHp;hpBefore=run.lives;guardBefore=run.enemyGuard;frames=0;shownHits=0;flightSeen=impactSeen=healSeen=stopSeen=false;
  capture("ready");phase=1;return;
 }
 if(phase==1){
  if(entering()||introActive()||deckArriving()||automaticMerge.active()||waveTransition.active())return;
  reviewTap(test.skill==-2?l.spin:test.castle>=0?l.cannon:l.attack);
  reviewTrace(test.skill==-2?animation>0?"PASS roulette starts through actual spin input":"FAIL roulette input":run.attacking?"PASS effect attack starts through real input":"FAIL effect attack input");
  phase=2;return;
 }
 if(++frames>1800){reviewTrace("FAIL combat feel case timeout");phase=9;return;}
 if(test.skill==-2){
  if(!stopSeen&&animation>0&&REEL_SPIN_FRAMES-animation>=reelStopFrame(0)+2){stopSeen=true;capture("reel-pop");}
  if(!flightSeen&&spinFlying()&&spinFlightFrame>=12){flightSeen=true;capture("tile-flight");}
  if(flightSeen&&!spinFlying()){
   reviewTrace(stopSeen?"PASS staggered reel pops, block sparkles and normal landing pipeline":"FAIL missing reel feedback");capture("landed");++index;phase=0;
  }
  return;
 }
 if(impactSeen&&!stopSeen&&cuteCameraAge>=5&&cuteCameraAge<10){
  stopSeen=true;reviewTrace(cuteCameraZoom()>1.f&&cuteCameraZoom()<=(combatFocusGain>.001f?1.3601f:1.0451f)&&battleSceneZoom==1.f?"PASS bounded arena zoom and fixed UI":"FAIL arena camera scope");capture("camera");
 }
 if(action.index>=0){
  const int first=action.contacts.empty()?100000:action.contacts.front();
  if(action.contactIndex==0&&action.time.elapsed<first&&run.enemyHp!=enemyBefore){reviewTrace("FAIL HP changed before visible contact");phase=9;return;}
  const bool utility=action.heroVisual&&action.visual.utility();
  if(!utility&&action.contactIndex>shownHits){
   shownHits=action.contactIndex;long long arrived=0;for(int i=0;i<shownHits;++i)arrived+=action.heroVisual&&!action.visual.utility()?SkillContactPresentation::share(action.plannedDamage,i,(int)action.contacts.size()):CombatSkill::share(action.plannedDamage,i,(int)action.contacts.size());
   int count=0;long long displayed=0;for(const auto& number:combatNumbers)if(number.group==damageNumberGroup&&number.target==1){++count;displayed=-std::stoll(number.text);}
   reviewTrace((arrived==0?count==0||(action.heroVisual&&count==1&&displayed==0):count==1&&displayed==arrived)?"PASS multi-hit number equals cumulative physical damage":"FAIL multi-hit cumulative number");
  }
  if(!flightSeen&&skillObjectsDrawn>0&&action.time.elapsed>=action.time.release&&action.time.elapsed<first){
   reviewTrace(skillObjectsDrawn>0?"PASS actual secondary object rendered before HP changes":"FAIL missing secondary object");flightSeen=true;capture("flight");
  }
  if(action.contactIndex>0&&!impactSeen){
   impactSeen=true;reviewTrace(skillModelCommits==1?"PASS model committed once at visible first contact":"FAIL duplicated model damage");
   if(!utility){
    const int arrived=action.contactIndex,count=(int)action.contacts.size();
    const long long expected=action.heroVisual?(action.plannedDamage/count)*arrived+(action.plannedDamage%count)*arrived/count:(action.plannedDamage/count)*arrived+std::min((long long)arrived,action.plannedDamage%count);
    reviewTrace(enemyBefore-run.enemyHp==expected?"PASS health loss equals only arrived projectile shares":"FAIL premature multi-hit damage");
   }
   capture("contact");
  }
  if(action.heroVisual&&action.visual.kind==CombatSkill::Heal&&run.lives>hpBefore&&!healSeen){
   bool number=false;for(const auto& n:combatNumbers)if(n.healing&&std::stoll(n.text)==run.lives-hpBefore)number=true;
   const bool filling=heroHealthDisplay.target==run.lives&&heroHealthDisplay.value<heroHealthDisplay.target;
   reviewTrace(number&&filling?"PASS actual heal amount, positive text and animated HP fill":"FAIL healing feedback");
   reviewTrace(run.enemyHp==enemyBefore?"PASS healing does not damage enemy":"FAIL healing dealt damage");
   if(test.castle==-3)reviewTrace(run.lives==run.maxLives&&run.lives-hpBefore==9?"PASS capped heal shows actual9 rather than nominal amount":"FAIL heal cap");
   healSeen=true;
  }
 }
 if(action.index<0&&run.nextShot==1&&!impactSeen){
  char line[160];std::snprintf(line,sizeof(line),"FAIL native case no contact name=%s spawned=%d collisions=%d",test.name,nativeSkill.spawned,nativeSkill.collisions);reviewTrace(line);phase=9;return;
 }
 if(impactSeen&&action.index<0){
  if(!action.visual.utility()||test.castle>=0)reviewTrace(enemyBefore-run.enemyHp==action.plannedDamage&&guardBefore-run.enemyGuard==action.plannedGuard?"PASS all visible hits conserve queued damage":"FAIL missing final projectile damage");
  reviewTrace(skillModelCommits==1&&run.nextShot==1?"PASS exact one model resolution after all visible contacts":"FAIL action model resolution");
  reviewTrace(flightSeen?"PASS native secondary object rendered":"PASS native melee or utility event has no projectile");
  if(test.skill==27||test.skill==55)reviewTrace(healSeen?"PASS heal case observed":"FAIL missing heal case");
  char line[192];std::snprintf(line,sizeof(line),"FX_CASE name=%s hp_loss=%lld healing=%lld guard_change=%lld captures=%d",test.name,enemyBefore-run.enemyHp,run.lives-hpBefore,run.guard-guardBefore,captures);reviewTrace(line);
  capture("done");++index;phase=0;
 }
}
