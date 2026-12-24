#pragma once
#include "MergeRouletteModel.h"

// Read-only lessons use the same ordered forecast as real combat, never grant a card.
namespace CrewStrategyTutorial {
enum Lesson { InspireLesson, HealLesson, ShieldLesson, ExposeLesson, StrikeLesson, VolleyLesson,
 ChillLesson, BurnLesson, CannonLesson, SummonLesson, HeroLesson, Count };
constexpr int LessonMask=(1<<Count)-1;
constexpr int SaveMask=255|(LessonMask<<8);
inline const char* key(int lesson){
 static const char* keys[]={"inspire","heal","shield","expose","strike","volley","chill","burn","cannon","summon","hero"};
 return lesson>=0&&lesson<Count?keys[lesson]:"";
}
inline const char* title(int lesson){
 static const char* titles[]={u8"고무와 공격 순서",u8"체력 회복",u8"보호막 보충",u8"표식과 집중 공격",u8"동료의 직접 공격",u8"연타와 증원 정리",u8"둔화와 반격 대비",u8"지속 피해",u8"공병과 포격",u8"소환과 후속 공격",u8"동료의 영웅 기술"};
 return lesson>=0&&lesson<Count?titles[lesson]:"";
}
inline const char* description(int lesson){
 static const char* descriptions[]={
  u8"오른쪽부터 행동합니다.\n앞선 동료의 고무가 다음 공격을 강화합니다.",
  u8"다쳤다면 회복 동료를 남겨 두세요.\n배치 중 행동할 때 체력을 회복합니다.",
  u8"다음 반격에 대비하세요.\n배치 중 행동할 때 보호막을 보충합니다.",
  u8"표식 동료를 주력 무기보다 먼저!\n뒤에 행동하는 공격의 피해가 증가합니다.",
  u8"이 동료는 적을 직접 공격합니다.\n공격 버튼을 눌러 함께 출격하세요.",
  u8"연타는 직접 공격을 강화합니다.\n광역 동료는 다른 적에게도 피해를 줍니다.",
  u8"물방울·포승탄·한기는 반격을 늦추거나 줄입니다.\n보스에게는 반격 경감이 적용됩니다.",
  u8"한 번의 공격 뒤에도 피해가 남습니다.\n지속 피해로 적을 압박하세요.",
  u8"배치된 공병이 대포 위력을 높입니다.\n가장 강한 지원 하나만 적용됩니다.",
  u8"이 동료는 공격 뒤 소환수를 남깁니다.\n소환수가 후속 공격을 돕습니다.",
  u8"이 동료는 영웅의 고유 기술을 부릅니다.\n다음 공격에서 실제 기술을 확인하세요."
 };return lesson>=0&&lesson<Count?descriptions[lesson]:"";
}
struct Plan {
 int lesson=-1,source=-1,recipient=-1,x=0,y=0,actor=-1;
 bool ready=false;
 long long amount=0;
};
inline int bit(int lesson){return 1<<(8+lesson);}
inline bool boostsWeapon(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,int actor,int* recipient=nullptr,int actorIndex=-1){
 using namespace MergeRoulette;
 Effects with,without;
 for(const auto& b:run.ordered()){
  const auto full=run.evaluate(b,stats,with);
  if(b.family<Roles&&b.crew==actor&&(actorIndex<0||
    (b.x==run.board[actorIndex].x&&b.y==run.board[actorIndex].y)))continue;
  const auto plain=run.evaluate(b,stats,without);
  if(b.family==Sword&&full.damage>plain.damage){
   if(recipient)for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family==Sword&&run.board[i].x==b.x&&run.board[i].y==b.y){*recipient=i;break;}
   return true;
  }
 }
 return false;
}
inline bool chiefBoostsWeapon(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,int* recipient=nullptr){return boostsWeapon(run,stats,3,recipient);}
inline bool eligible(int lesson,const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,const MergeRoulette::Block& b){
 using namespace MergeRoulette;
 if(b.family<0||b.family>=Roles||b.crew<0||b.crew>=64||!b.placed())return false;
 const auto& c=stats.crew[b.crew];
 Effects effects;const auto shot=run.evaluate(b,stats,effects);
 switch(lesson){
 case InspireLesson:return c.trait==Inspire&&!BattleStrategy::healer(b.crew)&&!BattleStrategy::shielder(b.crew);
 case HealLesson:return BattleStrategy::healer(b.crew)&&run.lives>0&&run.lives<run.maxLives&&run.forecast(stats).healing>0;
 case ShieldLesson:return BattleStrategy::shielder(b.crew)&&run.guard<run.guardMax&&run.forecast(stats).charge>0;
 case ExposeLesson:return c.trait==Expose;
 case StrikeLesson:return c.trait==Strike&&shot.damage>0&&!BattleStrategy::healer(b.crew)&&!BattleStrategy::shielder(b.crew)&&!BattleStrategy::engineer(b.crew);
 case VolleyLesson:return c.trait==Volley&&shot.damage>0&&!BattleStrategy::healer(b.crew)&&!BattleStrategy::shielder(b.crew);
 case ChillLesson:return c.trait==Chill&&(effects.skip>0||effects.half);
 case BurnLesson:return c.trait==Burn&&shot.dot>0&&shot.dotTurns>0;
 case CannonLesson:return c.cannonSupportPct>0&&run.cannonSupport(stats)>0;
 case SummonLesson:return shot.summonTurns>0;
 case HeroLesson:return c.heroSkill&&!run.heroDown();
 default:return false;
 }
}
inline Plan choose(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,int seen){
 using namespace MergeRoulette;
 Plan p;
 if(run.attacking||run.lost||run.choosing||run.battleEnergy<=0||!run.tray.empty()||!run.boardResolved())return p;
 for(int lesson=0;lesson<Count;++lesson){
 if(seen&bit(lesson))continue;
 for(int i=0;i<(int)run.board.size();++i){
  const auto& b=run.board[i];
  if(!eligible(lesson,run,stats,b))continue;
  p.lesson=lesson;p.source=i;p.actor=b.crew;
  if(lesson==InspireLesson||lesson==ExposeLesson){
   p.ready=boostsWeapon(run,stats,b.crew,&p.recipient,i);
   if(p.ready)return p;
   // Prefer moving the chief; if necessary show how to move a weapon behind him.
   for(int pass=0;pass<2;++pass)for(int j=0;j<(int)run.board.size();++j){
    if((pass==0&&j!=i)||(pass==1&&run.board[j].family!=Sword))continue;
    for(int x=run.shape.width-1;x>=0;--x)for(int y=0;y<run.shape.height;++y){
     Run trial=run;auto& moved=trial.board[j];moved.x=x;moved.y=y;
     if(!trial.fits(moved,j)||!boostsWeapon(trial,stats,b.crew,&p.recipient,i))continue;
     p.source=j;p.x=x;p.y=y;return p;
    }
   }
   p=Plan(); // No useful legal move: defer rather than trap a crowded formation.
  }else{p.ready=true;return p;}
 }
 }
 return Plan();
}
}
