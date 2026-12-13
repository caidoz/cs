#include "../../Classes/HeroFragmentPacing.h"
#include "../../Classes/AttendanceCalendar.h"
#include "../../Classes/HeroRegionFragmentLedger.h"
#include "../../Classes/GrowthJourney.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
struct Arrival {int first=0,second=0;};
Arrival simulate(int start,int clears,const std::vector<int>& order){
 int fragments[2]={};Arrival result;
 for(int day=1;day<=180&&!result.second;++day){
  const int attendanceDay=(day-1)%30+1;
  for(int source:order)for(int n=0;n<(source==1?clears:1);++n){
   const int hero=HeroFragmentPacing::target(fragments[0],fragments[1]);if(hero<0)break;
   const int quantity=source==0?HeroFragmentPacing::dailyChest(hero):source==1?HeroFragmentPacing::regionClear(hero):AttendanceCalendar::reward(attendanceDay,30).heroFragments;
   fragments[hero-1]+=quantity;
   if(fragments[0]>=100&&!result.first)result.first=day;
   if(fragments[1]>=100&&!result.second)result.second=day;
  }
 }
 return result;
}
int main(){
 using namespace HeroFragmentPacing;
 assert(target(99,0)==1&&target(100,0)==2&&target(137,137)==-1&&target(0,137)==1);
 assert(dailyChest(-1)==0&&regionClear(-1)==0);
 GrowthJourney::State journey;GrowthJourney::initialize(journey);journey.activeDays=100000;
 assert(!GrowthJourney::claimable(journey,GrowthJourney::Gunner)&&!GrowthJourney::claimable(journey,GrowthJourney::Hunter));
 journey.claims=31;assert(GrowthJourney::valid(journey)); // Preserve historical receipts.
 std::vector<int> first,second;int scenarios=0;
 // Four years cover leap February, all month lengths and all source orders.
 for(int start=1;start<=1461;++start){std::vector<int> order={0,1,2};do{
  const auto a=simulate(start,1,order);assert(a.first>=9&&a.first<=11&&a.second>=28&&a.second<=33);
  const auto fast=simulate(start,3,order),slow=simulate(start,0,order);
  assert(fast.first<a.first&&fast.second<a.second&&slow.first>a.first&&slow.second>a.second);
  first.push_back(a.first);second.push_back(a.second);++scenarios;
 }while(std::next_permutation(order.begin(),order.end()));}
 std::sort(first.begin(),first.end());std::sort(second.begin(),second.end());
 // A fresh sequential track starts at claim 1 regardless of calendar date.
 // Preserve the authored rewards; 10/30 remain approximate budget targets.
 assert(first[first.size()/2]>=FirstTargetDays-1&&first[first.size()/2]<=FirstTargetDays+1&&second[second.size()/2]==SecondTargetDays);
 std::ofstream json("output/hero-fragment-pacing/model.json");json<<"{\"status\":\"passed\",\"cohorts\":"<<scenarios<<",\"first\":["<<first.front()<<','<<first[first.size()/2]<<','<<first.back()<<"],\"second\":["<<second.front()<<','<<second[second.size()/2]<<','<<second.back()<<"],\"daily_chest\":[6,2],\"region_clear\":[3,2],\"region_daily_limit\":3,\"assumption\":\"One free chest, one real 15-encounter region clear and calendar attendance per play day; budget model, not observed player retention. No date-based grants.\"}";
 std::printf("PASS %d calendar/source-order cohorts: first %d/%d/%d days, second %d/%d/%d; faster and slower play change unlock dates; no hero date claims\n",scenarios,first.front(),first[first.size()/2],first.back(),second.front(),second[second.size()/2],second.back());
}
