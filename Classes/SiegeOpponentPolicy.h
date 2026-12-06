#pragma once
#include "MergeRouletteModel.h"
// Public-board decisions only. This RNG never advances the reel/merge RNG.
namespace SiegeOpponent {
enum Action {Grow,Attack,Cannon};
enum Style {Balanced,Aggressive,Builder};
struct Mind {
 unsigned rng=1;Style style=Balanced;int consecutiveGrowth=0;
 void begin(unsigned seed){rng=seed?seed:1;style=(Style)(next()%3);consecutiveGrowth=0;}
 unsigned next(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
 int between(int lo,int hi){return lo+(int)(next()%(unsigned)(hi-lo+1));}
 void remember(Action a){consecutiveGrowth=a==Grow?consecutiveGrowth+1:0;}
};
struct Hit {bool legal=false,lethal=false;long long health=0,shield=0;};
inline Hit forecast(const MergeRoulette::Run& state,const MergeRoulette::Stats& stats,long long shell,bool cannon){
 Hit hit;if(state.battleEnergy<=0||!state.boardResolved())return hit;
 auto copy=state;hit.legal=cannon?copy.fireCannon(stats,shell):copy.attack(stats);
 if(!hit.legal)return hit;
 while(copy.step()){}
 hit.health=state.enemyHp-copy.enemyHp;hit.shield=state.enemyGuard-copy.enemyGuard;hit.lethal=copy.enemyHp<=0;return hit;
}
inline int freeCells(const MergeRoulette::Run& state){
 int cells=0;for(int y=0;y<state.shape.height;++y)for(int x=0;x<state.shape.width;++x)if(state.shape.contains(x,y)&&state.at(x,y)<0)++cells;return cells;
}
struct Decision {Action action;const char* reason;};
inline Decision decide(const MergeRoulette::Run& state,const MergeRoulette::Stats& stats,long long shell,long long incoming,Mind& mind){
 const auto attack=forecast(state,stats,shell,false),cannon=forecast(state,stats,shell,true);
 if(attack.legal&&attack.lethal)return {Attack,"finish-formation"};
 if(cannon.legal&&cannon.lethal)return {Cannon,"finish-cannon"};
 const long long best=std::max(attack.health,cannon.health);
 const bool threatened=incoming>0&&incoming>=state.lives+state.guard;
 int growthChance=mind.style==Builder?52:mind.style==Aggressive?20:36;
 if(state.board.size()<4)growthChance+=24;
 if(best*3>=state.enemyHp)growthChance-=22;
 if(state.lives*3<state.maxLives)growthChance-=24;
 if(threatened)growthChance=0;
 // Siege refills the defender's guard before the next paid action. When
 // neither forecast reaches HP, shield-only damage cannot break the tie
 // across turns. Build while space and the existing growth limit allow it.
 if(attack.legal&&cannon.legal&&best==0&&state.canSpin()&&freeCells(state)>=3&&!threatened&&mind.consecutiveGrowth<2)
  return {Grow,"break-refilling-guard"};
 if(state.canSpin()&&freeCells(state)>=3&&mind.consecutiveGrowth<2&&mind.between(0,99)<growthChance)return {Grow,"build-board"};
 if(!attack.legal)return {Cannon,"empty-or-fallen-board"};
 if(!cannon.legal)return {Attack,"formation-only"};
 // Keep the existing action scoring outside the refill stalemate above.
 const long long a=attack.health+attack.shield/2,c=cannon.health+cannon.shield/2;
 if(a==0&&c==0&&state.canSpin()&&freeCells(state)>=3&&!threatened&&mind.consecutiveGrowth<2)return {Grow,"break-stalemate"};
 // Only vary genuinely close choices; never throw away a large advantage.
 if(std::max(a,c)>0&&std::min(a,c)*100>=std::max(a,c)*85)
  return mind.between(0,99)<(mind.style==Aggressive?60:40)?Decision{Cannon,"close-cannon"}:Decision{Attack,"close-formation"};
 return c>a?Decision{Cannon,"shield-or-burst"}:Decision{Attack,"strong-formation"};
}
}
