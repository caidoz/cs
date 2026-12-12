#pragma once
// Generated from content/crew_skill_loadout.tsv.
namespace CrewHeroCallTiers {
static const unsigned char Rank[64]={1,0,0,1,1,0,0,0,2,0,2,0,2,0,0,0,0,0,0,0,0,0,3,0,0,0,3,3,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,5,0,0,0,4,0,0,0,0,0,0,6,4,0,5,0,5,0,7,6,6};
inline bool contains(int c){return c>=0&&c<64&&Rank[c]>0;}
}
