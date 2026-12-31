#pragma once
// Absolute bonus-star probability per result, in parts per million.
// Ineligible stars fall back to the original result, without rerolling.
namespace MergeOwnedGear {
static const unsigned RollScale=1000000;
static const int Rate[6]={50000,5000,500,50,5,1};
inline int starForRoll(unsigned roll){
    unsigned end=0;
    for(int star=1;star<=6;++star){end+=Rate[star-1];if(roll<end)return star;}
    return 0;
}
// Flat native-detail ladder: weights 2^(N-1), ..., 2, 1.
inline unsigned long long totalWeight(int count){return (1ULL<<count)-1;}
inline int detailForTicket(unsigned long long ticket,int count){
    if(count<1||count>35||ticket>=totalWeight(count))return -1;
    for(int detail=0;detail<count;++detail){
        const unsigned long long weight=1ULL<<(count-detail-1);
        if(ticket<weight)return detail;
        ticket-=weight;
    }
    return -1;
}
template<class Random> int drawDetail(int count,Random random){
    // Uniform N-bit ticket; discard the one unused ticket. No percent rounding.
    unsigned long long ticket;
    do {ticket=0;for(int bits=0;bits<count;bits+=16){const int take=count-bits<16?count-bits:16;ticket=(ticket<<take)|random(1u<<take);}}
    while(ticket==totalWeight(count));
    return detailForTicket(ticket,count);
}
inline int cappedStarForRoll(unsigned roll,int maximum){
    const int star=starForRoll(roll);
    return star<=maximum?star:0;
}
}
