#pragma once
#include "BattleStatusView.h"
#include "MergeRouletteModel.h"
namespace MergeStatusView {
inline BattleStatusView::List enemy(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,int delivered){
 using namespace MergeRoulette;using namespace BattleStatusView;
 List list;if(run.monsterHealth()<=0)return list;
 if(run.tactical()){const int kinds[5]={Chilled,Blind,Poisoned,Stunned,Cursed};for(int i=0;i<5;++i)add(list,kinds[i],run.enemyDebuff[i]);if(run.enemyHp<=0)return List();return list;}
 bool typedDot=false;int exposed=0;
 if(run.attacking)for(int i=0;i<=(int)delivered&&i<(int)run.shots.size();++i){
  const auto& shot=run.shots[i];const auto& b=shot.block;
  if(b.family<0||b.family>=Roles||b.crew<0||b.crew>=64)continue;
  const auto trait=stats.crew[b.crew].trait;
  if(trait==Expose)exposed+=MergeBoard::ExposePct(b.level);
  if(trait==Chill)add(list,b.crew==12?Delayed:Chilled,run.strategyBoss()?1:std::max(1,MergeBoard::ChillSkipTurns(b.level)));
  if(trait==Burn&&shot.dot>0){
   const auto action=AllyBalance::Profiles[b.crew].action;
   const int kind=action==AllyBalance::Action::Poison?Poisoned:action==AllyBalance::Action::Bleed?Bleeding:Burning;
   add(list,kind,std::max(1,shot.dotTurns));typedDot=true;
  }
 }
 if(exposed>0)add(list,Exposed,exposed,Percent);
 if(!typedDot&&run.dot>0&&run.dotTurns>0)add(list,OngoingDamage,run.dotTurns);
 if(run.skipTurns>0)add(list,Delayed,run.skipTurns);
 return list;
}
inline BattleStatusView::List self(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,int delivered){
 using namespace MergeRoulette;BattleStatusView::List list;
 if(run.tactical()&&!run.heroDown()){
  const int kinds[5]={BattleStatusView::Chilled,BattleStatusView::Blind,BattleStatusView::Poisoned,BattleStatusView::Stunned,BattleStatusView::Cursed};
  for(int i=0;i<5;++i)BattleStatusView::add(list,kinds[i],run.heroDebuff[i]);
 }
 if(!run.attacking||run.heroDown())return list;
 Effects effects;
 for(int i=0;i<=delivered&&i<(int)run.shots.size();++i)if(run.shots[i].block.family>=0)run.evaluate(run.shots[i].block,stats,effects);
 if(effects.inspire>1)BattleStatusView::add(list,BattleStatusView::Empowered,effects.inspire,BattleStatusView::Stacks);
 return list;
}
}
