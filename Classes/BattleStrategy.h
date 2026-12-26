#pragma once
#include <algorithm>
#include "Config/BalanceGenerated.h"
#include "Data/AllyBalanceData.h"
#include "Data/MergeTreeData.h"
// Shared encounter identities. Values are percentages of the existing regional
// budget; no player stats enter boss selection or health calibration.
namespace BattleStrategy {
enum Kind { Heavy, Attrition, Window, Armored, Summoner, Flurry, Colossus, Bulwark, Carapace, Adaptive, Count };
struct Boss { const char* name; const char* hint; int health, attack, armor, regen; };
inline const Boss& boss(int kind){
 static const Boss rows[Count]={
  {u8"중격",u8"다음 강타에 방어 확보 · 철벽/균형",100,100,0,0},
  {u8"소모",u8"회복과 방어 유지 · 회복/포격",100,90,0,0},
  {u8"노출",u8"3행동마다 노출 · 검/표식 집중",95,100,0,0},
  {u8"중장갑",u8"표식으로 장갑 완화 · 표식/지속",100,90,22,0},
  {u8"소환",u8"3행동마다 증원 · 광역/포격",90,90,0,0},
  {u8"연격",u8"연격 전에 제어 · 빙결/철벽",95,105,0,0},
  {u8"거체",u8"누적 피해 유지 · 지속/검 집중",115,85,0,0},
  {u8"방벽",u8"포격은 방벽에 유리 · 공병/표식",100,90,18,0},
  {u8"갑각",u8"작은 연속 타격 유리 · 군단/광역",95,90,0,0},
  {u8"복합",u8"강타와 노출 교대 · 균형/제어",100,100,8,0}
 };return rows[std::max(0,std::min(Count-1,kind))];
}
inline int kind(int route){return std::max(0,route)%Count;}
inline int attackPct(int k,int turn){
 int p=boss(k).attack;
 if(k==Heavy||k==Adaptive)p=p*(turn%3==2?150:75)/100;
 if(k==Flurry)p=p*(turn%3==2?125:85)/100;
 return p;
}
inline int incomingPct(int k,int turn,bool cannon,bool dot,int expose){
 if(dot)return 100;
 int armor=boss(k).armor;
 if(cannon&&(k==Bulwark||k==Armored))armor/=3;
 armor=std::max(0,armor-std::min(armor,expose));
 int p=100-armor;
 if((k==Window||k==Adaptive)&&turn%3==2)p=p*130/100;
 return p;
}
inline bool cleanser(int crew){return crew>=0&&crew<64&&AllyBalance::Profiles[crew].action==AllyBalance::Action::Cleanse;}
inline bool healer(int crew){if(crew<0||crew>=64)return false;const auto a=AllyBalance::Profiles[crew].action;return a==AllyBalance::Action::Heal||a==AllyBalance::Action::Repair||a==AllyBalance::Action::PrototypeCleric;}
inline bool shielder(int crew){if(crew<0||crew>=64)return false;const auto a=AllyBalance::Profiles[crew].action;return a==AllyBalance::Action::Shield||a==AllyBalance::Action::Fortify;}
inline bool engineer(int crew){return crew>=0&&crew<64&&AllyBalance::Profiles[crew].action==AllyBalance::Action::PrototypeSmith;}
// Native equipment index: weapon 0, armor 1, gloves 4.
inline int linkedEquipment(int crew){return healer(crew)||shielder(crew)||cleanser(crew)||engineer(crew)?1:0;}
inline bool dotCrew(int c){if(c<0||c>=64)return false;const auto a=AllyBalance::Profiles[c].action;return a==AllyBalance::Action::Burn||a==AllyBalance::Action::Poison||a==AllyBalance::Action::Bleed;}
inline bool areaCrew(int c){return c>=0&&c<64&&!healer(c)&&!shielder(c)&&!engineer(c)&&(AllyBalance::Profiles[c].action==AllyBalance::Action::Volley||MergeTrees::Trait(c)==3);}
inline const char* raidHint(int k){return k==Window?u8"36초 주기 노출 · 집중 공격":k==Summoner?u8"36초마다 추가 증원 · 광역/포격":boss(k).hint;}
inline int healPct(int star){return 1+std::max(1,std::min(6,star));}
inline int engineeringPct(int star){return std::min(STRAT_CANNON_CAP_PCT,STRAT_CANNON_STAR_PCT*std::max(1,std::min(6,star)));}
inline const char* buildName(int i){static const char* names[]={u8"철벽 유지",u8"회복 지구전",u8"검 집중",u8"표식 집중",u8"광역 정리",u8"빙결 제어",u8"지속 피해",u8"공병 포격",u8"동료 군단",u8"균형 전환"};return names[std::max(0,std::min(9,i))];}
}
