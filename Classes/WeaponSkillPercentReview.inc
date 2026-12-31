// Isolated arithmetic sweep plus real native Core attack/contact playback.
static bool weaponSkillPercentReview(){
 if(!review||!getenv("CS_WEAPON_SKILL_PERCENT_REVIEW"))return false;
 static int sample=0,phase=0,frames=0,lastAction=-1;static long long before=0;static std::string assets;static bool audited=false;
 const auto check=[](bool ok,const char* text){reviewTrace((std::string(ok?"PASS ":"FAIL ")+text).c_str());};
 if(sample>=4||reviewCapturePending)return true;
 if(!audited){
  audited=true;std::ofstream csv(std::string(getenv("CS_MERGE_REVIEW_PATH"))+"balance.csv");csv<<"crew,star,level,weapon,coefficient_bps,links,cast_damage\n";
  int cases=0;bool valid=true;const auto savedProgress=robin.castleProgress;robin.castleProgress={};
  const int seats[6][2]={{3,1},{3,2},{1,1},{1,2},{2,0},{2,3}};
  for(int c=0;c<64;++c)if(Run::linkFamily(c)==Sword){long long prior=-1;
   for(int level=1;level<=14;++level){const auto quote=detailCrewStats(c,level,100,MergeTrees::OwnerHero(c));valid&=quote.weaponPercentBps>=prior;prior=quote.weaponPercentBps;
    for(long long power:{20LL,100LL,1000LL})for(int links=1;links<=6;++links){
     Stats st;st.weapon=power;st.crew[c]=quote;Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(10000,0);r.livingHeroMask=7;r.enemyHp=r.enemyMax=1000000000;
     Block source;source.family=MergeTrees::Role(c);source.crew=c;source.level=MergeTrees::Star(c);source.x=2;source.y=1;source.visualW=1;source.visualH=2;source.geometryExplicit=true;r.board={source};
     for(int n=0;n<links;++n){Block w;w.family=Sword;w.x=seats[n][0];w.y=seats[n][1];w.visualW=w.visualH=1;w.geometryExplicit=true;r.board.push_back(w);}
     valid&=r.boardResolved()&&r.linkCount(source)==links;Effects e;const auto shots=r.queuedBoardActions(st,e);long long total=0;int casts=0;for(const auto& shot:shots)if(shot.block.crew==c){total+=shot.damage;++casts;}
     valid&=casts==links;csv<<c<<','<<MergeTrees::Star(c)<<','<<level<<','<<power<<','<<quote.weaponPercentBps<<','<<links<<','<<total<<'\n';++cases;
    }
   }
  }
  robin.castleProgress=savedProgress;check(valid,"authored offensive crews: monotone training, three weapon powers, all six recipient counts");char text[96];snprintf(text,sizeof(text),"OBS native coefficient balance cases=%d",cases);reviewTrace(text);
 }
 if(phase==0){
  SetPlayerHero(ROBIN);configure();gCastleTutorialStep=CastleTutorial::Done;robin.railStory=RailStoryModel::Complete;
  run=Run();run.roster=&roster;run.choosing=false;run.setBattleShape(0);run.wave=2;run.setVitals(1000,100);run.configureGroup(ENEMY_TREE,1);run.enemyHp=sample==2?7:100000;run.enemyMax=100000;run.enemyAttack=1;
  stats=Stats();stats.weapon=9999;stats.weaponBy[0]=100;stats.weaponBy[1]=150;stats.realVitals=true;stats.crew[CREW_GRANDFA]=detailCrewStats(CREW_GRANDFA,sample==1?2:1,9999,ROBIN);
  Block strong;strong.family=Sword;strong.level=2;strong.x=strong.y=0;run.stampGeometry(strong);
  Block weak;weak.family=Sword;weak.x=1;weak.y=1;run.stampGeometry(weak);run.board={strong,weak};
  if(sample<3){Block elder;elder.family=MergeTrees::Role(CREW_GRANDFA);elder.crew=CREW_GRANDFA;elder.x=0;elder.y=2;run.board.push_back(elder);check(run.linkCount(elder)==2,"actual elder footprint touches two different weapon tiers");}
  check(run.boardResolved(),"native percentage fixture uses actual registered footprints");
  introElapsed=entryElapsed=startEventElapsed=-1;animation=0;spinFlightFrame=-1;partySortieAge=heroSortieAge=-1;pendingPass=false;
  resetCastleSorties(true);residentSpawns.clear();deckMerge.time.age=-1;waveTransition=MergeCombat::WaveTransition();action=CombatAction();enemyTurn=EnemyTurn();weaponSwap=MergeCombat::WeaponSwap();damagePause=MergeCombat::DamagePause();automaticMerge=AutomaticMerge();
  combatNumbers.clear();holdVitals=true;updateHeroCostume(false);costumeEffectTicks=0;for(auto& shown:deckReveal)shown.age=MergeCombat::ResidentReveal::Duration;
  assets=QAAccountSnapshot();frames=0;lastAction=-1;phase=1;return true;
 }
 if(phase==1){
  if(++frames<40||deckArriving())return true;char name[80];snprintf(name,sizeof(name),"percent-case-%d-ready",sample);reviewCapture(name);
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core){check(false,"native Core exists");return true;}
  const auto b=layout().attack;Touch t;const auto p=cocos2d::Director::getInstance()->convertToUI({b.x+b.w*.5f,b.y-b.h*.5f});t.setTouchInfo(985,p.x,p.y);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);check(run.attacking,"actual Core attack commits the percentage queue");
  before=run.monsterHealth();phase=2;frames=0;return true;
 }
 if(phase==2){
  if(++frames>2400){check(false,"native percentage playback timeout");sample=4;return true;}
  if(action.index>=0&&action.index<(int)run.shots.size()&&action.contactIndex>0&&lastAction!=action.index){
   lastAction=action.index;long long number=0;for(const auto& n:combatNumbers)if(n.group==damageNumberGroup&&n.target==1)number=-std::stoll(n.text);
   const auto& shot=run.shots[action.index];const auto actual=before-run.monsterHealth();check(number==action.displayDamage,"native damage number shows full post-mitigation contact budget");check(actual==action.plannedDamage,"native HP change remains capped to committed settlement");
   check(sample!=2||(actual==7&&number>actual),"lethal contact shows full damage while removing only remaining HP");
   char text[300];snprintf(text,sizeof(text),"PERCENT_CONTACT case=%d index=%d crew=%d recipient=%d,%d raw=%lld actual=%lld shown=%lld coefficient_bps=%lld",sample,action.index,shot.block.crew,shot.linkX,shot.linkY,shot.damage,actual,number,stats.crew[CREW_GRANDFA].weaponPercentBps);reviewTrace(text);
   Run saved;check(saved.decode(run.encode()),"percentage and display contact journal survives native checkpoint");before=run.monsterHealth();char name[80];snprintf(name,sizeof(name),"percent-case-%d-action-%d",sample,action.index);reviewCapture(name);
  }
  if(enemyTurn.started||run.monsterHealth()==0){check(assets==QAAccountSnapshot(),"native combat fixture preserves account balances and ownership");++sample;phase=0;if(sample==4)reviewTrace("DONE weapon skill percentage review");}
 }
 return true;
}
