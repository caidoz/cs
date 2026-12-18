#pragma once
#include "BattleStatusView.h"
#include "MergeRouletteModel.h"
namespace MergeStatusView {
inline int dotIcon(int kind){return kind==1?BattleStatusView::Burning:kind==2?BattleStatusView::Poisoned:kind==3?BattleStatusView::Bleeding:BattleStatusView::OngoingDamage;}
inline BattleStatusView::List enemy(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,int delivered){
 using namespace MergeRoulette;using namespace BattleStatusView;
 List list;if(run.monsterHealth()<=0||run.enemyHp<=0)return list;
 if(run.tactical()){const int kinds[5]={Chilled,Blind,Poisoned,Stunned,Cursed};for(int i=0;i<5;++i)add(list,kinds[i],run.enemyDebuff[i]);}
 if(run.dot>0&&run.dotTurns>0&&run.dotTarget<=0)add(list,dotIcon(run.dotKind),run.dotTurns);
 bool exposed=false;
 if(run.attacking)for(int i=0;i<=delivered&&i<(int)run.shots.size();++i){
  const auto& shot=run.shots[i];const auto& b=shot.block;
  if(!shot.skillActive||b.family<0||b.family>=Roles||b.crew<0||b.crew>=64)continue;
  const auto trait=stats.crew[b.crew].trait;
  if(trait==Expose)exposed=true;
  if(trait==Chill)add(list,Delayed,1);
  if(shot.dotApplied&&shot.dot>0&&run.effects.dotTarget<=0)add(list,dotIcon(shot.dotKind),shot.dotTurns);
 }
 if(exposed)add(list,Exposed,1);
 if(run.skipTurns>0)add(list,Delayed,run.skipTurns);
 return list;
}
inline BattleStatusView::List self(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,int delivered){
 using namespace MergeRoulette;using namespace BattleStatusView;List list;
 if(run.tactical()&&!run.heroDown()){
  const int kinds[5]={Chilled,Blind,Poisoned,Stunned,Cursed};
  for(int i=0;i<5;++i)add(list,kinds[i],run.heroDebuff[i]);
 }
 if(!run.attacking||run.heroDown())return list;
 int empowered=1;
 for(int i=0;i<=delivered&&i<(int)run.shots.size();++i){const auto& shot=run.shots[i];const auto& b=shot.block;
  if(!shot.skillActive)continue;
  if(b.family==Sword||(b.family>=0&&b.family<Roles))empowered=1;
  if(b.family>=0&&b.family<Roles&&b.crew>=0&&b.crew<64&&stats.crew[b.crew].trait==Inspire)empowered=MergeBoard::InspireMul(b.level);
 }
 if(empowered>1)add(list,Empowered,1);
 if(run.effects.half)add(list,Guarded,1);
 return list;
}
}
