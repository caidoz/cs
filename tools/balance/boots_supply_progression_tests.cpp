#include "runtime_profiles.h"
#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/RegionCombatRoster.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run ready(int level,bool normal){Run r;r.setBattleShape(0,0);r.choosing=false;r.wave=14;if(normal)r.configureMonster(RegionCombat::Rows[0].boss[2]);r.setVitals(1000,0);r.enemyHp=r.enemyMax=100000;r.enemyAttack=1;r.battleEnergy=3;Block b;b.family=Boots;b.level=level;b.x=b.y=0;r.board.push_back(b);assert(r.boardResolved());return r;}
static int finishAttack(Run& r){Stats st;st.realVitals=true;assert(r.attack(st));assert(r.spendBattleEnergy());while(r.step()){}int earned=r.finish();r.battleEnergy=std::min((int)Run::BattleEnergyMax,r.battleEnergy+earned);r.finishSupplies();return earned;}
int main(){
 BalanceQA::configureCaptainShapes();
 bool passed=true;
 for(int level=1;level<=MaxLevel;++level){auto r=ready(level,true);const int got=finishAttack(r);std::printf("normal boots=%d supply=%d energy=%d lost=%d\n",level,got,r.battleEnergy,r.lost);passed=passed&&got==0&&r.battleEnergy==2&&r.spins==SpinLimit&&!r.lost;}
 std::fflush(stdout);assert(passed);
 for(int level=1;level<=MaxLevel;++level){auto r=ready(level,false);const int got=finishAttack(r);assert(got==0&&r.battleEnergy==2&&r.spins==SpinLimit);}
 auto merge=ready(3,true);auto second=merge.board[0];second.x=1;merge.board.push_back(second);assert(merge.boardResolved());assert(merge.place(false,1,0,0,false));assert(merge.board.size()==1&&merge.board[0].level==4);assert(finishAttack(merge)==0&&merge.battleEnergy==2&&merge.spins==SpinLimit&&!merge.lost);
 auto last=ready(6,true);last.battleEnergy=1;assert(finishAttack(last)==0&&last.battleEnergy==0&&last.lost);
 auto saved=ready(6,true);saved.spins=8;const auto wire=saved.encode();Run restored;assert(restored.decode(wire)&&restored.spins==8&&restored.battleEnergy==3);assert(finishAttack(restored)==0&&restored.battleEnergy==2&&restored.spins==SpinLimit);
 std::puts("PASS all boot tiers and merges grant no energy or extra spins, existing exhaustion and saved balances remain authoritative");
}
