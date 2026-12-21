#pragma once
#include <algorithm>
#include <cstdint>
namespace GrowthJourney {
constexpr int Version=1,Fields=12,JournalSize=4096;
enum Mode { GearDungeon, CrewDungeon, CastleShooter, Modes };
enum Milestone { Grid20,Gunner,Grid24,Grid28,Hunter,Milestones };
struct State {
 std::int32_t version=0,activeDays=0,lastActiveDay=0,claims=0;
 std::int32_t rewardDay[3]={},bestTier[3]={},reserved[2]={};
};
static_assert(sizeof(State)==48,"Journey transport uses twelve fixed integer fields");
inline int milestoneDay(int n){const int days[]={7,10,14,28,30};return n>=0&&n<Milestones?days[n]:0;}
inline int gems(int n){return n==Grid20?3000:n==Grid24?8000:n==Grid28?15000:0;}
inline int hero(int n){return n==Gunner?1:n==Hunter?2:-1;}
inline int modeDay(int n){const int days[]={3,5,18};return n>=0&&n<Modes?days[n]:0;}
inline void initialize(State& s){if(s.version!=Version)s=State();s.version=Version;}
inline bool active(State& s,int day){
 initialize(s);if(day<=0||day<=s.lastActiveDay)return false;
 s.lastActiveDay=day;s.activeDays=std::min(100000,s.activeDays+1);return true;
}
inline bool unlocked(const State& s,int mode){return mode>=0&&mode<Modes&&s.activeDays>=modeDay(mode);}
// Hero slots remain stable for old receipts, but are read-only acquisition goals.
inline bool claimable(const State& s,int n){return n>=0&&n<Milestones&&gems(n)>0&&s.activeDays>=milestoneDay(n)&&!(s.claims&(1<<n));}
inline bool valid(const State& s){
 if(s.version!=Version||s.activeDays<0||s.activeDays>100000||s.lastActiveDay<0||s.claims<0||s.claims>31)return false;
 for(int m=0;m<Modes;++m)if(s.rewardDay[m]<0||s.bestTier[m]<0||s.bestTier[m]>5)return false;
 return true;
}
inline int tier(const State& s,int mode){return std::min(5,std::max(0,(s.activeDays-modeDay(mode))/7));}
inline long long rewardGold(int mode,int tier){return (mode+1)*500LL*(tier+1);}
}
void GrowthJourneyRecordActivity();
void GrowthJourneyOpen();
bool GrowthJourneyHasClaimable();
void GrowthJourneyDrawLobby();
bool GrowthJourneyDraw();
bool GrowthJourneyTouch(int phase,int id,float x,float y);
bool GrowthJourneyBack();
bool GrowthJourneyKeyboard(int code,bool down);
void GrowthJourneySuspend();
bool GrowthJourneyCombatRunning();

bool GrowthJourneyIsOpen();
bool GrowthJourneyModeVisible(int mode);
