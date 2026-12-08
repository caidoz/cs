// Read-only export of compiled live economy. No account, save or reward writes.
#include "../../Classes/ProgressionEconomy.h"
#include "../../Classes/AttendanceCalendar.h"
#include "../../Classes/DailySupplyModel.h"
#include "../../Classes/MaterialEconomy.h"
#include "../../Classes/Data/BossRaidRules.h"
#include "../../Classes/HeroRegionFragmentLedger.h"
#include <cstdio>
int main(){
 std::printf("{\"grid_costs\":[%d,%d,%d],\"grid_cells\":[16,20,24,28,32],\"cash_final_won\":19900,",Progression::gridCost(0),Progression::gridCost(1),Progression::gridCost(2));
 std::printf("\"region_fragment_amount\":%d,\"region_fragment_daily_limit\":%d,",HeroRegionFragmentLedger::Amount,HeroRegionFragmentLedger::Limit);
 std::printf("\"intro_free_seconds\":%d,\"passes\":[",BalancePacing::IntroFreeSeconds);
 for(int p=0;p<3;++p){if(p)std::printf(",");std::printf("[");for(int t=0;t<20;++t){if(t)std::printf(",");auto r=Progression::reward(p,t,false);std::printf("{\"goal\":%d,\"gems\":%lld}",Progression::threshold(p,t),r.gems);}std::printf("]");}
 std::printf("],\"attendance\":{");for(int days=28;days<=31;++days){if(days!=28)std::printf(",");std::printf("\"%d\":[",days);for(int d=1;d<=days;++d){if(d!=1)std::printf(",");auto r=AttendanceCalendar::reward(d,days);std::printf("{\"gems\":%lld,\"fragments\":%d}",r.gems,r.heroFragments);}std::printf("]");}
 const auto basic=DailySupply::Daily(false,false),paid=DailySupply::Daily(true,false);
 std::printf("},\"supply\":{\"free_gems\":%lld,\"paid_growth_gems\":%lld},",basic.gems,paid.gems);
 std::printf("\"material_two_collections\":[");for(int f=0;f<4;++f){if(f)std::printf(",");std::printf("%d",MaterialEconomy::production(f,48).count*2);}std::printf("],");
 std::printf("\"raid_period_days\":%d,\"raid_test_always_open\":%s,\"current_mode_minutes\":[%d,%d,%d]}",BossRaidRules::PeriodDays,BossRaidRules::TestAlwaysOpen?"true":"false",BalancePacing::IntroExpeditionMinutes,BalancePacing::IntroRaidMinutes,BalancePacing::IntroSiegeMinutes);
}
