#pragma once
#include "MergeRouletteModel.h"
// Direct reel draws consume an OWNED-only roster, never the completed merge ladder.
namespace MergeCrewDraw {
static const unsigned Weight[6]={6500,2500,800,150,45,5};
inline unsigned totalWeight(const MergeRoulette::Roster& owned,int role){
    unsigned total=0;for(int star=1;star<=6;++star)if(owned.has(role,star))total+=Weight[star-1];return total;
}
inline int starForTicket(const MergeRoulette::Roster& owned,int role,unsigned ticket){
    for(int star=1;star<=6;++star)if(owned.has(role,star)){
        if(ticket<Weight[star-1])return star;
        ticket-=Weight[star-1];
    }
    return 0;
}
inline int crewForIndex(const MergeRoulette::Roster& owned,int role,int star,unsigned index){
    return owned.has(role,star)?owned.crew[role][star][index%owned.count[role][star]]:-1;
}
}
