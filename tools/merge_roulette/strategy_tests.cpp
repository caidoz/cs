#include "../balance/runtime_profiles.h"
#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/MergeTreeData.h"
#include "../../Classes/MergeWaveCurve.h"
#include "../../Classes/Data/RegionCombatRoster.h"
#include "../../Classes/QACannonTactics.h"
#include "../../Classes/BossRaidShop.h"
#include "../../Classes/Data/CastleTurretProgression.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Block card(int f,int lv,int c=-1){Block b;b.family=f;b.level=lv;b.crew=c;b.x=b.y=-1;return b;}
static void put(Run& r,Block b){r.board.push_back(b);}
static bool pack(Run& r,const std::vector<Block>& cards,size_t i=0){if(i==cards.size())return true;Block b=cards[i];for(int rot=0;rot<2;++rot){for(int y=0;y<r.shape.height;++y)for(int x=0;x<r.shape.width;++x){b.x=x;b.y=y;if(r.fits(b)){r.board.push_back(b);if(pack(r,cards,i+1))return true;r.board.pop_back();}}b.rot=!b.rot;}return false;}
static void finish(Run& r){while(r.step()){}const int supply=r.finish();r.battleEnergy=std::min((int)Run::BattleEnergyMax,r.battleEnergy+supply);}
static Stats stats(long long unit){Stats s;s.realVitals=true;s.weapon=unit;s.heroHealth=unit*8;s.heroArmor=unit;
 for(int c=0;c<64;++c){s.crew[c].power=unit/2;s.crew[c].trait=(Trait)MergeTrees::Trait(c);s.crew[c].cannonSupportPct=BattleStrategy::engineer(c)?8:0;}
 for(int g=0;g<GearCount;++g)for(int l=0;l<MaxLevel;++l)s.armor[g][l]=unit*(l+1)/2;
 return s;}
static int crew(int id){return MergeTrees::Role(id);}
static Run fixture(int type,int stage,int expansion,const Stats& st){Run r;r.setBattleShape(stage,expansion);r.choosing=false;r.stage=stage;r.wave=14;r.setVitals(st.heroHealth,st.heroArmor);r.configureMonster(RegionCombat::Rows[RaidRegionScenery::regionForStage(stage)].boss[2]+std::min(2,(stage%10)/4)*51);
 put(r,card(Boots,2));put(r,card(Sword,3));
 auto add=[&](int id){assert(id>=0&&id<64);put(r,card(crew(id),MergeTrees::Star(id),id));};
 switch(type){
 case 0:put(r,card(Armor,3));put(r,card(Helm,2));put(r,card(Pants,2));add(6);break;
 case 1:add(2);add(14);put(r,card(Armor,3));add(6);break;
 case 2:put(r,card(Sword,4));add(3);put(r,card(Armor,2));add(6);break;
 case 3:add(11);add(3);put(r,card(Sword,4));put(r,card(Armor,2));break;
 case 4:add(0);add(22);add(6);put(r,card(Armor,3));break;
 case 5:add(15);add(25);add(6);put(r,card(Armor,3));break;
 case 6:add(26);add(40);add(6);put(r,card(Armor,3));break;
 case 7:add(36);put(r,card(Armor,3));add(14);add(6);break;
 case 8:add(6);add(10);add(17);add(39);break;
 default:add(3);add(14);add(6);put(r,card(Armor,3));break;
 }
 auto cards=r.board;r.board.clear();assert(pack(r,cards));
 int f=0;for(int role=0;role<Roles;++role){bool found=false;for(const auto& b:r.board)found=found||b.family==role;if(found){assert(f<3);r.families[f++]=role;}}while(f<3)r.families[f++]=Sword;
 assert(r.boardResolved());for(const auto& b:r.board)if(b.family<Roles){assert(b.level==MergeTrees::Star(b.crew));assert(b.family==MergeTrees::Role(b.crew));}return r;
}
static void regression(){
 auto st=stats(100);auto r=fixture(1,0,0,st);r.lives=200;
 assert(r.attack(st));assert(r.effects.healing>0);auto encoded=r.encode();Run resumed;assert(resumed.decode(encoded));assert(resumed.effects.healing==r.effects.healing);
 finish(r);finish(resumed);assert(r.encode()==resumed.encode());
 const auto saved=r.encode();auto quote=r.forecast(st);assert(r.encode()==saved&&quote.healing>0);
 // Area contacts preserve individual target HP through every cold restart.
 r=fixture(4,0,0,st);r.enemyHp=r.enemyMax=100000;r.monsterObjects={{120,120,0},{300,300,0}};
 assert(r.fireCannon(st,1000));Run full=r;assert(full.step());
 assert(r.planContact(0));assert(r.monsterObjects[0].hp==120);long long damage=r.contactDamage,guard=r.contactGuard;
 r.deliverContact(damage/2,guard/2);Run cold;assert(cold.decode(r.encode()));cold.deliverContact(damage-damage/2,guard-guard/2);cold.clearContacts();
 assert(cold.enemyHp==full.enemyHp&&cold.monsterObjects.size()==full.monsterObjects.size());
 for(size_t i=0;i<cold.monsterObjects.size();++i)assert(cold.monsterObjects[i].hp==full.monsterObjects[i].hp);
 // Healing does not revive a defeated captain and quotes never grant anything.
 r=fixture(1,0,0,st);r.lives=0;r.gatherDefense(st);assert(r.effects.healing==0);
 // Boss CC is mitigation, never an indefinitely skipped counter.
 r=fixture(5,0,0,st);r.enemyHp=r.enemyMax=100000;assert(r.attack(st));assert(r.effects.skip==0&&r.effects.half);finish(r);assert(r.monsterActionTurn==1);
 // Legacy practice is isolated from new normal boss mechanics.
 r=fixture(1,0,0,st);r.monsterNpc=-1;assert(r.attack(st));assert(r.effects.healing==0);
 std::puts("PASS healing idempotence, forecast purity, per-target contact cold restart, no revive, bounded CC and practice isolation");
}
int main(){
 BalanceQA::configureCaptainShapes();
 regression();
 std::puts("FIXTURE prepared endgame cards, all heroes eligible; not natural acquisition evidence; native captain catalog footprints, legal packed boards");
 std::puts("mode,stage,region,capacity,build,won,turns,cannon,hp_before_finish_pct,effective_healing,absorbed");
 int wins[10]={},trials[10]={},maxTurns=0;int fast[19][2]={};
 for(int stage=0;stage<19;++stage)for(int expansion: {0,4})for(int build=0;build<10;++build){
  int region=RaidRegionScenery::regionForStage(stage);long long unit=std::max(27LL,(long long)BalancePacing::raidWeapon(region));auto st=stats(unit);
  Run r=fixture(build,stage,expansion,st);r.enemyHp=r.enemyMax=MergeWave::waveHp(stage,14,unit*3);r.enemyAttack=MergeWave::waveAttack(stage,14);
  const int originalStage=stage;int turns=0,cannon=0;long long lastHp=r.lives,healed=0,absorbed=0;
  while(r.stage==originalStage&&!r.lost&&turns<30&&r.battleEnergy>0){
   long long shell=r.cannonQuote(st,unit*CastleTurrets::Percent(stage,5)/100);
   const auto a=QACannonTactics::forecast(r,st,shell,false),c=QACannonTactics::forecast(r,st,shell,true);
   bool fire=QACannonTactics::preferCannon(a,c);if(fire)++cannon;
   assert(fire?r.fireCannon(st,shell):r.attack(st));assert(r.spendBattleEnergy());while(r.step()){}healed+=std::min(r.effects.healing,r.maxLives-r.lives);absorbed+=r.monsterAbsorption();lastHp=r.lives;const int recovered=r.finish();r.battleEnergy=std::min((int)Run::BattleEnergyMax,r.battleEnergy+recovered);r.finishSupplies();++turns;
  }
  bool won=r.stage!=originalStage;if(won&&turns<=15)++fast[stage][expansion?1:0];++trials[build];wins[build]+=won;if(won)maxTurns=std::max(maxTurns,turns);
  std::printf("normal,%d,%d,%d,%d,%d,%d,%d,%lld,%lld,%lld\n",stage,region,16+4*expansion,build,won,turns,cannon,lastHp*100/r.maxLives,healed,absorbed);
 }
 for(int stage=0;stage<19;++stage)for(int e=0;e<2;++e)assert(fast[stage][e]>=2);
 for(int i=0;i<10;++i){assert(wins[i]==trials[i]);std::fprintf(stderr,"BUILD %d wins %d/%d\n",i,wins[i],trials[i]);}assert(maxTurns<=15);std::fprintf(stderr,"max winning turns=%d\n",maxTurns);return 0;
}
