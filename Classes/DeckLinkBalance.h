#pragma once
#include <algorithm>
// Battle-deck tuning only. Inventory powers, prices and ownership are untouched.
namespace DeckLinkBalance {
inline int star(int n){return std::max(1,std::min(6,n));}
constexpr int MinorStandalonePct=20;
constexpr int CastBudgetPct=65;
constexpr int WeaponSupportCap=60,ArmorSupportCap=60,RecoverySupportCap=50;
constexpr int HealCapBps=800,ShieldCapBps=1000,MitigationCap=20,CannonCap=25;
inline int perTargetPct(int links){return links<=1?100:links==2?65:150/std::max(1,links);}
inline int minorBasePct(int level){return star(level);}
inline int glovePct(int level){return 8+4*star(level);}
inline int helmPct(int level){return 10+5*star(level);}
inline int pantsPct(int level){return 2+2*star(level);}
inline int bootsPct(int level){return 10+5*star(level);}
inline int inspirePct(int level){return 6+3*star(level);}
inline int exposePct(int level){return 4+2*star(level);}
inline int healBps(int level){return 100+35*star(level);}
inline int shieldBps(int level){return 150+50*star(level);}
inline int cannonPct(int level){return 5+3*star(level);}
inline int controlPct(int level){return 6+2*star(level);}
inline long long cast(long long value,int links){return value*CastBudgetPct/100*perTargetPct(links)/100;}
}
