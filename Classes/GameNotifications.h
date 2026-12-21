#pragma once
#include <cstdint>
#include <vector>
namespace GameNotifications {
enum { Energy=1,Construction=2,Repair=3,EnergyTag=501,ConstructionTag=502,RepairTag=503 };
struct Input {bool enabled=false;unsigned off=0;std::int64_t now=0,energy=0,cap=0,energyStamp=0;int interval=0,amount=0;bool construction=false,committed=false;std::int64_t until=0,repairUntil=0;};
struct Reminder {int tag=0,kind=0,seconds=0;};
inline std::vector<Reminder> plan(const Input& v){
 std::vector<Reminder> result;if(!v.enabled||v.now<=0)return result;
 if(!(v.off&(1u<<Energy))&&v.energy>=0&&v.energy<v.cap&&v.cap<=1000000&&v.amount>0&&v.interval>0){
  const auto stamp=v.energyStamp>0&&v.energyStamp<=v.now?v.energyStamp:v.now;
  const auto ticks=(v.cap-v.energy+v.amount-1)/v.amount;
  const auto delay=ticks*v.interval-(v.now-stamp);
  if(delay>0&&delay<=604800)result.push_back({EnergyTag,Energy,(int)delay});
 }
 if(!(v.off&(1u<<Construction))&&v.construction&&!v.committed&&v.until>v.now&&v.until-v.now<=604800)result.push_back({ConstructionTag,Construction,(int)(v.until-v.now)});
 if(!(v.off&(1u<<Construction))&&v.repairUntil>v.now&&v.repairUntil-v.now<=604800)result.push_back({RepairTag,Repair,(int)(v.repairUntil-v.now)});
 return result;
}
bool supported();
bool allowed();
void requestPermission();
void openSettings();
void cancel();
void background();
}
