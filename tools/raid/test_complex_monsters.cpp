#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/BossRaidShop.h"
#include <cassert>
#include <cstdio>
int main(){
 for(int palette=0;palette<7;++palette){
  const int npc=ENEMY_CASTLE_BOSS3+51*palette;
  MergeRoulette::Run turn;turn.realVitals=true;turn.lives=turn.maxLives=100000;turn.enemyHp=turn.enemyMax=700;turn.enemyAttack=1;turn.configureMonster(npc);
  turn.takeCounter();assert(turn.monsterObjects.empty());turn.takeCounter();assert(turn.monsterObjects.size()==1&&turn.monsterObjects[0].hp==100);
  turn.hurtMonster(40);assert(turn.monsterObjects[0].hp==60&&turn.enemyHp==700);
  MergeRoulette::Run restored;const bool decoded=restored.decode(turn.encode());if(!decoded||restored.encode()!=turn.encode())fprintf(stderr,"TURN_SAVE decoded=%d\n%s\n%s\n",decoded,turn.encode().c_str(),restored.encode().c_str());assert(decoded&&restored.encode()==turn.encode());
  restored.hurtMonster(80);assert(restored.monsterObjects.empty()&&restored.enemyHp==680);
  FieldBattle::State field;field.castle=field.castleMax=10000;field.begin(14,100,700,1);field.enemies.clear();field.bossNpc=npc;field.spawn(FieldRules::Boss,4);field.turn=2;
  const int id=field.nextId;long long guard=0,hp=100000;field.enemyPhase(guard,hp);assert(field.find(id)&&field.find(id)->kind==FieldRules::Mini);
  assert(field.find(id)->npc==npc&&field.find(id)->hp==100);
  field.gridHit(40);assert(field.find(id)&&field.find(id)->hp==60);
  std::ostringstream encoded;field.encode(encoded);std::istringstream in(encoded.str());FieldBattle::State copy;assert(copy.decode(in)&&copy.find(id)->hp==60&&copy.bossNpc==npc);
  for(int i=0;i<4;++i)field.enemyPhase(guard,hp);assert(field.find(id)&&field.find(id)->hp==60); // Contact never deletes a live bug.
  BossRaid::State raid;raid.begin({},1,10000,0);raid.hero=0;raid.spawn=raid.rush=100000;raid.summonerNpc=npc;raid.bossEvery=100000;raid.boss()->attack=100000;
  raid.boss()->hp=raid.boss()->maxHp=700;
  for(int i=0;i<850;++i)raid.step(1.f/60);
  int bug=0;for(const auto& e:raid.enemies)if(e.look==4){bug=e.id;assert(e.hp==100);}
  assert(bug&&raid.spawned==0);
  BossRaid::Shot shot;shot.target=bug;shot.source=-1;shot.damage=40;shot.flight=.001f;raid.shots.push_back(shot);raid.step(.01f);assert(raid.find(bug)&&raid.find(bug)->hp==60);
  raid.minionTotal=100;raid.party.resize(3);BossShop::Shop shop;shop.seats=1;BossShop::Meta meta;
  const std::string saved=BossShop::save(raid,shop,meta);BossRaid::State loaded;BossShop::Shop savedShop;BossShop::Meta savedMeta;
  assert(BossShop::load(saved,loaded,savedShop,savedMeta)&&loaded.find(bug)&&loaded.find(bug)->hp==60&&loaded.summonerNpc==npc);
  std::string legacy=saved;{const size_t metaEnd=legacy.find('\n',4),maskEnd=legacy.find('\n',metaEnd+1);legacy.erase(metaEnd+1,maskEnd-metaEnd);}legacy.replace(0,3,"BR5");size_t at=0;for(int line=0;line<3;++line)at=legacy.find('\n',at)+1;legacy.erase(at,legacy.find('\n',at)-at+1);
  assert(BossShop::load(legacy,loaded,savedShop,savedMeta)&&loaded.summonerNpc==-1);
  shot.damage=60;raid.shots.push_back(shot);raid.step(.01f);assert(!raid.find(bug)&&raid.kills==0&&raid.boss()->hp==700);
 }
 puts("PASS 7 C50 palettes: turn damage interception, field target/advance/contact persistence, real-time HP/kill, save and reload");
}
