#include "runtime_profiles.h"
#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/MergeTreeData.h"
#include "../../Classes/Data/RegionCombatRoster.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Block crew(int id,int x,int y){Block b;b.family=MergeTrees::Role(id);b.level=MergeTrees::Star(id);b.crew=id;b.x=x;b.y=y;return b;}
static Block sword(int x,int y){Block b;b.family=Sword;b.level=1;b.x=x;b.y=y;return b;}
static Run battle(){Run r;r.setBattleShape(0,0);r.families[0]=0;r.families[1]=1;r.families[2]=2;r.choosing=false;r.wave=14;r.configureMonster(RegionCombat::Rows[0].boss[2]);r.enemyHp=r.enemyMax=100000;r.enemyAttack=10;r.setVitals(1000,0);return r;}
static Stats stats(){Stats s;s.realVitals=true;s.heroHealth=1000;s.weapon=100;for(int c=0;c<64;++c){s.crew[c].power=20;s.crew[c].trait=(Trait)MergeTrees::Trait(c);s.crew[c].cannonSupportPct=BattleStrategy::engineer(c)?STRAT_CANNON_STAR_PCT:0;}return s;}
static long long actualDamage(Run r,const Stats& st){const auto hp=r.monsterHealth();assert(r.attack(st));while(r.step()){}return hp-r.monsterHealth();}
int main(){
 BalanceQA::configureCaptainShapes();
 auto st=stats();auto good=battle();good.board={crew(3,3,0),sword(0,0)};auto bad=battle();bad.board={sword(3,0),crew(3,0,0)};
 assert(good.boardResolved()&&bad.boardResolved());const auto original=good.encode();
 const auto a=actualDamage(good,st),b=actualDamage(bad,st);
 assert(a>b*3/2&&good.encode()==original);
 std::printf("PASS same legal cards/cost: commander before sword damage=%lld, reverse=%lld; actual contacts, source unchanged\n",a,b);
 auto engineer=battle();engineer.board={crew(36,0,0)};assert(engineer.boardResolved());
 auto duplicate=engineer;duplicate.board.push_back(crew(36,2,0));assert(duplicate.boardResolved());
 // Authored 2-turn interval compensates the old +32% cast by 67%, truncating to +21%.
 assert(engineer.cannonSupport(st)==21&&engineer.cannonQuote(st,1000)==1210);
 assert(duplicate.cannonQuote(st,1000)==engineer.cannonQuote(st,1000));
 auto cold=Run();assert(cold.decode(engineer.encode()));assert(cold.cannonQuote(st,1000)==1210);
 std::puts("PASS native 4-star engineer gives compensated +21%; same-level copies do not stack; cold quote preserved");
 auto healer=battle();healer.board={crew(2,0,0)};healer.lives=400;assert(healer.passTurn(st));healer.finish();assert(healer.lives>400);
 healer=battle();healer.board={crew(2,0,0)};healer.lives=0;healer.gatherDefense(st);assert(healer.effects.healing==0);
 std::puts("PASS legal low-star healer offsets a real counter but never revives a defeated captain");
 auto area=battle();area.monsterObjects={{20,20,0},{20,20,0},{20,20,0}};
 auto single=area;auto before=area.monsterHealth();Shot shot;shot.block=crew(0,0,0);shot.damage=100;
 area.attacking=true;area.shots.push_back(shot);assert(area.step());
 shot.block=crew(6,0,0);single.attacking=true;single.shots.push_back(shot);assert(single.step());
 assert(before-area.monsterHealth()>before-single.monsterHealth());
 std::puts("PASS legal area companion removes multiple durable reinforcements with the same raw hit budget");
}
