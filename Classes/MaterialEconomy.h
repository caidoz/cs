#pragma once
#include <algorithm>
#include "Config/BalanceGenerated.h"
// Existing material families only; runtime adapters map these to ITEM_* IDs.
namespace MaterialEconomy {
enum Family {Iron,Leather,Cloth,Wood};
enum {ProductionSeconds=MATERIAL_PRODUCTION_SECONDS,ProductionTicks=MATERIAL_PRODUCTION_TICKS};
static_assert(CASTLE_STARTER_MATERIAL_PCT>0&&CASTLE_STARTER_MATERIAL_PCT<=100,"Starter material percentage must be within 1..100");
struct Stack {int family=Iron,detail=0,count=0;};
struct Quote {long long gold=0;Stack materials[2];};
inline Quote equipment(int slot,int hero,int star,int step){
 Quote q;if(step<0||step>=6)return q;
 star=std::max(1,std::min(6,star));const int n=step+1;
 const int family=slot==0?(hero==0?Iron:Wood):slot==1?(hero==0?Iron:Cloth):slot==2||slot==4?(hero==1?Cloth:Leather):slot==3?Leather:hero==0?Iron:Leather;
 q.gold=50LL*star*star*n;q.materials[0]={family,0,2*star*n};
 if(star>=5)q.materials[1]={Iron,star==5?5:6,n};
 return q;
}
inline Quote castle(int castle,int level,int effect,bool turret){
 Quote q;if(level<0||level>=5)return q;
 castle=std::max(0,std::min(18,castle));const int n=(level+1)*(1+castle/4);
 const int family=turret?Iron:effect==0||effect==1||effect==11?Wood:effect==4||effect==10?Cloth:effect==3?Leather:Iron;
 q.materials[0]={family,0,(turret?4:3)*n};q.materials[1]={family==Wood?Iron:Wood,0,2*n};
 if(castle==0)for(auto& material:q.materials)material.count=(material.count*CASTLE_STARTER_MATERIAL_PCT+99)/100;
 return q;
}
inline int ticks(long long elapsed){return (int)(std::max(0LL,std::min((long long)ProductionSeconds*ProductionTicks,elapsed))/ProductionSeconds);}
inline Stack production(int family,int ticks){return {family,0,std::max(0,std::min<int>(ProductionTicks,ticks))*(family==Iron||family==Wood?2:1)};}
inline Stack expedition(int family,int tier){return {family,0,(family==Iron||family==Wood?8:4)*(1+std::max(0,std::min(7,tier)))};}
}
