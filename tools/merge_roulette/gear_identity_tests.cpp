#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Block gear(int family,int detail,long long id){Block b;b.family=family;b.level=1;b.ownedId=id;b.ownedDetail=detail;b.ownedW=b.ownedH=1;b.geometryExplicit=true;b.ownedPower=10;return b;}
static Run battle(){Run r;r.choosing=false;r.setBattleShape(0,4);r.setVitals(100,10);return r;}
int main(){
 int pairs=0;
 for(int family=Sword;family<FamilyCount;++family)for(int a=0;a<(family==Sword?35:8);++a)for(int b=0;b<(family==Sword?35:8);++b){
  Run r=battle();const auto left=gear(family,a,100+a),right=gear(family,b,200+b);
  assert(r.mergeable(left,right)==(a==b));++pairs;
 }
 Run r=battle();Block club=gear(Sword,0,300),rapier=gear(Sword,1,301);club.x=club.y=0;rapier.x=2;rapier.y=0;r.board={club,rapier};
 const auto before=r.encode();Block preview;assert(!r.mergedPreview(0,rapier,1,preview));
 assert(!r.place(false,1,0,0,false)&&r.lastFail=="family"&&r.encode()==before);
 assert(!r.drop(false,1,.5f,.5f)&&r.encode()==before);
 Run plan;bool fromTray=false;int source=-1,target=-1;assert(!r.automaticMergePlan(plan,fromTray,source,target));assert(r.encode()==before);
 r.board.resize(1);r.tray={rapier};assert(!r.mergedPreview(0,rapier,-1,preview));assert(!r.automaticMergePlan(plan,fromTray,source,target));
 r.tray.clear();r.board.push_back(club);r.board[1].ownedId=999;r.board[1].x=2;
 assert(r.mergeable(r.board[0],r.board[1])&&r.mergedPreview(0,r.board[1],1,preview));
 assert(r.automaticMergePlan(plan,fromTray,source,target));
 r.board[1].ownedGrade=1;assert(!r.mergeable(r.board[0],r.board[1]));
 Run loaded;assert(loaded.decode(r.encode()));assert(!loaded.mergeable(loaded.board[0],loaded.board[1]));
 Block legacy;legacy.family=Sword;legacy.level=1;club.ownedDetail=MergeTrees::GearDetail(Sword,0,1);assert(r.mergeable(legacy,club));
 Roster roster;assert(roster.add(0,2,11));r.roster=&roster;
 Block crewA;crewA.family=0;crewA.crew=3;Block crewB=crewA;crewB.crew=7;assert(r.mergeable(crewA,crewB));
 std::printf("PASS %d design pairs; distinct designs rejected by preview/automatic plans; same design separate IDs merges; grade/save/legacy and crew rules\n",pairs);
}
