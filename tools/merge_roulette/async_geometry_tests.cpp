#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <iostream>
using namespace MergeRoulette;
int main(){
 int remote[GearCount][MaxLevel][2];
 for(int g=0;g<GearCount;++g)for(int l=0;l<MaxLevel;++l){remote[g][l][0]=1;remote[g][l][1]=g==0?2:1;}
 remote[0][1][1]=3;
 MergeBoard::ResetGearShapes();MergeBoard::SetGearShape(0,1,1,4);MergeBoard::SetGearShape(0,2,2,2);
 Run own,foe;own.setBattleShape(0,0);foe.setBattleShape(9,0);foe.visualGearShapes=&remote[0][0][0];
 Block mine=own.starter(Sword),theirs=foe.starter(Sword);
 assert(Wide(mine)==1&&Tall(mine)==4);assert(Wide(theirs)==1&&Tall(theirs)==2);
 // Each public board's footprint remains stable when the other side changes
 // the legacy renderer's global geometry table.
 MergeBoard::SetGearShape(0,1,3,1);assert(Wide(theirs)==1&&Tall(theirs)==2);
 theirs.x=0;theirs.y=0;foe.board.push_back(theirs);Block moving=theirs;moving.x=1;
 Block merged;assert(foe.mergedPreview(0,moving,-1,merged));
 assert(merged.level==2&&Wide(merged)==1&&Tall(merged)==3);
 assert(!merged.ownedId&&!merged.ownedPower); // Geometry does not create owned equipment.
 // Ordinary MR3 data stays on its existing persisted format; no remote
 // presentation pointer is serialized into a normal account's journal.
 Run ordinary;ordinary.setBattleShape(0,0);ordinary.board={mine};ordinary.board[0].x=ordinary.board[0].y=0;
 const auto saved=ordinary.encode();Run restored;assert(restored.decode(saved));assert(restored.encode()==saved);assert(restored.visualGearShapes==nullptr);
 std::cout<<"PASS per-profile remote starter/merge geometry, no equipment grants and unchanged normal MR3 roundtrip\n";
}
