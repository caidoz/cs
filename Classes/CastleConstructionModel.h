#pragma once
#include <cstdint>
#include <algorithm>
#include "CastleMenuModel.h"
namespace CastleConstruction {
enum Kind { None, Room, Turret, Expansion };
#pragma pack(push,1)
struct State {
 std::int32_t version=0,kind=0,castle=0,part=0,level=0,paidGold=0;
 std::int64_t started=0,until=0;
 std::int32_t committed=0;
 template<class A>void serialize(A& a){a(version,kind,castle,part,level,paidGold,started,until,committed);}
};
#pragma pack(pop)
static_assert(sizeof(State)==44,"Construction flag bytes must match on all platforms");
inline int seconds(int kind,int castle,int level){
 castle=std::max(0,std::min(18,castle));level=std::max(0,std::min(4,level));
 if(kind==Expansion)return std::min(21600,300*(castle+1)*(castle+1));
 return std::min(900,(kind==Turret?45:30)*(level+1)*(1+castle/3));
}
inline int quotedSeconds(int kind,int castle,int level,const CastleMenuModel::Progress& progress){
 if((kind==Room||kind==Turret)&&castle==0&&level==0&&CastleMenuModel::Current(progress)==0&&CastleMenuModel::TurretLevel(progress,0)==0){
  bool first=true;for(int r=0;r<CastleMenuModel::ActualRoomCount(0);++r)if(CastleMenuModel::ActualRoomLevel(progress,0,r)>0)first=false;
  if(first)return 3;
 }
 return seconds(kind,castle,level);
}
inline bool valid(const State& s){return s.version==1&&s.kind>=Room&&s.kind<=Expansion&&s.castle>=0&&s.castle<19&&
 (s.kind!=Expansion||s.castle<18)&&s.part>=0&&s.part<=24&&s.level>=0&&s.level<5&&s.paidGold>0&&
 s.started>0&&s.until>s.started&&s.until-s.started<=7*86400&&(s.committed==0||s.committed==1);}
inline bool busy(const State& s){return valid(s);}
inline std::int64_t remaining(const State& s,std::int64_t now){return busy(s)?std::max<std::int64_t>(0,s.until-now):0;}
inline bool start(State& s,int kind,int castle,int part,int level,int price,std::int64_t now,int duration=0){
 if(busy(s)||duration<0)return false;
 State n;n.version=1;n.kind=kind;n.castle=castle;n.part=part;n.level=level;n.paidGold=price;n.started=now;n.until=now+(duration>0?duration:seconds(kind,castle,level));
 if(!valid(n))return false;s=n;return true;
}
}
