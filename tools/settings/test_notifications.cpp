#include "../../Classes/GameNotifications.h"
#include <cassert>
#include <limits>
#include <cstdio>
int main(){
 using namespace GameNotifications;Input v;v.enabled=true;v.now=1000;v.energy=3;v.cap=10;v.energyStamp=980;v.amount=2;v.interval=60;
 auto p=plan(v);assert(p.size()==1&&p[0].tag==501&&p[0].seconds==220);
 v.construction=true;v.until=1100;p=plan(v);assert(p.size()==2&&p[1].tag==502&&p[1].seconds==100);
 v.off=1<<Energy;p=plan(v);assert(p.size()==1&&p[0].tag==502);
 v.off|=1<<Construction;assert(plan(v).empty());v.off=0;
 v.enabled=false;assert(plan(v).empty());v.enabled=true;
 v.energy=11;p=plan(v);assert(p.size()==1&&p[0].tag==502); // Reward overflow is never truncated.
 v.energy=3;v.committed=true;assert(plan(v).size()==1);v.committed=false;
 v.until=v.now;assert(plan(v).size()==1);v.until=v.now+604801;assert(plan(v).size()==1);
 v.construction=false;v.energyStamp=v.now+1;p=plan(v);assert(p[0].seconds==240);
 v.energyStamp=0;assert(plan(v)[0].seconds==240);
 v.energyStamp=1;assert(plan(v).empty()); // Already recovered, no stale reminder.
 v.now=std::numeric_limits<long long>::max();v.energyStamp=v.now-20;assert(plan(v)[0].seconds==220);
 v.interval=std::numeric_limits<int>::max();assert(plan(v).empty());
 v.interval=60;v.now=1000;v.energyStamp=980;v.repairUntil=1180;
 p=plan(v);assert(p.size()==2&&p[1].tag==RepairTag&&p[1].seconds==180);
 v.off=1<<Construction;assert(plan(v).size()==1);v.off=0;
 v.repairUntil=-1180;assert(plan(v).size()==1); // Settled repair receipt.
 v.repairUntil=1000;assert(plan(v).size()==1);
 v.repairUntil=605801;assert(plan(v).size()==1);
 v.repairUntil=1180;v.construction=true;v.until=1100;
 p=plan(v);assert(p.size()==3&&p[0].tag!=p[1].tag&&p[1].tag!=p[2].tag);
 v.now=0;assert(plan(v).empty());puts("PASS notification policy: independent tags, opt-out, overflow energy, real deadlines, clock bounds");
}
