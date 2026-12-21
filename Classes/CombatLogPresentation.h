#pragma once
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

// Presentation events only. Nothing here reads or advances a combat model.
namespace CombatLog {
enum Kind { Damage, Absorbed, Healing, ShieldRestored, Status, Defeated, Arrived, StrengthUp, EnergyUp };
struct Entry {
 Kind kind;int target,detail;long long amount;unsigned long long group;
 float age=0,slot=-.8f;int hits=1;
};
struct Feed {
 enum { VisibleRows=4,Capacity=24 };
 std::vector<Entry> entries;
 static bool numeric(Kind kind){return kind<=ShieldRestored||kind==StrengthUp||kind==EnergyUp;}
 void clear(){entries.clear();}
 void push(Kind kind,int target,long long amount,unsigned long long group=0,int detail=-1){
  if(numeric(kind)&&(amount<0||(amount==0&&(kind==Damage||kind==Absorbed))))return;
  if(group)for(auto& e:entries)if(e.group==group&&e.kind==kind&&e.target==target&&e.detail==detail){
   if(numeric(kind))e.amount=std::min(e.amount,std::numeric_limits<long long>::max()-amount)+amount;
   ++e.hits;e.age=0;return;
  }
  if(entries.size()>=Capacity)entries.erase(entries.begin());
  entries.push_back({kind,target,detail,std::max(0LL,amount),group});
 }
 void advance(float seconds){
  const float dt=std::max(0.f,seconds),follow=1.f-std::exp(-dt*14.f);
  for(int i=0;i<(int)entries.size();++i){auto& e=entries[i];e.age+=dt;
   e.slot+=((float)(entries.size()-1-i)-e.slot)*follow;
  }
  entries.erase(std::remove_if(entries.begin(),entries.end(),[](const Entry& e){return e.age>=8.f;}),entries.end());
 }
 static float opacity(const Entry& e){
  const float arrival=std::max(0.f,std::min(1.f,(e.slot+.8f)/.8f));
  const float edge=std::max(0.f,std::min(1.f,(float)VisibleRows-e.slot));
  return arrival*edge*std::max(0.f,std::min(1.f,(8.f-e.age)/2.f));
 }
};
}
