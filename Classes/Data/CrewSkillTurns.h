#pragma once
// Generated from content/crew-skill-turns.tsv by tools/crew/build_skill_turns.py.
namespace CrewSkillTurns {
static const unsigned char Intervals[64]={2,2,2,3,2,1,2,2,2,2,2,2,3,3,2,2,2,2,2,2,2,3,2,2,3,3,2,2,2,2,2,3,2,2,2,2,2,3,2,3,2,2,2,3,2,2,2,3,2,3,3,3,2,2,3,3,2,3,2,3,2,3,3,3};
static const unsigned char PotencyPct[64]={50,67,67,100,50,50,67,67,50,67,50,67,75,100,67,67,50,67,67,67,67,100,50,67,100,100,50,50,67,67,67,100,67,67,50,50,67,100,67,60,67,67,50,60,50,50,67,60,67,75,75,100,50,67,50,60,50,60,50,60,50,50,50,50};
inline int interval(int crew){return crew>=0&&crew<64?Intervals[crew]:0;}
inline long long scale(int crew,long long value){return crew>=0&&crew<64?value*PotencyPct[crew]/100:value;}
}
