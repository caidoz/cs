#pragma once
// 합성 룰렛 전투판 튜토리얼의 순수 상태기(docs/기획_튜토리얼_합성.md).
// Learn formation/cannon actions, then defeat the third encounter's tree boss.
// 옛 사건 이름(Entered·Placed·Setup·ShopOpened·Bought·Next)은 호출하는 자리가 남아 있어 값만 둔다 - 어디로도 가지 않는다.
namespace CastleTutorial {
enum Step { Welcome, Depart, Spin, Counter, Merge, Attack, Energy, Cannon, CrewSupply, CrewMerge, CrewSkill, Goal, Done };
enum Event { Next, Entered, Placed, Setup, Started, ShopOpened, Bought, Spun, Merged, Attacked, Observed, CannonFired, RewardClaimed, CrewSkillUsed };
enum { Version=12, StepCount=3 };
inline int Lesson(int step){return step==Spin||step==Merge?1:step==Attack?2:step==Cannon?3:0;}
inline int CompactStep(int step){return step==Counter?Merge:step==Energy?Cannon:step==CrewMerge?CrewSkill:step;}
inline bool GuidedStep(int step){return step==Depart||Lesson(step)>0||step==CrewSupply||step==CrewSkill;}
enum { CompletionWave=2 }; // Zero-based third encounter; never a region-clear receipt.
inline bool CompletionKill(int step,int wave,bool skillUsed=false){return wave>=CompletionWave&&(step==Goal||(step==CrewSkill&&skillUsed));} // Honor older in-progress lessons already beyond encounter three.
// A real defeated encounter advances the explanation even when a different action was chosen.
inline int AfterEncounter(int step,int wave){
 if(step<Spin||step>=Done)return step;
 if(wave>=CompletionWave)return Goal;
 if(wave==1)return CrewSupply;
 if(wave==0&&step<Cannon)return Cannon;
 return step;
}
inline int Clamp(int step){return step<0?-1:step>Done?Done:step;}
inline bool Observing(int step,bool recap=false){(void)step;(void)recap;return false;}
inline bool Skippable(int step,bool repeat=false){return repeat&&step>=Spin&&step<Done;}
inline int Advance(int step,Event event,bool recap=false){
 (void)recap; // Completion history never substitutes reading for an action.
 if(step==Spin&&event==Spun)return Merge;
 if(step==Merge&&event==Merged)return Attack;
 if(step==Attack&&event==Attacked)return Cannon;
 if(step==Goal&&event==RewardClaimed)return Done;
 if(step==CrewSupply&&event==Spun)return CrewMerge;
 if(step==CrewMerge&&event==Merged)return CrewSkill;
 if(step==CrewSkill&&event==CrewSkillUsed)return Goal;
 if(step==Cannon&&event==CannonFired)return Goal;
 if((step==Welcome&&event==Next)||(step==Depart&&event==Started)||
    (step==Spin&&event==Spun)||(step==Counter&&event==Observed)||
    (step==Merge&&event==Merged)||
    (step==Energy&&event==Observed))return step+1;
 return step;
}
//옛 저장(형식 1)의 단계를 옮긴다. 옛 끝(12)은 끝이고, 도중이던 것은 출정부터 다시 한다.
inline int FromVersion1(int step){return step<0?-1:step>=12?(int)Done:step>Depart?(int)Depart:step;}
// 로비 힌트(튜토리얼 뒤 처음 쓸 수 있게 된 순간 한 번).
//HintRaid · HintSiege 는 보스 습격·공성전에 처음 들어갔을 때의 안내를 본 표시다(ModeGuide.inc).
enum Hint { HintVault=1, HintExpedition=2, HintEquip=4, HintCastle=8, HintStartEvent=16, HintRaid=32, HintSiege=64, HintSebastianRecap=128, HintCrewReward=1<<19, HintCrewMenu=1<<20, HintCrewSkill=1<<21 };
inline int UpgradeStep(int version,int step,int hints=0){
 if(version<2)step=FromVersion1(step);
 if(version<8&&step>=8)step=step>=9?Done:Goal; // Preserve completed guides and committed legacy chests.
 if(version<5&&(hints&HintSebastianRecap)&&step>Depart)return Depart;
 if(version<5&&step>=Done)return Depart;
 if(version<6&&step>=Energy&&step<Done)return Attack;
 // Version 6 Goal may own an already committed terminal chest. Honor it;
 // completed lessons and existing reward receipts never restart or regrant.
 if(version<12&&step>=CrewSupply&&step<=CrewSkill)step=Goal;
 return CompactStep(Clamp(step));
}
inline int UpgradeHints(int version,int step,int hints){
 if(version<2)step=FromVersion1(step);
 if(version<8&&step>=8)step=step>=9?Done:Goal;
 return (hints|(version<5&&step>=Done?HintSebastianRecap:0))&4194303;
}
}
