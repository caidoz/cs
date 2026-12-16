#include "qa_boss_pattern.inc"
// Prepared isolated QA only. Real Core attack, native counter timeline, no forced win.
namespace QAMonsterAudit {
int index=getenv("CS_QA_MONSTER_ATTACK_CASE")?atoi(getenv("CS_QA_MONSTER_ATTACK_CASE")):0,age=0;bool ready=false,done=false,pressed=false,laserCaptured=false,satelliteCaptured=false;
long long hpBefore=0,monsterBefore=0;int turnBefore=0;
int observedPattern=-1,observedHits=0;
bool focusCaptured=false;std::string focusWire;
const int types[]={ENEMY_SPIDER,ENEMY_SPIDER,ENEMY_SPIDER,ENEMY_TREE,ENEMY_MACHINE,ENEMY_BAHAMUT};
int npcForCase(){return getenv("CS_QA_FOGRA_REVIEW")?(index==3?ENEMY_FOGRA_RED:ENEMY_FOGRA):types[index];}
void prepare(){
 if(getenv("CS_QA_BOSS_PATTERN_REVIEW")){QABossPatternAudit::prepare();return;}
 if(!getenv("CS_QA_MONSTER_ATTACK_AUDIT")||!crewSampleReady||ready||done)return;
 HeroFragmentsEnsure();robin.heroFragments[DIANA]=robin.heroFragments[MAXX]=100;
 run=Run();run.roster=&roster;run.choosing=false;run.drafted=true;run.stage=0;run.wave=index==1?4:index==2||index==5?14:index==3?8:index==4?3:0;
 if(getenv("CS_QA_FOGRA_REVIEW")&&index==5){run.stage=RaidRegionScenery::sceneForBiome(2);run.wave=9;}
 reviewEnemyNpc=npcForCase();run.setBattleShape(0,0);run.enemyHp=run.enemyMax=1000000;run.enemyAttack=100;
 run.setVitals(100000,0);run.guard=0;run.setCastleHealth(10000);run.configureGroup(npcForCase(),getenv("CS_QA_FOGRA_REVIEW")&&index==5?2:index>=2?index==4?2:3:1);
 if(const char* turn=getenv("CS_QA_MONSTER_COUNTER_TURN"))run.monsterActionTurn=atoi(turn);
 Block sword;sword.family=Sword;sword.level=1;sword.x=sword.y=0;run.board={sword};run.battleEnergy=5;
 stats=Stats();stats.weapon=100;stats.realVitals=true;stats.partyAttack[0]=stats.partyAttack[1]=20;holdVitals=true;
 action=CombatAction();enemyTurn=EnemyTurn();animation=0;pendingPass=false;waveTransition=MergeCombat::WaveTransition();
 ready=true;pressed=laserCaptured=satelliteCaptured=false;age=0;observedPattern=-1;observedHits=0;
 focusCaptured=false;focusWire.clear();
}
void draw(){
 if(getenv("CS_QA_BOSS_PATTERN_REVIEW")){QABossPatternAudit::draw();return;}
 if(!getenv("CS_QA_MONSTER_ATTACK_AUDIT")||!ready||done||reviewCapturePending)return;
 if(++age>3000){reviewTrace("FAIL monster audit actual turn timeout");done=true;return;}
 if(!pressed){
  if(age<60||entering()||introActive()||deckArriving()||startEventActive())return;
  char msg[240];snprintf(msg,sizeof(msg),"MONSTER_AUDIT case=%d npc=%d wave=%d count=%d zoom=%.4f heroes=%d/%d/%d",index,npcForCase(),run.wave,run.groupCount,monsterZoom(layout(),npcForCase(),enemyData[npcForCase()*ENEMYDATASIZE+ENEMYDATA_CMF]),IsGetHero(ROBIN),IsGetHero(DIANA),IsGetHero(MAXX));reviewTrace(msg);
  char name[60];snprintf(name,sizeof(name),"monster-audit-%d-ready",index);reviewCapture(name);
  hpBefore=run.lives;monsterBefore=run.monsterHealth();turnBefore=run.monsterActionTurn;
  const auto l=layout();Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){reviewTrace("FAIL monster audit missing Core");done=true;return;}
  cocos2d::Touch touch;touch.setTouchInfo(987,l.attack.x+l.attack.w/2,DY-(l.attack.y-l.attack.h/2));core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);
  if(!run.attacking){reviewTrace("FAIL monster audit attack input rejected");done=true;return;}pressed=true;age=0;return;
 }
 if(enemyTurn.started){observedPattern=enemyTurn.pattern.index;observedHits=enemyTurn.hits;}
 if(getenv("CS_QA_BOSS_CAMERA_REVIEW")&&enemyTurn.started){
  if(bossAttackCamera.attacking&&!bossAttackCamera.ready()){
   if(enemyTurn.time.elapsed!=0){reviewTrace("FAIL boss attack starts before focus settles");done=true;return;}
   if(focusWire.empty())focusWire=run.encode();else if(focusWire!=run.encode()){reviewTrace("FAIL camera preflight changes model save");done=true;return;}
  }
  if(!focusCaptured&&bossAttackCamera.attacking&&bossAttackCamera.ready()&&enemyTurn.time.elapsed>=enemyTurn.phases.approach+24){
   const bool framed=bossAttackCamera.bodyTop+bossAttackCamera.baseY+bossAttackCamera.y<=bossAttackCamera.safeTop+.1f&&bossAttackCamera.bodyBottom+bossAttackCamera.baseY+bossAttackCamera.y>=0;
   if(!framed||AdaptiveUi::scale()!=1||ticks-bossUiRenderedTick>4||bossGaugeCount<5||bossGaugeLowest<0){char why[260];snprintf(why,sizeof(why),"FAIL boss focus framed=%d bottom=%.3f scale=%.3f ui_age=%d gauges=%d lowest=%.3f",framed,bossAttackCamera.bodyBottom+bossAttackCamera.baseY+bossAttackCamera.y,AdaptiveUi::scale(),ticks-bossUiRenderedTick,bossGaugeCount,bossGaugeLowest);reviewTrace(why);done=true;return;}
   char gauge[240];snprintf(gauge,sizeof(gauge),"BOSS_GAUGES count=%d lowest=%.3f world_pan=%.3f ui_pan=%.3f",bossGaugeCount,bossGaugeLowest,bossCameraPanY(),bossControlPanY());reviewTrace(gauge);
   char name[80];snprintf(name,sizeof(name),"boss-camera-%d-focus",index);reviewCapture(name);focusCaptured=true;reviewTrace("PASS boss body fully framed at unchanged scale after camera settles; combat UI still rendered and translated");
  }
 }
 if(enemyTurn.started&&getenv("CS_QA_FOGRA_REVIEW")&&FograCombat::enabled&&!FograCombat::frames.empty()){
  const int t=enemyTurn.time.elapsed;
  const int cmf=enemyData[npcForCase()*ENEMYDATASIZE+ENEMYDATA_CMF];const auto& frame=FograCombat::at(t);const short* attack=cmd_m_crash[cmf]+frame.body.motion*8;
  if(t<FograCombat::impact&&run.lives<hpBefore){reviewTrace("FAIL Fogra HP changes before native contact");done=true;return;}
  if(!laserCaptured&&frame.beam.active){char name[60];snprintf(name,sizeof(name),"fogra-%d-overhead-laser",index);reviewCapture(name);laserCaptured=true;}
  else if(!satelliteCaptured&&!FograCombat::at(t).shots.empty()){char name[60];snprintf(name,sizeof(name),"fogra-%d-satellite-fire",index);reviewCapture(name);satelliteCaptured=true;}
 }
 if(enemyTurn.started&&npcForCase()==ENEMY_SPIDER&&!laserCaptured&&(renderedEnemyMotion==PO_C27_D_LAY2||renderedEnemyMotion==PO_C27_D_LAY3||renderedEnemyMotion==PO_C27_U_LAY2||renderedEnemyMotion==PO_C27_U_LAY3)){
  char name[60];snprintf(name,sizeof(name),"monster-audit-%d-laser-motion",index);reviewCapture(name);laserCaptured=true;
 }
 if(run.attacking||age<60)return;
 if(getenv("CS_QA_BOSS_CAMERA_REVIEW")){
  if(!focusCaptured||bossCameraPanY()!=0){reviewTrace("FAIL camera does not return before player control");done=true;return;}
  char name[80];snprintf(name,sizeof(name),"boss-camera-%d-restored",index);reviewCapture(name);reviewTrace("PASS camera restores exactly before next player action");
 }
 const bool paidDamage=run.battleEnergy==4&&run.monsterHealth()<monsterBefore;
 char msg[420];snprintf(msg,sizeof(msg),"MONSTER_AUDIT_RESULT case=%d hp=%lld->%lld shared_pool=1 laser_motion_seen=%d counter_patterns=%d primary_pattern=%d survivors=%d counter_turns=%d energy=%d monster_hp=%lld->%lld paid_damage=%d",index,hpBefore,run.lives,laserCaptured,observedHits,observedPattern,run.livingMonsters(),run.monsterActionTurn-turnBefore,run.battleEnergy,monsterBefore,run.monsterHealth(),paidDamage);reviewTrace(msg);
 if(!paidDamage)reviewTrace("ANOMALY actual attack accepted but expected paid damage not observed; not a passing case");
 char name[60];snprintf(name,sizeof(name),"monster-audit-%d-settled",index);reviewCapture(name);
 if(++index==6){done=true;reviewTrace("DONE actual monster attack audit");return;}ready=false;
}
}
