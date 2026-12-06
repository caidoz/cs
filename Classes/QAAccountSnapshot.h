#pragma once
#include <algorithm>
#include <string>
#include <vector>
// Semantic account comparison: slot compaction and unused option bytes are not assets.
inline std::string QAAccountSnapshot(){
 std::string value=std::to_string(robin.gold)+","+std::to_string(robin.coin)+","+std::to_string(robin.heart)+","+std::to_string(robin.hammer);
 for(int v:robin.progression)value+=","+std::to_string(v);
 for(int v:robin.progressionOwned)value+=","+std::to_string(v);
 for(int v:robin.dailySupplyClaimDay)value+=","+std::to_string(v);
 for(int v:robin.heroFragments)value+=","+std::to_string(v);
 std::vector<std::string> items;
 for(int n=0;n<GetMaxInven();++n){const auto& it=robin.inven[n];if(it.type==EMPTY)continue;
  std::string item=std::to_string(it.type)+","+std::to_string(it.detail)+","+std::to_string(it.lv)+","+std::to_string(it.grade)+","+std::to_string(it.count)+","+std::to_string(it.id)+","+std::to_string(it.cooldown)+","+std::to_string(it.locked?1:0);
  for(int j=0;j<12;++j)if(it.option[j][0]!=EMPTYINT)item+=",o"+std::to_string(j)+":"+std::to_string(it.option[j][0])+":"+std::to_string(it.option[j][1]);
  for(int j=0;j<MAXSOCKET;++j)if(it.socket[j]!=EMPTYINT)item+=",s"+std::to_string(j)+":"+std::to_string(it.socket[j]);
  items.push_back(item);
 }
 std::sort(items.begin(),items.end());for(const auto& item:items)value+=";"+item;
 return value;
}
