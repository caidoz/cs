#pragma once
#include "MergeRouletteModel.h"

// Read-only lessons use the same ordered forecast as real combat, never grant a card.
namespace CrewStrategyTutorial {
enum Lesson { InspireLesson, HealLesson, ShieldLesson, ExposeLesson, StrikeLesson, VolleyLesson,
 ChillLesson, BurnLesson, CannonLesson, SummonLesson, HeroLesson, EquipmentLesson, MultiLinkLesson, Count };
constexpr int LessonMask=(1<<Count)-1;
constexpr int SaveMask=255|(LessonMask<<8);
inline const char* key(int lesson){
 static const char* keys[]={"inspire","heal","shield","expose","strike","volley","chill","burn","cannon","summon","hero","equipment","multi-link"};
 return lesson>=0&&lesson<Count?keys[lesson]:"";
}
inline const char* title(int lesson){
 static const char* titles[]={u8"고무와 무기 연결",u8"체력 회복",u8"보호막 보충",u8"표식과 집중 공격",u8"동료의 직접 공격",u8"연타와 증원 정리",u8"둔화와 반격 대비",u8"지속 피해",u8"공병과 포격",u8"소환과 후속 공격",u8"동료의 영웅 기술",u8"보조 장비 연결",u8"한 동료, 여러 장비"};
 return lesson>=0&&lesson<Count?titles[lesson]:"";
}
inline const char* description(int lesson){
 static const char* descriptions[]={
  u8"무기 옆에 고무 동료를 붙이세요.\n연결된 무기의 공격을 강화합니다.",
  u8"회복 동료를 갑옷 옆에 붙이세요.\n행동할 때 체력을 회복합니다.",
  u8"보호 동료를 갑옷 옆에 붙이세요.\n행동할 때 보호막을 보충합니다.",
  u8"표식 동료를 무기 옆에 붙이세요.\n연결된 무기의 피해가 증가합니다.",
  u8"동료를 무기 옆에 붙이세요.\n연결된 무기의 공격에 스킬이 발동합니다.",
  u8"연타는 직접 공격을 강화합니다.\n광역 동료는 다른 적에게도 피해를 줍니다.",
  u8"물방울·포승탄·한기는 반격 피해를 줄입니다.\n매 턴 발동해도 적의 턴을 없애지는 않습니다.",
  u8"한 번의 공격 뒤에도 피해가 남습니다.\n지속 피해로 적을 압박하세요.",
  u8"공병을 갑옷 옆에 붙이세요.\n가장 강한 지원 하나가 대포를 강화합니다.",
  u8"이 동료는 공격 뒤 소환수를 남깁니다.\n소환수가 후속 공격을 돕습니다.",
  u8"이 동료는 영웅의 고유 기술을 부릅니다.\n연결된 무기마다 실제 기술을 사용합니다.",
  u8"장갑은 무기, 투구·바지·신발은 갑옷을 돕습니다.\n닿은 주 장비가 밝아지면 공격해 보세요.",
  u8"동료는 닿은 장비 전부를 지원합니다.\n두 개 연결 시 각각 65%로 발동합니다."
 };return lesson>=0&&lesson<Count?descriptions[lesson]:"";
}
struct Plan {
 int lesson=-1,source=-1,recipient=-1,x=0,y=0,actor=-1;
 bool ready=false;
 long long amount=0;
};
inline int bit(int lesson){return 1<<(8+lesson);}
// Recommend a move only: actual occupied cells, owned attack values and all
// other deployed pieces remain untouched. A blocked strongest weapon falls
// back to the next strongest weapon with a legal adjacent seat.
inline Plan weaponPlacement(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,int source){
 using namespace MergeRoulette;
 Plan none;
 if(source<0||source>=(int)run.board.size()||Run::targetFamily(run.board[source])!=Sword)return none;
 std::vector<int> weapons;
 for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family==Sword&&run.heroAlive(run.board[i].weaponHero))weapons.push_back(i);
 const auto power=[&](const Block& b){return b.weaponHero>0?std::max(0LL,stats.partyAttack[b.weaponHero-1]):stats.weaponDamageOf(b)*Run::HeroGearPct/100;};
 std::stable_sort(weapons.begin(),weapons.end(),[&](int a,int b){return power(run.board[a])>power(run.board[b]);});
 const auto& actor=run.board[source];
 for(int target:weapons){
  Plan p;p.source=source;p.actor=actor.crew;p.recipient=target;p.x=actor.x;p.y=actor.y;
  if(run.linkedTo(actor,run.board[target])){p.ready=true;return p;}
  int nearest=0x7fffffff;
  for(int x=run.shape.width-1;x>=0;--x)for(int y=0;y<run.shape.height;++y){
   Block moved=actor;moved.x=x;moved.y=y;
   if(!run.fits(moved,source)||!run.linkedTo(moved,run.board[target]))continue;
   const int distance=std::abs(x-actor.x)+std::abs(y-actor.y);
   if(distance>=nearest)continue;
   nearest=distance;p.x=x;p.y=y;
  }
  if(nearest!=0x7fffffff)return p;
 }
 return none;
}
inline bool boostsWeapon(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,int actor,int* recipient=nullptr,int actorIndex=-1){
 using namespace MergeRoulette;
 Run removed=run;
 removed.board.erase(std::remove_if(removed.board.begin(),removed.board.end(),[&](const Block& b){return b.family>=0&&b.family<Roles&&b.crew==actor&&(actorIndex<0||(b.x==run.board[actorIndex].x&&b.y==run.board[actorIndex].y));}),removed.board.end());
 Effects with,without;
 for(const auto& b:run.ordered()){
  const auto full=run.evaluate(b,stats,with);
  if(b.family<Roles&&b.crew==actor&&(actorIndex<0||
    (b.x==run.board[actorIndex].x&&b.y==run.board[actorIndex].y)))continue;
  const auto plain=removed.evaluate(b,stats,without);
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
 if(lesson==EquipmentLesson)return b.family>=Roles&&!Run::primary(b.family)&&run.linkCount(b)>0;
 if(lesson==MultiLinkLesson)return b.family>=0&&b.family<Roles&&run.crewReady(b)&&run.linkCount(b)>1;
 if(b.family<0||b.family>=Roles||b.crew<0||b.crew>=64||!b.placed())return false;
 const auto& c=stats.crew[b.crew];
 if(lesson!=InspireLesson&&lesson!=ExposeLesson&&!run.crewReady(b))return false;
 Effects effects;const auto shot=run.evaluate(b,stats,effects);
 switch(lesson){
 case InspireLesson:return c.trait==Inspire&&!BattleStrategy::healer(b.crew)&&!BattleStrategy::shielder(b.crew);
 case HealLesson:return BattleStrategy::healer(b.crew)&&run.lives>0&&run.lives<run.maxLives&&run.forecast(stats).healing>0;
 case ShieldLesson:return BattleStrategy::shielder(b.crew)&&run.guard<run.guardMax&&run.forecast(stats).charge>0;
 case ExposeLesson:return c.trait==Expose;
 case StrikeLesson:return c.trait==Strike&&shot.damage>0&&!BattleStrategy::healer(b.crew)&&!BattleStrategy::shielder(b.crew)&&!BattleStrategy::engineer(b.crew);
 case VolleyLesson:return c.trait==Volley&&shot.damage>0&&!BattleStrategy::healer(b.crew)&&!BattleStrategy::shielder(b.crew);
 case ChillLesson:return c.trait==Chill&&effects.controlPct>0;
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
  if(b.family>=0&&b.family<Roles&&Run::targetFamily(b)==Sword&&lesson!=EquipmentLesson&&lesson!=MultiLinkLesson){
   Plan best=weaponPlacement(run,stats,i);
   if(best.source>=0){
    Run trial=run;trial.board[i].x=best.x;trial.board[i].y=best.y;
    if(eligible(lesson,trial,stats,trial.board[i])&&
      ((lesson!=InspireLesson&&lesson!=ExposeLesson)||boostsWeapon(trial,stats,b.crew,nullptr,i))){best.lesson=lesson;return best;}
   }
  }
  if(!eligible(lesson,run,stats,b)){
   if(b.family<0||(b.family>=Roles&&lesson!=EquipmentLesson))continue;
   for(int x=run.shape.width-1;x>=0;--x)for(int y=0;y<run.shape.height;++y){
    Run trial=run;trial.board[i].x=x;trial.board[i].y=y;
    if(!trial.fits(trial.board[i],i)||!eligible(lesson,trial,stats,trial.board[i]))continue;
    p.lesson=lesson;p.source=i;p.actor=b.crew;p.x=x;p.y=y;p.ready=false;return p;
   }
   continue;
  }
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
