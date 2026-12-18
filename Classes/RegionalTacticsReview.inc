// Explicit, isolated, funded fixtures. This is native input/contact validation,
// not evidence of natural acquisition, progression time, or real-device safety.
namespace RegionalTacticsReview {
static int index=getenv("CS_REGIONAL_REVIEW_START")?atoi(getenv("CS_REGIONAL_REVIEW_START")):0,age=0,phase=0;static bool ready=false,done=false;
static long long before=0,predicted=0,healed=0;
static std::string account;
static bool counterResumed=false;
int limit(){const char* n=getenv("CS_REGIONAL_REVIEW_LIMIT");return n?std::max(1,std::min(65,atoi(n))):65;}
void prepare(){
 if(!review||!getenv("CS_REGIONAL_TACTICS_REVIEW")||!crewSampleReady||ready||done)return;
 if(account.empty()){
  account=QAAccountSnapshot();
  for(int h=0;h<3;++h)for(int c=0;c<64;++c){const auto a=detailCrewStats(c,1,20,h);char line[220];snprintf(line,sizeof(line),"ATTR_SOURCE hero=%d crew=%d owner=%d star=%d element=%d pierce=%d status=%d",h,c,MergeTrees::OwnerHero(c),MergeTrees::Star(c),a.element,a.piercing?1:0,a.status);reviewTrace(line);}
  for(int h=0;h<3;++h)for(int d=0;d<35;++d){char line[100];snprintf(line,sizeof(line),"ATTR_GEAR hero=%d detail=%d element=%d",h,d,CombatElement::weapon(h,d));reviewTrace(line);}
 }
 const int region=index<45?index/3:index==51||index==53?6:index==52||index==54?5:index==56?1:index==57?9:0;
 const int stage=RaidRegionScenery::sceneForBiome(region);
 const int wave=index>=61&&index<=62?0:index<45?(index%3==0?4:index%3==1?9:14):index>=59?14:index==58?9:index==45||index>=51?0:index==46?2:index==47?3:index>=49?4:7;
 reviewEnemyNpc=-1;run=Run();run.choosing=false;run.drafted=true;run.stage=stage;run.wave=wave;
 run.enemyHp=run.enemyMax=90000;run.enemyAttack=5;run.setVitals(1000000,0);run.lives=run.maxLives;run.guard=0;
 run.setBattleShape(stage,0);int npc=RegionalEncounter::npc(stage,wave);if(index>=53&&index<=57){const int carriers[]={ENEMY_SNOWMAN,ENEMY_FLAME,ENEMY_FROG,ENEMY_GOLEM,ENEMY_DARKGIANT};npc=carriers[index-53];}
 if(index==63)npc=ENEMY_LARVA;if(index==64)npc=ENEMY_IFRIT;
 run.configureGroup(npc,index>=61?1:RegionalEncounter::count(stage,wave));
 Block sword;sword.family=Sword;sword.level=1;sword.x=sword.y=0;run.board={sword};
 stats.weapon=100;stats.weaponPiercing=false;stats.weaponDetail[0]=0;stats.partyAttack[0]=stats.partyAttack[1]=0;stats.heroElement=run.heroElement=0;
 if(run.encounterPattern()==RegionalEncounter::Regrowth)run.enemyHp=run.enemyMax*40/100;
 if(index==46)stats.weaponDetail[0]=ITEM_SWORD_FRAME;
 if(index==49)run.monsterActionTurn=2;
 if(index==50||index==60){
  int source=-1;
  for(int c=0;c<64;++c){const auto a=detailCrewStats(c,1,20,ROBIN);if(a.piercing&&MergeTrees::OwnerHero(c)==DIANA){source=c;break;}}
  if(source<0){reviewTrace("FAIL no actual reflection-laser crew source");done=true;return;}
  Block crew;crew.family=MergeTrees::Role(source);crew.crew=source;crew.level=MergeTrees::Star(source);crew.x=crew.y=0;run.board={crew};run.selected=run.families[0]=crew.family;stats.crew[source]=detailCrewStats(source,1,20,ROBIN);
 }
 if(index==51)stats.weaponDetail[0]=ITEM_SWORD_FRAME;
 if(index==52)stats.weaponDetail[0]=ITEM_SWORD_ICE;
 if(index>=53&&index<=57)run.monsterActionTurn=2;
 if(index==58||index==59){Block crew;crew.crew=15;crew.family=MergeTrees::Role(15);crew.level=MergeTrees::Star(15);crew.x=crew.y=0;run.board={crew};run.selected=run.families[0]=crew.family;stats.crew[15]=detailCrewStats(15,1,20,ROBIN);}
 if(index==61||index==62){
  const int id=index==61?13:21;Block crew;crew.crew=id;crew.family=MergeTrees::Role(id);crew.level=MergeTrees::Star(id);crew.x=crew.y=0;
  run.board={crew};run.selected=run.families[0]=crew.family;stats.crew[id]=detailCrewStats(id,1,20,ROBIN);
  for(auto& n:run.heroDebuff)n=2;run.heroDebuff[3]=1;
 }
 if(index==63)run.monsterActionTurn=1;
 if(index==64)stats.heroElement=run.heroElement=CombatElement::Frost;
 holdVitals=true;run.battleEnergy=Run::BattleEnergyMax;enemyTurn=EnemyTurn();action=CombatAction();
 waveTransition=MergeCombat::WaveTransition();portraitCameraY=0;
 age=phase=0;healed=0;counterResumed=false;ready=true;
}
void capture(const char* part){char name[80];snprintf(name,sizeof(name),"regional-%02d-%s",index,part);reviewCapture(name);}
void draw(){
 if(!review||!getenv("CS_REGIONAL_TACTICS_REVIEW")||!crewSampleReady||!ready||done||reviewCapturePending)return;
 if(++age>1800){reviewTrace("FAIL regional native encounter timeout");done=true;return;}
 if(phase==0){
  if(age<36||entering()||introActive()||deckArriving()||startEventActive())return;
  capture("ready");phase=1;return;
 }
 if(phase==1){
  before=run.monsterHealth();predicted=run.preview(stats);
  char line[260];snprintf(line,sizeof(line),"REGIONAL_CASE index=%d stage=%d region=%d wave=%d npc=%d count=%d pattern=%d forecast=%lld hero_home=%d enemy_home=%d retreat=32",index,run.stage,RegionalEncounter::region(run.stage),run.wave,run.monsterNpc,run.groupCount,(int)run.encounterPattern(),predicted,monsterHeroX(layout()),monsterHomeX(layout(),run.monsterNpc,enemyData[run.monsterNpc*ENEMYDATASIZE+ENEMYDATA_CMF]));reviewTrace(line);
  const auto l=layout();Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){reviewTrace("FAIL regional missing Core");done=true;return;}
  cocos2d::Touch touch;touch.setTouchInfo(990,l.attack.x+l.attack.w/2,DY-(l.attack.y-l.attack.h/2));core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);
  if(!run.attacking){reviewTrace("FAIL regional actual attack input");done=true;return;}
  phase=2;age=0;return;
 }
 if(enemyTurn.healing>healed)healed=enemyTurn.healing;
 if(getenv("CS_ENEMY_MULTIHIT_REVIEW")&&!counterResumed&&run.counterContacts.active()&&run.counterContacts.delivered>=std::max(1,run.counterContacts.count/2)){
  Run restored;const auto wire=run.encode();if(!restored.decode(wire)||restored.encode()!=wire){reviewTrace("FAIL ENEMY_COUNTER_MID_RESTORE");done=true;return;}
  run=restored;run.roster=&roster;enemyTurn=EnemyTurn();counterResumed=true;
  capture("enemy-mid");
  reviewTrace("PASS ENEMY_COUNTER_MID_RESTORE actual controller replays only remaining saved contacts");return;
 }
 if(phase==2){
  if(action.index>=0&&action.contactIndex>0){capture("contact");phase=3;return;}
 }
 if((phase==2||phase==3)&&!run.attacking&&age>24){
  const auto delivered=before-run.monsterHealth()+healed;
  if(delivered!=predicted||run.battleEnergy!=Run::BattleEnergyMax-1){char line[180];snprintf(line,sizeof(line),"FAIL regional forecast/contact index=%d predicted=%lld actual=%lld heal=%lld energy=%d",index,predicted,delivered,healed,run.battleEnergy);reviewTrace(line);done=true;return;}
  if(index>=53&&index<=57&&run.heroDebuff[index-53]<=0){reviewTrace("FAIL native species status delivery");done=true;return;}
  if(index==58&&run.enemyDebuff[2]<=0){reviewTrace("FAIL native poison crew status delivery");done=true;return;}
  if(index==59&&(run.enemyDebuff[2]>0||run.monsterObjects.empty()||run.monsterObjects[0].debuff[2]<=0)){reviewTrace("FAIL escort poison target identity");done=true;return;}
  if(index==60){bool affected=run.enemyDebuff[0]>0;for(const auto& e:run.monsterObjects)affected=affected&&e.debuff[0]>0;if(!affected){reviewTrace("FAIL area slow target identities");done=true;return;}}
  if(index==61||index==62)for(auto n:run.heroDebuff)if(n>0){reviewTrace("FAIL native companion cleanse did not resolve");done=true;return;}
  if(index==63&&run.heroDebuff[2]!=2){reviewTrace("FAIL native boss poison pattern contact");done=true;return;}
  if(index==64){auto neutral=run;neutral.monsterActionTurn=0;neutral.heroElement=CombatElement::Physical;auto weak=neutral;weak.heroElement=CombatElement::Frost;if(weak.counterHit()!=2*neutral.counterHit()){reviewTrace("FAIL native armor elemental weakness");done=true;return;}}
  Run restored;if(!restored.decode(run.encode())||restored.encode()!=run.encode()){reviewTrace("FAIL regional native save roundtrip");done=true;return;}
  if(QAAccountSnapshot()!=account){reviewTrace("FAIL regional fixture changed account");done=true;return;}
  reviewTrace("PASS regional actual Core action, physical damage, energy, resume and account invariant");capture("settled");
  if(++index>=limit()){reviewTrace("DONE regional tactics native review");done=true;return;}
  ready=false;
 }
}
}
