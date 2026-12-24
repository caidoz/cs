#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
namespace SkillContactPresentation {
// Spread integer rounding across the whole skill; preserve the exact total.
inline long long share(long long total,int index,int count){
 if(count<=0)return 0;
 const long long remainder=total%count;
 return total/count+remainder*(index+1)/count-remainder*index/count;
}
struct Timeline {
 int begin,first,last,end,windup,hits,recovery;
 Timeline(int start,int finish,const std::vector<int>& contacts):begin(start),first(contacts.empty()?finish:contacts.front()),last(contacts.empty()?finish:contacts.back()),end(finish){
  windup=std::max(first-begin,contacts.empty()?0:24);
  int distinct=0;for(size_t i=1;i<contacts.size();++i)if(contacts[i]>contacts[i-1])++distinct;
  const int cadence=distinct>24?2:4;
  hits=std::max(last-first,distinct?std::max(60,distinct*cadence):0);
  recovery=std::max(end-last,contacts.empty()?0:24);
 }
 static int part(int value,int length,int duration){return length<=0?0:(int)std::ceil(value*(double)duration/length);}
 int frame(int value)const{
  if(value<=begin)return value;
  if(value<=first)return begin+part(value-begin,first-begin,windup);
  if(value<=last)return begin+windup+part(value-first,last-first,hits);
  return begin+windup+hits+part(value-last,end-last,recovery);
 }
};
}
