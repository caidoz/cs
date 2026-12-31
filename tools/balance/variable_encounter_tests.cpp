#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <set>
#include <cstdio>
using namespace MergeRoulette;
static Run spawn(int stage,int wave){Run r;r.campaignStage=stage;r.prepareEncounterPlan();r.wave=wave;r.choosing=false;r.enemyHp=r.enemyMax=r.plannedHealthBudget(wave);r.enemyAttack=r.encounterPlan.attack*r.encounterPlan.waves[wave].attackPct/100;r.setVitals(1000000,0);r.guard=0;r.configureGroup(r.encounterNpc(wave),r.encounterCount());return r;}
int main(){
 // New actions recover before the counter, never again at finish or on pass.
 Stats shieldStats;shieldStats.realVitals=true;shieldStats.weapon=1;shieldStats.armor[Armor-Sword][0]=20;
 auto shieldFixture=[&](){auto r=spawn(0,0);r.setVitals(1000,40);r.guard=100;r.enemyHp=r.enemyMax=1000000;
   Block sword;sword.family=Sword;sword.x=0;sword.y=0;r.stampGeometry(sword);
   Block armor;armor.family=Armor;armor.x=3;armor.y=0;r.stampGeometry(armor);r.board={sword,armor};return r;};
 auto hit=shieldFixture();const auto expected=hit.baseArmor+hit.forecast(shieldStats).charge;
 assert(expected>40&&hit.attack(shieldStats)&&hit.guard==100+expected);
 const auto started=hit.encode();Run resumed;assert(resumed.decode(started)&&resumed.attackGuardRecovery&&resumed.guard==hit.guard&&resumed.encode()==started);
 while(resumed.step()){}resumed.counterResolved=true;resumed.guard=7;resumed.finish();assert(resumed.guard==7);
 auto counter=shieldFixture();assert(counter.attack(shieldStats));while(counter.step()){}
 const auto recoveredGuard=counter.guard;counter.takeCounter();const auto damagedGuard=counter.guard;
 assert(damagedGuard<recoveredGuard);counter.counterResolved=true;counter.finish();assert(counter.guard==damagedGuard);
 const auto idleGuard=counter.guard;assert(counter.attack(shieldStats));const auto onceGuard=counter.guard;assert(onceGuard>=idleGuard);
 assert(!counter.attack(shieldStats)&&counter.guard==onceGuard);
 auto pass=shieldFixture();assert(pass.passTurn(shieldStats)&&pass.guard==100);pass.counterResolved=true;pass.guard=9;pass.finish();assert(pass.guard==9);
 auto cannon=shieldFixture();assert(cannon.fireCannon(shieldStats,1)&&cannon.guard==100+expected);while(cannon.step()){}cannon.counterResolved=true;cannon.guard=11;cannon.finish();assert(cannon.guard==11);
 auto full=shieldFixture();full.guard=full.guardMax;assert(full.attack(shieldStats)&&full.guard==full.guardMax);
 auto legacyPaid=shieldFixture();assert(legacyPaid.attack(shieldStats));legacyPaid.attackGuardRecovery=false;legacyPaid.guard=13;
 const auto oldWire=legacyPaid.encode();Run oldPaid;assert(oldPaid.decode(oldWire)&&!oldPaid.attackGuardRecovery&&oldPaid.encode()==oldWire);
 while(oldPaid.step()){}oldPaid.counterResolved=true;oldPaid.finish();assert(oldPaid.guard==13+expected);
 assert(oldPaid.attack(shieldStats)&&oldPaid.attackGuardRecovery&&oldPaid.guard==13+2*expected);
 assert(!oldPaid.decode(started+" GUARDPHASE1"));
 std::set<int> lengths;long long bosses=0,ordinary=0;
 for(int s=0;s<1500;++s){const auto& p=CampaignEncounters::at(s);lengths.insert(p.count);assert(p.count==3||p.count==5||p.count==12||p.count==15);
  assert(p.waves[0].healthPct==100&&p.waves[0].attackPct==100);
  assert(p.waves[p.count-1].healthPct==520&&p.waves[p.count-1].attackPct==226);
  for(int w=1;w<p.count;++w){assert(p.waves[w].healthPct>p.waves[w-1].healthPct&&p.waves[w].attackPct>p.waves[w-1].attackPct);
   if(w>1){assert(p.waves[w].healthPct-p.waves[w-1].healthPct>=p.waves[w-1].healthPct-p.waves[w-2].healthPct);assert(p.waves[w].attackPct-p.waves[w-1].attackPct>=p.waves[w-1].attackPct-p.waves[w-2].attackPct);}}
  for(int w=0;w<p.count;++w){auto r=spawn(s,w);assert(r.monsterHealth()==r.plannedHealthBudget(w));const bool expected=(p.count==3||p.count==5)?w==p.count-1:(w+1)%(p.count/3)==0;assert(r.bossWave()==expected);
   for(int m=0;m<r.groupCount;++m){assert(MonsterParts::enemy(r.memberNpc(m)));if(r.memberBoss(m)){++bosses;assert(r.plannedHealth(w,m)==5*std::max(1LL,p.health*p.waves[w].healthPct/100));assert(r.plannedAttack(w,m)==5*std::max(1LL,p.attack*p.waves[w].attackPct/100));if(BossAttack::species(r.memberNpc(m))>=ENEMY_FROG)assert(r.groupCount==1);}else ++ordinary;}
   auto wire=r.encode();Run copy;assert(copy.decode(wire)&&copy.encode()==wire&&copy.waveLimit()==p.count);assert(wire.size()<8192);
   assert(!copy.decode(wire+" extra"));assert(r.counterHit()>0||r.bossPattern().powerPct==0);
  }
 }
 assert(lengths.size()==4);
 // Already admitted plans retain the former 2%-per-encounter table on reload.
 {auto prior=CampaignEncounters::at(7);prior.attack*=2;for(int w=0;w<prior.count;++w)prior.waves[w].healthPct=prior.waves[w].attackPct=100+2*w;
  Run oldPaid;oldPaid.campaignStage=7;oldPaid.bindEncounterPlan(prior);oldPaid.wave=4;oldPaid.choosing=false;
  oldPaid.enemyHp=oldPaid.enemyMax=oldPaid.plannedHealthBudget(4);oldPaid.setVitals(1000000,0);oldPaid.configureGroup(oldPaid.encounterNpc(4),oldPaid.encounterCount());
  assert(oldPaid.fireCannon(1));const auto wire=oldPaid.encode();Run restored;
  assert(restored.decode(wire)&&restored.encode()==wire&&restored.encounterPlan.attack==prior.attack&&restored.encounterPlan.attack==2*CampaignEncounters::at(7).attack&&restored.encounterPlan.waves[4].healthPct==108&&CampaignEncounters::at(7).waves[4].healthPct==140);}
 // Display snapshots never grant, spin or consume their pending cards.
 auto reels=spawn(0,0);const auto seed=reels.rng;const auto energy=reels.battleEnergy;const auto legacyReels=reels.encode();
 reels.captureReelDisplay();assert(reels.hasLastReels&&reels.board.empty()&&reels.tray.empty()&&reels.rng==seed&&reels.battleEnergy==energy);
 Block weapon;weapon.family=Sword;weapon.level=2;reels.stampGeometry(weapon);
 Block armor;armor.family=Armor;armor.level=1;reels.stampGeometry(armor);
 reels.tray={weapon,armor};reels.captureReelDisplay(true);
 assert(reels.lastReels[0].family==Sword&&reels.lastReels[1].family==Sword&&reels.lastReels[2].family==Armor&&reels.tray.size()==2);
 auto reelTail=[](const Run& r){const auto wire=r.encode();return wire.substr(wire.find(" REELS1"));};
 const auto stopped=reelTail(reels);reels.tray.erase(reels.tray.begin());reels.captureReelDisplay();assert(reelTail(reels)==stopped);
 const auto partialReels=reels.encode();Run resumedReels;assert(resumedReels.decode(partialReels)&&resumedReels.encode()==partialReels);resumedReels.captureReelDisplay();assert(reelTail(resumedReels)==stopped);
 reels.tray.clear();reels.captureReelDisplay();assert(reelTail(reels)==stopped&&reels.rng==seed&&reels.battleEnergy==energy);
 auto malformedReels=partialReels;malformedReels.replace(malformedReels.find("REELS1 3"),8,"REELS1 4");assert(!resumedReels.decode(malformedReels)&&resumedReels.encode()==partialReels);
 Run legacyReelCopy;assert(legacyReelCopy.decode(legacyReels)&&!legacyReelCopy.hasLastReels&&legacyReelCopy.encode()==legacyReels);
 Block owned=weapon;const auto footprint=Footprint(owned);owned.ownedId=123456789;owned.ownedPower=777;owned.ownedDetail=2;owned.ownedGrade=1;owned.ownedW=footprint.w;owned.ownedH=footprint.h;
 Block crew;crew.family=MergeTrees::Role(0);crew.crew=0;
 reels.tray={owned,crew,armor};reels.captureReelDisplay(true);const auto ownedDisplay=reels.encode();Run ownedCopy;
 assert(ownedCopy.decode(ownedDisplay)&&ownedCopy.encode()==ownedDisplay&&ownedCopy.lastReels[0].ownedId==owned.ownedId&&ownedCopy.lastReels[1].crew==0&&ownedDisplay.size()<8192);
 Run capped;capped.campaignStage=0;capped.prepareEncounterPlan();capped.enemyHp=capped.enemyMax=14;capped.configureGroup(ENEMY_SNAIL,1);assert(capped.enemyHp==14&&capped.enemyMax==14);
 auto first=spawn(0,2);assert(first.memberBoss()&&first.bossPatternActive()&&first.encounterNpc(2)==ENEMY_TREE_RED&&first.enemyMax==first.plannedHealth(2,0));
 assert(first.counterHit()>20); // The tutorial boss must not retain ordinary 6-damage budgeting.
 auto saved=first.encode();Run restored;assert(restored.decode(saved));assert(restored.encounterPlan.health==first.encounterPlan.health);
 assert(first.fireCannon(first.enemyMax*10));while(first.step()){}first.finish();assert(first.stage==1&&first.wave==0);
 first.pendingTutorial=first.pendingRegionClear=true;first.pendingChest=1;Run::PendingCard reward;reward.type=30;reward.count=10;first.pendingRewards.push_back(reward);Run receipt;assert(receipt.decode(first.encode())&&receipt.pendingTutorial&&receipt.pendingRegionClear);
 // Pending native contacts retain their committed raw budget and plan.
 auto paid=spawn(5,3);paid.captureReelDisplay();assert(paid.fireCannon(1));while(paid.step()){}assert(paid.beginCounterContacts({1,4,7}));assert(paid.deliverCounterContact());auto pending=paid.encode();Run q;assert(q.decode(pending)&&q.encode()==pending&&q.counterContacts.raw==paid.counterContacts.raw&&q.hasLastReels&&reelTail(q)==reelTail(paid));
 Run old;old.configureGroup(ENEMY_TREE,1);const auto legacy=old.encode();Run oldCopy;assert(oldCopy.decode(legacy)&&!oldCopy.hasEncounterPlan()&&oldCopy.waveLimit()==15&&oldCopy.encode()==legacy);
 // Metadata, rather than seat zero or appearance, controls member multipliers.
 auto mixed=spawn(5,3);mixed.encounterPlan.waves[3].count=2;mixed.encounterPlan.waves[3].bossMask=2;mixed.encounterPlan.waves[3].npc[0]=ENEMY_SNAIL;mixed.encounterPlan.waves[3].npc[1]=ENEMY_TREE_RED;
 assert(!mixed.memberBoss(0)&&mixed.memberBoss(1)&&mixed.plannedAttack(3,1)==mixed.plannedAttack(3,0)*5);
 const auto authored=mixed.encounterPlan;mixed.bindEncounterPlan(authored);assert(mixed.memberBoss(0)&&!mixed.memberBoss(1)&&mixed.encounterPlan.waves[3].npc[0]==ENEMY_TREE_RED&&mixed.encounterPlan.waves[3].npc[1]==ENEMY_SNAIL);
 std::printf("PASS 1500 full stage arrays; lengths 3/5/12/15; %lld bosses / %lld ordinary bodies; per-member 5x; frozen plans, legacy saves and paid contact roundtrips\n",bosses,ordinary);
}
