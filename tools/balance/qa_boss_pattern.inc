// Isolated prepared account, real Core pointer actions and full native timelines.
namespace QABossPatternAudit {
std::vector<int> npcs;int sample=0,turn=0,age=0,expected=-1,observed=-1,cycles=0;bool ready=false,pressed=false,done=false,barrageCaptured=false;
long long hp=0;int energy=0;std::vector<int> sequence;
void prepare(){
 if(!getenv("CS_QA_BOSS_PATTERN_REVIEW")||!crewSampleReady||ready||done)return;
 if(npcs.empty()){
  if(const char* selected=getenv("CS_QA_BOSS_PATTERN_NPC"))npcs.push_back(atoi(selected));
  else {
   for(const auto& row:RegionCombat::Rows)for(int n:row.boss)if(std::find(npcs.begin(),npcs.end(),n)==npcs.end())npcs.push_back(n);
   std::sort(npcs.begin(),npcs.end());
   if(const char* start=getenv("CS_QA_BOSS_PATTERN_START"))npcs.erase(std::remove_if(npcs.begin(),npcs.end(),[&](int n){return n<atoi(start);}),npcs.end());
  }
  if(npcs.empty()){reviewTrace("FAIL boss pattern empty authored roster");done=true;return;}
 }
 const int npc=npcs[sample],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
 sequence.clear();for(int i=0;i<3;++i){int p=nativeEnemyPattern(npc,cmf,i).index;if(std::find(sequence.begin(),sequence.end(),p)==sequence.end())sequence.push_back(p);}
 if(sequence.empty()||sequence[0]<0){reviewTrace("FAIL boss has no actual native attack pattern");done=true;return;}
 HeroFragmentsEnsure();robin.heroFragments[DIANA]=robin.heroFragments[MAXX]=npc==ENEMY_FOGRA?100:0;
 run=Run();run.roster=&roster;run.choosing=false;run.drafted=true;run.wave=14;run.enemyHp=run.enemyMax=3000000;run.configureGroup(npc,3);reviewEnemyNpc=npc;
 run.enemyAttack=100;run.setVitals(1000000,0);run.guard=0;run.setCastleHealth(100000);run.setBattleShape(0,0);
 Block sword;sword.family=Sword;sword.level=1;sword.x=sword.y=0;Block boots;boots.family=Boots;boots.level=1;boots.x=1;boots.y=0;run.board={sword,boots};run.battleEnergy=5;
 stats=Stats();stats.weapon=100;stats.realVitals=true;stats.partyAttack[0]=stats.partyAttack[1]=20;holdVitals=true;
 action=CombatAction();enemyTurn=EnemyTurn();animation=0;pendingPass=false;waveTransition=MergeCombat::WaveTransition();
 turn=age=0;pressed=false;ready=true;cycles=(int)sequence.size()*2;
 barrageCaptured=false;
}
void draw(){
 if(!getenv("CS_QA_BOSS_PATTERN_REVIEW")||!ready||done||reviewCapturePending)return;
 if(++age>4000){reviewTrace("FAIL boss pattern Core turn timeout");done=true;return;}
 if(!pressed){
  if(age<30||entering()||introActive()||deckArriving()||startEventActive())return;
  expected=sequence[turn%sequence.size()];observed=-1;hp=run.lives;energy=run.battleEnergy;
  const auto l=layout();const auto button=turn==0?l.attack:l.cannon;Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){reviewTrace("FAIL boss cycle missing Core");done=true;return;}
  cocos2d::Touch touch;touch.setTouchInfo(987,button.x+button.w/2,DY-(button.y-button.h/2));core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);
  if(!run.attacking||run.battleEnergy!=energy-1){reviewTrace("FAIL boss cycle input or energy charge");done=true;return;}pressed=true;age=0;return;
 }
 if(enemyTurn.started){observed=enemyTurn.pattern.index;if(observed!=expected){reviewTrace("FAIL boss cycle native pattern order");done=true;return;}}
 if(enemyTurn.started&&!enemyTurn.complete&&NativeRig::special(npcs[sample])&&renderedEnemyPattern!=expected){reviewTrace("FAIL multipart visual switches pattern during counter impact");done=true;return;}
 if(FograCombat::enabled&&enemyTurn.started&&enemyTurn.time.elapsed<FograCombat::impact&&run.lives!=hp){reviewTrace("FAIL Fogra premature damage");done=true;return;}
 if(FograCombat::enabled&&enemyTurn.started&&FograCombat::pattern==2&&!barrageCaptured&&FograCombat::at(enemyTurn.time.elapsed).shots.size()>=9){reviewCapture("boss-cycle-fogra-satellite-barrage");barrageCaptured=true;}
 if(run.attacking||age<30)return;
 if(run.monsterActionTurn!=turn+1||observed!=expected){reviewTrace("FAIL boss cycle paid action or turn count");done=true;return;}
 Run decoded;if(!decoded.decode(run.encode())||decoded.monsterActionTurn!=run.monsterActionTurn){reviewTrace("FAIL boss cycle save continuity");done=true;return;}
 char line[280];snprintf(line,sizeof(line),"BOSS_CYCLE npc=%d turn=%d pattern=%d expected=%d patterns=%d hp=%lld->%lld energy=%d fogra_mask=%u fogra_targets=%u",npcs[sample],turn,observed,expected,(int)sequence.size(),hp,run.lives,run.battleEnergy,FograCombat::enabled?FograCombat::hitMask:0,FograCombat::enabled?FograCombat::targetMask:0);reviewTrace(line);
 if(turn==0){char name[70];snprintf(name,sizeof(name),"boss-cycle-%d-settled",npcs[sample]);reviewCapture(name);}
 ++turn;pressed=false;age=0;
 if(turn>=cycles){ready=false;if(++sample==(int)npcs.size()){done=true;reviewTrace("DONE actual boss pattern cycles");}}
}
}
