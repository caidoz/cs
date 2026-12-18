#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/BossRaidShop.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
using namespace MergeRoulette;
static Run battle(int npc,int wave=14){
 Run r;r.choosing=false;r.stage=0;r.wave=wave;r.enemyHp=r.enemyMax=1000000;r.enemyAttack=1000;
 r.setVitals(1000000,0);r.lives=r.maxLives;r.guard=0;r.configureGroup(npc,1);return r;
}
static Block crew(int id){Block b;b.family=0;b.crew=id;b.x=b.y=0;return b;}
int main(){
#if defined(_WIN32)
 _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);
 _set_error_mode(_OUT_TO_STDERR);
#endif
 using namespace CombatElement;
 static_assert(Physical==0&&Fire==1&&Frost==2&&Thunder==3&&Holy==4&&Dark==5&&Earth==6,"save-stable IDs");
 for(int a=0;a<Count;++a)for(int d=0;d<Count;++d){
  const bool opposedPair=(a==Fire&&d==Frost)||(a==Frost&&d==Fire)||(a==Thunder&&d==Earth)||(a==Earth&&d==Thunder)||(a==Holy&&d==Dark)||(a==Dark&&d==Holy);
  assert(matchup(a,d)==(opposedPair?200:100));
 }
 assert(weapon(0,13)==Earth&&weapon(0,10)==Fire&&weapon(0,11)==Frost);
 assert(affinity(ENEMY_FROG)==Thunder&&affinity(ENEMY_LARVA)==Fire&&affinity(ENEMY_FACE)==Frost);
 assert(affinity(ENEMY_TREE)==Earth&&affinity(ENEMY_GOLEM)==Earth&&affinity(ENEMY_CIRCLE)==Holy);
 for(int n=3;n<360;++n)assert(affinity(n)==affinity(3+(n-3)%51));
 assert(equipment(6,5)==Earth&&equipment(6,7)==Frost&&equipment(0,0)==Physical);
 assert(skillElement(1,13,Frost)==Frost&&skillElement(0,16,Earth)==Earth);
 // Symmetric weaknesses affect a real counter before its shield absorption.
 {auto neutral=battle(ENEMY_IFRIT),weak=neutral;weak.heroElement=Frost;
  assert(weak.counterHit()==neutral.counterHit()*2);
  const auto quote=weak.counterDamage(),hp=weak.lives;weak.takeCounter();assert(hp-weak.lives==quote);
 }
 // Exact 10x large-attack/basic ratio at the same regional strategy phase.
 {auto r=battle(ENEMY_ELKEIN,4);r.nativeBossSlot=0;const auto basic=r.counterHit();r.nativeBossSlot=2;
  assert(r.counterHit()==basic*10);const auto quote=r.counterDamage(),hp=r.lives;r.takeCounter();assert(hp-r.lives==quote);
 }
 int checkedPatterns=0;
 for(int npc=3;npc<=53;++npc)for(int slot=0;slot<3;++slot){
  const auto p=BossAttack::get(npc,0,slot);if(p.slot!=slot)continue;
  auto r=battle(npc);r.nativeBossSlot=slot;
  const auto loadout=r.monsterLoadout();
  const auto reference=std::max(1LL,MonsterParts::attackDamage(r.enemyAttack*2,loadout)*r.strategyAttackPct()/100*BOSS_NATIVE_BASIC_PCT/100);
  assert(r.counterHit()==reference*p.powerPct/100&&r.counterHit(0)==0);
  const auto quote=r.counterDamage(),hp=r.lives;r.takeCounter();assert(hp-r.lives==quote);
  Run saved;assert(saved.decode(r.encode())&&saved.encode()==r.encode());++checkedPatterns;
 }
 assert(checkedPatterns==80);
 // Boss poison is applied on its actual poison-shot turn, not every third turn.
 {auto r=battle(ENEMY_LARVA);r.monsterActionTurn=1;assert(r.bossPattern().status==2);
  const auto hp=r.lives;r.takeCounter();assert(r.lives<hp&&r.heroDebuff[2]==2);
  Run saved;assert(saved.decode(r.encode())&&saved.heroDebuff[2]==2&&saved.monsterActionTurn==2);
  for(int mode=0;mode<4;++mode){auto p=battle(ENEMY_LARVA);p.monsterActionTurn=1;
   if(mode==0)p.statusImmuneMask=1<<2;if(mode==1)p.statusResistPct=100;if(mode==2)p.guard=p.guardMax;
   const auto hp=p.lives;p.takeCounter(mode==3?0:~0u);
   if(mode==2){assert(p.heroDebuff[2]==2&&p.lives==hp);}else assert(p.heroDebuff[2]==0);
  }
 }
 // A missed Fogra laser and idle satellite bodies cannot grant damage or curse.
 {auto r=battle(ENEMY_FOGRA);const auto hp=r.lives;r.takeCounter(0);assert(r.lives==hp&&r.heroDebuff[4]==0);
  assert(BossAttack::get(ENEMY_FOGRA,0).powerPct==1000&&BossAttack::get(ENEMY_FOGRA,1).slot==1&&BossAttack::get(ENEMY_FOGRA,2).slot==2);
 }
 // The two existing cleansers remove every tactical ailment at action resolution.
 for(int id:{13,21}){auto r=battle(ENEMY_SNAIL,0);Stats st;r.families[0]=0;r.board={crew(id)};
  for(auto& n:r.heroDebuff)n=2;r.heroDebuff[3]=1;
  assert(r.attack(st)&&r.planContact(0));for(auto n:r.heroDebuff)assert(n>0);
  Run saved;assert(saved.decode(r.encode()));saved.deliverContact(saved.contactDamage,saved.contactGuard);
  for(auto n:saved.heroDebuff)assert(n==0);assert(saved.debuffFresh==0);
 }
 // Hero-call skills inherit the actual captain weapon, despite their native art.
 {Run r=battle(ENEMY_SNOWMAN,0);Stats st;st.equippedWeaponElement=Earth;st.crew[0].heroSkill=true;st.crew[0].element=Fire;
  Effects e;const auto shot=r.evaluate(crew(0),st,e);assert(shot.element==Earth&&!shot.fire);
  st.crew[0].casterHero=1;st.heroWeaponElement[1]=Frost;e=Effects();assert(r.evaluate(crew(0),st,e).element==Frost);
 }
 // Raid: damage and native animation consume the same persisted attack counter.
 {BossRaid::State s;s.bossNpc=ENEMY_ELKEIN;s.nativePatternMask=3;
  assert(s.bossPattern(0).slot==0&&s.bossPattern(1).slot==1&&s.bossPattern(2).slot==0&&s.bossPattern(3).slot==1);
 }
 // Raid poison is delivered by its attack, ticks HP, respects immunity, and is
 // removed by each deployed cleanser's actual scheduled action.
 for(int id:{13,21})for(bool immune:{false,true}){
  BossRaid::State s;s.begin({},20,1000000,0);s.bossNpc=ENEMY_LARVA;s.holdBoss();s.bossEvery=100;s.spawn=100;
  BossRaid::Hero h;h.hp=h.hpMax=1000000;h.timer=100;if(immune)h.immuneMask=1<<2;s.party={h};
  auto* boss=s.boss();assert(boss);boss->attacks=1;boss->windup=.001f;
  s.step(.01f);assert((s.party[0].debuff[2]>0)==!immune);
  const auto hp=s.party[0].hp;s.step(1.01f);assert(hp-s.party[0].hp==(immune?0:30000));
  BossRaid::Fighter f;f.crew=id;f.damage=1;f.interval=12;f.timer=0;s.fighters={f};s.step(.01f);
  for(auto n:s.party[0].debuff)assert(n==0);
 }
 // In-flight projectiles retain the launch element when equipment changes.
 {BossRaid::State s;s.castle=s.castleMax=1000;s.hero=s.heroMax=1000;s.bossNpc=ENEMY_SNOWMAN;s.bossSpeed=0;s.bossEvery=100;s.spawn=100;
  BossRaid::Enemy e;e.id=1;e.boss=true;e.x=.7f;e.hp=e.maxHp=10000;e.attack=100;s.enemies={e};
  BossRaid::Shot shot;shot.id=1;shot.source=BossRaid::HeroSourceBase;shot.target=1;shot.damage=100;shot.flight=.01f;shot.element=Fire;s.shots={shot};
  s.step(.02f);assert(s.enemies[0].hp==9800);
 }
 // Optional BR7 extension round-trips ailments and launch elements, and the old
 // BR7 body still loads when the extension is absent.
 {BossRaid::State s;BossShop::Shop shop;BossShop::Meta meta;meta.castle=0;meta.region=0;meta.hero=0;
  shop.begin(s,{},4,123);s.party[0].debuff[2]=5.25f;s.party[1].debuff[4]=3;s.poisonClock=.4f;
  s.party[0].weaponElement=Earth;s.party[0].armorElement=Frost;
  BossRaid::Shot projectile;projectile.id=1;projectile.source=BossRaid::HeroSourceBase;projectile.target=1;projectile.damage=50;projectile.element=Fire;s.shots={projectile};
  const auto wire=BossShop::save(s,shop,meta);BossRaid::State resumed;BossShop::Shop owned;BossShop::Meta receipts;
  assert(BossShop::load(wire,resumed,owned,receipts));assert(resumed.party[0].debuff[2]==5.25f&&resumed.party[0].armorElement==Frost&&resumed.poisonClock==.4f);
  assert(resumed.shots.size()==1&&resumed.shots[0].element==Fire);
  assert(BossShop::save(resumed,owned,receipts)==wire);
  const auto start=wire.find("ATTR1 ");assert(start!=std::string::npos);const auto legacy=wire.substr(0,start)+"END\n";
  assert(BossShop::load(legacy,resumed,owned,receipts));for(auto n:resumed.party[0].debuff)assert(n==0);
  resumed.party[0].debuff[2]=2;resumed.cleanseParty();assert(resumed.party[0].debuff[2]==0);
 }
 std::puts("PASS 49 element matchups, all 80 native pattern damage/save budgets, armor counter weakness, boss 10x/poison/immunity/miss, contact cleanse, equipment skill inheritance, raid poison/cleanse/element snapshot and BR7 migration");
}
