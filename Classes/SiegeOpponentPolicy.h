#pragma once
#include "MergeRouletteModel.h"
#include "SiegeVitals.h"
// Public-board decisions only. This RNG never advances the reel/merge RNG.
namespace SiegeOpponent {
enum Action {Grow,Attack,Cannon};
enum Style {Balanced,Aggressive,Builder};
struct Mind {
 unsigned rng=1;Style style=Balanced;int consecutiveGrowth=0,growthActions=0;
 void begin(unsigned seed){rng=seed?seed:1;style=(Style)(next()%3);consecutiveGrowth=growthActions=0;}
 unsigned next(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
 int between(int lo,int hi){return lo+(int)(next()%(unsigned)(hi-lo+1));}
 void remember(Action a){consecutiveGrowth=a==Grow?consecutiveGrowth+1:0;if(a==Grow)++growthActions;}
};
struct Hit {bool legal=false,lethal=false;long long health=0,shield=0;};
inline long long equipmentGuard(const MergeRoulette::Run& state,const MergeRoulette::Stats& stats){
 if(!state.heroAlive(0))return 0;
 long long value=state.baseArmor;
 for(const auto& card:state.board)if(MergeRoulette::DefensiveGear(card.family))value+=state.armorOf(card,stats);
 return SiegeVitals::protection(value);
}
inline Hit forecast(const MergeRoulette::Run& state,const MergeRoulette::Stats& stats,long long shell,bool cannon){
 Hit hit;if(!state.hasBattleEnergy()||!state.boardResolved())return hit;
 auto copy=state;hit.legal=cannon?copy.fireCannon(stats,shell):copy.attack(stats);
 if(!hit.legal)return hit;
 while(copy.step()){}
 hit.health=state.enemyHp-copy.enemyHp;hit.shield=state.enemyGuard-copy.enemyGuard;hit.lethal=copy.enemyHp<=0;return hit;
}
inline long long incomingDamage(const MergeRoulette::Run& opponent,const MergeRoulette::Stats& power,long long rawCannon,
 const MergeRoulette::Run& target,const MergeRoulette::Stats& targetPower){
 auto reply=opponent;reply.enemyHp=target.lives;reply.enemyMax=target.maxLives;
 reply.enemyGuard=reply.enemyGuardMax=equipmentGuard(target,targetPower);
 const long long shell=opponent.cannonQuote(power,SiegeVitals::artillery(rawCannon,opponent.stage));
 return std::max(forecast(reply,power,shell,false).health,forecast(reply,power,shell,true).health);
}
inline int freeCells(const MergeRoulette::Run& state){
 int cells=0;for(int y=0;y<state.shape.height;++y)for(int x=0;x<state.shape.width;++x)if(state.shape.contains(x,y)&&state.at(x,y)<0)++cells;return cells;
}
struct Decision {Action action;const char* reason;};
// Call after visible merge/tray handling. Discarding a battle card is free;
// this only proposes one public defensive card, never persistent equipment.
inline int makeRoomForGrowth(const MergeRoulette::Run& state,const MergeRoulette::Stats& stats,long long shell,long long incoming){
 if((!state.unlimitedActions&&state.battleEnergy<=1)||!state.boardResolved()||!state.canSpin()||freeCells(state)>=2||incoming>=state.lives)return -1;
 const auto hit=forecast(state,stats,shell,false),cannon=forecast(state,stats,shell,true);
 if(!hit.legal||!cannon.legal||hit.lethal||cannon.lethal||std::max(hit.health,cannon.health)*20>=state.enemyHp)return -1;
 int selected=-1,bestCost=1000000;
 for(int n=0;n<(int)state.board.size();++n){const auto& card=state.board[n];if(!MergeRoulette::DefensiveGear(card.family))continue;
  auto copy=state;if(!copy.discard(false,n))continue;
  const auto nextHit=forecast(copy,stats,shell,false),nextShell=forecast(copy,stats,shell,true);
  if(std::max(nextHit.health,nextShell.health)<std::max(hit.health,cannon.health))continue;
  const int freed=freeCells(copy)-freeCells(state);if(freed<=0)continue;
  const int cost=card.level*100-std::min(9,freed);if(cost<bestCost){bestCost=cost;selected=n;}
 }
 return selected;
}
inline Decision decide(const MergeRoulette::Run& state,const MergeRoulette::Stats& stats,long long shell,long long incoming,Mind& mind){
 const auto attack=forecast(state,stats,shell,false),cannon=forecast(state,stats,shell,true);
 const bool invest=(state.unlimitedActions||(state.battleEnergy>1&&mind.growthActions<3))&&mind.consecutiveGrowth<2&&state.canSpin();
 if(attack.legal&&attack.lethal)return {Attack,"finish-formation"};
 if(cannon.legal&&cannon.lethal)return {Cannon,"finish-cannon"};
 const long long best=std::max(attack.health,cannon.health);
 const bool threatened=incoming>0&&incoming>=state.lives;
 int growthChance=mind.style==Builder?52:mind.style==Aggressive?20:36;
 if(state.board.size()<4)growthChance+=24;
 if(best*3>=state.enemyHp)growthChance-=22;
 if(state.lives*3<state.maxLives)growthChance-=24;
 if(threatened)growthChance=0;
 // Tiny HP chips against a refilling guard can take hundreds of turns. Two
 // free cells already admit a starter sword; waiting for three permanently
 // rejects that investment on a nearly full board. Visible tray resolution
 // still owns every later placement/discard, and growth/threat limits remain.
 if(attack.legal&&cannon.legal&&best*20<state.enemyHp&&invest&&freeCells(state)>=2&&!threatened)
  return {Grow,best==0?"break-refilling-guard":"grow-past-chip-damage"};
 if(invest&&freeCells(state)>=3&&mind.between(0,99)<growthChance)return {Grow,"build-board"};
 if(!attack.legal)return {Cannon,"empty-or-fallen-board"};
 if(!cannon.legal)return {Attack,"formation-only"};
 // Keep the existing action scoring outside the refill stalemate above.
 const long long a=attack.health+attack.shield/2,c=cannon.health+cannon.shield/2;
 if(a==0&&c==0&&invest&&freeCells(state)>=3&&!threatened)return {Grow,"break-stalemate"};
 // Only vary genuinely close choices; never throw away a large advantage.
 if(std::max(a,c)>0&&std::min(a,c)*100>=std::max(a,c)*85)
  return mind.between(0,99)<(mind.style==Aggressive?60:40)?Decision{Cannon,"close-cannon"}:Decision{Attack,"close-formation"};
 return c>a?Decision{Cannon,"shield-or-burst"}:Decision{Attack,"strong-formation"};
}
}
