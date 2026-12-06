#include "../../Classes/CastleRoomGrowth.h"
#include "../../Classes/TurretAttackPresentation.h"
#include "../../Classes/CombatSkillPresentation.h"
#include <cassert>
#include <cstdio>
#include <cstring>
static long long power(const CastleMenuModel::Progress& p,int c,int level){
 return 1000LL*CastleTurrets::Percent(c,level)/100*(100+CastleRoomGrowth::Bonus(p,c,CastleRoomGrowth::TurretDamage))/100;
}
int main(){
 using namespace CastleMenuModel;Progress p={};int old[4]={};Migrate(p,0,old);long long gold=100000000;
 long long previousMax=0;
 for(int c=0;c<19;++c){
  const auto& s=CastleTurrets::Of(c);assert(s.width>0&&s.foot>0&&s.foot<s.width&&s.portCount>=1&&s.portCount<=4);
  assert(s.shots==TurretAttack::burstCount(c)&&s.kind==TurretAttack::kind(c));
  for(int earlier=0;earlier<c;++earlier)assert(std::strcmp(s.name,CastleTurrets::Of(earlier).name));
  if(c){
   const auto& prev=CastleTurrets::Of(c-1);assert(s.width>prev.width);
   assert(s.width/(float)PortraitCastleArt::Sizes[c].w>=prev.width/(float)PortraitCastleArt::Sizes[c-1].w);
   assert(s.entryPercent>=prev.maxPercent&&s.maxPercent>prev.maxPercent);
   assert(power(p,c,0)>=previousMax);
  }
  for(int lv=0;lv<5;++lv)assert(CastleTurrets::Percent(c,lv)<CastleTurrets::Percent(c,lv+1));
  assert(CannonTurnPercent(c,0)==s.entryPercent&&CannonTurnPercent(c,5)==s.maxPercent);
  for(int shot=-1;shot<s.shots;++shot){const auto port=CastleTurrets::Muzzle(c,shot);assert(port.x>0&&port.x<=1&&port.y>=0&&port.y<=1);}
  for(int grade=0;grade<=5;++grade){
   TurretAttack::Sequence sequence;sequence.begin(c,grade);int contacts[12]={},n=0;
   if(sequence.type==TurretAttack::Laser){for(int i=0;i<3;++i)contacts[n++]=sequence.release+sequence.flight+i*TurretEnergy::look(c).gap;}
   else for(int i=0;i<sequence.count;++i)contacts[n++]=sequence.launch(i)+sequence.flight;
   assert(contacts[n-1]==sequence.impact()&&sequence.end()>contacts[n-1]);
   long long delivered=0;int hits=0;
   for(int tick=0;tick<=sequence.end();++tick){
    for(int i=0;i<n;++i)if(tick==contacts[i]){delivered+=CombatSkill::share(123,i,n);++hits;}
    assert(delivered>=0&&delivered<=123);
    if(tick<contacts[0])assert(delivered==0);
   }
   assert(hits==n&&delivered==123); // Volley/beam count never multiplies total damage.
  }
  for(int r=0;r<ActualRoomCount(c);++r)while(ActualRoomLevel(p,c,r)<5)assert(UpgradeActualRoom(p,c,r,gold));
  Turret(p,c)=5;previousMax=power(p,c,5);
  if(c<18){assert(Advance(p,c,gold,c+1));assert(power(p,c+1,0)>=previousMax);}
 }
 assert(CastleTurrets::Of(0).kind==TurretAttack::Stone);
 assert(CastleTurrets::Of(1).kind==TurretAttack::Shell&&CastleTurrets::Of(2).kind==TurretAttack::Shell);
 assert(CastleTurrets::Of(6).shots==3&&CastleTurrets::Of(10).shots==4&&CastleTurrets::Of(15).shots==2);
 assert(CastleTurrets::Of(18).shots==4&&CastleTurrets::Of(18).kind==TurretAttack::Composite);
 assert(CannonTurnPercent(0)==MERGE_STARTER_CANNON_PCT&&CannonTurnPercent(5)==850&&sizeof(Progress)==108);
 std::puts("PASS 19 names, increasing sizes/relative sizes, 114 upgrade timelines, exact volley totals and no power loss on growth");
}
