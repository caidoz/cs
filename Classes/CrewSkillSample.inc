// Opt-in, isolated interactive fixtures. Uses the real action and damage paths.
bool crewSkillSampleEnabled(){return review&&(std::getenv("CS_CREW_SKILL_SAMPLE")||std::getenv("CS_CREW_SKILL_MATRIX"));}
int crewSampleMode=2,crewSampleBuffer=-1,crewSampleRecipient=61,crewSampleMultiplier=1;
long long crewSampleBase=0,crewSampleBoosted=0;
bool crewSampleReady=false;
Box crewSampleButton(int index){const float s=DX/640.f;return {(int)((16+index*154)*s),DY-(int)(110*s),(int)(146*s),(int)(30*s)};}
void crewSkillSampleMeasure(){
 Effects effects;crewSampleBase=crewSampleBoosted=0;crewSampleMultiplier=1;
 for(const auto& b:run.ordered()){
  const Shot current=run.evaluate(b,stats,effects);
  if((crewSampleMode==1&&b.family==Sword)||(crewSampleMode!=1&&b.crew==crewSampleRecipient)){
   Effects plain;crewSampleBase=run.evaluate(b,stats,plain).damage;crewSampleBoosted=current.damage;
   crewSampleMultiplier=crewSampleBase>0?(int)(crewSampleBoosted/crewSampleBase):1;
  }
 }
}
void crewSkillSampleReset(int mode){
 crewSampleRecipient=std::getenv("CS_CREW_SKILL_SAMPLE_STARTER")?CREW_GRANDFA:61;
 if(getenv("CS_BILLY_REVIEW"))crewSampleRecipient=CREW_MAN;
 crewSampleMode=mode;crewSampleBuffer=mode==0?-1:mode==1?3:63;
 run=Run();run.roster=&roster;run.choosing=false;run.stage=0;run.setBattleShape(0);
 run.setVitals(9999,0);run.guard=0;run.enemyHp=run.enemyMax=1000000;run.enemyAttack=1;run.battleEnergy=5;
 run.board.clear();run.tray.clear();holdVitals=true;debugFirstBoss=false;reviewEnemyNpc=ENEMY_SNAIL;
 auto place=[&](int crew,int x){Block b;b.crew=crew;b.family=MergeTrees::Role(crew);b.level=MergeTrees::Star(crew);b.x=x;b.y=0;if(run.fits(b))run.board.push_back(b);};
 if(crewSampleBuffer>=0)place(crewSampleBuffer,3);
 if(mode==1){Block sword;sword.family=Sword;sword.level=1;sword.x=2;sword.y=0;if(run.fits(sword))run.board.push_back(sword);}
 else place(crewSampleRecipient,2);
 if(std::getenv("CS_CREW_SKILL_SAMPLE_REVERSE")&&crewSampleBuffer>=0)run.board.front().x=0;
 crewSkillSampleMeasure();
 action=CombatAction();enemyTurn=EnemyTurn();animation=0;introElapsed=-1;entryElapsed=MergeCastleTransition::Duration;startEventElapsed=-1;
 waveTransition=MergeCombat::WaveTransition();turretFire.age=-1;spinFlightFrame=-1;spinDrops.clear();combatNumbers.clear();
 automaticMerge=AutomaticMerge();pendingPass=false;refillPending=false;heartDisplay=5;spentHeart=-1;portraitCameraY=0;
 entryChoiceOpen=resumePromptOpen=quitPromptOpen=false;resumePromptChecked=true;finger=picked=-1;touchDisable=false;
 heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
 guardDisplay=MergeCombat::AnimatedValue();guardDisplay.set(run.guard);guardDisplay.advance(1);
 for(const auto& b:run.board)if(b.crew>=0)deckReveal[b.crew].age=MergeCombat::ResidentReveal::Duration;
 updateHeroCostume(false);resetCastleSorties(true);rememberReelSymbols();crewSampleReady=true;
 char detail[240];std::snprintf(detail,sizeof(detail),"SAMPLE mode=%d buffer=%d recipient=%d cells=%d multiplier=%d baseline=%lld boosted=%lld",mode,crewSampleBuffer,mode==1?-1:crewSampleRecipient,(int)run.board.size(),crewSampleMultiplier,crewSampleBase,crewSampleBoosted);reviewTrace(detail);
}
void crewSkillSampleInitialize(){
 if(!crewSkillSampleEnabled()||crewSampleReady)return;
 const char* mode=std::getenv("CS_CREW_SKILL_SAMPLE");if(!mode)mode="hero";crewSkillSampleReset(!std::strcmp(mode,"hero")?0:!std::strcmp(mode,"buff")?1:2);
}
bool crewSkillSampleTouch(int phase,int id,float x,float y){
 if(!crewSkillSampleEnabled())return false;
 static int pressed=-1;
 if(phase==0)for(int i=0;i<4;++i)if(crewSampleButton(i).has(x,y)){pressed=id;if(!run.attacking)crewSkillSampleReset(i<3?i:crewSampleMode);return true;}
 if(id==pressed){if(phase==2||phase==3)pressed=-1;return true;}return false;
}
void drawSkillValidationLabel();
void drawBossRealtimeReview();
void drawCrewSkillSample(){
 if(getenv("CS_BOSS_REALTIME_REVIEW")){drawBossRealtimeReview();return;}
 if(getenv("CS_QA_FOGRA_REVIEW")){label(u8"QA 준비계정",DX/2,DY-64,.36f,0xBEE6D5);return;}
 if(getenv("CS_SKILL_FULL_AUDIT")){drawSkillValidationLabel();return;}
 if(getenv("CS_SKILL_TITLE_REVIEW")||getenv("CS_BATTLE_STATUS_REVIEW")||getenv("CS_GROUP_ENCOUNTER_REVIEW")||getenv("CS_REGIONAL_TACTICS_REVIEW")||getenv("CS_REGIONAL_PLAYTHROUGH"))return;
 if(!crewSkillSampleEnabled())return;crewSkillSampleMeasure();const float s=DX/640.f;
 if(std::getenv("CS_CREW_SKILL_MATRIX")){
  char title[160];std::snprintf(title,sizeof(title),"ALL SKILLS / hero %d / request %d / direct %d",curHero,crewMatrixRequest,crewMatrixDirect);
  label(title,DX/2,DY-(int)(90*s),.52f,0xFFE2A2);return;
 }
 const char* modes[]={u8"\ud788\uc5b4\ub85c \uc2a4\ud0ac",u8"\ubc84\ud504",u8"\uc870\ud569",u8"\ub2e4\uc2dc \ubc30\uce58"};
 label(u8"NPC \uc2a4\ud0ac \uc0d8\ud50c \u00b7 \uacf5\uaca9 \ubc84\ud2bc\uc73c\ub85c \ubc1c\ub3d9",DX/2,DY-(int)(84*s),.55f,0xFFE2A2);
 for(int i=0;i<4;++i){const Box b=crewSampleButton(i);panel(b,i==crewSampleMode?0x395A59:0x182735,0xB99850);label(modes[i],b.x+b.w/2,b.y-(int)(6*s),.48f,0xFFE8C5);}
 char info[192];std::snprintf(info,sizeof(info),u8"%s \u00b7 \ub2e4\uc74c \uacf5\uaca9 x%d \u00b7 %lld -> %lld",crewSampleMode==0?(crewSampleRecipient==CREW_GRANDFA?u8"히어로 호출 동료 *1":u8"\uc5d0\ubc18 *6"):crewSampleMode==1?u8"\ucd08\ubcf4 \ucd1d\uc7a5 *1 -> \uac80":u8"\ud669\uae08\uc655 *6 -> \uc5d0\ubc18 *6",crewSampleMultiplier,crewSampleBase,crewSampleBoosted);
 label(info,DX/2,DY-(int)(148*s),.46f,0xBEE6D5);
}
void crewSkillMatrixReview(const Layout& l);
void combatFeelReview(const Layout& l);
void billySkillReview(const Layout& l){
 static int phase=0,frames=0,lastHit=0;static long long before=0,expected=0;
 if(reviewCapturePending||phase==4)return;
 if(phase==0){
  holdVitals=false;refreshHeroVitals();
  const long long oldWeapon=stats.weapon,oldPower=stats.crew[CREW_MAN].power;
  Block sword;sword.family=Sword;sword.level=3;sword.x=0;sword.y=0;run.board.push_back(sword);updateHeroCostume(false);
  const auto quote=detailCrewStats(CREW_MAN,combatCrewLevels[CREW_MAN],stats.weapon,hero.type);
  char growth[200];snprintf(growth,sizeof(growth),"BILLY_GROWTH weapon=%lld->%lld power=%lld->%lld quoted=%lld",oldWeapon,stats.weapon,oldPower,stats.crew[CREW_MAN].power,quote.power);reviewTrace(growth);
  reviewTrace(stats.weapon>oldWeapon&&stats.crew[CREW_MAN].power>oldPower&&stats.crew[CREW_MAN].power==quote.power?"PASS landed captain weapon refreshes Billy skill power":"FAIL stale Billy growth quote");
  run.board.back().family=Gloves;updateHeroCostume(false);crewSkillSampleMeasure();holdVitals=true;run.setVitals(9999,0);run.lives=9999;
  ++damageNumberGroup;combatNumbers.clear();
  bool ok=true;for(int i=1;i<=10;++i){accumulateCombatDamage(10,1,300,400,0xFFE19A);ok=ok&&combatNumbers.size()==1&&combatNumbers[0].text=="-"+std::to_string(i*10)&&combatNumbers[0].pulseAge==0&&combatNumbers[0].hits==i;}
  reviewTrace(ok?"PASS ten physical damage shares keep one cumulative number 10 through 100":"FAIL cumulative damage number");
  ++damageNumberGroup;accumulateCombatDamage(7,1,300,400,0xFFE19A);accumulateCombatDamage(9,2,300,400,0xFFE19A);
  reviewTrace(combatNumbers.size()==3&&combatNumbers[1].hits==1&&combatNumbers[2].hits==1?"PASS separate attacks and targets keep separate totals":"FAIL damage number grouping");combatNumbers.clear();
  before=run.enemyHp;reviewCapture("billy-ready");phase=1;return;
 }
 if(phase==1){if(entering()||introActive()||deckArriving())return;reviewTap(l.attack);reviewTrace(run.attacking?"PASS Billy attack through actual Core input":"FAIL Billy input");phase=2;return;}
 if(++frames>1800){reviewTrace("FAIL Billy skill timeout");phase=4;return;}
 if(action.index>=0&&action.contactIndex>lastHit){
  lastHit=action.contactIndex;expected=action.plannedDamage;long long arrived=0;
  for(int i=0;i<lastHit;++i)arrived+=CombatSkill::share(expected,i,(int)action.contacts.size());
  int count=0;for(const auto& number:combatNumbers)if(number.group==damageNumberGroup&&number.target==1){++count;reviewTrace(-std::stoll(number.text)==arrived?"PASS displayed cumulative number equals physically delivered damage":"FAIL displayed damage total");}
  reviewTrace(count==1&&before-run.enemyHp==arrived?"PASS one live number and exact HP at native contact":"FAIL Billy damage delivery");
  reviewCapture("billy-hit");phase=3;
 }
 if(phase==3&&action.index<0){
  reviewTrace(expected>0&&before-run.enemyHp==expected&&skillModelCommits==1?"PASS Billy skill delivers full queued damage exactly once":"FAIL Billy final damage");
  reviewCapture("billy-done");reviewTrace("DONE Billy skill review");phase=4;
 }
}
#include "SkillValidationReview.inc"
#include "BossRealtimeReview.inc"
void crewSkillSampleReview(const Layout& l){
 if(getenv("CS_BOSS_REALTIME_REVIEW")){bossRealtimeReview(l);return;}
 if(getenv("CS_REGIONAL_PLAYTHROUGH")){RegionalPlaythroughReview::tick(l);return;}
 if(getenv("CS_SKILL_FULL_AUDIT")){skillValidationReview(l);return;}
 if(getenv("CS_BILLY_REVIEW")){billySkillReview(l);return;}
 if(std::getenv("CS_COMBAT_FX_REVIEW")){combatFeelReview(l);return;}
 if(std::getenv("CS_CREW_SKILL_MATRIX")){crewSkillMatrixReview(l);return;}
 if(!std::getenv("CS_CREW_SKILL_SAMPLE_TEST"))return;
 static int phase=0,frames=0;static bool heroSeen=false,buffVerified=false;static int titleStage=0;
 if(reviewCapturePending||phase==3)return;
 if(phase==0){
  bool fits=run.board.size()==(crewSampleMode?2:1);for(int i=0;i<(int)run.board.size();++i)fits=fits&&run.fits(run.board[i],i);
  reviewTrace(fits?"PASS native sample NPCs placed without overlap":"FAIL sample placement");
  const int expectedMultiplier=crewSampleMode&&!std::getenv("CS_CREW_SKILL_SAMPLE_REVERSE")?MergeBoard::InspireMul(MergeTrees::Star(crewSampleBuffer)):1;
  reviewTrace(crewSampleMultiplier==expectedMultiplier&&crewSampleBoosted==crewSampleBase*expectedMultiplier?"PASS sample forecast applies the exact next-attack buff":"FAIL sample forecast buff");
  reviewCapture("skill-sample-formation");phase=1;return;
 }
 if(phase==1){reviewTap(l.attack);reviewTrace(run.attacking?"PASS actual attack button starts sample combat":"FAIL sample attack input");phase=2;return;}
 if(++frames>3000){reviewTrace("FAIL sample combat timeout");phase=3;return;}
 if(crewSampleMode&&!buffVerified&&!run.shots.empty()){
  long long queued=-1;for(const auto& shot:run.shots)if((crewSampleMode==1&&shot.block.family==Sword)||(crewSampleMode!=1&&shot.block.crew==61))queued=shot.damage;
  buffVerified=queued==crewSampleBoosted;
  reviewTrace(buffVerified?"PASS queued recipient damage includes native Inspire buff":"FAIL sample queued buff");
  if(crewSampleMode==1)reviewCapture("skill-sample-buff");
 }
 if(getenv("CS_SKILL_HANDOFF_REVIEW")&&action.handoff&&action.sourceHeadKnown&&action.targetHeadKnown){
  static bool captured[3]={false,false,false};const int age=action.time.elapsed;
  const int stage=age<SkillHandoff::Rise?0:age<SkillHandoff::Rise+SkillHandoff::Flight?1:2;
  const int threshold=stage==0?4:stage==1?SkillHandoff::Rise+6:SkillHandoff::Rise+SkillHandoff::Flight+2;
  if(!captured[stage]&&age>=threshold&&age<action.heroStart){
   captured[stage]=true;char name[64];snprintf(name,sizeof(name),"skill-handoff-%d",stage);reviewCapture(name);
   const auto pose=SkillHandoff::pose(age,action.sourceHead,action.targetHead,DX/640.f);
   char line[240];snprintf(line,sizeof(line),"HANDOFF stage=%d age=%d hero_start=%d source=%.1f,%.1f target=%.1f,%.1f icon=%.1f,%.1f",stage,age,action.heroStart,action.sourceHead.x,action.sourceHead.y,action.targetHead.x,action.targetHead.y,pose.at.x,pose.at.y);reviewTrace(line);
   reviewTrace(action.heroStart==SkillHandoff::HeroStart&&action.contactIndex==0?"PASS icon handoff precedes native hero action and contacts":"FAIL premature handoff action");return;
  }
 }
 if(getenv("CS_SKILL_TITLE_REVIEW")){
  if(titleStage==0&&combatSkillTitle.visible()&&combatSkillTitle.age>=.02f){
   reviewTrace("PASS skill title enters at actual hero activation");reviewCapture("skill-title-enter");titleStage=1;return;
  }
  if(titleStage==1&&combatSkillTitle.visible()&&combatSkillTitle.age>=.10f){
   reviewTrace(combatSkillTitle.opacity()>.8f?"PASS skill title holds briefly":"FAIL skill title opacity");reviewCapture("skill-title-hold");titleStage=2;return;
  }
  if(titleStage==2&&!combatSkillTitle.visible()){
   reviewTrace(combatSkillTitle.age>=CombatText::SkillTitle::Life?"PASS skill title expires independently of native action":"FAIL skill title expiry");reviewCapture("skill-title-gone");titleStage=3;return;
  }
 }
 if(crewSampleMode!=1&&!heroSeen&&!action.heroMotion.empty()&&action.kind==HEROSKILL&&action.time.elapsed>=action.heroStart){
  heroSeen=true;reviewTrace(action.heroMotion.size()>1?"PASS NPC requests full native hero skill motion":"FAIL hero skill fell back to idle");reviewCapture("skill-sample-hero");
 }
 if(!run.attacking){
  if(getenv("CS_SKILL_TITLE_REVIEW")&&titleStage!=3)return;
  reviewTrace((crewSampleMode==1||heroSeen)&&(!crewSampleMode||buffVerified)&&run.nextShot==(int)run.shots.size()?"PASS sample resolves each NPC once including the buffed recipient":"FAIL incomplete skill sample");
  reviewCapture("skill-sample-complete");reviewTrace("DONE crew skill sample");phase=3;
 }
}

#include "CrewSkillMatrixReview.inc"

#include "CombatFeelReview.inc"
