#include "../../Classes/CrewStrategyTutorial.h"
#include "../../Classes/CastleTutorialModel.h"
#include "../../Classes/MergeCombatPresentation.h"
#include "../../Classes/HeroCallBalance.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
using namespace CrewStrategyTutorial;
static Block crew(int id,int x,int y=0){Block b;b.family=MergeTrees::Role(id);b.crew=id;b.level=MergeTrees::Star(id);b.x=x;b.y=y;return b;}
static Run battle(){Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(1000,100);r.monsterNpc=3;return r;}
int main(){
 // Retained MR3 residents keep their old levels after the two promotions.
 {
  Run old;old.choosing=false;old.setBattleShape(0);old.families[0]=MergeTrees::Role(49);
  Block a=crew(49,0),b=crew(54,1);a.level=4;b.level=5;old.board={a,b};
  Run resumed;assert(resumed.decode(old.encode()));
  assert(resumed.board[0].level==4&&resumed.board[1].level==5);
  assert(MergeTrees::SavedStar(49,4)&&MergeTrees::SavedStar(54,5));
  assert(!MergeTrees::SavedStar(49,3)&&!MergeTrees::SavedStar(54,4));
  assert(MergeTrees::Star(49)==5&&MergeTrees::Star(54)==6);
 }
 // One direct-damage tier per call: no extra Strike/Volley or healer penalty.
 for(int c=0;c<64;++c)if(CrewHeroCallTiers::contains(c)){
  const int rank=CrewHeroCallTiers::Rank[c],star=MergeTrees::Star(c);
  const int pct=(int)std::floor(100*std::pow(2.5,rank-1)+.5);
  Stats st;st.crew[c].power=HeroCallBalance::power(100,pct,star);st.crew[c].trait=(Trait)MergeTrees::Trait(c);
  for(int npc:{-1,3}){Run r;r.monsterNpc=npc;Effects e;const auto hit=r.evaluate(crew(c,0),st,e);
   const long long expected=100*pct/100;
   assert(std::abs(hit.damage-expected)<=MergeBoard::CrewMul(star)/2);
  }
 }
 // Called party heroes step from their actual rear seat, cast, then return.
 // Native collision anchors and drawing both call this same mirrored pose.
 for(int member:{1,2})for(int frame:{0,12,24,80,116,128}){
  const int right=MergeCombat::partySkillX(300,550,member,frame,24,104,1,1.f);
  const int left=MergeCombat::partySkillX(340,90,member,frame,24,104,-1,1.f);
  assert(right+left==640);
  if(frame==0||frame==128)assert(right==300-member*MergeCombat::HeroRearSpacing);
  if(frame==24)assert(right==364);
 }
 Stats stats;stats.weapon=20;stats.realVitals=true;
 for(int i=0;i<64;++i){stats.crew[i].power=10;stats.crew[i].trait=(Trait)MergeTrees::Trait(i);}
 Run r=battle();Block sword;sword.family=Sword;sword.level=1;sword.x=2;sword.y=0;
 r.board={crew(3,0),sword};assert(r.boardResolved());
 const auto before=r.encode();const auto lesson=choose(r,stats,0);
 assert(lesson.lesson==InspireLesson&&!lesson.ready&&lesson.source>=0);
 assert(r.encode()==before); // Inspection cannot spend energy, reroll or mutate inventory/board.
 r.board[lesson.source].x=lesson.x;r.board[lesson.source].y=lesson.y;
 assert(r.boardResolved());assert(choose(r,stats,0).ready);
 assert(chiefBoostsWeapon(r,stats));
 Run predicted=r;const long long forecast=r.preview(stats);assert(predicted.attack(stats));
 long long queued=0;for(const auto& shot:predicted.shots)queued+=shot.damage;
 assert(queued==forecast); // Lesson's ordering is the actual queued combat ordering.
 assert(choose(r,stats,bit(InspireLesson)).lesson<0);
 // An intervening attacking companion consumes the next-hit buff: a spatial hint alone is insufficient.
 r.board={crew(3,3),crew(0,2),sword};r.board.back().x=0;
 assert(!chiefBoostsWeapon(r,stats));
 r.board={crew(3,0),crew(3,3),sword};r.board.back().x=2;
 assert(!boostsWeapon(r,stats,3,nullptr,0));
 assert(boostsWeapon(r,stats,3,nullptr,1)); // Attribute the buff to the actual duplicate block that supplied it.
 r.board={crew(3,0)};assert(choose(r,stats,0).lesson<0); // No weapon: wait, never grant one.
 r=battle();r.board={crew(2,0)};r.lives=r.maxLives;
 assert(choose(r,stats,0).lesson<0);
 r.lives=500;assert(choose(r,stats,0).lesson==HealLesson);
 assert(choose(r,stats,bit(HealLesson)).lesson<0);
 r.board={crew(1,0)};r.guard=0;
 assert(choose(r,stats,0).lesson==ShieldLesson);
 r.guard=r.guardMax;assert(choose(r,stats,0).lesson<0);
 r.guard=0;r.battleEnergy=0;assert(choose(r,stats,0).lesson<0);
 r.battleEnergy=5;r.attacking=true;assert(choose(r,stats,0).lesson<0);
 r.attacking=false;r.tray.push_back(sword);assert(choose(r,stats,0).lesson<0);
 const int hints=SaveMask;
 const int low=hints&255,mid=(hints>>8)&255,high=(hints>>16)&7;
 assert(CastleTutorial::UpgradeHints(6,CastleTutorial::Done,low|(mid<<8)|(high<<16))==hints);
 assert(CastleTutorial::UpgradeHints(6,CastleTutorial::Done,255)==255);
 // Every strategic class has a valid representative among the 64 authored companions.
 for(int lesson=0;lesson<Count;++lesson){
  bool found=false;
  for(int c=0;c<64&&!found;++c){
   r=battle();r.lives=500;r.guard=0;r.board={crew(c,0),sword};
   stats.crew[c].cannonSupportPct=BattleStrategy::engineer(c)?8:0;
   stats.crew[c].summon=MergeTrees::Star(c)>=5; // Explicit action metadata fixture.
   stats.crew[c].heroSkill=MergeTrees::Star(c)>=5;
   auto p=choose(r,stats,SaveMask&~bit(lesson));
   if(p.lesson!=lesson)continue;
   if(!p.ready){r.board[p.source].x=p.x;r.board[p.source].y=p.y;p=choose(r,stats,SaveMask&~bit(lesson));}
   assert(p.ready);assert(choose(r,stats,SaveMask).lesson<0);found=true;
  }
  assert(found);
 }
 // Column, row, mirroring, entitlement geometry and duplicates use one world pose.
 for(float scale:{.5f,1.f,1.6875f})for(int columns:{4,5,6,7,8})for(int rear:{0,1,2}){
  const int width=(int)(640*scale);const float captain=237*scale,ground=500*scale;
  const auto pose=[&](int col,int row,int dir){return MergeCombat::formationPosition(col,row,1,2,columns,4,width,dir>0?captain:width-captain,ground,scale,dir,rear);};
  const auto back=pose(0,0,1),front=pose(columns-1,0,1),lower=pose(0,2,1),mirror=pose(columns-1,0,-1);
  assert(front.x>back.x&&lower.y==back.y&&back.y==ground);
  assert(front.x<=captain-(rear*MergeCombat::HeroRearSpacing+MergeCombat::DeckGap)*scale+.01f);
  assert(std::abs(front.x+mirror.x-width)<.01f&&front.y==mirror.y);
  assert(pose(0,0,1).x!=pose(1,0,1).x); // Same crew ID never collapses two blocks into one seat.
  assert(pose(0,0,1).x>pose(0,2,1).x);
  for(int col=1;col<columns;++col){
   assert(pose(col,2,1).x>pose(col-1,0,1).x);
   assert(pose(col,0,-1).x<pose(col,2,-1).x);
  }
  for(int row=0;row<4;++row)for(int height:{1,2,3,4})for(int dir:{-1,1}){
   const auto p=MergeCombat::formationPosition(0,row,1,height,columns,4,width,dir>0?captain:width-captain,ground,scale,dir,rear);
   assert(p.y==ground);
  }
 }
 std::puts("PASS all eleven strategic classes, exact duplicate-provider attribution, real attack queues, grid/world axes, mirrored poses and byte-safe migration");
}
