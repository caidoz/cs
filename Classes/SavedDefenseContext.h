#pragma once
#include "CastleRoomGrowth.h"
#include "CastleRepairModel.h"
// Read-only native quote context. No foreign save is installed into robin.
struct SavedDefenseContext {
 CastleMenuModel::Progress progress={};CastleRepair::State repair={};int castle=0;
 bool statues[256]={};
 int room(int effect)const{
  if(progress.version<4||!CastleMenuModel::Owned(progress,castle))return 0;
  int total=CastleMenuModel::RoomCarry(progress,effect);
  for(int r=0;r<CastleRoomGrowth::Count(castle);++r)if(CastleRoomGrowth::Room(castle,r).effect==effect)
   total+=CastleRepair::effect(repair,r,CastleRoomGrowth::Value(castle,r,CastleMenuModel::ActualRoomLevel(progress,castle,r)));
  return total;
 }
 int team(int kind)const{
  const int c=CastleMenuModel::Clamp(castle);
  return room(kind==0?CastleRoomGrowth::HeroAttack:kind==1?CastleRoomGrowth::HeroHealth:CastleRoomGrowth::HeroDefense)+
   (kind==0?CastleMenuModel::Attack(progress,c)+CastleMenuModel::All(progress,c):kind==1?CastleMenuModel::Health(progress,c)+CastleMenuModel::All(progress,c):CastleMenuModel::Defense(progress,c)+CastleMenuModel::All(progress,c));
 }
};
extern const SavedDefenseContext* gSavedDefenseContext;
