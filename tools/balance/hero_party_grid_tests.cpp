#include "../../Classes/HeroPartyBalance.h"
#include "../../Classes/MergeCrewGrowth.h"
#include "../../Classes/MergeWaveCurve.h"
#include "../../Classes/BossRaidShop.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
int main(){
 const int widths[]={0,1,1,1,2,3,3},heights[]={0,2,2,3,2,2,2};
 for(int g=0;g<GearCount;++g)for(int l=1;l<=MaxLevel;++l)MergeBoard::SetGearShape(g,l,g==0?widths[l]:1,g==0?heights[l]:1);
 Stats solo;solo.weapon=100;Stats trio=solo;trio.partyAttack[0]=trio.partyAttack[1]=20;
 Roster captain,all;int mainCrew=-1,supportCrew=-1;
 for(int c=0;c<64;++c){if(MergeTrees::OwnerHero(c)==0&&mainCrew<0)mainCrew=c;if(MergeTrees::OwnerHero(c)!=0&&supportCrew<0)supportCrew=c;}
 assert(mainCrew>=0&&supportCrew>=0);captain.add(MergeTrees::Role(mainCrew),MergeTrees::Star(mainCrew),mainCrew);all=captain;all.add(MergeTrees::Role(supportCrew),MergeTrees::Star(supportCrew),supportCrew);
 solo.crew[mainCrew].power=trio.crew[mainCrew].power=400;
 solo.crew[supportCrew].power=trio.crew[supportCrew].power=100000;
 assert(HeroPartyBalance::difficultyPower(solo,captain,0)==400);
 assert(HeroPartyBalance::difficultyPower(trio,all,0)==400);
 assert(MergeWave::waveHp(8,14,400)==MergeWave::waveHp(8,14,HeroPartyBalance::difficultyPower(trio,all,0)));
 std::puts("PASS joining hero/foreign crew cannot inflate enemy HP; captain progression still defines difficulty");
 Roster noOwned,reachable=noOwned;Stats fresh;fresh.weapon=20;
 for(int c=0;c<64;++c)fresh.crew[c].power=100000;
 MergeCrewGrowth::complete(reachable,1);
 assert(HeroPartyBalance::difficultyPower(fresh,noOwned,0)==60);
 assert(HeroPartyBalance::difficultyPower(fresh,reachable,0)>60);
 assert(MergeWave::waveHp(0,0,HeroPartyBalance::difficultyPower(fresh,noOwned,0))==288);
 std::puts("PASS empty physical ownership stays at starter HP 288 despite reachable high-tier merge crew");
 int cases=0;
 for(int grid=0;grid<=4;++grid)for(unsigned seed=1;seed<=100;++seed){
  Run one;one.choosing=false;one.roster=&captain;one.setBattleShape(0,grid);one.rng=seed;
  one.families[0]=Sword;one.families[1]=Armor;one.families[2]=Boots;
  Run three=one;
  for(int turn=0;turn<12;++turn){
   assert(one.spin()&&three.spin());assert(one.encode()==three.encode());
   while(!one.tray.empty()){if(!one.autoPlace(0))one.tray.erase(one.tray.begin());if(!three.autoPlace(0))three.tray.erase(three.tray.begin());}
   assert(one.encode()==three.encode());one.spins=three.spins=10;
  }
  if(one.board.empty()){Block b;b.family=Sword;b.x=b.y=0;one.board.push_back(b);three=one;}
  one.enemyHp=one.enemyMax=three.enemyHp=three.enemyMax=100000000;one.enemyAttack=three.enemyAttack=0;
  one.battleEnergy=three.battleEnergy=5;
  assert(three.preview(trio)==one.preview(solo)+40);
  assert(one.attack(solo)&&three.attack(trio));assert(one.spendBattleEnergy()&&three.spendBattleEnergy());
  while(one.step()){}while(three.step()){}
  assert(one.enemyHp-three.enemyHp==40&&one.battleEnergy==three.battleEnergy&&one.board.size()==three.board.size());
  ++cases;
 }
 std::printf("PASS %d paired seeds, 16/20/24/28/32 cells: same cards, footprints, draw RNG and action cost; extra heroes only add damage\n",cases);
 double priorDps=0;long long bossHp=0;
 for(int mask:{1,3,7}){
  BossRaid::State raid;raid.begin({},100,200,0,0);BossShop::Shop shop;shop.begin(raid,{},4,12345,mask);
  BossShop::Item weapon;weapon.kind=BossShop::Gear;weapon.id=1000;weapon.slot=BossShop::slotOf(0,BossShop::Weapon);weapon.star=2;
  shop.gear[weapon.slot]=weapon;shop.apply(raid);
  double dps=0;for(const auto& member:raid.party)if(member.damage>0)dps+=member.damage/member.every;
  if(mask==1)bossHp=raid.boss()->hp;else assert(dps>priorDps&&raid.boss()->hp==bossHp);
  assert(shop.seats==4&&shop.team.empty());priorDps=dps;
 }
 std::puts("PASS boss raid 1/2/3 heroes: same captain investment and four crew seats, unchanged boss HP, increasing hero DPS");
}
