#include "../../Classes/MergeStatusView.h"
#include "../../Classes/BossRaidShop.h"
#include "../../Classes/StageAllyBalanceModel.h"
#include <cassert>
#include <cstdio>
using namespace BattleStatusView;
static bool has(const List& entries,int kind){for(const auto& e:entries)if(e.kind==kind)return true;return false;}
static MergeRoulette::Block card(int c,int x){MergeRoulette::Block b;b.crew=c;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);b.x=x;b.y=0;return b;}
int main(){
 for(float scale:{.5f,1.f,1.6875f})for(int n=1;n<=Count;++n)for(float head:{100.f,700.f,2000.f}){
  const float w=640*scale,limit=758*scale;
  for(float x:{-10.f,50.f,320.f,640.f}){const auto tiles=layout(n,x*scale,head*scale,w,limit,scale);assert(tiles.size()==n);
   for(const auto& t:tiles){assert(t.x-t.size/2>=0&&t.x+t.size/2<=w+.001f&&t.y+t.size/2<=limit+.001f);}
  }
 }
 assert(legacyKind(0)==Petrified&&legacyKind(3)==Stunned&&legacyKind(5)==-1);
 {
  using namespace MergeRoulette;
  Run r;r.choosing=false;r.setBattleShape(0);r.enemyHp=r.enemyMax=100000;
  Stats st;for(int c=0;c<64;++c){st.crew[c].power=100;st.crew[c].trait=(Trait)MergeTrees::Trait(c);}
  r.board={card(33,3),card(26,2),card(25,1)};assert(r.attack(st));
  const auto untouched=r.encode();assert(MergeStatusView::enemy(r,st,-1).empty());
  assert(r.encode()==untouched&&r.step());
  auto visible=MergeStatusView::enemy(r,st,0);assert(has(visible,Exposed)&&!has(visible,Burning)&&!has(visible,Chilled));
  assert(r.step());visible=MergeStatusView::enemy(r,st,1);assert(has(visible,Burning));
  assert(r.step());const auto beforeView=r.encode();visible=MergeStatusView::enemy(r,st,2);assert(has(visible,Delayed));assert(r.encode()==beforeView);
  r.attacking=false;r.shots.clear();r.dot=10;r.dotTurns=2;
  visible=MergeStatusView::enemy(r,st,-1);assert(visible.size()==1&&has(visible,OngoingDamage));
  r.enemyHp=0;assert(MergeStatusView::enemy(r,st,9).empty());
 }
 {
  BossRaid::State s;s.begin({},100,1000,0,0);
  BossShop::Shop shop;shop.begin(s,{},16,123);BossShop::Meta meta;
  assert(!s.enemies.empty());const int target=s.enemies.front().id;
  BossRaid::Shot q;q.id=42;q.target=target;q.source=BossRaid::PeriodicSource;q.damage=7;
  q.flight=BossRaidRules::ShotFlight+3;q.affliction=Poisoned;s.shots.push_back(q);
  assert(s.statuses(target).empty());s.shots[0].age=BossRaidRules::ShotFlight;
  assert(has(s.statuses(target),Poisoned));const auto before=BossShop::save(s,shop,meta);
  BossRaid::State restored;BossShop::Shop restoredShop;BossShop::Meta restoredMeta;
  assert(BossShop::load(before,restored,restoredShop,restoredMeta));
  assert(restored.shots[0].affliction==Poisoned&&restored.shots[0].damage==7);
  assert(has(restored.statuses(target),Poisoned)&&BossShop::save(restored,restoredShop,restoredMeta)==before);
  auto old=before;const auto begin=old.find("STATUS1 "),end=old.find("END",begin);assert(begin!=std::string::npos);old.erase(begin,end-begin);
  assert(BossShop::load(old,restored,restoredShop,restoredMeta));assert(restored.shots[0].affliction==-1&&has(restored.statuses(target),OngoingDamage));
  auto corrupt=before;const auto record=corrupt.find("42 ",corrupt.find("STATUS1 "));assert(record!=std::string::npos);corrupt.replace(record,4,"42 3");
  assert(!BossShop::load(corrupt,restored,restoredShop,restoredMeta));
  s.shots[0].age=s.shots[0].flight;assert(s.statuses(target).empty());
  BossRaid::Fighter cold;for(int c=0;c<64;++c)if(AllyBalance::Profiles[c].action==AllyBalance::Action::Chill){cold.crew=c;break;}
  assert(cold.crew>=0);s.fighters.push_back(cold);
  s.enemies[0].boss=true;assert(has(s.statuses(target),Chilled));
  s.enemies[0].boss=false;s.waveRegion=0;assert(!has(s.statuses(target),Chilled));
 }
 {
  AllyBalance::StatusState s;s.Apply(AllyBalance::Burning,2,60);assert(s.Tick(true,1)==6);
  s.Apply(AllyBalance::Chilled,3,60);assert(s.SlowPermille()==150);
  s.Apply(AllyBalance::Bleeding,2,60);assert(s.Bleed(7)==6&&s.Bleed(7)==0);
  s.Apply(AllyBalance::Shocked,3,60);assert(s.Consume(AllyBalance::Shocked)==3&&!s.stacks[AllyBalance::Shocked]);
 }
 std::puts("PASS all status head layouts, committed-only turn views, original BR7/typed DOT resume, effect expiry and existing status mechanics");
}
