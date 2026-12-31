#include "../../Classes/CastleTutorialModel.h"
#include "../../Classes/RailStoryModel.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace CastleTutorial;
 static_assert(StepCount==3,"Only three visible lesson groups");
 assert(Advance(Depart,Started)==Spin);
 assert(Advance(Spin,Spun)==Merge&&Lesson(Spin)==1&&Lesson(Merge)==1);
 assert(Advance(Merge,Merged)==Attack&&Lesson(Attack)==2);
 assert(Advance(Attack,Attacked)==Cannon&&Lesson(Cannon)==3);
 assert(Advance(Cannon,CannonFired)==Goal&&Lesson(Goal)==0);
 assert(Advance(Goal,RewardClaimed)==Done);
 for(int step=Welcome;step<=Done;++step){
  assert(Lesson(step)==0||step==Spin||step==Merge||step==Attack||step==Cannon);
  assert(!Observing(step));
  assert(UpgradeStep(Version,step)==CompactStep(step));
  const int legacy=step>=CrewSupply&&step<=CrewSkill?Goal:CompactStep(step);
  assert(UpgradeStep(10,step)==legacy);
  assert(UpgradeStep(9,step)==legacy);
 }
 assert(UpgradeStep(10,Counter)==Merge&&UpgradeStep(10,Energy)==Cannon);
 for(int step=CrewSupply;step<=CrewSkill;++step)assert(UpgradeStep(10,step)==Goal);
 for(int version=6;version<=7;++version){assert(UpgradeStep(version,8)==Goal);assert(UpgradeStep(version,9)==Done);}
 assert(UpgradeStep(8,CrewSkill)==Goal&&UpgradeStep(1,12)==Depart);
 const int hints=HintCrewReward|HintCrewMenu|HintCrewSkill|HintRaid;
 assert(UpgradeHints(Version,Done,hints)==hints);
 for(int step=Spin;step<Done;++step){
  assert(AfterEncounter(step,0)==(step<Cannon?Cannon:step));
  assert(AfterEncounter(step,1)==CrewSupply&&AfterEncounter(step,2)==Goal);
  assert(CompletionKill(AfterEncounter(step,2),2));
 }
 assert(!CompletionKill(Goal,1)&&CompletionKill(Goal,2));
 assert(AfterEncounter(Done,2)==Done&&UpgradeStep(10,Done)==Done);
 assert(GuidedStep(Depart)&&GuidedStep(CrewSupply)&&GuidedStep(CrewSkill)&&!GuidedStep(Goal));
 assert(UpgradeStep(Version,CrewSupply)==CrewSupply&&UpgradeStep(Version,CrewSkill)==CrewSkill);
 assert(CompactStep(Advance(CrewSupply,Spun))==CrewSkill);
 assert(Advance(CrewSkill,CrewSkillUsed)==Goal);
 for(int s=RailStoryModel::Legacy;s<=RailStoryModel::Complete;++s)
  assert(RailStoryModel::extraLesson(s)==(s>=RailStoryModel::AfterBattle&&s<RailStoryModel::Complete));
 puts("PASS three visible lesson groups, combined supply/merge, free-choice defeat milestones, silent legacy crew continuation, earned boss completion and save migration");
}
