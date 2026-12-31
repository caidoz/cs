// Visible, wall-clock paced QA. Only prepares isolated inputs; tick(), native
// movement/contact delivery and finishCombatTurn() own the complete exchange.
namespace BossRealtimeReview {
const int skills[3][9]={{0,4,18,19,20,21,22,23,24},{30,34,48,49,50,51,52,53,54},{60,64,79,80,81,82,83,84,85}};
const char* names[19]={"Frog","Larva","Salamander","Giant","Ifrit","Mammoth","Machine","Angel","Kimera","Ship","Fogra","Bahamut","Death","Debrion","Elkein II","Tetra","Castle Boss IV","Labeth","Elkein"};
int boss=getenv("CS_BOSS_REALTIME_BEGIN")?std::max(0,std::min(18,atoi(getenv("CS_BOSS_REALTIME_BEGIN")))):0;
int round=0,phase=0,actor=0,skill=0,heroHits=0,bossHits=0,issues=0,turnTick=0;
bool heroSeen=false,heroDone=false,bossSeen=false,bossDone=false,overlap=false,finished=false;
long long enemyBefore=0,allyBefore=0;double waitUntil=0;
const auto started=std::chrono::steady_clock::now();
double seconds(){return std::chrono::duration<double>(std::chrono::steady_clock::now()-started).count();}
void log(const char* event){char line[480];snprintf(line,sizeof(line),"BOSS_REALTIME event=%s wall=%.3f tick=%d boss=%d npc=%d round=%d hero=%d skill=%d hero_hits=%d boss_hits=%d enemy_hp=%lld ally_hp=%lld native_pattern=%d overlap=%d",event,seconds(),ticks,boss,ENEMY_FROG+boss,round,actor,skill,heroHits,bossHits,run.monsterHealth(),run.lives,enemyTurn.pattern.index,overlap);reviewTrace(line);}
}
void drawBossRealtimeReview(){
 using namespace BossRealtimeReview;
 const float s=DX/640.f;const int index=std::min(18,boss);char text[180];
 snprintf(text,sizeof(text),u8"보스 %02d / 19 · %s",index+1,names[index]);label(text,DX/2,DY-176*s,.56f,0xFFE2A2);
 const char* heroes[]={u8"로빈",u8"디아나",u8"맥스"};
 snprintf(text,sizeof(text),u8"실시간 1배속 · %s · 스킬 %d · %02d / 27",heroes[actor],skill,std::min(27,round+1));label(text,DX/2,DY-204*s,.46f,0xBEE6D5);
 const char* state=finished?u8"검사 완료":run.lost?u8"실제 패배":enemyTurn.started?u8"보스 접근 → 공격 → 복귀":action.index>=0?u8"히어로 접근 → 스킬 → 복귀":u8"다음 턴 대기";
 label(state,DX/2,DY-231*s,.43f,0xFFFFFF);
}
void bossRealtimeReview(const Layout& l){
 using namespace BossRealtimeReview;
 if(finished)return;
 if(phase==0){
  if(boss==19){log("DONE");reviewTrace("DONE realtime boss gameplay review");finished=true;return;}
  crewSkillSampleReset(0);run.board.clear();run.wave=14;run.stage=std::min(18,boss);run.campaignStage=-1;
  cocos2d::Director::getInstance()->setAnimationInterval(1.f/60.f);
  reviewEnemyNpc=ENEMY_FROG+boss;run.enemyHp=run.enemyMax=30000;run.enemyAttack=100;
  run.setVitals(30000,0);run.guard=0;run.setCastleHealth(30000);run.livingHeroMask=7;
  HeroFragmentsEnsure();robin.heroFragments[DIANA]=robin.heroFragments[MAXX]=100;
  run.configureGroup(reviewEnemyNpc,1);run.battleEnergy=5;run.spins=1000;round=0;
  holdVitals=true;stats.realVitals=true;stats.partyAttack[0]=stats.partyAttack[1]=0;
  introElapsed=entryElapsed=startEventElapsed=-1;heroSortieAge=partySortieAge=-1;
  bossAttackCamera.clear();combatNumbers.clear();heroHpHold=-1;
  waitUntil=seconds()+3;phase=1;log("BOSS_BEGIN");return;
 }
 if(phase==1){
  if(seconds()<waitUntil||run.attacking||entering()||introActive()||deckArriving())return;
  actor=round%3;skill=skills[actor][round/3];crewMatrixRequest=-1;crewMatrixDirect=skill;
  const long long budget=100LL*HeroSkillStrength::totalPct(skill)/100;
  stats.weapon=budget;stats.weaponBy[0]=budget;stats.partyAttack[0]=stats.partyAttack[1]=0;if(actor>0)stats.partyAttack[actor-1]=budget;
  Block weapon;weapon.family=Sword;weapon.level=1;weapon.weaponHero=actor;weapon.x=0;weapon.y=0;weapon.visualW=weapon.visualH=1;weapon.geometryExplicit=true;
  run.board={weapon};run.battleEnergy=5;heartDisplay=5;run.choosing=false;
  enemyBefore=run.monsterHealth();allyBefore=run.lives;heroHits=bossHits=0;heroSeen=heroDone=bossSeen=bossDone=overlap=false;
  turnTick=ticks;reviewTap(l.attack);
  if(!run.attacking){log("INPUT_BLOCKED");++issues;waitUntil=seconds()+2;return;}
  log("TURN_BEGIN");phase=2;return;
 }
 if(action.index>=0){
  if(!heroSeen){heroSeen=true;log("HERO_BEGIN");}
  if(enemyTurn.started&&!enemyTurn.complete&&!overlap){overlap=true;++issues;log("FAIL_OVERLAP");}
  if(action.heroVisual&&action.caster.type!=actor&&!overlap){overlap=true;++issues;log("FAIL_ACTOR");}
  if(action.contactIndex>heroHits){heroHits=action.contactIndex;log("HERO_CONTACT");}
 }else if(heroSeen&&!heroDone){heroDone=true;log("HERO_RETURNED");}
 if(enemyTurn.started){
  if(!bossSeen){bossSeen=true;log("BOSS_BEGIN_ATTACK");}
  if(enemyTurn.hitsShown>bossHits){bossHits=enemyTurn.hitsShown;log("BOSS_CONTACT");}
  if(enemyTurn.complete&&!bossDone){bossDone=true;log("BOSS_RETURNED");}
 }
 if(run.attacking){
  if(ticks-turnTick>60*120&&phase!=3){++issues;phase=3;log("FAIL_TIMEOUT");}
  return;
 }
 const bool defeated=run.lost,cleared=run.stage!=std::min(18,boss)||run.wave!=14||!run.pendingRewards.empty();
 if(!heroSeen||heroHits==0){++issues;log("FAIL_NO_HERO_CONTACT");}
 log(defeated?"DEFEAT":cleared?"CLEAR":"TURN_END");
 if(defeated||cleared||++round==27){
  log("BOSS_END");RewardPopup::closeNow();++boss;phase=0;
 }else {phase=1;waitUntil=seconds()+1.5;}
}
