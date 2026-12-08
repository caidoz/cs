#include "../../Classes/JourneyChallengeModel.h"
#include "../../Classes/ProgressionEconomy.h"
#include <cassert>
#include <iostream>
using namespace GrowthJourney;
int main(){
 assert(gems(Grid20)==Progression::gridCost(0)&&gems(Grid24)==Progression::gridCost(1)&&gems(Grid28)==Progression::gridCost(2));
 State s;for(int day=1;day<=30;++day){assert(active(s,day));assert(!active(s,day));assert(!active(s,day-1));
  for(int n=0;n<Milestones;++n){assert(claimable(s,n)==(gems(n)>0&&day>=milestoneDay(n)&&!(s.claims&(1<<n))));if(claimable(s,n))s.claims|=1<<n;}
  for(int m=0;m<Modes;++m)assert(unlocked(s,m)==(day>=modeDay(m)));
 }assert(s.activeDays==30&&s.claims==13&&valid(s));
 State old=s;old.claims=31;initialize(old);assert(old.claims==31&&old.activeDays==30);assert(!active(old,0));assert(!claimable(old,Gunner)&&!claimable(old,Hunter));
 int shooterWins[6]={};
 for(int m=0;m<3;++m)for(int t=0;t<=5;++t)for(unsigned seed=1;seed<=60;++seed){
  JourneyChallenge::Run r;r.begin(m,t,100,seed);if(m<2){r.cardCount=1;r.cards[0]={m==0?1:JourneyChallenge::CrewType,0,0,44};}
  if(m<2){for(int i=0;i<12;++i){assert(r.place(0,i));JourneyChallenge::Run copy;assert(copy.decode(r.encode()));assert(copy.encode()==r.encode());}
   while(!r.status){assert(r.attack());JourneyChallenge::Run copy;assert(copy.decode(r.encode()));assert(copy.encode()==r.encode());}assert(r.status==1);
  }else{
   for(int frame=0;frame<5400&&!r.status;++frame){int move=0;const JourneyChallenge::Enemy* target=nullptr;for(auto& e:r.enemies)if(e.hp&&(!target||e.y<target->y))target=&e;if(target&&std::abs(target->x-r.x)>8)move=target->x>r.x?1:-1;r.step(move,false);
    if(frame%17==0){JourneyChallenge::Run copy;assert(copy.decode(r.encode()));assert(copy.encode()==r.encode());r=copy;}
   }assert(r.status!=0);if(r.status==1)++shooterWins[t];
  }
  JourneyChallenge::Run copy;assert(copy.decode(r.encode()));assert(!copy.decode(r.encode()+" garbage"));assert(!copy.decode("JC1 99 0"));
  if(m<2){auto corrupt=r;corrupt.cards[0].type=9999;assert(!copy.decode(corrupt.encode()));corrupt=r;corrupt.cards[0].detail=9999;assert(!copy.decode(corrupt.encode()));}
 }
 for(int t=0;t<6;++t)std::cout<<"Shooter tier "<<t+1<<": tracking-controller wins "<<shooterWins[t]<<"/60 (model, not user win rate)\n";
 std::cout<<"PASS 30 active-day schedule, all mode/claim boundaries, 1080 challenge seeds, settled outcomes and exact cold journals\n";
}
