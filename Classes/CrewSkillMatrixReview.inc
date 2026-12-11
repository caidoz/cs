// One isolated process per selected hero: all owned active skills plus every
// NPC HEROSKILL/SUMMONHERO row, including normally inactive star bands.
struct CrewMatrixCase{int crew,band,request,direct;};
std::vector<CrewMatrixCase> crewMatrixCases;
int crewMatrixCaseIndex=0,crewMatrixHero=0;
bool crewMatrixReady=false;
#include "HeroSkillStrengthReview.inc"
void crewSkillMatrixReview(const Layout& l){
 if(getenv("CS_HERO_SKILL_STRENGTH_AUDIT")){heroSkillStrengthReview(l);return;}
 static int phase=0,frames=0;static bool captured=false,motionOk=false,actorOk=false,boundsOk=false;
 static long long hpBefore=0,expectedDamage=0;static int expectedActor=0,actualActor=-1,actualSkill=-1,attackType=0,motionCount=0;
 static int passed=0,motionOnly=0,unsupported=0,issues=0;
 if(reviewCapturePending||phase==4)return;
 if(!crewMatrixReady){
  const char* chosen=std::getenv("CS_CREW_SKILL_MATRIX_HERO");crewMatrixHero=chosen?std::max(0,std::min(2,std::atoi(chosen))):0;
  SetPlayerHero(crewMatrixHero);configure();
  for(int skill=0;skill<NPC_CREW_SKILL1;++skill)if(SkillKind(skill)==ACTIVE){
   const int owner=skill<SKILL_COMMON_DIANA1?ROBIN:skill<SKILL_COMMON_MAXX1?DIANA:MAXX;
   if(owner==crewMatrixHero)crewMatrixCases.push_back({61,2,NPC_EVAN_SKILL3,skill});
  }
  for(int c=0;c<64;++c)for(int band=0;band<3;++band){
   const int skill=crewData[c*CREWDATASIZE+CREWDATA_SKILL1+band],kind=SkillKind(skill);
   if(kind==HEROSKILL||kind==SUMMONHERO)crewMatrixCases.push_back({c,band,skill,-1});
  }
  if(const char* path=std::getenv("CS_MERGE_REVIEW_PATH")){
   std::ofstream out(std::string(path)+"matrix.tsv");out<<"hero\tcase\tcrew\tband\trequest\tdirect\tresolved_skill\texpected_actor\tactual_actor\tattack_type\tmotion_frames\texpected_damage\tactual_damage\tnative_objects\tnative_contacts\tmodel_commits\tstatus\n";
  }
  crewMatrixReady=true;reviewTrace("START all hero skills and NPC hero calls");
 }
 if(phase==0){
  if(crewMatrixCaseIndex>=(int)crewMatrixCases.size()){
   char summary[200];std::snprintf(summary,sizeof(summary),"MATRIX_SUMMARY hero=%d total=%d motion_damage=%d motion_only=%d unsupported=%d issues=%d",crewMatrixHero,(int)crewMatrixCases.size(),passed,motionOnly,unsupported,issues);reviewTrace(summary);
   reviewTrace("DONE crew hero skill matrix");phase=4;return;
  }
  const auto& test=crewMatrixCases[crewMatrixCaseIndex];
  crewMatrixRequest=test.request;crewMatrixDirect=test.direct;
  crewSkillSampleReset(0);run.board.clear();run.lives=5000;run.guard=0;run.enemyHp=run.enemyMax=1000000000000LL;
  Block b;b.family=MergeTrees::Role(test.crew);b.level=MergeTrees::Star(test.crew);b.crew=test.crew;b.x=2;b.y=0;run.board.push_back(b);
  deckReveal[b.crew].age=MergeCombat::ResidentReveal::Duration;
  // A utility NPC can have zero configured attack. Force a positive fixture
  // payload so an unconnected offensive skill cannot pass with zero==zero.
  stats.crew[test.crew].power=100;
  Effects e;expectedDamage=run.evaluate(b,stats,e).damage;hpBefore=run.enemyHp;
  expectedActor=SkillKind(test.request)==SUMMONHERO?SkillSummonHeroType(test.request):crewMatrixHero;
  frames=0;captured=motionOk=actorOk=boundsOk=false;actualActor=actualSkill=-1;motionCount=attackType=0;
  reviewTap(l.attack);phase=1;return;
 }
 ++frames;
 if(action.index>=0&&!captured&&action.time.elapsed>=action.heroStart){
  actualActor=action.caster.type;actualSkill=action.caster.currentSkill;attackType=action.caster.attack;motionCount=(int)action.heroMotion.size();
  actorOk=actualActor==expectedActor&&hero.type==crewMatrixHero&&curHero==crewMatrixHero;
  expectedDamage=MonsterParts::incomingDamage(run.shots.front().damage,run.monsterLoadout());
  const int limit=actualActor==MAXX?MAXX_TOTAL_SKILL:actualActor==DIANA?DIANA_TOTAL_SKILL:ROBIN_TOTAL_SKILL;
  boundsOk=attackType>0&&attackType<limit;motionOk=motionCount>1;
  if(motionOk)for(int frame:action.heroMotion)if(frame<0||frame>=cmf_m_cnt[action.caster.cmf])motionOk=false;
  char name[80];std::snprintf(name,sizeof(name),"hero-%d-case-%02d-skill-%d",crewMatrixHero,crewMatrixCaseIndex,actualSkill);reviewCapture(name);captured=true;
 }
 // Ally timeline has finished and its one model impact has resolved. Enemy
 // counterattacks are independent and are not repeated for every skill probe.
 if(captured&&action.index<0&&run.nextShot==(int)run.shots.size()){
  const auto& test=crewMatrixCases[crewMatrixCaseIndex];const long long dealt=hpBefore-run.enemyHp;
  const bool damageOk=dealt==expectedDamage&&run.nextShot==1;
  const bool effectNeedsAdapter=attackType>=18; // Existing local turn adapter has no hero status/heal mapping.
  const char* status;
  if(!boundsOk){status="unsupported_attack_slot";++unsupported;}
  else if(!actorOk||!motionOk||!damageOk){status="issue";++issues;}
  else if(effectNeedsAdapter){status="motion_only_effect_unverified";++motionOnly;}
  else{status="motion_and_damage_pass";++passed;}
  if(const char* path=std::getenv("CS_MERGE_REVIEW_PATH")){
   std::ofstream out(std::string(path)+"matrix.tsv",std::ios::app);
   out<<crewMatrixHero<<'\t'<<crewMatrixCaseIndex<<'\t'<<test.crew<<'\t'<<test.band<<'\t'<<test.request<<'\t'<<test.direct<<'\t'<<actualSkill<<'\t'<<expectedActor<<'\t'<<actualActor<<'\t'<<attackType<<'\t'<<motionCount<<'\t'<<expectedDamage<<'\t'<<dealt<<'\t'<<nativeSkill.spawned<<'\t'<<nativeSkill.collisions<<'\t'<<skillModelCommits<<'\t'<<status<<'\n';
  }
  char line[240];std::snprintf(line,sizeof(line),"MATRIX_CASE hero=%d case=%d request=%d direct=%d actor=%d expected_actor=%d motion=%d damage=%lld status=%s",crewMatrixHero,crewMatrixCaseIndex,test.request,test.direct,actualActor,expectedActor,motionCount,dealt,status);reviewTrace(line);
  ++crewMatrixCaseIndex;phase=0;return;
 }
 if(frames>1800){reviewTrace("ISSUE matrix case timeout");++issues;++crewMatrixCaseIndex;phase=0;}
}
