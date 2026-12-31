#include "../../Classes/MergeCrewDrawPolicy.h"
#include "../../Classes/MergeCrewGrowth.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace MergeRoulette;
 // All ownership-star masks: missing stars get zero tickets, available stars renormalize.
 for(unsigned mask=0;mask<64;++mask){Roster owned;unsigned expected=0,counts[7]={};
  for(int star=1;star<=6;++star)if(mask&(1u<<(star-1))){assert(owned.add(0,star,star-1));expected+=MergeCrewDraw::Weight[star-1];}
  assert(MergeCrewDraw::totalWeight(owned,0)==expected);
  for(unsigned ticket=0;ticket<expected;++ticket){const int star=MergeCrewDraw::starForTicket(owned,0,ticket);assert(star>=1&&star<=6&&owned.has(0,star));++counts[star];assert(MergeCrewDraw::crewForIndex(owned,0,star,99)==star-1);}
  for(int star=1;star<=6;++star)assert(counts[star]==((mask&(1u<<(star-1)))?MergeCrewDraw::Weight[star-1]:0));
  assert(MergeCrewDraw::starForTicket(owned,0,expected)==0);
 }
 // Each hero mask gates actual owned IDs before the independent merge ladder expands.
 for(unsigned heroMask=0;heroMask<8;++heroMask){Roster owned;bool ids[64]={};
  for(int c=0;c<64;++c)if((c%3==0||MergeTrees::Star(c)==1)&&(heroMask&(1u<<MergeTrees::OwnerHero(c)))){ids[c]=true;owned.add(MergeTrees::Role(c),MergeTrees::Star(c),c);}
  const Roster before=owned;Roster merge=owned;MergeCrewGrowth::complete(merge,heroMask);
  for(int role=0;role<Roles;++role){const unsigned total=MergeCrewDraw::totalWeight(owned,role);
   for(unsigned t=0;t<total;++t){int star=MergeCrewDraw::starForTicket(owned,role,t);for(int i=0;i<owned.count[role][star];++i){int c=MergeCrewDraw::crewForIndex(owned,role,star,i);assert(ids[c]&&(heroMask&(1u<<MergeTrees::OwnerHero(c))));}}
   for(int star=1;star<=6;++star){assert(owned.count[role][star]==before.count[role][star]);for(int i=0;i<before.count[role][star];++i)assert(owned.crew[role][star][i]==before.crew[role][star][i]);}
  }
 }
 // Actual tutorial companion remains direct-owned; higher companions remain merge-only.
 Roster direct;direct.add(MergeTrees::Role(0),1,0);Roster merge=direct;MergeCrewGrowth::complete(merge,1u<<MergeTrees::OwnerHero(0));assert(MergeCrewDraw::totalWeight(direct,MergeTrees::Role(0))==6500);assert(!direct.has(MergeTrees::Role(0),2)&&merge.has(MergeTrees::Role(0),2));
 puts("PASS 64 ownership masks, all eight hero masks, renormalized star weights, exact owned IDs and independent merge growth");
}
