#include "SkillAreaReview.inc"
void skillAreaNumberDraw(int target,int hits,long long damage,float left,float right,float top,float bottom){SkillAreaReview::number(target,hits,damage,left,right,top,bottom);}
void skillAreaFrameDone(){SkillAreaReview::frameDone();}
// Explicit local native-game fixtures. No ownership or wallet grants are saved.
struct SkillValidationCase {int crew=-1,band=0,direct=-1,copies=1;bool mixed=false;};
struct SkillValidationEvent {
 int index=-1,crew=-1,request=-1,skill=-1,actor=-1,expectedActor=-1,attack=0,icon=-1,iconX=0,iconY=0,contacts=0,commits=0,buff=-1,buffBefore=0,buffAfter=0,summonsBefore=0,summonsAfter=0,summonsExpected=0;
 long long hp=0,allyHp=0,damage=0,expected=0,healing=0;bool native=false,utility=false,motion=true,finished=false,iconSeen=false,effect=true;
 int plannedContacts=0,firstContact=0,lastContact=0,endFrame=0,heroStart=0,hitCap=0,soundStart=0,sounds=0;
 int renderFrames=0,crewFrames=0,transferFrames=0,heroFrames=0,projectileFrames=0,targetFrames=0,beneficiaryFrames=0,zoomFrames=0,inBoundsFrames=0,maxHits=0,priorHits=0;
 long long shownDamage=0,renderedDamage=0;int renderedHits=0;float maxZoom=1.f;bool displayOk=true,timingOk=true,cameraOk=true,offensive=false;
};
std::vector<SkillValidationCase> skillValidationCases;
std::vector<SkillValidationEvent> skillValidationEvents;
int skillValidationIndex=0,skillValidationCaptain=0;
bool skillValidationEnabled(){return review&&getenv("CS_SKILL_FULL_AUDIT");}
void drawSkillValidationLabel(){
 if(SkillAreaReview::enabled()){char text[160];snprintf(text,sizeof(text),"AREA QA / hero %d / case %d / 3 enemy seats",SkillAreaReview::owner,SkillAreaReview::index);label(text,DX/2,DY-(int)(90*DX/640.f),.48f,0xFFE2A2);return;}
 char text[180];const int skill=skillValidationEvents.empty()?-1:skillValidationEvents.back().skill;
 snprintf(text,sizeof(text),"SKILL QA / captain %d / case %d / skill %d",skillValidationCaptain,skillValidationIndex,skill);
 label(text,DX/2,DY-(int)(90*DX/640.f),.52f,0xFFE2A2);
 label("ISOLATED FIXTURE / automatic Core input",DX/2,DY-(int)(120*DX/640.f),.46f,0xBEE6D5);
}
void skillAuditBegin(){
 if(SkillAreaReview::enabled()){SkillAreaReview::begin();return;}
 if(!skillValidationEnabled())return;
 if(run.shots[action.index].block.family>=Roles)return;
 SkillValidationEvent e;e.index=action.index;e.crew=run.shots[action.index].block.crew;e.request=action.skill;e.native=action.heroVisual;e.soundStart=GameSfxPlayedCount();
 e.plannedContacts=(int)action.contacts.size();e.firstContact=action.contacts.empty()?-1:action.contacts.front();e.lastContact=action.contacts.empty()?-1:action.contacts.back();e.endFrame=action.time.end;e.heroStart=action.heroStart;
 e.hp=run.enemyHp;e.allyHp=run.lives;Run quote=run;unsigned eligible=~0u;
 if(nativeSkill.physicalTargets&&nativeSkill.masks.size()==action.contacts.size()){eligible=0;for(auto mask:nativeSkill.masks)eligible|=mask;}
 quote.planContact(action.index,eligible);e.expected=quote.contactDamage;
 e.summonsBefore=(int)run.summons.size();e.summonsExpected=run.shots[action.index].summonTurns>0?1:0;
 if(e.native){
  e.skill=action.caster.currentSkill;e.actor=action.caster.type;e.attack=action.caster.attack;e.utility=action.visual.utility();e.hitCap=e.skill>=0?SkillHitMax(e.skill):0;
  e.expectedActor=crewMatrixDirect>=0?skillValidationCaptain:SkillSummonHeroType(action.skill);
  e.buff=GetPersistentBuffBySkill(e.skill);if(e.buff>=0)e.buffBefore=hero.buff[e.buff];
  e.motion=nativeSkill.ownerInitialized&&action.heroMotion.size()>1;for(int m:action.heroMotion)e.motion=e.motion&&m>=0&&m<cmf_m_cnt[action.caster.cmf];
  if(action.caster.attack==ATTACK_DOWN){
   bool landed=false,rebounded=false,settled=false;int previousY=0;
   e.motion=nativeSkill.ownerInitialized&&action.jumpPrelude.size()==JUMPFRAME&&action.heroMotion.size()==1;
   for(const auto& p:action.jumpPrelude){e.motion=e.motion&&p.y<=previousY&&p.motion>=0&&p.motion<cmf_m_cnt[action.caster.cmf];previousY=p.y;}
   for(const auto& f:nativeSkillFrames){e.motion=e.motion&&f.owner.motion>=0&&f.owner.motion<cmf_m_cnt[action.caster.cmf];if(f.owner.y>=nativeSkillObjectFloor){if(!landed)landed=true;else if(rebounded)settled=true;}else if(landed)rebounded=true;}
   e.motion=e.motion&&previousY<0&&landed&&rebounded&&settled&&action.returnFrames>=0;
  }
  if(e.utility)e.expected=0;
 }else{
  const int npc=crewData[e.crew*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
  e.motion=action.crewMotion.size()>1;for(int m:action.crewMotion)e.motion=e.motion&&m>=0&&m<cmf_m_cnt[cmf];
  if(action.nativeCrewSummon){e.actor=nativeSkillFrames.empty()?-1:nativeSkillFrames.front().owner.type;e.expectedActor=npc;
   e.motion=nativeSkill.ownerInitialized&&nativeSkill.scriptDoneAt>=0;
   for(const auto& f:nativeSkillFrames)e.motion=e.motion&&f.owner.type==npc&&f.owner.motion>=0&&f.owner.motion<cmf_m_cnt[cmf];
  }
 }
 e.offensive=!e.utility&&(e.native||run.shots[action.index].damage>0||action.bulletIcon>=0);
 skillValidationEvents.push_back(e);
}
void skillAuditPresentation(float zoom,float x,float y,int subject){
 if(SkillAreaReview::enabled()){SkillAreaReview::observe();return;}
 if(!skillValidationEnabled()||!getenv("CS_SKILL_PRESENTATION_AUDIT")||skillValidationEvents.empty())return;
 auto& e=skillValidationEvents.back();if(action.index!=e.index||e.finished)return;
 ++e.renderFrames;e.maxZoom=std::max(e.maxZoom,zoom);if(zoom>=1.1f)++e.zoomFrames;
 if(subject==FocusCrew)++e.crewFrames;
 if(subject==FocusTransfer)++e.transferFrames;
 if(subject==FocusHero)++e.heroFrames;
 if(subject==FocusProjectile)++e.projectileFrames;
 if(subject==FocusEnemy)++e.targetFrames;
 if(subject==FocusBeneficiary)++e.beneficiaryFrames;
 const float screenX=cuteCameraX+(x-cuteCameraX)*zoom,screenY=cuteCameraY+(y-cuteCameraY)*zoom;
 if(screenX>=-8&&screenX<=DX+8&&screenY>=-8&&screenY<=DY+8)++e.inBoundsFrames;
 if(e.offensive&&action.contactIndex>0){
  int count=0,hits=0;long long shown=0;
  for(const auto& number:combatNumbers)if(number.group==damageNumberGroup&&number.target==1){++count;hits=number.hits;shown=-std::stoll(number.text);}
  const int arrived=action.contactIndex,n=e.plannedContacts;
  // Independent cumulative oracle: preserve the quoted total, not the helper implementation.
  const long long expected=e.native?(e.expected/n)*arrived+(e.expected%n)*arrived/n:(e.expected/n)*arrived+std::min((long long)arrived,e.expected%n);
  e.displayOk=e.displayOk&&count==1&&hits==arrived&&shown==expected&&hits>=e.priorHits;
  e.maxHits=std::max(e.maxHits,hits);e.shownDamage=shown;
  if(hits!=e.priorHits){char trace[240];snprintf(trace,sizeof(trace),"PRESENT_CONTACT case=%d shot=%d contacts=%d hits=%d shown=%lld expected=%lld zoom=%.3f",skillValidationIndex,e.index,arrived,hits,shown,expected,zoom);reviewTrace(trace);}
  e.priorHits=hits;
 }
}
void skillAuditNumberDraw(int hits,long long damage){
 if(!skillValidationEnabled()||!getenv("CS_SKILL_PRESENTATION_AUDIT")||skillValidationEvents.empty())return;
 auto& e=skillValidationEvents.back();if(action.index!=e.index||e.finished)return;
 e.renderedHits=std::max(e.renderedHits,hits);e.renderedDamage=damage;
}
void skillAuditIcon(int icon,int x,int y){
 if(!skillValidationEnabled()||skillValidationEvents.empty())return;
 if(action.index!=skillValidationEvents.back().index)return;
 auto& e=skillValidationEvents.back();e.icon=icon;e.iconX=x;e.iconY=y;e.iconSeen=true;
}
void skillAuditFinish(){
 if(SkillAreaReview::enabled()){SkillAreaReview::finish();return;}
 if(!skillValidationEnabled()||skillValidationEvents.empty())return;
 if(action.index!=skillValidationEvents.back().index)return;
 auto& e=skillValidationEvents.back();e.finished=true;e.damage=e.hp-run.enemyHp;e.healing=run.lives-e.allyHp;e.commits=skillModelCommits;e.contacts=action.contactIndex;e.sounds=GameSfxPlayedCount()-e.soundStart;
 e.summonsAfter=(int)run.summons.size();
 // The orbital beam invokes real collision checks throughout its active life.
 // A first-hit-only replay mask must never pass as a valid one-hit skill.
 if(e.native&&e.actor==DIANA&&e.attack==DIANA_SKILL_SATELLITESHOT)e.effect=e.effect&&e.contacts>1;
 if(e.native&&e.hitCap>0)e.effect=e.effect&&e.contacts<=e.hitCap;
 if(e.buff>=0)e.buffAfter=hero.buff[e.buff];
 if(getenv("CS_SKILL_PRESENTATION_AUDIT")){
  e.timingOk=e.lastContact<e.endFrame&&e.endFrame-e.lastContact>=24;
  if(e.native)e.timingOk=e.timingOk&&e.endFrame-e.heroStart>=48;
  // Native contact cadence is authored; never demand synthetic 60-frame stretching.
  if(!e.utility&&e.plannedContacts>1)e.timingOk=e.timingOk&&(e.native?e.lastContact>=e.firstContact:e.lastContact-e.firstContact>=60);
  const bool offensive=e.offensive;
  e.cameraOk=e.renderFrames>0&&e.maxZoom>=1.1f&&e.zoomFrames>0&&e.inBoundsFrames*5>=e.renderFrames*4;
  e.cameraOk=e.cameraOk&&(e.native?e.heroFrames>0:e.crewFrames>0);
  e.cameraOk=e.cameraOk&&(offensive?e.targetFrames>0:e.beneficiaryFrames>0);
  if(e.native&&action.handoff)e.cameraOk=e.cameraOk&&e.crewFrames>0&&e.transferFrames>0;
  if(offensive)e.displayOk=e.displayOk&&e.maxHits==e.plannedContacts&&e.shownDamage==e.expected&&e.renderedHits==e.plannedContacts&&e.renderedDamage==e.expected;
 }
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
 if(SkillAreaReview::enabled()){SkillAreaReview::drive(l);return;}
 static int phase=0,frames=0,issues=0;static long long before=0;static int lastCaptured=-1,lastHitCaptured=-1,lastHeroCaptured=-1,lastFinalCaptured=-1;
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
   std::ofstream out(std::string(folder)+"audit.tsv");out<<"captain\tcase\tcopy_count\tband\tdirect\tmixed\tshot\tcrew\trequest\tskill\tactor\texpected_actor\tattack\ticon\ticon_seen\tmotion_ok\tcontacts\tcommits\texpected_damage\tdamage\thealing\tbuff\tbuff_before\tbuff_after\teffect_ok\tsummons_before\tsummons_after\tsummons_expected\tstatus\tplanned_contacts\tfirst_contact\tlast_contact\tend_frame\thero_start\trender_frames\tcrew_frames\ttransfer_frames\thero_frames\tprojectile_frames\ttarget_frames\tbeneficiary_frames\tzoom_frames\tin_bounds_frames\tmax_zoom\tvisible_hits\tshown_damage\tdisplay_ok\ttiming_ok\tcamera_ok\trendered_hits\trendered_damage\thit_cap\tsounds_played\n";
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
   if(!getenv("CS_SKILL_STRENGTH_AUDIT"))stats.crew[crew].power=getenv("CS_SKILL_AUDIT_POWER")?std::max(1,std::min(10000,atoi(getenv("CS_SKILL_AUDIT_POWER")))):100;
   else if(c.direct>=0){
    // Direct native selection uses the same complete budget as an actual caller.
    stats.crew[crew].heroSkill=true;stats.crew[crew].casterHero=skillValidationCaptain;
    stats.crew[crew].power=stats.weapon*HeroSkillStrength::totalPct(c.direct)/100;
    stats.crew[crew].trait=Strike;
    stats.crew[crew].piercing=CombatElement::skillPierces(skillValidationCaptain,SkillAttackType(c.direct));
    stats.crew[crew].area=false;
   }
   const int request=c.mixed?crewData[crew*CREWDATASIZE+CREWDATA_SKILL1]:crewMatrixRequest,kind=SkillKind(request);
   stats.crew[crew].summon=kind==SUMMON||kind==CREWSUMMON||kind==SUMMONHERO;
   deckReveal[crew].age=MergeCombat::ResidentReveal::Duration;
  }
  const auto companions=run.board;
  for(const auto& crew:companions){Block gear;gear.family=Run::linkFamily(crew.crew);gear.x=crew.x;gear.y=2;gear.visualW=gear.visualH=1;gear.geometryExplicit=true;run.board.push_back(gear);}
  skillValidationEvents.clear();frames=0;lastCaptured=lastHitCaptured=lastHeroCaptured=lastFinalCaptured=-1;before=run.enemyHp;phase=2;return;
 }
 if(phase==2){
  if(entering()||introActive()||deckArriving())return;
  reviewTap(l.attack);if(!run.attacking){reviewTrace("FAIL full audit actual Core attack input");phase=9;return;}phase=3;return;
 }
 if(++frames>3600){reviewTrace("FAIL full audit action timeout");phase=9;return;}
 // Captures come from actual rendered frames; never advance a case while PNG is pending.
 if(getenv("CS_DOWN_ATTACK_REVIEW")&&action.index>=0&&action.heroVisual&&action.caster.attack==ATTACK_DOWN){
  static std::set<std::string> taken;int bounceFrame=action.heroStart+1,bounceY=0;bool landed=false;
  for(const auto& f:nativeSkillFrames){if(f.owner.y>=nativeSkillObjectFloor)landed=true;if(landed&&f.owner.y-nativeSkillObjectFloor<bounceY){bounceY=f.owner.y-nativeSkillObjectFloor;bounceFrame=f.elapsed;}}
  const int points[]={std::max(1,action.approachFrames/2),action.jumpStart+JUMPFRAME-1,action.jumpStart+JUMPFRAME+3,action.contacts.empty()?action.heroStart:action.contacts.front(),bounceFrame,action.returnStart+std::max(1,action.returnFrames/2)};
  const char* names[]={"run","apex","descent","impact","bounce","return"};
  for(int phase=0;phase<6;++phase)if(action.time.elapsed>=points[phase]){const std::string name="down-h"+std::to_string(action.caster.type)+"-case"+std::to_string(skillValidationIndex)+"-shot"+std::to_string(action.index)+"-"+names[phase];if(taken.insert(name).second){reviewCapture(name.c_str());return;}}
 }
 if(!skillValidationEvents.empty()){
  const auto& e=skillValidationEvents.back();
  if(e.index!=lastCaptured&&(e.iconSeen||(!e.native&&action.bulletIcon<0&&e.finished))){
   char name[100];snprintf(name,sizeof(name),"audit-h%d-case-%03d-shot-%d-skill-%d",skillValidationCaptain,skillValidationIndex,e.index,e.native?e.skill:e.request);reviewCapture(name);lastCaptured=e.index;return;
  }
  if(e.index!=lastHitCaptured&&((action.index==e.index&&action.contactIndex>0)||e.finished)){
   char name[100];snprintf(name,sizeof(name),"audit-h%d-case-%03d-shot-%d-hit",skillValidationCaptain,skillValidationIndex,e.index);reviewCapture(name);lastHitCaptured=e.index;return;
  }
  if(getenv("CS_SKILL_PRESENTATION_AUDIT")&&action.index==e.index){
   if(e.native&&e.index!=lastHeroCaptured&&action.time.elapsed>=action.heroStart&&action.contactIndex==0){
    char name[100];snprintf(name,sizeof(name),"audit-h%d-case-%03d-shot-%d-hero-focus",skillValidationCaptain,skillValidationIndex,e.index);reviewCapture(name);lastHeroCaptured=e.index;return;
   }
   if(e.index!=lastFinalCaptured&&action.contactIndex==e.plannedContacts){
    char name[100];snprintf(name,sizeof(name),"audit-h%d-case-%03d-shot-%d-final",skillValidationCaptain,skillValidationIndex,e.index);reviewCapture(name);lastFinalCaptured=e.index;return;
   }
  }
 }
 if(action.index>=0||run.nextShot!=(int)run.shots.size()||skillValidationEvents.empty()||!skillValidationEvents.back().finished)return;
 const auto& c=skillValidationCases[skillValidationIndex];int casts=0;for(const auto& shot:run.shots)if(shot.skillActive&&shot.block.family<Roles)++casts;bool ok=run.battleEnergy==4&&(int)skillValidationEvents.size()==casts&&hero.type==skillValidationCaptain&&curHero==skillValidationCaptain;
 long long sum=0;
 for(const auto& e:skillValidationEvents){
  bool pass=e.finished&&e.damage==e.expected&&e.commits==1&&e.contacts>0&&e.effect&&e.motion;
  pass=pass&&e.summonsAfter-e.summonsBefore==e.summonsExpected;
  if(getenv("CS_SKILL_STRENGTH_AUDIT"))pass=pass&&e.sounds>0;
  if(e.native)pass=pass&&e.motion&&e.actor==e.expectedActor&&e.iconSeen&&e.icon==GetHeroSkillIcon(e.skill);
  else if(SkillKind(e.request)==CREWBULLET)pass=pass&&e.iconSeen&&e.icon==SkillBulletIcon(e.request);
  else if(SkillKind(e.request)==CREWSUMMON)pass=pass&&e.actor==e.expectedActor&&e.actor>=NPC_CAPTAIN;
  if(getenv("CS_SKILL_PRESENTATION_AUDIT"))pass=pass&&e.displayOk&&e.timingOk&&e.cameraOk;
  ok=ok&&pass;sum+=e.damage;
  if(const char* folder=getenv("CS_MERGE_REVIEW_PATH")){
   std::ofstream out(std::string(folder)+"audit.tsv",std::ios::app);
   out<<skillValidationCaptain<<'\t'<<skillValidationIndex<<'\t'<<c.copies<<'\t'<<c.band<<'\t'<<c.direct<<'\t'<<c.mixed<<'\t'<<e.index<<'\t'<<e.crew<<'\t'<<e.request<<'\t'<<e.skill<<'\t'<<e.actor<<'\t'<<e.expectedActor<<'\t'<<e.attack<<'\t'<<e.icon<<'\t'<<e.iconSeen<<'\t'<<e.motion<<'\t'<<e.contacts<<'\t'<<e.commits<<'\t'<<e.expected<<'\t'<<e.damage<<'\t'<<e.healing<<'\t'<<e.buff<<'\t'<<e.buffBefore<<'\t'<<e.buffAfter<<'\t'<<e.effect<<'\t'<<e.summonsBefore<<'\t'<<e.summonsAfter<<'\t'<<e.summonsExpected<<'\t'<<(pass?"pass":"issue")
      <<'\t'<<e.plannedContacts<<'\t'<<e.firstContact<<'\t'<<e.lastContact<<'\t'<<e.endFrame<<'\t'<<e.heroStart<<'\t'<<e.renderFrames<<'\t'<<e.crewFrames<<'\t'<<e.transferFrames<<'\t'<<e.heroFrames<<'\t'<<e.projectileFrames<<'\t'<<e.targetFrames<<'\t'<<e.beneficiaryFrames<<'\t'<<e.zoomFrames<<'\t'<<e.inBoundsFrames<<'\t'<<e.maxZoom<<'\t'<<e.maxHits<<'\t'<<e.shownDamage<<'\t'<<e.displayOk<<'\t'<<e.timingOk<<'\t'<<e.cameraOk<<'\t'<<e.renderedHits<<'\t'<<e.renderedDamage<<'\t'<<e.hitCap<<'\t'<<e.sounds<<'\n';
  }
 }
 long long gearDamage=0;for(const auto& shot:run.shots)if(shot.block.family>=Roles)gearDamage+=run.monsterNpc>=0&&!shot.piercing?MonsterParts::incomingDamage(shot.damage,run.monsterLoadout()):shot.damage;
 ok=ok&&before-run.enemyHp==sum+gearDamage;
 if(!ok)++issues;
 char trace[180];snprintf(trace,sizeof(trace),"AUDIT_CASE captain=%d case=%d crew=%d band=%d direct=%d copies=%d damage=%lld status=%s",skillValidationCaptain,skillValidationIndex,c.crew,c.band,c.direct,c.copies,sum,ok?"pass":"issue");reviewTrace(trace);
 ++skillValidationIndex;phase=1;
}
