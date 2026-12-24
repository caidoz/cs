#include "../../Classes/CastleTutorialModel.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>
int main(){
 using namespace CastleTutorial;
 const Event opening[]={Next,Started,Spun,Observed,Merged,Attacked,Observed,CannonFired};
 const int steps[]={Welcome,Depart,Spin,Counter,Merge,Attack,Energy,Cannon,CrewSupply};
 int step=Welcome;
 for(int i=0;i<8;++i){
  assert(step==steps[i]);
  for(int event=Next;event<=CrewSkillUsed;++event)
   if(event!=opening[i])assert(Advance(step,(Event)event)==step);
  step=Advance(step,opening[i]);assert(step==steps[i+1]);
 }
 assert(Advance(Cannon,CannonFired)==CrewSupply);
 assert(Advance(CrewSupply,Spun)==CrewMerge); // Runtime skips the optional merge for the first boss.
 assert(Advance(CrewMerge,Merged)==CrewSkill);
 assert(Advance(CrewSkill,Attacked)==CrewSkill);
 assert(Advance(CrewSkill,CrewSkillUsed)==Goal);
 assert(Advance(Goal,RewardClaimed)==Done);
 assert(StepCount==11);
 for(int wave=0;wave<15;++wave){
  assert(CompletionKill(Goal,wave)==(wave>=2));
  assert(!CompletionKill(Cannon,wave)&&!CompletionKill(CrewSkill,wave));
  assert(CompletionKill(CrewSkill,wave,true)==(wave>=2));
 }
 assert(!Skippable(CrewSupply)&&!Skippable(CrewSkill));
 for(int version:{6,7}){
  assert(UpgradeStep(version,9)==Done); // Previous completed step remains completed.
  assert(UpgradeStep(version,8)==Goal); // Already committed terminal chest remains valid.
  for(int old=0;old<8;++old)assert(UpgradeStep(version,old)==old);
 }
 for(int current=Welcome;current<=Done;++current){
  assert(UpgradeStep(9,current)==current);
  assert(UpgradeStep(8,current)==(current>=CrewSupply&&current<=CrewSkill?Goal:current));
 }
 assert(UpgradeStep(1,12)==Depart&&UpgradeStep(1,5)==Depart);
 assert(UpgradeStep(4,9)==Depart&&UpgradeHints(4,9,HintRaid)==(HintRaid|HintSebastianRecap));
 const int stagedHints=HintCrewReward|HintCrewMenu|HintCrewSkill|HintRaid;
 const int wire=(stagedHints&255)|(((stagedHints>>8)&255)<<8)|(((stagedHints>>16)&63)<<16);
 assert(UpgradeHints(Version,Done,wire)==stagedHints);
 assert(!Observing(CrewSkill)&&Advance(CrewSkill,Attacked)==CrewSkill);
 assert(CompletionWave==2);
 puts("PASS real-action lesson starts unchanged, third-enemy completion, older advanced lessons, skill-contact gate and version 6/7/8 save migration");
}
