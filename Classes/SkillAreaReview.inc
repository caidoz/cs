// Explicit 3-enemy / 3-hero / 3-companion fixtures. No persistent grants.
namespace SkillAreaReview {
struct Case {int skill,crew,variant;};
struct Event {
 bool active=false,done=false,hpOk=true,displayOk=true,utility=false;int shot=-1,skill=-1,contacts=0,seen=0,group=0,soundStart=0,sounds=0,buff=-1;
 long long before[3]={},budget[3]={},shown[3]={},rendered[3]={},allyBefore=0,allyAfter=0,healExpected=0,pendingHeal=0;
 int renderedHits[3]={},targetContacts[3]={};
 float left[3]={},right[3]={},top[3]={},bottom[3]={};
} event;
std::vector<Case> cases;int index=0,owner=0;
bool enabled(){return review&&getenv("CS_SKILL_AOE_AUDIT");}
long long hp(int seat){if(!seat)return run.enemyHp;for(const auto& e:run.monsterObjects)if(e.steps==seat)return e.hp;return 0;}
int numberSeat(int target){if(target==1){int count=0,seat=0;for(int s=0;s<3;++s)if(event.budget[s]>0){++count;seat=s;}return count==1?seat:0;}return target>=101&&target<=102?target-100:-1;}
void begin(){
 if(!enabled()||action.index<0||index>=(int)cases.size()||run.shots[action.index].block.crew!=cases[index].crew)return;event=Event();auto& e=event;e.active=true;e.shot=action.index;e.skill=action.heroVisual?action.caster.currentSkill:-1;e.group=damageNumberGroup;e.soundStart=GameSfxPlayedCount();
 e.contacts=(int)action.contacts.size();e.utility=action.heroVisual&&action.visual.utility();e.allyBefore=run.lives;e.pendingHeal=run.effects.healing;
 for(int s=0;s<3;++s)e.before[s]=hp(s);
 Run quote=run;unsigned eligible=~0u;
 if(nativeSkill.physicalTargets&&nativeSkill.masks.size()==action.contacts.size()){
  eligible=0;for(auto mask:nativeSkill.masks){eligible|=mask;for(int seat=0;seat<3;++seat)if(mask&(1u<<seat))++e.targetContacts[seat];}
 }else for(auto& n:e.targetContacts)n=e.contacts;
 quote.planContact(action.index,eligible);
 for(size_t i=0;i<quote.contactTargets.size();++i){const int seat=i<run.monsterObjects.size()?run.monsterObjects[i].steps:0;if(seat>=0&&seat<3)e.budget[seat]=quote.contactTargets[i];}
 e.buff=e.utility&&action.visual.kind!=CombatSkill::Heal&&action.visual.kind!=CombatSkill::Cleanse?GetPersistentBuffBySkill(e.skill):-1;
 if(e.utility&&action.visual.kind==CombatSkill::Heal&&!BattleStrategy::healer(run.shots[action.index].block.crew))e.healExpected=std::min(run.maxLives-run.lives,run.maxLives*std::max(1,SkillValue(e.skill))/100);
}
void number(int target,int hits,long long damage,float left,float right,float top,float bottom){if(!enabled()||!event.active||event.done||event.group!=damageNumberGroup)return;const int s=numberSeat(target);if(s>=0){event.rendered[s]=damage;event.renderedHits[s]=hits;event.left[s]=left;event.right[s]=right;event.top[s]=top;event.bottom[s]=bottom;event.displayOk=event.displayOk&&left>=0&&right<=DX&&bottom>=0&&top<=DY;}}
void frameDone(){auto& e=event;if(!enabled()||!e.active||e.done||action.index!=e.shot||action.contactIndex<=0)return;for(int a=0;a<3;++a)for(int b=a+1;b<3;++b)if(e.budget[a]>0&&e.budget[b]>0){const bool overlap=std::min(e.right[a],e.right[b])-std::max(e.left[a],e.left[b])>2&&std::min(e.top[a],e.top[b])-std::max(e.bottom[a],e.bottom[b])>2;e.displayOk=e.displayOk&&!overlap;}}
void observe(){
 auto& e=event;if(!enabled()||!e.active||e.done||action.index!=e.shot||action.contactIndex<=0)return;
 const int arrived=action.contactIndex,n=e.contacts;
 for(int s=0;s<3;++s){
  int hits=arrived,total=n;
  if(nativeSkill.physicalTargets&&nativeSkill.masks.size()==action.contacts.size()){
    hits=0;for(int k=0;k<arrived;++k)hits+=(nativeSkill.masks[k]&(1u<<s))!=0;total=std::max(1,e.targetContacts[s]);
  }
  const long long expected=(e.budget[s]/total)*hits+(action.heroVisual?(e.budget[s]%total)*hits/total:std::min((long long)hits,e.budget[s]%total));
  e.hpOk=e.hpOk&&e.before[s]-hp(s)==expected;
  long long shown=0;int count=0;
  for(const auto& v:combatNumbers)if(v.group==e.group&&numberSeat(v.target)==s){shown=-std::stoll(v.text);++count;}
  if(e.budget[s]>0&&hits>0)e.displayOk=e.displayOk&&count==1&&shown==expected;
  else e.displayOk=e.displayOk&&shown==0;
  e.shown[s]=shown;
 }
 if(arrived!=e.seen){char line[240];snprintf(line,sizeof(line),"AOE_CONTACT case=%d contact=%d hp=%lld,%lld,%lld shown=%lld,%lld,%lld",index,arrived,e.before[0]-hp(0),e.before[1]-hp(1),e.before[2]-hp(2),e.shown[0],e.shown[1],e.shown[2]);reviewTrace(line);e.seen=arrived;}
}
void finish(){
 auto& e=event;if(!enabled()||!e.active||action.index!=e.shot)return;observe();e.done=true;e.allyAfter=run.lives;e.sounds=GameSfxPlayedCount()-e.soundStart;
 for(int s=0;s<3;++s){e.hpOk=e.hpOk&&e.before[s]-hp(s)==e.budget[s];if(e.budget[s]>0)e.displayOk=e.displayOk&&e.rendered[s]==e.budget[s]&&e.renderedHits[s]==e.targetContacts[s];}
}
void drive(const Layout& l){
 static int phase=0,frames=0,issues=0,captured=-1;
 if(reviewCapturePending||phase==9)return;
 if(!phase){
  owner=getenv("CS_CREW_SKILL_MATRIX_HERO")?atoi(getenv("CS_CREW_SKILL_MATRIX_HERO")):0;
  HeroFragmentsEnsure();robin.heroFragments[DIANA]=robin.heroFragments[MAXX]=100;robin.castleProgress={};robin.castle=0;SetPlayerHero(ROBIN);configure();
  for(int s=0;s<NPC_CREW_SKILL1;++s)if(SkillKind(s)==ACTIVE&&(s<30?0:s<60?1:2)==owner)for(int v=0;v<2;++v)cases.push_back({s,61,v});
  for(int c=0;c<64;++c)if(MergeTrees::OwnerHero(c)==owner)for(int v=0;v<2;++v)cases.push_back({-1,c,v});
  if(const char* folder=getenv("CS_MERGE_REVIEW_PATH")){std::ofstream out(std::string(folder)+"area.tsv");out<<"case\tskill\tcrew\tvariant\tcontacts\tbudget0\tbudget1\tbudget2\tshown0\tshown1\tshown2\thp_ok\tdisplay_ok\tally_before\tally_after\theal_expected\tutility_ok\tsounds\tstatus\n";}
  if(getenv("CS_SKILL_AREA_START_CASE"))index=std::max(0,atoi(getenv("CS_SKILL_AREA_START_CASE")));
  phase=1;
 }
 if(phase==1){
  if(index==(int)cases.size()){char text[160];snprintf(text,sizeof(text),"AOE_DONE owner=%d cases=%d issues=%d",owner,index,issues);reviewTrace(text);reviewTrace("DONE native area audit");phase=9;return;}
  const auto c=cases[index];crewMatrixDirect=c.skill;const int star=MergeTrees::Star(c.crew),band=(star-1)/2;
  crewMatrixRequest=c.skill>=0?NPC_EVAN_SKILL3:crewData[c.crew*CREWDATASIZE+CREWDATA_SKILL1+band];crewSkillSampleReset(0);
  run.board.clear();run.setVitals(10000,0);run.lives=c.variant?10000:5000;run.guard=0;run.enemyHp=run.enemyMax=3000000;run.configureGroup(ENEMY_SNAIL,3);run.groupHealthBudget=3000000;run.enemyAttack=0;run.skipTurns=2;run.livingHeroMask=7;
  if(c.variant)for(auto& enemy:run.monsterObjects)if(enemy.steps==1)enemy.hp=0;
  stats.weapon=1000;stats.partyAttack[0]=stats.partyAttack[1]=0;
  std::memset(hero.buff,0,sizeof(hero.buff));std::memset(hero.debuf,0,sizeof(hero.debuf));
  Block b;b.crew=c.crew;b.family=MergeTrees::Role(c.crew);b.level=star;b.x=2;b.y=0;run.board={b};stats.crew[c.crew]=detailCrewStats(c.crew,1,stats.weapon,ROBIN);
  if(c.skill>=0){auto& st=stats.crew[c.crew];st.heroSkill=true;st.casterHero=owner;st.power=stats.weapon*HeroSkillStrength::totalPct(c.skill)/100;st.trait=Strike;st.piercing=CombatElement::skillPierces(owner,SkillAttackType(c.skill));const auto p=CombatSkill::profile(owner,SkillAttackType(c.skill));st.area=p.kind==CombatSkill::Spread||p.kind==CombatSkill::Beam||p.kind==CombatSkill::Flame||p.kind==CombatSkill::Satellite;st.summon=false;}
  if(c.variant){const int caster=stats.crew[c.crew].casterHero;run.livingHeroMask&=~(1u<<(caster==MAXX?DIANA:MAXX));}
  for(int other:{5,6})if(other!=c.crew){Block a;a.crew=other;a.family=MergeTrees::Role(other);a.level=MergeTrees::Star(other);a.x=other-5;a.y=0;run.board.push_back(a);run.crewCooldown[other]=3;deckReveal[other].age=MergeCombat::ResidentReveal::Duration;}
  Block gear;gear.family=Run::linkFamily(c.crew);gear.x=3;gear.y=0;gear.visualW=gear.visualH=1;gear.geometryExplicit=true;run.board.push_back(gear);
  event=Event();frames=0;captured=-1;phase=2;return;
 }
 if(phase==2){if(entering()||introActive()||deckArriving())return;reviewTap(l.attack);if(!run.attacking){reviewTrace("FAIL area Core attack input");phase=9;return;}phase=3;return;}
 if(++frames>3600){reviewTrace("FAIL area timeout");phase=9;return;}
 observe();
 if(event.active&&captured<0&&action.index==event.shot&&action.contactIndex>0){char name[90];snprintf(name,sizeof(name),"area-%03d-first",index);reviewCapture(name);captured=0;return;}
 if(!event.done||action.index>=0||run.attacking)return;
 const auto c=cases[index];const bool utilityOk=event.allyAfter-event.allyBefore==event.healExpected&&run.lives==std::min(run.maxLives,event.allyBefore+event.healExpected+event.pendingHeal)&&(!event.utility||std::all_of(event.budget,event.budget+3,[](long long n){return n==0;}))&&(event.buff<0||hero.buff[event.buff]==std::max(1,SkillValue(event.skill)));
 const bool pass=event.hpOk&&event.displayOk&&utilityOk&&event.sounds>0;
 if(!pass)++issues;
 if(const char* folder=getenv("CS_MERGE_REVIEW_PATH")){std::ofstream out(std::string(folder)+"area.tsv",std::ios::app);out<<index<<'\t'<<c.skill<<'\t'<<c.crew<<'\t'<<c.variant<<'\t'<<event.contacts;for(auto n:event.budget)out<<'\t'<<n;for(auto n:event.shown)out<<'\t'<<n;out<<'\t'<<event.hpOk<<'\t'<<event.displayOk<<'\t'<<event.allyBefore<<'\t'<<event.allyAfter<<'\t'<<event.healExpected<<'\t'<<utilityOk<<'\t'<<event.sounds<<'\t'<<(pass?"pass":"issue")<<'\n';}
 char line[220];snprintf(line,sizeof(line),"AOE_CASE owner=%d case=%d skill=%d crew=%d hp_ok=%d display_ok=%d utility_ok=%d status=%s",owner,index,c.skill,c.crew,event.hpOk,event.displayOk,utilityOk,pass?"pass":"issue");reviewTrace(line);
 if(captured<1){char name[90];snprintf(name,sizeof(name),"area-%03d-final",index);reviewCapture(name);captured=1;}
 ++index;phase=1;
}
}
