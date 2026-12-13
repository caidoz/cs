#pragma once
// Acquisition targets, never date-based unlocks or missing-fragment top-ups.
// Budget: daily free chest + one 15-encounter regional clear per play day,
// with the repeating 30-claim attendance track. Faster/slower play changes the dates.
namespace HeroFragmentPacing {
constexpr int Required=100,FirstTargetDays=10,SecondTargetDays=30;
inline int target(int gunner,int hunter){return gunner<Required?1:hunter<Required?2:-1;}
inline int dailyChest(int hero){return hero==0||hero==1?6:hero==2?2:0;}
inline int regionClear(int hero){return hero==0||hero==1?3:hero==2?2:0;}
}
