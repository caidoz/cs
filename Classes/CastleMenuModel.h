#pragma once
#include "Data/CastleFacilities.h"
#include "Data/CastleInteriorParts.h"
#include <cstring>
namespace CastleMenuModel {
enum { Count=10, VisualCount=19, Categories=5, MaxLevel=5 };
// Count is the immutable on-disk array extent: ROBINDATA is also saved as raw bytes.
// Nine unused fifth-room slots carry the nine additional per-stage turret levels.
struct Progress {
 int version; unsigned int owned;
 unsigned char parts[Count][Categories],rooms[Count][Categories];
 template<class Archive> void serialize(Archive& ar) { ar(version,owned,parts,rooms); }
};
inline int Clamp(int c) { return c<0?0:c>=Count?Count-1:c; }
inline int ClampVisual(int c){return c<0?0:c>=VisualCount?VisualCount-1:c;}
inline unsigned char& Turret(Progress& p,int c){c=ClampVisual(c);return c<Count?p.parts[c][3]:p.rooms[c-Count][4];}
inline int TurretLevel(const Progress& p,int c){c=ClampVisual(c);return c<Count?p.parts[c][3]:p.rooms[c-Count][4];}
inline int RoomLevel(const Progress& p,int c,int i){return p.rooms[p.version>=4?0:Clamp(c)][i];}
inline bool Owned(const Progress& p,int c) { return c>=0&&c<VisualCount&&(p.owned&(1u<<c))!=0; }
inline bool EnableAllCastles(Progress& p) {const unsigned all=(1u<<VisualCount)-1;const bool changed=p.owned!=all;p.owned=all;return changed;}
inline int Current(const Progress& p){int c=0;for(int i=0;i<VisualCount;++i)if(Owned(p,i))c=i;return c;}
// The 40 retired cosmetic part slots hold the current castle's independent
// room levels. Turret slots, legacy earned bonuses, raw save size and network
// array extents remain unchanged. Earlier castles are completed and read-only.
enum { ActualRoomCapacity=24 };
inline int ActualRoomCount(int c){return CastleInteriorParts::Size(ClampVisual(c))-1;}
inline unsigned char& ActualRoomSlot(Progress& p,int r){static const int column[4]={0,1,2,4};return p.parts[r/4][column[r%4]];}
// Twelve inherited effect totals, each encoded in four base-6 digits. All
// stored bytes stay 0..5, matching the existing player_flag transport. The
// duplicated old room rows and twelve more retired cosmetic slots are enough.
inline unsigned char& RoomCarryDigit(Progress& p,int d){return d<36?p.rooms[1+d/4][d%4]:ActualRoomSlot(p,24+d-36);}
inline int RoomCarry(const Progress& p,int effect){
 if(p.version<4||effect<0||effect>=12)return 0;
 int value=0,mul=1;for(int n=0;n<4;++n){const int d=effect*4+n;static const int column[4]={0,1,2,4};
  const int digit=d<36?p.rooms[1+d/4][d%4]:p.parts[(24+d-36)/4][column[(24+d-36)%4]];
  value+=(digit>5?5:digit)*mul;mul*=6;
 }return value;
}
inline void SetRoomCarry(Progress& p,int effect,int value){
 value=value<0?0:value>1295?1295:value;
 for(int n=0;n<4;++n){RoomCarryDigit(p,effect*4+n)=(unsigned char)(value%6);value/=6;}
}
inline int ActualRoomLevel(const Progress& p,int c,int r){
 if(r<0||r>=ActualRoomCount(c))return 0;
 c=ClampVisual(c);if(c!=Current(p))return Owned(p,c)?5:0;
 static const int column[4]={0,1,2,4};return p.parts[r/4][column[r%4]]>5?5:p.parts[r/4][column[r%4]];
}
inline int ActualRoomCost(int c,int level){return (120+20*ClampVisual(c))*(level+1);}
inline bool ActualRoomsReady(const Progress& p,int c){
 for(int r=0;r<ActualRoomCount(c);++r)if(ActualRoomLevel(p,c,r)<5)return false;
 return TurretLevel(p,c)>=5;
}
inline bool UpgradeActualRoom(Progress& p,int c,int r,long long& gold){
 if(p.version<4||c!=Current(p)||!Owned(p,c)||r<0||r>=ActualRoomCount(c))return false;
 const int level=ActualRoomLevel(p,c,r),cost=ActualRoomCost(c,level);
 if(level>=5||gold<cost)return false;
 gold-=cost;ActualRoomSlot(p,r)=(unsigned char)(level+1);return true;
}
inline int Completed(const Progress& p,int c) {int n=TurretLevel(p,c);for(int i=0;i<4;++i)n+=RoomLevel(p,c,i);return n;}
inline bool Unlocked(const Progress& p,int c) { return c==0||(c>0&&c<VisualCount&&Owned(p,c-1)&&(p.version>=4?ActualRoomsReady(p,c-1):Completed(p,c-1)==25)); }
inline int Price(int c) { return 300*(ClampVisual(c)+1); }
inline int UpgradeCost(int c,int lv,bool room) { return (room?240:300*(ClampVisual(c)+1))*(lv+1); }
inline int GoldPrice(int c) { return Price(c)*100; }
inline bool BuyGold(Progress& p,int c,long long& gold) {
 if(c<0||c>=VisualCount||Owned(p,c)||!Unlocked(p,c)||gold<GoldPrice(c)) return false;
 gold-=GoldPrice(c); p.owned|=1u<<c; return true;
}
inline bool Buy(Progress& p,int c,long long& currency) {
 if(c<0||c>=VisualCount||Owned(p,c)||!Unlocked(p,c)||currency<Price(c)) return false;
 currency-=Price(c); p.owned|=1u<<c; return true;
}
inline bool Upgrade(Progress& p,int c,int i,bool room,long long& gold) {
 if(p.version>=4&&room)return false; // Retired shared-room writes would overwrite inherited-effect digits.
 if(!room&&i!=3)return false;
 if(!Owned(p,c)||i<0||i>=(room?CastleFacilities::RoomCount:Categories)) return false;
 unsigned char& lv=room?p.rooms[Clamp(c)][i]:Turret(p,c);
 if(lv>=MaxLevel||gold<UpgradeCost(c,lv,room)) return false;
 gold-=UpgradeCost(c,lv,room); ++lv;
 if(room)for(int k=0;k<Count;++k)p.rooms[k][i]=lv;
 return true;
}
inline void Migrate(Progress& p,int current,const int* oldLevels) {
 if(p.version>=4)return;
 if(p.version<3){
 if(p.version<2){
 if(p.version<1){
  current=Clamp(current);p.owned=(1u<<(current+1))-1;
  for(int c=0;c<Count;++c)for(int i=0;i<Categories;++i){p.parts[c][i]=c<current?MaxLevel:0;p.rooms[c][i]=0;}
  for(int i=0;i<4;++i)p.parts[current][i]=(unsigned char)(oldLevels[i]<0?0:oldLevels[i]>5?5:oldLevels[i]);
 }
 unsigned char shared[4]={};
 for(int c=0;c<Count;++c)if(Owned(p,c)){
  for(int i=0;i<4;++i)if(p.rooms[c][i]>shared[i])shared[i]=p.rooms[c][i];
  if(p.parts[c][0]>shared[1])shared[1]=p.parts[c][0];
  if(p.rooms[c][4]>shared[1])shared[1]=p.rooms[c][4];
  if(p.parts[c][2]>shared[2])shared[2]=p.parts[c][2];
  if(p.parts[c][1]>shared[3])shared[3]=p.parts[c][1];
  for(int i=1;i<4;++i)if(p.parts[c][4]>shared[i])shared[i]=p.parts[c][4];
 }
 for(int c=0;c<Count;++c)for(int i=0;i<4;++i)p.rooms[c][i]=shared[i]>5?5:shared[i];
 p.version=2;
 }
 for(int c=0;c<VisualCount-Count;++c)p.rooms[c][4]=0;
 p.owned=(1u<<(ClampVisual(current)+1))-1u;
 p.version=3;
 }
 // Preserve all previously earned shared bonuses and turret levels. Seed each
 // new independent room from the corresponding old facility investment.
 const int active=Current(p);unsigned char levels[ActualRoomCapacity]={};
 unsigned char legacy[4]={};for(int c=0;c<Count;++c)for(int r=0;r<4;++r)if(p.rooms[c][r]>legacy[r])legacy[r]=p.rooms[c][r];
 for(int r=0;r<ActualRoomCount(active);++r){
  const auto& part=CastleInteriorParts::Parts[CastleInteriorParts::Begin(active)+r];
  const int old=part.effect==4?2:part.effect==3?3:(part.effect==0||part.effect==1||part.effect==11)?0:1;
  levels[r]=(unsigned char)RoomLevel(p,active,old);
 }
 for(int r=0;r<ActualRoomCapacity;++r)ActualRoomSlot(p,r)=levels[r]>5?5:levels[r];
 for(int r=0;r<4;++r)p.rooms[0][r]=legacy[r]>5?5:legacy[r];
 for(int e=0;e<12;++e)SetRoomCarry(p,e,0);
 p.version=4;
}
//---- 성 획득 조건 (고칠 곳은 여기) ----
//성 N+1 = 지금 성의 모든 방·포탑 Lv.5(Unlocked) + 스테이지 N 클리어 + 골드(GoldPrice).
//스테이지 N 은 성 N 으로 출정해 15번째 보스까지 잡는 곳이다. c 는 0부터 센 성 번호이고
//cleared 는 클리어한 가장 높은 스테이지 번호(1부터, 없으면 0).
inline int RequiredStage(int c){return ClampVisual(c);}
inline bool StageMet(int c,int cleared){return cleared>=RequiredStage(c);}
inline bool Advance(Progress& p,int current,long long& gold,int cleared){
 const int next=current+1;if(current!=Current(p)||next>=VisualCount||!StageMet(next,cleared))return false;
 unsigned char inherited[ActualRoomCapacity]={};
 int carry[12]={};for(int e=0;e<12;++e)carry[e]=RoomCarry(p,e);
 if(p.version>=4)for(int r=0;r<ActualRoomCount(next);++r){
  const auto& incoming=CastleInteriorParts::Parts[CastleInteriorParts::Begin(next)+r];
  for(int old=0;old<ActualRoomCount(current);++old){
   const auto& prior=CastleInteriorParts::Parts[CastleInteriorParts::Begin(current)+old];
   if(std::strcmp(prior.name,incoming.name)==0){inherited[r]=(unsigned char)ActualRoomLevel(p,current,old);break;}
  }
 }
 if(p.version>=4)for(int old=0;old<ActualRoomCount(current);++old){
  const auto& prior=CastleInteriorParts::Parts[CastleInteriorParts::Begin(current)+old];bool retained=false;
  for(int r=0;r<ActualRoomCount(next);++r)if(std::strcmp(prior.name,CastleInteriorParts::Parts[CastleInteriorParts::Begin(next)+r].name)==0){retained=true;break;}
  if(!retained)carry[prior.effect]+=prior.step*ActualRoomLevel(p,current,old);
 }
 if(!BuyGold(p,next,gold))return false;
 if(p.version>=4){for(int r=0;r<ActualRoomCapacity;++r)ActualRoomSlot(p,r)=inherited[r];for(int e=0;e<12;++e)SetRoomCarry(p,e,carry[e]);}
 return true;
}
inline int Inventory(const Progress& p,int c,int base,int per,int maximum) { c=Clamp(c);int n=base+c*per+20;return n>maximum?maximum:n; }
inline int Equipment(const Progress& p,int c,int physical) { return physical<1?1:physical; }
inline int Attack(const Progress& p,int c) { c=Clamp(c);return CastleFacilities::Output(c,1,RoomLevel(p,c,1)); }
inline int Health(const Progress& p,int c) { c=Clamp(c);return CastleFacilities::Output(c,2,RoomLevel(p,c,2)); }
inline int Defense(const Progress& p,int c) { c=Clamp(c);return CastleFacilities::Output(c,3,RoomLevel(p,c,3)); }
inline int All(const Progress& p,int c) { return 0; }
inline int CannonDamageMultiplier(const Progress& p,int c) { return 100+10*TurretLevel(p,c); }
inline int CannonCooldownMultiplier(const Progress& p,int c) { return 100-3*TurretLevel(p,c); }
//턴 포격 계수(2026-11-22 ×4): 포 한 발 = 히어로 공격력 × 이 값. 번개 1개를 써서 쏘는 것이라 룰렛 한 번(블록 셋)을
//포기하는 값이어야 한다 - Lv0 200% 는 ★1 블록 셋 한 번 공격, Lv5 850% 는 검 Lv2 세 장 값. 옛 50~250% 는 ★1 블록 반 개였다.
inline int CannonTurnPercent(int level){return CastleTurrets::Percent(0,level);}
inline int CannonTurnPercent(int castle,int level){return CastleTurrets::Percent(castle,level);}
}
