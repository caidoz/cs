#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/MergeTreeData.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run normal(){Run r;r.choosing=false;r.enemyHp=r.enemyMax=10000;r.setBattleShape(0,0);r.setVitals(1000,0);r.configureMonster(ENEMY_SNAIL);return r;}
static void shapes(){
 const int types[6]={0,6,15,3,9,12};
 for(int g=0;g<GearCount;++g)for(int level=1;level<=MaxLevel;++level){const int d=MergeTrees::GearDetail(Sword+g,0,level);const auto f=EquipmentFootprint::of(types[g],d);MergeBoard::SetGearShape(g,level,f.w,f.h,f.cells);}
}
int main(){
 int compact=0,large=0;
 for(int type=3;type<=17;++type)for(int d=0;d<8;++d){const auto f=EquipmentFootprint::of(type,d);assert(f.w==1&&(f.h==1||f.h==2));compact+=f.h==1;large+=f.h==2;if(f.h==2)assert(type>=6&&type<=8);}
 assert(compact==96&&large==24);
 assert(EquipmentFootprint::of(10,1).h==1); // The gold/green gunner bracelet.
 for(int hero=0;hero<3;++hero)for(int detail=0;detail<8;++detail)assert(EquipmentFootprint::of(6+hero,detail).h==2);
 shapes();
 Stats stats;stats.realVitals=true;stats.armor[Helm-Sword][1]=100;stats.armor[Armor-Sword][1]=100;
 Block small;small.family=Helm;small.level=2;small.ownedId=101;small.ownedPower=100;small.ownedDetail=1;small.ownedW=small.ownedH=1;small.geometryExplicit=true;
 Block big=small;big.family=Armor;big.ownedH=2;
 Run r=normal();assert(r.armorOf(small,stats)==150*DeckLinkBalance::MinorStandalonePct/100&&r.armorOf(big,stats)==150);
 r.monsterNpc=-1;assert(r.armorOf(small,stats)==150*DeckLinkBalance::MinorStandalonePct/100);
 r=normal();r.field.active=true;assert(r.armorOf(small,stats)==150*DeckLinkBalance::MinorStandalonePct/100);
 {Stats transition;transition.realVitals=true;transition.armor[Armor-Sword][0]=20;transition.armor[Armor-Sword][1]=30;transition.armor[Armor-Sword][2]=45;
  Block armor;armor.family=Armor;armor.level=2;armor.visualW=1;armor.visualH=2;armor.geometryExplicit=true;
  r=normal();const auto old=r.armorOf(armor,transition);armor.level=3;armor.visualH=2;assert(old==30&&r.armorOf(armor,transition)==45);}
 assert(CompactEquipment::bonus(20,40)==30&&CompactEquipment::bonus(40,20)==40);
 r=normal();for(int lv=1;lv<=6;++lv){Block boot;boot.family=Boots;boot.level=lv;boot.visualW=boot.visualH=1;boot.geometryExplicit=true;assert(r.bootSupply(boot)==0);assert(r.bootSpins(boot)==0);}
 Roster roster;roster.add(0,1,0);long long gear=0,crew=0,little=0;int allGear=0;
 for(unsigned seed=1;seed<=10000;++seed){Run roll=normal();roll.roster=&roster;roll.families[0]=Sword;roll.families[1]=0;roll.families[2]=Armor;roll.rng=seed;assert(roll.spin());int gears=0;for(const auto& b:roll.tray){if(b.family<Sword)++crew;else{++gear;++gears;little+=b.family>Sword&&EquipmentFootprint::count(Footprint(b))==1;}}assert(gears>=1);allGear+=gears==3;}
 const double pct=crew*100./(gear+crew),smallPct=little*100./(gear+crew);
 std::printf("normal crew %.2f%%, equipment %.2f%%, 1x1 %.2f%%, all-equipment spins %d/10000\n",pct,100-pct,smallPct,allGear);
 assert(pct>13&&pct<17&&smallPct>63&&allGear>5000);
 for(unsigned seed=1;seed<=100;++seed){Run legacy;legacy.choosing=false;legacy.roster=&roster;legacy.families[0]=Sword;legacy.families[1]=0;legacy.families[2]=Armor;legacy.rng=seed;assert(legacy.spin());int gears=0;for(const auto& b:legacy.tray)gears+=b.family>=Sword;assert(gears>=1&&gears<=2);}
 Run migrate=normal();small.level=1;small.x=small.y=0;small.ownedW=1;small.ownedH=2;migrate.board={small};const auto authored=[](const Block&){return EquipmentFootprint::of(3,0);};
 auto before=migrate.encode();migrate.attacking=true;auto frozen=migrate.encode();assert(!migrate.restoreFootprints(authored)&&migrate.encode()==frozen);migrate.attacking=false;migrate.spinPending=true;assert(!migrate.restoreFootprints(authored));migrate.spinPending=false;
 assert(migrate.restoreFootprints(authored)&&migrate.board.size()==1&&migrate.board[0].ownedId==101&&migrate.board[0].ownedH==1&&migrate.board[0].ownedPower==100&&migrate.board[0].x==0&&migrate.board[0].y==0);
 Run loaded;assert(loaded.decode(migrate.encode())&&loaded.board[0].ownedId==101&&loaded.board[0].ownedH==1);
 {Run repair=normal();Block armor=big;armor.level=3;armor.ownedDetail=2;armor.ownedH=1;armor.x=armor.y=0;repair.board={armor};
  const auto shape=[](const Block&){return EquipmentFootprint::of(6,2);};
  repair.attacking=true;const auto paid=repair.encode();assert(!repair.restoreFootprints(shape)&&repair.encode()==paid);repair.attacking=false;
  assert(repair.restoreFootprints(shape)&&repair.board.size()==1&&repair.board[0].ownedH==2&&repair.board[0].ownedId==101&&repair.board[0].ownedPower==100);
  Run saved;assert(saved.decode(repair.encode())&&saved.board[0].ownedH==2);}
 std::puts("PASS 96 compact/24 large, every armor tier, frozen paid actions and lossless one-to-two-cell armor migration");
}
