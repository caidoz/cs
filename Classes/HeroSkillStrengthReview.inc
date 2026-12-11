#include "Data/CrewHeroCalls.h"
// Matched native probes: one fixed attacker, no grants or persistent save writes.
void heroSkillStrengthReview(const Layout& l){
 static std::vector<int> skills;static int index=0,phase=0,frames=0,actor=0;
 static long long before=0,hp=0,guard=0;static int contacts=0,first=-1,last=-1,duration=0;
 static const char* directory=nullptr;
 static int crew=-1;static long long single=0,multiple=0,healingQuote=0,guardQuote=0,dotQuote=0,weaponGain=0;
 const bool loadout=getenv("CS_HERO_SKILL_LOADOUT_AUDIT")!=nullptr;
 const bool captainAudit=getenv("CS_HERO_SKILL_CAPTAIN_AUDIT")!=nullptr;
 if(phase==9)return;
 if(!directory){
  directory=getenv("CS_MERGE_REVIEW_PATH");if(!directory)return;
  actor=getenv("CS_CREW_SKILL_MATRIX_HERO")?std::atoi(getenv("CS_CREW_SKILL_MATRIX_HERO")):0;
  // Explicit acquired-party fixture; never stored and never acquisition evidence.
  if(captainAudit){HeroFragmentsEnsure();robin.heroFragments[DIANA]=robin.heroFragments[MAXX]=100;}
  SetPlayerHero(captainAudit?ROBIN:actor);configure();
  if(loadout){for(const auto& call:CrewHeroCalls::Calls)if(call.hero==actor)skills.push_back(call.crew);}
  else for(int s=0;s<NPC_CREW_SKILL1;++s)if(SkillKind(s)==ACTIVE){const int owner=s<SKILL_COMMON_DIANA1?0:s<SKILL_COMMON_MAXX1?1:2;if(owner==actor)skills.push_back(s);}
  std::ofstream out(std::string(directory)+"strength.tsv");
  out<<"hero\tskill\tkind\tnominal_hits\tcontacts\tfirst_frame\tlast_frame\tduration\tdamage\thealing\tguard\tbuffs\tenergy\tcrew\tsingle_quote\tfour_target_quote\thealing_quote\tguard_quote\tdot_quote\tnext_weapon_gain\n";
 }
 if(phase==0){
  if(index==(int)skills.size()){reviewTrace("DONE hero skill strength audit");phase=9;return;}
  crewMatrixRequest=NPC_EVAN_SKILL3;crewMatrixDirect=skills[index];crewSkillSampleReset(0);
  stats.crew[61].power=100;stats.crew[61].trait=Strike;
  run.board.front().level=1;run.setVitals(10000,0);run.lives=5000;run.guard=0;run.enemyHp=run.enemyMax=1000000000;
  crew=-1;single=multiple=healingQuote=guardQuote=dotQuote=weaponGain=0;
  if(loadout){
   crew=skills[index];const int star=MergeTrees::Star(crew),band=star<=2?0:star<=4?1:2;
   crewMatrixRequest=crewData[crew*CREWDATASIZE+CREWDATA_SKILL1+band];crewMatrixDirect=-1;
   stats.weapon=100;stats.crew[crew]=detailCrewStats(crew,1,stats.weapon,actor);stats.partyAttack[0]=stats.partyAttack[1]=0;
   Block b;b.crew=crew;b.family=MergeTrees::Role(crew);b.level=star;b.x=2;b.y=0;run.board={b};
   run.configureMonster(ENEMY_SNAIL);run.enemyHp=run.enemyMax=1000000000;
   const auto effects=run.forecast(stats);healingQuote=effects.healing;guardQuote=effects.charge;dotQuote=effects.dot;
   Block sword;sword.family=Sword;sword.level=1;sword.x=1;sword.y=0;
   Run withWeapon=run,weaponOnly=run;withWeapon.board.push_back(sword);weaponOnly.board={sword};
   weaponGain=withWeapon.preview(stats)-run.preview(stats)-weaponOnly.preview(stats);
   const long long own=GetCrewPower(crew,1),pct=SkillDamagePct(crewMatrixRequest);
   const long long bonus=100+CastleEffectiveCrewBonus(robin.castleProgress,robin.castle,MergeTrees::Role(crew));
   for(long long captain:{0LL,100LL,10000LL}){
    const auto actual=detailCrewStats(crew,1,captain,actor);
    const long long expected=std::max(own,captain*bonus/100)*pct/100;
    if(actual.power!=expected){reviewTrace("FAIL discontinuous hero skill growth quote");phase=9;return;}
   }
   for(int count:{1,4}){Run probe=run;for(int n=1;n<count;++n){Run::DurableEnemy enemy;enemy.hp=enemy.maxHp=1000000000;probe.monsterObjects.push_back(enemy);}
    const auto before=probe.monsterHealth();if(!probe.attack(stats)||!probe.step()){reviewTrace("FAIL loadout model attack");phase=9;return;}
    if(count==1)single=before-probe.monsterHealth();else multiple=before-probe.monsterHealth();
   }
  }
  std::memset(hero.buff,0,sizeof(hero.buff));std::memset(hero.debuf,0,sizeof(hero.debuf));
  before=run.enemyHp;hp=run.lives;guard=run.guard;contacts=duration=frames=0;first=last=-1;
  reviewTap(l.attack);if(!run.attacking){reviewTrace("FAIL strength audit attack input");phase=9;return;}phase=1;return;
 }
 if(++frames>2400){reviewTrace("FAIL strength audit timeout");phase=9;return;}
 if(action.index>=0){
  if(loadout&&(action.caster.type!=actor||hero.type!=(captainAudit?ROBIN:actor)||curHero!=hero.type)){reviewTrace("FAIL caller identity or captain changed");phase=9;return;}
  duration=std::max(duration,action.time.elapsed);
  contacts=std::max(contacts,(int)nativeSkill.contacts.size());
  if(!nativeSkill.contacts.empty()){first=nativeSkill.contacts.front();last=nativeSkill.contacts.back();}
 }
 if(action.index<0&&run.nextShot==(int)run.shots.size()){
  const int s=loadout?SkillHeroSkill(crewMatrixRequest):skills[index];const auto p=CombatSkill::profile(actor,SkillAttackType(s));int buffs=0;for(auto value:hero.buff)if(value>0)++buffs;
  std::ofstream out(std::string(directory)+"strength.tsv",std::ios::app);
  out<<actor<<'\t'<<s<<'\t'<<(int)p.kind<<'\t'<<skillData[s*SKILLDATASIZE+SKILLDATA_HITMAX]<<'\t'<<contacts<<'\t'<<first<<'\t'<<last<<'\t'<<duration<<'\t'<<before-run.enemyHp<<'\t'<<run.lives-hp<<'\t'<<run.guard-guard<<'\t'<<buffs<<'\t'<<run.battleEnergy<<'\t'<<crew<<'\t'<<single<<'\t'<<multiple<<'\t'<<healingQuote<<'\t'<<guardQuote<<'\t'<<dotQuote<<'\t'<<weaponGain<<'\n';
  if(loadout&&(contacts<=0||single<=0||before-run.enemyHp!=single)){reviewTrace("FAIL loadout native damage differs from real single-target model");phase=9;return;}
  char trace[180];snprintf(trace,sizeof(trace),"STRENGTH hero=%d skill=%d contacts=%d damage=%lld healing=%lld guard=%lld",actor,s,contacts,before-run.enemyHp,run.lives-hp,run.guard-guard);reviewTrace(trace);
  ++index;phase=0;
 }
}
