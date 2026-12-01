#pragma once
// 합성 룰렛 전투판 튜토리얼의 순수 상태기(docs/기획_튜토리얼_합성.md).
// 몬스터 두 마리: 출정 → 룰렛 → 반격 관찰 → 끌어서 합성 → 공격 → 번개 관찰 → 대포 → 목표 관찰 → 끝.
// 옛 사건 이름(Entered·Placed·Setup·ShopOpened·Bought·Next)은 호출하는 자리가 남아 있어 값만 둔다 - 어디로도 가지 않는다.
namespace CastleTutorial {
enum Step { Welcome, Depart, Spin, Counter, Merge, Attack, Energy, Cannon, Goal, Done };
enum Event { Next, Entered, Placed, Setup, Started, ShopOpened, Bought, Spun, Merged, Attacked, Observed, CannonFired };
enum { Version=5, StepCount=Done-Depart };   //v5: returning players also complete actual battle actions.
inline int Clamp(int step){return step<0?-1:step>Done?Done:step;}
inline bool Observing(int step,bool recap=false){(void)recap;return step==Counter||step==Energy||step==Goal;}
inline bool Skippable(int step,bool repeat=false){return step>=(repeat?Spin:Attack)&&step<Done;}
inline int Advance(int step,Event event,bool recap=false){
 (void)recap; // Completion history never substitutes reading for an action.
 if((step==Welcome&&event==Next)||(step==Depart&&event==Started)||
    (step==Spin&&event==Spun)||(step==Counter&&event==Observed)||
    (step==Merge&&event==Merged)||(step==Attack&&event==Attacked)||
    (step==Energy&&event==Observed)||(step==Cannon&&event==CannonFired)||
    (step==Goal&&event==Observed))return step+1;
 return step;
}
//옛 저장(형식 1)의 단계를 옮긴다. 옛 끝(12)은 끝이고, 도중이던 것은 출정부터 다시 한다.
inline int FromVersion1(int step){return step<0?-1:step>=12?(int)Done:step>Depart?(int)Depart:step;}
// 로비 힌트(튜토리얼 뒤 처음 쓸 수 있게 된 순간 한 번).
//HintRaid · HintSiege 는 보스 습격·공성전에 처음 들어갔을 때의 안내를 본 표시다(ModeGuide.inc).
enum Hint { HintVault=1, HintExpedition=2, HintEquip=4, HintCastle=8, HintStartEvent=16, HintRaid=32, HintSiege=64, HintSebastianRecap=128 };
inline int UpgradeStep(int version,int step,int hints=0){
 if(version<2)step=FromVersion1(step);
 if(version<Version&&(hints&HintSebastianRecap)&&step>Depart)return Depart;
 return version<Version&&step>=Done?(int)Depart:Clamp(step);
}
inline int UpgradeHints(int version,int step,int hints){
 if(version<2)step=FromVersion1(step);
 return (hints|(version<Version&&step>=Done?HintSebastianRecap:0))&255;
}
}
