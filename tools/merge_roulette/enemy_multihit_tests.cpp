#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/MergeCombatPresentation.h"
#include "../../Classes/BossRaidShop.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
using namespace MergeRoulette;
static Run counter(int npc=ENEMY_FOGRA){
 Run r;r.choosing=false;r.stage=0;r.wave=14;r.enemyHp=r.enemyMax=10000000;r.enemyAttack=1000;
 r.setVitals(1000000,0);r.lives=r.maxLives;r.guard=0;r.configureGroup(npc,1);
 Stats st;assert(r.passTurn(st));r.spendBattleEnergy();return r;
}
static std::vector<int> frames(int n){std::vector<int> f;for(int i=0;i<n;++i)f.push_back(30+i*2);return f;}
int main(){
#if defined(_WIN32)
 _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);_set_error_mode(_OUT_TO_STDERR);
#endif
 {EnemyStrike::Budget q;q.raw=1000;q.count=10;for(int i=0;i<10;++i){const auto h=q.next();assert(h.damage==100&&h.guard==0&&h.last==(i==9));}assert(!q.active());}
 {EnemyStrike::Budget q;q.raw=1000;q.blocked=500;q.count=10;for(int i=0;i<10;++i){const auto h=q.next();assert(h.guard==(i<5?100:0)&&h.damage==(i<5?0:100));}}
 for(int n:{10,30,60})for(int pierce:{0,15}){EnemyStrike::Budget q;q.raw=1003;q.blocked=std::min(500LL,1003LL-1003*pierce/100);q.count=n;q.piercePct=pierce;
  long long hp=0,guard=0;while(q.active()){const auto h=q.next();hp+=h.damage;guard+=h.guard;}assert(hp+guard==1003&&guard==q.blocked);}
 // Physical misses never consume shields or leak their planned damage into HP.
 {EnemyStrike::Budget q;q.raw=1000;q.blocked=500;q.count=10;for(int i=0;i<5;++i){const auto h=q.next(false);assert(h.raw==0&&h.guard==0&&h.damage==0);}for(int i=0;i<5;++i)assert(q.next().damage==0);assert(q.landedRaw==500);}
 assert(MergeCombat::contactFrames({3,8,12},30)==std::vector<int>({3,8,12}));
 assert(MergeCombat::contactFrames({},30).empty());
 // A neutral snail and an earthen tree contribute their OWN elemental ratio,
 // independently of which one leads. Only the tree is strong against thunder armor.
 for(int wave:{1,6}){Run r;r.choosing=false;r.stage=0;r.wave=wave;r.enemyHp=r.enemyMax=100000;r.enemyAttack=10000;r.setVitals(1000000,0);r.guard=0;
  r.configureGroup(wave==1?ENEMY_SNAIL:ENEMY_TREE,2);const auto base=r.counterHit();r.heroElement=CombatElement::Thunder;
  assert(r.counterHit()==base*3/2);
  r.monsterObjects[0].debuff[3]=1;const auto one=r.counterHit();r.heroElement=0;const auto plain=r.counterHit();
  assert(one==plain*(wave==1?1:2));
 }
 // Planning preserves HP/guard and payment; a first strike cannot remove the
 // later strikes' HP. Every saved boundary finishes with the exact old total.
 for(int n:{10,30,60})for(int boundary:{0,1,4,9}){
  auto r=counter();r.guard=800;const auto paid=r.battleEnergy;
  auto immediate=r;assert(immediate.counterattack());const auto hp=r.lives,guard=r.guard;
  assert(r.beginCounterContacts(frames(n)));assert(r.lives==hp&&r.guard==guard&&r.monsterActionTurn==0);
  const auto wire=r.encode();assert(r.finish()==0&&r.encode()==wire);
  for(int i=0;i<boundary;++i){assert(r.deliverCounterContact());assert(!r.counterResolved&&r.monsterActionTurn==0);}
  Run restored;assert(restored.decode(r.encode())&&restored.encode()==r.encode());
  assert(!restored.counterattack()); // The ordinary API cannot double-charge a pending flurry.
  while(restored.counterContacts.active())assert(restored.deliverCounterContact());
  assert(restored.lives==immediate.lives&&restored.guard==immediate.guard&&restored.enemyHp==immediate.enemyHp);
  assert(restored.monsterActionTurn==1&&restored.counterResolved&&restored.battleEnergy==paid);
  assert(restored.encode()==immediate.encode());
 }
 {auto r=counter(ENEMY_LARVA);r.monsterActionTurn=1;assert(r.beginCounterContacts(frames(10)));assert(r.heroDebuff[2]==0);
  assert(r.deliverCounterContact()&&r.heroDebuff[2]==2);r.heroDebuff[2]=1;
  while(r.counterContacts.active())r.deliverCounterContact();assert(r.heroDebuff[2]==1&&r.monsterActionTurn==2);
 }
 {auto r=counter();const auto hp=r.lives;assert(r.beginCounterContacts(frames(30)));while(r.counterContacts.active())r.deliverCounterContact(false);assert(r.lives==hp&&r.heroDebuff[4]==0&&r.monsterActionTurn==1);}
 {auto r=counter();r.lives=1;r.setCastleHealth(20);auto old=r;assert(old.counterattack());assert(r.beginCounterContacts(frames(30))&&r.deliverCounterContact());
  Run saved;assert(saved.decode(r.encode()));while(saved.counterContacts.active())saved.deliverCounterContact();assert(saved.lives==old.lives&&saved.castleHealth==old.castleHealth&&saved.monsterActionTurn==1);
 }
 // All declared native patterns preserve their total, even with partial shields.
 int patterns=0;for(int npc=3;npc<=53;++npc)for(int slot=0;slot<3;++slot){const auto p=BossAttack::get(npc,0,slot);if(p.slot!=slot)continue;
  auto r=counter(npc);r.nativeBossSlot=slot;r.guard=1000;auto old=r;assert(old.counterattack());
  assert(r.beginCounterContacts(frames(p.hits)));while(r.counterContacts.active())r.deliverCounterContact();
  assert(r.encode()==old.encode());++patterns;
 }assert(patterns==80);
 // BR7 carries remaining enemy strikes and their one ailment roll across restart.
 {BossRaid::State s;s.begin({},20,1000000,0);BossShop::Shop shop;shop.begin(s,{},4,123);s.bossNpc=ENEMY_FOGRA;
  s.holdBoss();s.spawn=100;s.bossEvery=100;s.boss()->windup=.001f;const auto hp=s.castle;
  s.step(.02f);assert(s.castle<hp&&s.shots.size()>10);
  long long remaining=0;for(const auto& q:s.shots)if(q.source==BossRaid::EnemyBurstSource)remaining+=q.damage;
  BossShop::Meta meta;meta.castle=meta.region=meta.hero=0;
  const auto wire=BossShop::save(s,shop,meta);assert(wire.find("BURST1")!=std::string::npos);
  BossRaid::State restored;BossShop::Shop inventory;BossShop::Meta receipts;assert(BossShop::load(wire,restored,inventory,receipts));
  restored.bossNpc=ENEMY_FOGRA;restored.spawn=100;restored.bossEvery=100;const auto before=restored.castle;
  int hits=0;for(int t=0;t<200;++t){restored.step(.01f);for(const auto& e:restored.events)if(e.type==BossRaid::CastleHit&&e.group>0)++hits;}
  assert(before-restored.castle==remaining&&hits>10&&restored.boss()->attacks==1);
 }
 std::puts("PASS 1000=100x10, 30/60 strikes, shield-before-HP, physical misses, every resume boundary, one ailment/action, all 80 pattern totals and BR7 remaining burst journal");
}
