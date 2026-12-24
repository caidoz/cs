#pragma once
namespace CompactEquipment {
constexpr int GearPercent=85;
constexpr float CardScale=.70f;
inline long long effect(long long value){return value<=0?0:value/2+value%2;}
inline long long bonus(long long baseline,long long value){return value>baseline?baseline+effect(value-baseline):baseline;}
inline int weight(int family,int cells){return family>4&&cells==1?2:1;}
inline double bodyTier(int level){double value=1;for(int i=2;i<=level;++i)value*=1.5;return value;}
}
