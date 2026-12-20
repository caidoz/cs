#pragma once
#include <algorithm>
#include <cmath>
#include "Config/BalanceGenerated.h"
// First calibration: 30 minutes/day, two collection sessions, ~180-day growth.
// Premium prices, purchased entitlements, item identities and save layouts stay fixed.
namespace BalancePacing {
constexpr int DailyMinutes=30,TargetDays=180;
constexpr int IntroFreeSeconds=4*60*60;
constexpr int IntroExpeditionMinutes=20,IntroRaidMinutes=45,IntroSiegeMinutes=90;
constexpr int StageClearEnergy=2;
constexpr int SiegeHeroHealthPct=SIEGE_HERO_HEALTH_PCT,SiegeCastleBase=SIEGE_CASTLE_HEALTH_BASE;
constexpr int SiegeCastleGrowth=SIEGE_CASTLE_HEALTH_GROWTH_PCT,SiegeCastleGearPct=SIEGE_CASTLE_GEAR_HEALTH_PCT;
constexpr int SiegeProtectionPct=SIEGE_PROTECTION_PCT,SiegeCannonEntryPct=SIEGE_CANNON_ENTRY_PCT,SiegeCannonStagePct=SIEGE_CANNON_STAGE_PCT;
inline int equipmentSaleGold(int star){int gold=EQUIPMENT_SALE_BASE_GOLD;for(int n=1;n<std::max(1,std::min(6,star));++n)gold*=EQUIPMENT_SALE_STAR_FACTOR;return gold;}
inline int castle(int c){return std::max(0,std::min(18,c));}
inline long long incomeHour(int c,int crew){return 1000LL+100*castle(c)+10*std::max(0,std::min(64,crew));}
inline int encounterGold(int c){return 150+75*castle(c);}
inline int encounterAttackPct(int c){return 65+5*std::max(0,std::min(7,c));}
inline int clearWeaponStar(int c){return std::min(5,1+castle(c)/4);}
inline long long incomeCapacity(long long hourly,int storagePct){return hourly*4*(100+std::max(0,storagePct))/100;}
inline int expansionGold(int next){next=std::max(1,castle(next));const int factor=2200+900*std::min(4,next-1);return factor*next*next;}
//보스 패스는 한 시즌(30일)에 습격이 열리는 날이 10번뿐이라 10승으로 20단계를 채운다: 두 단계마다 승리 1회.
inline int passThreshold(int pass,int tier){return pass==2?(tier+2)/2:(tier+1)*(pass==0?15:30);}
inline double raidWeapon(int region){return 27.0*std::pow(1.28,std::max(0,std::min(14,region)));}
inline double raidHealth(int region){return 60.0*std::pow(1.23,std::max(0,std::min(14,region)));}
}
