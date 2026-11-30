void demonHeartCannonReviewRun(){
 static int phase=0;static bool initialized=false,done=false;static long long before=0,shotDamage=0;static float hitTime=0;
 if(done||reviewCapturePending)return;
 if(!initialized){
  run.stage=13;active=false;BossRaidScene::start();active=true;
  auto& state=BossRaidScene::state;state.waveRegion=13;state.heroTimer=100000;
  for(int n=0;n<3;++n)state.waveEmitted[n]=BossRaidWaves::Get(13).waves[n].count;
  state.enemies.erase(std::remove_if(state.enemies.begin(),state.enemies.end(),[](const BossRaid::Enemy& e){return !e.boss;}),state.enemies.end());
  state.boss()->hp=state.boss()->maxHp=1000000000000LL;state.boss()->windup=BossRaidRules::BossWindup;
  BossRaidScene::bossLook=BossRaidScene::battleLook(ENEMY_CASTLE_BOSS4,true);demonRealm.step(true,200000+BossRaidScene::castle*512+BossRaidScene::bossLook.npc);demonRealm.age=160;
  before=state.castle;initialized=true;cocos2d::Director::getInstance()->setDisplayStats(false);
 }
 active=false;BossRaidScene::advance(1.f/60+.00001f);BossRaidScene::draw();active=true;
 auto& state=BossRaidScene::state;const auto* boss=state.boss();const BossRaid::Shot* bolt=nullptr;
 for(const auto& shot:state.shots)if(shot.source==BossRaid::HeartSource)bolt=&shot;
 const auto capture=[&](const char* name){reviewCapture(name);++phase;};
 if(phase==0&&boss&&boss->windup<1){capture("heart-01-charge");return;}
 if(phase==1&&boss&&boss->windup<.2f&&boss->windup>0){reviewTrace(demonHeartCharge>.8f&&state.castle==before?"PASS heart charges before damage":"FAIL charge timing");capture("heart-02-ready");return;}
 if(phase==2&&bolt){shotDamage=bolt->damage;reviewTrace(state.castle==before&&demonHeartKick>0?"PASS heart launches without early damage":"FAIL launch timing");capture("heart-03-launch");return;}
 if(phase==3&&bolt&&bolt->age>.30f){reviewTrace(state.castle==before?"PASS native energy ball flies before damage":"FAIL flight damage");capture("heart-04-flight");return;}
 if(phase==4&&state.castle<before){
  bool impact=false;for(const auto& burst:cuteBursts)impact|=burst.hit&&burst.kind==ImpactKind::Energy;
  reviewTrace(impact&&!combatNumbers.empty()&&cuteHitStop==4?"PASS contact synchronizes damage particles and hit stop":"FAIL impact feedback");
  hitTime=state.time;BossRaidScene::confirming=true;BossRaidScene::advance(.2f);BossRaidScene::confirming=false;
  reviewTrace(state.time==hitTime?"PASS pause holds cannon simulation":"FAIL cannon pause");capture("heart-05-impact");return;
 }
 if(phase==5&&state.time>hitTime+.15f){reviewTrace(state.castle==before-shotDamage?"PASS one shot applies damage exactly once":"FAIL duplicate heart damage");capture("heart-06-cooldown");BossRaidScene::close();reviewTrace("DONE demon heart cannon review");done=true;}
}
void castle20InteriorReviewRun(){
 static int phase=0;static bool initialized=false,done=false;
 if(done||reviewCapturePending)return;
 if(!initialized){run.stage=13;active=false;BossRaidScene::start();active=true;
  BossRaidScene::bossLook=BossRaidScene::battleLook(ENEMY_CASTLE_BOSS4,true);demonRealmClear();initialized=true;}
 demonRealm.step(true,200000+BossRaidScene::castle*512+BossRaidScene::bossLook.npc);demonRealm.age=160;
 active=false;BossRaidScene::draw();active=true;
 const auto tap=[](){const float x=demonCastleDrawn.x+demonCastleDrawn.w*.5f,y=demonCastleDrawn.y-demonCastleDrawn.h*.5f;
  BossRaidScene::touch(0,987,x,y);BossRaidScene::touch(2,987,x,y);};
 if(phase==0){reviewCapture("castle20-closed");tap();reviewTrace(demonCastleInterior?"PASS castle tap opens interior":"FAIL interior tap");++phase;return;}
 if(phase==1){
  const auto a=sprite[DEMON_CASTLE_SPECIAL_IMG]->getTexture()->getContentSizeInPixels(),b=sprite[DEMON_CASTLE_INTERIOR_SPECIAL_IMG]->getTexture()->getContentSizeInPixels();
  reviewTrace(a.width==b.width&&a.height==b.height?"PASS exterior and interior share native canvas":"FAIL paired canvases");
  reviewCapture("castle20-interior");tap();reviewTrace(!demonCastleInterior?"PASS second tap restores exterior":"FAIL close interior");++phase;return;}
 if(phase==2){reviewCapture("castle20-restored");BossRaidScene::close();reviewTrace(!demonCastleInterior&&demonCastleDrawn.w==0?"PASS closing raid clears interior state":"FAIL interior leaked");reviewTrace("DONE castle20 interior review");done=true;}
}
void raidAtmosphereReviewRun(){
 static int area=0;static bool initialized=false,done=false;
 if(done||reviewCapturePending)return;
 if(!initialized){active=false;BossRaidScene::start();active=true;initialized=true;}
 if(area<15){
  BossRaidScene::state.waveRegion=area;
  const int npc=kRegionRoster[area].boss[2];
  BossRaidScene::bossLook=BossRaidScene::makeLook(npc,240*DX/640.f,260*DX/640.f);
  demonRealmClear();
  if(demonRealmNpc(npc)){demonRealm.step(true,200000+BossRaidScene::castle*512+npc);demonRealm.age=99;}
  else{RaidAtmosphere::step(true,area,npc);RaidAtmosphere::state.age=99;}
  const float time=BossRaidScene::state.time;const long long gold=robin.gold;
  active=false;BossRaidScene::draw();active=true;
  reviewTrace(BossRaidScene::state.time==time&&robin.gold==gold?"PASS atmosphere preserves simulation":"FAIL atmosphere mutates simulation");
  reviewTrace(demonRealmNpc(npc)?(demonRealm.visible()&&!RaidAtmosphere::state.visible()?"PASS demon keeps exclusive castle":"FAIL demon overlap"):(RaidAtmosphere::state.visible()&&!demonRealm.visible()?"PASS region atmosphere active":"FAIL missing atmosphere"));
  char name[64];std::snprintf(name,sizeof(name),"boss-atmosphere-%02d",area+1);reviewCapture(name);++area;return;
 }
 if(area==15){
  for(int n=0;n<92;++n)RaidAtmosphere::step(false,14,0);
  reviewTrace(!RaidAtmosphere::state.visible()?"PASS atmosphere fades on defeat":"FAIL atmosphere persists");
  BossRaidScene::close();reviewTrace(!demonRealm.visible()&&!RaidAtmosphere::state.visible()?"PASS atmosphere clears on close":"FAIL atmosphere leaks");
  active=true;drawWorld(layout(),false);reviewCapture("boss-atmosphere-lobby");reviewTrace("DONE boss atmosphere review");done=true;
 }
}
void demonRealmReviewRun(){
 if(std::getenv("CS_DEMON_HEART_CANNON_REVIEW")){demonHeartCannonReviewRun();return;}
 if(std::getenv("CS_CASTLE20_INTERIOR_REVIEW")){castle20InteriorReviewRun();return;}
 if(std::getenv("CS_RAID_ATMOSPHERE_REVIEW")){raidAtmosphereReviewRun();return;}
 static int phase=0;static bool initialized=false,done=false;static long long gold=0,gems=0;static float time=0;
 if(done||reviewCapturePending)return;
 if(!initialized){
  run.stage=13;active=false;BossRaidScene::start();active=true;
  BossRaidScene::bossLook=BossRaidScene::makeLook(ENEMY_CASTLE_BOSS4,250*DX/640.f,260*DX/640.f);
  demonRealmClear();gold=robin.gold;gems=robin.coin;time=BossRaidScene::state.time;initialized=true;
 }
 const auto capture=[&](const char* name){reviewCapture(name);++phase;};
 if(phase<6){
  active=false;BossRaidScene::draw();active=true;
  if(phase==0&&demonRealm.age>=12){capture("realm-01-omen");return;}
  if(phase==1&&demonRealm.age>=80){capture("realm-02-rising");return;}
  if(phase==2&&demonRealm.age>=160){capture("realm-03-rupture");return;}
  if(phase==3&&demonRealm.age>=330){
   reviewTrace(demonRealm.rise()==1&&demonRealm.impact()==0?"PASS demon castle settles after arrival":"FAIL realm phase");
   capture("realm-04-settled");if(auto* boss=BossRaidScene::state.boss())boss->hp=0;return;
  }
  if(phase==4&&demonRealm.exit>=45){capture("realm-05-receding");return;}
  if(phase==5&&!demonRealm.visible()){
   reviewTrace(BossRaidScene::state.time==time&&robin.gold==gold&&robin.coin==gems?"PASS realm rendering leaves combat time and currency unchanged":"FAIL realm mutated combat");
   capture("realm-06-cleared");BossRaidScene::close();
   run=Run();run.stage=13;run.wave=14;run.setBattleShape(13);run.enemyHp=run.enemyMax=10000;run.lives=run.maxLives=100;
   run.field.active=false;run.attacking=run.choosing=false;reviewEnemyNpc=ENEMY_CASTLE_BOSS4;
   entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;animation=0;waveTransition=MergeCombat::WaveTransition();enemyTurn=EnemyTurn();return;
  }
 }else{
  active=true;drawWorld(layout(),true);
  if(phase==6){reviewTrace(!demonRealm.visible()?"PASS normal combat keeps its original scene":"FAIL realm leaked to normal combat");capture("realm-07-normal-combat");reviewEnemyNpc=ENEMY_SNAIL;demonRealmClear();return;}
  if(phase==7){reviewTrace(!demonRealm.visible()&&!demonRealmNpc(ENEMY_SNAIL)?"PASS ordinary monsters keep their original scene":"FAIL realm leaked to ordinary fight");capture("realm-08-ordinary");reviewTrace("DONE demon realm review");done=true;}
 }
}
