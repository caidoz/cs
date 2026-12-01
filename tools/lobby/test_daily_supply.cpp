#include "../../Classes/DailySupplyModel.h"
#include "../../Classes/MergeExpeditionModel.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace DailySupply;const long long midnight=10000LL*86400;
 int claims[3]={};const auto free=Pending(midnight,0,0,claims);
 assert(free.gold==300&&free.gems==0&&free.energy==5);
 Mark(midnight,0,0,claims);assert(!Any(Pending(midnight,0,0,claims)));
 const auto topup=Pending(midnight,midnight+100,midnight+100,claims);
 assert(topup.gold==700&&topup.gems==300&&topup.energy==10);
 Mark(midnight,midnight+100,midnight+100,claims);assert(!Any(Pending(midnight,midnight+100,midnight+100,claims)));
 assert(!Any(Pending(midnight-1,midnight+100,midnight+100,claims)));
 const auto tomorrow=Pending(midnight+86400,midnight+100,midnight+100,claims);
 assert(tomorrow.gold==300&&tomorrow.gems==0&&tomorrow.energy==5);
 const auto renewed=Pending(midnight+86400,midnight+172800,midnight+172800,claims);
 assert(renewed.gold==1000&&renewed.gems==300&&renewed.energy==15);
 assert(Day(midnight-1)+1==Day(midnight));
 assert(MergeExpedition::Cost==10&&MergeExpedition::BattleCost==5);
 assert(!MergeExpedition::affordable(9)&&MergeExpedition::affordable(10));
 puts("PASS KST rollover, repeated claims, purchase after free claim, stacked passes, expiry and separate admission costs");
}
