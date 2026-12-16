#pragma once
#include "CastleMenuModel.h"
namespace CastleRoomGrowth {
enum Effect {Income,Storage,HeroAttack,HeroDefense,HeroHealth,TurretDamage,
 CommandCrew,BombardCrew,SupportCrew,AssaultCrew,AllCrew,EnergyCapacity,EffectCount};
static const char* Names[EffectCount]={
 u8"\uace8\ub4dc \uc0dd\uc0b0",u8"\uae08\uace0 \uc800\uc7a5\ub7c9",u8"\ud788\uc5b4\ub85c \uacf5\uaca9\ub825",u8"\ud788\uc5b4\ub85c \ubc29\uc5b4\ub825",
 u8"\ud788\uc5b4\ub85c \ucd5c\ub300 \uccb4\ub825",u8"\ud3ec\ud0d1 \ud53c\ud574",u8"\uc9c0\ud718\uad70 \uacf5\uaca9\ub825",u8"\ud3ec\uaca9\uad70 \uacf5\uaca9\ub825",
 u8"\uc9c0\uc6d0\uad70 \uacf5\uaca9\ub825",u8"\uacf5\uaca9\uad70 \uacf5\uaca9\ub825",u8"\ubaa8\ub4e0 \ub3d9\ub8cc \uacf5\uaca9\ub825",u8"\ucd5c\ub300 \ubc88\uac1c"};
constexpr int EnergyCapacityLimit=HEART_ROOM_CAPACITY_MAX; // Flat capacity; effect ID 11 and saved carry stay compatible.
inline int CapacityBonus(int value){return std::max(0,std::min(EnergyCapacityLimit,value));}
inline const char* Unit(int effect){return effect==EnergyCapacity?u8"\uac1c":"%";}
inline int Count(int c){return CastleMenuModel::ActualRoomCount(c);}
inline const CastleInteriorParts::Part& Room(int c,int r){return CastleInteriorParts::Parts[CastleInteriorParts::Begin(c)+r];}
inline int Value(int c,int r,int level){return Room(c,r).step*(level<0?0:level>5?5:level);}
inline int Bonus(const CastleMenuModel::Progress& p,int c,int effect){
 if(p.version<4||!CastleMenuModel::Owned(p,c)||effect<0||effect>=EffectCount)return 0;
 int total=CastleMenuModel::RoomCarry(p,effect);for(int r=0;r<Count(c);++r)if(Room(c,r).effect==effect)total+=Value(c,r,CastleMenuModel::ActualRoomLevel(p,c,r));
 return total;
}
inline int CrewBonus(const CastleMenuModel::Progress& p,int c,int role){
 return Bonus(p,c,AllCrew)+(role>=0&&role<4?Bonus(p,c,CommandCrew+role):0);
}
static_assert(sizeof(CastleMenuModel::Progress)==108,"Room growth must preserve raw save/network layout");
static_assert(CastleMenuModel::ActualRoomCapacity<=40,"Use only retired cosmetic part slots");
}
