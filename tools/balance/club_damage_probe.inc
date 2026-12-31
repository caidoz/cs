// Injected into a disposable QA translation unit, never production sources.
void clubDamageReview(){
 static int sample=0,phase=0,frames=0,lastAction=-1,lastContact=-1;
 static long long before=0,lastHp=0;
 if(sample>=6||reviewCapturePending)return;
 const auto trace=[&](const char* tag){
  const int index=action.index;
  const int star=index>=0&&index<(int)run.shots.size()?run.shots[index].block.level:0;
  const long long raw=index>=0&&index<(int)run.shots.size()?run.shots[index].damage:0;
  long long number=0;int hits=0;
  for(const auto& n:combatNumbers)if(n.group==damageNumberGroup&&n.target==1){number=-std::stoll(n.text);hits=n.hits;}
  char line[480];snprintf(line,sizeof(line),"CLUB_PROBE %s case=%d action=%d star=%d attack=%lld raw=%lld hp=%lld before=%lld removed=%lld planned=%lld contact=%d contacts=%d frame=%d number=%lld hits=%d costume=%d caster=%d",tag,sample,index,star,stats.weapon,raw,run.monsterHealth(),before,before-run.monsterHealth(),action.plannedDamage,action.contactIndex,(int)action.contacts.size(),action.time.elapsed,number,hits,hero.equip[EQUIP_WEAPON].detail,action.caster.equip[EQUIP_WEAPON].detail);reviewTrace(line);
 };
 if(phase==0){
  SetPlayerHero(ROBIN);configure();
  run=Run();run.roster=&roster;run.choosing=false;run.stage=0;run.wave=2;run.setShape(castleShape(0));
  run.setVitals(60,60);run.setCastleHealth(95);run.enemyMax=sample>=4?324:10000;run.enemyHp=sample>=4?140:10000;run.enemyAttack=1;run.configureMonster(ENEMY_TREE);
  Block blade;blade.family=Sword;blade.level=2;blade.x=sample%2?1:0;blade.y=0;
  Block club;club.family=Sword;club.level=1;club.x=sample%2?0:1;club.y=0;
  run.board={blade,club};
  if(sample==2||sample==3){for(int f:{Armor,Gloves,Boots}){Block b;b.family=f;b.level=1;b.x=f==Armor?3:4;b.y=f==Gloves?1:0;run.board.push_back(b);}}
  introElapsed=entryElapsed=startEventElapsed=-1;animation=0;spinFlightFrame=-1;partySortieAge=heroSortieAge=-1;
  resetCastleSorties(true);residentSpawns.clear();deckMerge.time.age=-1;waveTransition=MergeCombat::WaveTransition();
  action=CombatAction();enemyTurn=EnemyTurn();weaponSwap=MergeCombat::WeaponSwap();damagePause=MergeCombat::DamagePause();attackWeaponLevel=0;
  combatNumbers.clear();holdVitals=false;updateHeroCostume(false);
  if(sample<2||sample>=4){stats.weapon=87;holdVitals=true;}
  costumeEffectTicks=0;frames=0;lastAction=-1;lastContact=-1;phase=1;
  cocos2d::Director::getInstance()->setDisplayStats(false);
  char line[200];snprintf(line,sizeof(line),"CLUB_SETUP case=%d blade_detail=%d club_detail=%d blade_mul=%.3f club_mul=%.3f attack=%lld",sample,treeEquipment[0][1].detail,treeEquipment[0][0].detail,MergeBoard::GearMulOf(0,2),MergeBoard::GearMulOf(0,1),stats.weapon);reviewTrace(line);
  return;
 }
 if(phase==1){
  if(++frames<20)return;
  char file[80];snprintf(file,sizeof(file),"case-%d-before",sample);reviewCapture(file);
  if(!run.attack(stats)){reviewTrace("FAIL club fixture attack");sample=6;return;}
  phase=2;return;
 }
 if(action.index>=0){
  if(action.index!=lastAction){lastAction=action.index;before=lastHp=run.monsterHealth();lastContact=0;trace("BEGIN");}
  if(run.monsterHealth()!=lastHp||action.contactIndex!=lastContact){
   trace("CONTACT");lastHp=run.monsterHealth();lastContact=action.contactIndex;
   char file[80];snprintf(file,sizeof(file),"case-%d-action-%d-contact-%d",sample,action.index,action.contactIndex);reviewCapture(file);
  }
 }
 if(enemyTurn.started||run.monsterHealth()==0){trace("END");reviewTrace("PASS native weapon queue reached enemy turn or lethal contact");++sample;phase=0;if(sample==6)reviewTrace("DONE club damage review");}
}
