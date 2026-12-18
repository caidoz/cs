// Explicit local native-game fixtures. No ownership or wallet grants are saved.
struct SkillValidationCase {int crew=-1,band=0,direct=-1,copies=1;bool mixed=false;};
struct SkillValidationEvent {
 int index=-1,crew=-1,request=-1,skill=-1,actor=-1,expectedActor=-1,attack=0,icon=-1,iconX=0,iconY=0,contacts=0,commits=0,buff=-1,buffBefore=0,buffAfter=0,summonsBefore=0,summonsAfter=0,summonsExpected=0;
 long long hp=0,allyHp=0,damage=0,expected=0,healing=0;bool native=false,utility=false,motion=true,finished=false,iconSeen=false,effect=true;
};
std::vector<SkillValidationCase> skillValidationCases;
std::vector<SkillValidationEvent> skillValidationEvents;
int skillValidationIndex=0,skillValidationCaptain=0;
bool skillValidationEnabled(){return review&&getenv("CS_SKILL_FULL_AUDIT");}
void drawSkillValidationLabel(){
 char text[180];const int skill=skillValidationEvents.empty()?-1:skillValidationEvents.back().skill;
 snprintf(text,sizeof(text),"SKILL QA / captain %d / case %d / skill %d",skillValidationCaptain,skillValidationIndex,skill);
 label(text,DX/2,DY-(int)(90*DX/640.f),.52f,0xFFE2A2);
 label("ISOLATED FIXTURE / automatic Core input",DX/2,DY-(int)(120*DX/640.f),.46f,0xBEE6D5);
}
void skillAuditBegin(){
 if(!skillValidationEnabled())return;
 SkillValidationEvent e;e.index=action.index;e.crew=run.shots[action.index].block.crew;e.request=action.skill;e.native=action.heroVisual;
 e.hp=run.enemyHp;e.allyHp=run.lives;Run quote=run;quote.planContact(action.index);e.expected=quote.contactDamage;
 e.summonsBefore=(int)run.summons.size();e.summonsExpected=run.shots[action.index].summonTurns>0?1:0;
 if(e.native){
  e.skill=action.caster.currentSkill;e.actor=action.caster.type;e.attack=action.caster.attack;e.utility=action.visual.utility();
  e.expectedActor=crewMatrixDirect>=0?skillValidationCaptain:SkillSummonHeroType(action.skill);
  e.buff=GetPersistentBuffBySkill(e.skill);if(e.buff>=0)e.buffBefore=hero.buff[e.buff];
  e.motion=action.heroMotion.size()>1;for(int m:action.heroMotion)e.motion=e.motion&&m>=0&&m<cmf_m_cnt[action.caster.cmf];
  if(e.utility)e.expected=0;
 }else{
  const int npc=crewData[e.crew*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
  e.motion=action.crewMotion.size()>1;for(int m:action.crewMotion)e.motion=e.motion&&m>=0&&m<cmf_m_cnt[cmf];
 }
 skillValidationEvents.push_back(e);
}
void skillAuditIcon(int icon,int x,int y){
 if(!skillValidationEnabled()||skillValidationEvents.empty())return;
 auto& e=skillValidationEvents.back();e.icon=icon;e.iconX=x;e.iconY=y;e.iconSeen=true;
}
void skillAuditFinish(){
 if(!skillValidationEnabled()||skillValidationEvents.empty())return;
 auto& e=skillValidationEvents.back();e.finished=true;e.damage=e.hp-run.enemyHp;e.healing=run.lives-e.allyHp;e.commits=skillModelCommits;e.contacts=action.contactIndex;
 e.summonsAfter=(int)run.summons.size();
 if(e.buff>=0)e.buffAfter=hero.buff[e.buff];
 if(e.native&&e.utility){
  if(action.visual.kind==CombatSkill::Cleanse){for(auto v:hero.debuf)e.effect=e.effect&&v==0;}
  else if(action.visual.kind==CombatSkill::Heal){
   const bool modelHealer=run.monsterNpc>=0&&BattleStrategy::healer(e.crew)&&crewMatrixDirect<0;
   const long long expected=modelHealer?e.healing:CombatSkill::healing(e.allyHp,run.maxLives,std::max(1,SkillValue(e.skill)));
   e.effect=e.healing==expected;
  }else e.effect=e.buff>=0&&e.buffAfter==std::max(1,SkillValue(e.skill));
 }
}
void skillValidationReview(const Layout& l){
 static int phase=0,frames=0,issues=0;static long long before=0;static int lastCaptured=-1,lastHitCaptured=-1;
 if(reviewCapturePending||phase==9)return;
 if(phase==0){
  skillValidationCaptain=getenv("CS_CREW_SKILL_MATRIX_HERO")?atoi(getenv("CS_CREW_SKILL_MATRIX_HERO")):0;
  SetPlayerHero(skillValidationCaptain);configure();stats.partyAttack[0]=stats.partyAttack[1]=0;
  for(int s=0;s<NPC_CREW_SKILL1;++s)if(SkillKind(s)==ACTIVE){
   const int h=s<SKILL_COMMON_DIANA1?0:s<SKILL_COMMON_MAXX1?1:2;
   if(h==skillValidationCaptain){skillValidationCases.push_back({61,2,s,1,false});skillValidationCases.push_back({61,2,s,2,false});}
  }
  for(int c=0;c<64;++c)if(c%3==skillValidationCaptain){
   for(int b=0;b<3;++b)skillValidationCases.push_back({c,b,-1,1,false});
   int star=MergeTrees::Star(c),band=star<=2?0:star<=4?1:2;
   int kind=SkillKind(crewData[c*CREWDATASIZE+CREWDATA_SKILL1+band]);
   skillValidationCases.push_back({c,band,-1,2,false});
  }
  skillValidationCases.push_back({-1,0,-1,3,true});
  if(const char* folder=getenv("CS_MERGE_REVIEW_PATH")){
   std::ofstream out(std::string(folder)+"audit.tsv");out<<"captain\tcase\tcopy_count\tband\tdirect\tmixed\tshot\tcrew\trequest\tskill\tactor\texpected_actor\tattack\ticon\ticon_seen\tmotion_ok\tcontacts\tcommits\texpected_damage\tdamage\thealing\tbuff\tbuff_before\tbuff_after\teffect_ok\tsummons_before\tsummons_after\tsummons_expected\tstatus\n";
   std::ofstream list(std::string(folder)+"cases.tsv");list<<"case\tcrew\tband\tdirect\tcopies\tmixed\n";
   for(int i=0;i<(int)skillValidationCases.size();++i){const auto& c=skillValidationCases[i];list<<i<<'\t'<<c.crew<<'\t'<<c.band<<'\t'<<c.direct<<'\t'<<c.copies<<'\t'<<c.mixed<<'\n';}
  }
  if(getenv("CS_SKILL_AUDIT_CASE"))skillValidationIndex=std::max(0,atoi(getenv("CS_SKILL_AUDIT_CASE")));
  char trace[120];snprintf(trace,sizeof(trace),"AUDIT_START captain=%d cases=%d",skillValidationCaptain,(int)skillValidationCases.size());reviewTrace(trace);phase=1;
 }
 if(phase==1){
  if(skillValidationIndex>=(int)skillValidationCases.size()||(getenv("CS_SKILL_AUDIT_CASE")&&skillValidationIndex>atoi(getenv("CS_SKILL_AUDIT_CASE")))){
   char trace[140];snprintf(trace,sizeof(trace),"AUDIT_DONE captain=%d cases=%d issues=%d",skillValidationCaptain,skillValidationIndex,issues);reviewTrace(trace);reviewTrace("DONE full native skill audit");phase=9;return;
  }
  const auto& c=skillValidationCases[skillValidationIndex];
  crewMatrixRequest=c.mixed?-1:crewData[c.crew*CREWDATASIZE+CREWDATA_SKILL1+c.band];crewMatrixDirect=c.direct;
  crewSkillSampleReset(0);run.board.clear();run.setVitals(10000,0);run.lives=5000;run.guard=0;run.enemyHp=run.enemyMax=1000000000000LL;
  stats.partyAttack[0]=stats.partyAttack[1]=0;stats.weapon=100;
  std::memset(hero.buff,0,sizeof(hero.buff));std::memset(hero.buffRemainTurn,0,sizeof(hero.buffRemainTurn));std::memset(hero.buffRemainUse,0,sizeof(hero.buffRemainUse));std::memset(hero.debuf,0,sizeof(hero.debuf));hero.debuf[POISON]=100;
  for(int i=0;i<c.copies;++i){
   int crew=c.mixed?(i==0?3:i==1?4:0):c.crew;
   Block b;b.crew=crew;b.family=MergeTrees::Role(crew);b.level=c.mixed?MergeTrees::Star(crew):c.band*2+1;b.x=c.mixed?i:i*2;b.y=0;
   run.board.push_back(b);stats.crew[crew]=detailCrewStats(crew,1,100,skillValidationCaptain);
   stats.crew[crew].power=100; // Positive diagnostic payload, never a live grant.
   const int request=c.mixed?crewData[crew*CREWDATASIZE+CREWDATA_SKILL1]:crewMatrixRequest,kind=SkillKind(request);
   stats.crew[crew].summon=kind==SUMMON||kind==CREWSUMMON||kind==SUMMONHERO;
   deckReveal[crew].age=MergeCombat::ResidentReveal::Duration;
  }
  skillValidationEvents.clear();frames=0;lastCaptured=lastHitCaptured=-1;before=run.enemyHp;phase=2;return;
 }
 if(phase==2){
  if(entering()||introActive()||deckArriving())return;
  reviewTap(l.attack);if(!run.attacking){reviewTrace("FAIL full audit actual Core attack input");phase=9;return;}phase=3;return;
 }
 if(++frames>3600){reviewTrace("FAIL full audit action timeout");phase=9;return;}
 // Captures come from actual rendered frames; never advance a case while PNG is pending.
 if(!skillValidationEvents.empty()){
  const auto& e=skillValidationEvents.back();
  if(e.index!=lastCaptured&&(e.iconSeen||(!e.native&&action.bulletIcon<0&&e.finished))){
   char name[100];snprintf(name,sizeof(name),"audit-h%d-case-%03d-shot-%d-skill-%d",skillValidationCaptain,skillValidationIndex,e.index,e.native?e.skill:e.request);reviewCapture(name);lastCaptured=e.index;return;
  }
  if(e.index!=lastHitCaptured&&((action.index==e.index&&action.contactIndex>0)||e.finished)){
   char name[100];snprintf(name,sizeof(name),"audit-h%d-case-%03d-shot-%d-hit",skillValidationCaptain,skillValidationIndex,e.index);reviewCapture(name);lastHitCaptured=e.index;return;
  }
 }
 if(action.index>=0||run.nextShot!=(int)run.shots.size()||skillValidationEvents.empty()||!skillValidationEvents.back().finished)return;
 const auto& c=skillValidationCases[skillValidationIndex];int casts=0;for(const auto& shot:run.shots)if(shot.skillActive)++casts;bool ok=run.battleEnergy==4&&(int)skillValidationEvents.size()==casts&&hero.type==skillValidationCaptain&&curHero==skillValidationCaptain;
 long long sum=0;
 for(const auto& e:skillValidationEvents){
  bool pass=e.finished&&e.damage==e.expected&&e.commits==1&&e.contacts>0&&e.effect&&e.motion;
  pass=pass&&e.summonsAfter-e.summonsBefore==e.summonsExpected;
  if(e.native)pass=pass&&e.motion&&e.actor==e.expectedActor&&e.iconSeen&&e.icon==GetHeroSkillIcon(e.skill);
  else if(SkillKind(e.request)==CREWBULLET||SkillKind(e.request)==CREWSUMMON)pass=pass&&e.iconSeen&&e.icon==SkillBulletIcon(e.request);
  ok=ok&&pass;sum+=e.damage;
  if(const char* folder=getenv("CS_MERGE_REVIEW_PATH")){
   std::ofstream out(std::string(folder)+"audit.tsv",std::ios::app);
   out<<skillValidationCaptain<<'\t'<<skillValidationIndex<<'\t'<<c.copies<<'\t'<<c.band<<'\t'<<c.direct<<'\t'<<c.mixed<<'\t'<<e.index<<'\t'<<e.crew<<'\t'<<e.request<<'\t'<<e.skill<<'\t'<<e.actor<<'\t'<<e.expectedActor<<'\t'<<e.attack<<'\t'<<e.icon<<'\t'<<e.iconSeen<<'\t'<<e.motion<<'\t'<<e.contacts<<'\t'<<e.commits<<'\t'<<e.expected<<'\t'<<e.damage<<'\t'<<e.healing<<'\t'<<e.buff<<'\t'<<e.buffBefore<<'\t'<<e.buffAfter<<'\t'<<e.effect<<'\t'<<e.summonsBefore<<'\t'<<e.summonsAfter<<'\t'<<e.summonsExpected<<'\t'<<(pass?"pass":"issue")<<'\n';
  }
 }
 ok=ok&&before-run.enemyHp==sum;
 if(!ok)++issues;
 char trace[180];snprintf(trace,sizeof(trace),"AUDIT_CASE captain=%d case=%d crew=%d band=%d direct=%d copies=%d damage=%lld status=%s",skillValidationCaptain,skillValidationIndex,c.crew,c.band,c.direct,c.copies,sum,ok?"pass":"issue");reviewTrace(trace);
 ++skillValidationIndex;phase=1;
}
