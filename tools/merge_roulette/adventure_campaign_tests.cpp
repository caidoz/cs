#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/MergeWaveCurve.h"
#include <cassert>
#include <cstdio>
#include <set>
#include <string>
using namespace MergeRoulette;
static Run fight(int stage,int wave){
 Run r;r.stage=0;r.campaignStage=stage;r.wave=wave;r.choosing=false;
 r.enemyHp=r.enemyMax=MergeWave::waveHp(0,wave,81,stage);
 r.enemyAttack=MergeWave::waveAttack(0,wave,stage);
 r.setVitals(1000000000,0);r.guard=0;
 r.configureGroup(r.encounterNpc(wave),r.encounterCount());return r;
}
static double counter(Run r){
 double total=0;for(int t=0;t<12;++t){r.monsterActionTurn=t;total+=r.counterHit();}return total/12;
}
// Fixed neutral damage probes compare the same action and native reductions,
// regeneration, splash, boss windows and occupied seats. No account is changed.
static int actions(Run r,bool area){
 const long long raw=120*AdventureCampaign::growth(r.campaignStage);
 for(int t=1;t<=1000;++t){
  assert(r.fireCannon(raw));r.shots[0].block.family=area?-1:Sword;r.shots[0].area=area;
  while(r.step()){}r.finish();if(r.monsterStage==-1)return t;
  r.lives=r.maxLives;r.guard=0;r.lost=false;
 }
 return 1001;
}
int main(){
 assert(AdventureCampaign::npc(0,0)==ENEMY_SNAIL&&AdventureCampaign::npc(0,1)==ENEMY_SNAIL&&AdventureCampaign::npc(0,2)==ENEMY_TREE_RED);
 FILE* csv=std::fopen("output/region-campaign-20261223/encounters.csv","w");assert(csv);
 std::fprintf(csv,"campaign,region,stage,wave,count,npc0,npc1,npc2,hp,attack,counter_mean,single_actions,area_actions\n");
 int variants=0,finals=0,curveErrors=0;std::set<std::string> formations[15];
 for(int stage=0;stage<1500;++stage){
  Run rows[15];double threats[15];int single[15],area[15];
  for(int w=0;w<15;++w){
   auto r=fight(stage,w);rows[w]=r;assert(r.groupCount>=1&&r.groupCount<=3);
   assert(r.monsterHealth()==MergeWave::waveHp(0,w,81,stage));
   std::string formation;
   for(int m=0;m<r.groupCount;++m){
    const int n=r.memberNpc(m);assert(MonsterParts::enemy(n));formation+=std::to_string(n)+",";
    if(!(stage==0&&w==2)&&!RegionalEncounter::boss(w))assert(n==AdventureCampaign::basic(stage/100,0)||n==AdventureCampaign::basic(stage/100,1));
    if(n>=54){assert(m==0&&(AdventureCampaign::rareVariant(stage,w)||n==ENEMY_TREE_RED));if(AdventureCampaign::rareVariant(stage,w))++variants;}
    if(m==0&&RegionalEncounter::boss(w))assert(n!=ENEMY_TREE);
    if(stage/100==0&&n==ENEMY_FROG){assert(stage==99&&w==14&&m==0);++finals;}
   }
   if(!RegionalEncounter::boss(w))formations[stage/100].insert(formation);
   Run restored;assert(restored.decode(r.encode())&&restored.encode()==r.encode()&&restored.campaignStage==stage&&restored.memberNpc(r.groupCount-1)==r.memberNpc(r.groupCount-1));
   threats[w]=counter(r);single[w]=actions(r,false);area[w]=actions(r,true);
   std::fprintf(csv,"%d,%d,%d,%d,%d,%d,%d,%d,%lld,%lld,%.3f,%d,%d\n",stage+1,stage/100+1,stage%100+1,w+1,r.groupCount,r.monsterNpc,r.groupCount>1?r.memberNpc(1):-1,r.groupCount>2?r.memberNpc(2):-1,r.monsterHealth(),r.enemyAttack,threats[w],single[w],area[w]);
  }
  for(int b:{4,9}){
   bool ok=rows[b].monsterHealth()>rows[b+1].monsterHealth()&&rows[b+1].monsterHealth()>rows[b-1].monsterHealth()&&threats[b]>threats[b+1]&&threats[b+1]>=threats[b-1]&&single[b]>=single[b+1]&&area[b]>=area[b+1]&&single[b+1]>=single[b-1]&&area[b+1]>=area[b-1];
   if(!ok){if(curveErrors<20)std::fprintf(stderr,"curve stage=%d boss=%d counter=%.1f/%.1f/%.1f single=%d/%d/%d area=%d/%d/%d\n",stage,b+1,threats[b-1],threats[b],threats[b+1],single[b-1],single[b],single[b+1],area[b-1],area[b],area[b+1]);++curveErrors;}
  }
  if(rows[14].monsterHealth()<=rows[9].monsterHealth()||threats[14]<=threats[9]||single[14]<single[9]||area[14]<area[9]){
   if(curveErrors<20)std::fprintf(stderr,"final curve stage=%d counter=%.1f/%.1f single=%d/%d area=%d/%d\n",stage,threats[9],threats[14],single[9],single[14],area[9],area[14]);++curveErrors;
  }
  if(stage&&stage%100){auto prev=fight(stage-1,0);assert(rows[0].monsterHealth()>=prev.monsterHealth()&&counter(rows[0])>=counter(prev));}
 }
 std::fclose(csv);assert(finals==1&&variants==150);
 for(int r=0;r<15;++r)assert(formations[r].size()>=10);
 assert(AdventureCampaign::next(0,0)==1&&AdventureCampaign::next(1,0)==1&&AdventureCampaign::next(1500,1499)==1500);
 // Legacy paid saves have no campaign trailer and preserve identities/budgets.
 Run legacy;legacy.stage=0;legacy.wave=7;legacy.configureMonster(ENEMY_TREE_RED);const auto wire=legacy.encode();Run old;assert(old.decode(wire)&&old.campaignStage==-1&&old.encode()==wire);
 // Build a real v27 payload by removing every v28..v33 field, including
 // the 64 cooldown entries; the historical smoke fixture removed only 15.
 {auto v27=wire;for(int i=0;i<86;++i)v27.erase(v27.find_last_of(' '));v27.replace(4,2,"27");Run restored;assert(restored.decode(v27)&&restored.campaignStage==-1&&restored.encounterRules==0&&restored.enemyHp==legacy.enemyHp&&restored.monsterNpc==legacy.monsterNpc);}
 {auto r=fight(99,14);assert(r.fireCannon(1));while(r.step()){}assert(r.beginCounterContacts({1,3,5}));assert(r.deliverCounterContact());const auto paid=r.encode();Run restored;assert(restored.decode(paid)&&restored.encode()==paid&&restored.campaignStage==99&&restored.counterContacts.delivered==1);assert(!restored.decode(paid+" extra"));}
 std::fprintf(stderr,"campaign audit: 22500 encounters, 150 rare variants, 15 region finals, curve_errors=%d\n",curveErrors);
 return curveErrors?1:0;
}
