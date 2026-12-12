// Explicit display/contact fixture: no natural acquisition or reward evidence.
namespace GroupEncounterReview {
static int phase=0,age=0,captures=0;static bool ready=false,pressed=false,done=false;
static std::string account;
static long long beforeHealth=0,expectedDamage=0;
void prepare(){
 if(!review||!getenv("CS_GROUP_ENCOUNTER_REVIEW")||!crewSampleReady||done||ready)return;
 if(account.empty())account=QAAccountSnapshot();
 reviewEnemyNpc=ENEMY_SNAIL;run.stage=0;run.wave=0;run.monsterStage=-1;
 run.monsterNpc=-1;run.attacking=false;run.shots.clear();run.clearContacts();
 run.enemyHp=run.enemyMax=900000;run.enemyAttack=60;run.lost=false;
 run.configureGroup(ENEMY_SNAIL,std::min(3,phase+1));
 if(phase==3)run.enemyHp=0;
 run.battleEnergy=Run::BattleEnergyMax;enemyTurn=EnemyTurn();action=CombatAction();
 ready=true;age=0;
}
void draw(){
 if(!review||!getenv("CS_GROUP_ENCOUNTER_REVIEW")||!crewSampleReady||done||!ready||reviewCapturePending)return;
 if(++age<30)return;
 const char* names[]={"group-one","group-two","group-three","group-lead-defeated"};
 if(phase<4){
  reviewCapture(names[phase]);++captures;++phase;
  if(phase<4)ready=false;
  return;
 }
 if(!pressed){
  if(entering()||waveTransition.active()||run.attacking||weaponSwap.running())return;
  beforeHealth=run.monsterHealth();expectedDamage=run.preview(stats);
  const auto l=layout();MergeRouletteTouch(0,999,l.attack.x+l.attack.w/2,l.attack.y-l.attack.h/2);
  MergeRouletteTouch(2,999,l.attack.x+l.attack.w/2,l.attack.y-l.attack.h/2);
  pressed=true;age=0;return;
 }
 if(run.attacking||age<60)return;
 if(run.battleEnergy!=Run::BattleEnergyMax-1){reviewTrace("FAIL grouped real attack did not cost exactly one action");done=true;return;}
 if(run.wave!=0||run.monsterHealth()<=0||run.enemyHp!=0){reviewTrace("FAIL surviving group cleared early or lead resurrected");done=true;return;}
 if(expectedDamage<=0||beforeHealth-run.monsterHealth()!=expectedDamage){reviewTrace("FAIL grouped native contacts differ from real forecast");done=true;return;}
 reviewCapture("group-survivors-after-attack");++captures;
 reviewTrace(QAAccountSnapshot()==account?"PASS grouped battle preserves account wallets and inventory":"FAIL grouped battle mutates account");
 reviewTrace(captures==5?"PASS five grouped native presentations and actual paid attack with surviving enemies":"FAIL grouped native captures");
 reviewTrace("DONE grouped encounter presentation");done=true;
}
}
