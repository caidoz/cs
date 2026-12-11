// Compare the HUD's current expression against guaranteed defense on actual
// named QA checkpoints. This is a read-only model inspection, not a new fight.
#include "../../Classes/MergeRouletteModel.h"
#include <cstdio>
#include <fstream>
#include <string>
#include <cstring>
using namespace MergeRoulette;
int main(int argc,char** argv){
 const bool cards=argc==3&&!std::strcmp(argv[2],"--cards");
 if(argc!=2&&!cards)return 2;std::ifstream input(argv[1]);if(!input)return 3;
 std::puts(cards?"checkpoint,stage,wave,energy,family0,family1,family2,board_blocks,boots,highest_sword":"checkpoint,stage,wave,old_counter,board_defense_counter,old_half,board_half");
 std::string line;int n=0;
 while(std::getline(input,line)){
  Run r;if(!r.decode(line))return 4;++n;
  if(cards){int boots=0,sword=0;for(const auto& b:r.board){boots+=b.family==Boots;if(b.family==Sword)sword=std::max(sword,b.level);}std::printf("%d,%d,%d,%d,%d,%d,%d,%zu,%d,%d\n",n,r.stage,r.wave,r.battleEnergy,r.families[0],r.families[1],r.families[2],r.board.size(),boots,sword);continue;}
  if(!r.strategyBoss()||r.attacking)continue;
  Stats stats;stats.realVitals=true;stats.heroHealth=r.maxLives;
  const bool oldHalf=r.effects.half;
#ifdef QA_USE_NEXT_COUNTER_QUOTE
  const long long old=r.nextCounterQuote(stats);
#else
  const long long old=r.counterHit();
#endif
  r.gatherDefense(stats);
  if(old!=r.counterHit())std::printf("%d,%d,%d,%lld,%lld,%d,%d\n",n,r.stage,r.wave,old,r.counterHit(),oldHalf,r.effects.half);
 }
}
