#pragma once
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <string>
#include "GrowthJourney.h"
namespace JourneyChallenge {
constexpr int CrewType=39; // Stable ITEM_CREW identity; asserted by the runtime.
struct Card {int type=-1,detail=0,grade=0,power=0;};
struct Enemy {float x=0,y=0;int hp=0;};
struct Shot {float x=0,y=0;int alive=0;};
struct Run {
 int version=1,mode=0,tier=0,hp=100,wave=0,foeHp=0,turn=0,age=0,status=0,day=0;
 unsigned rng=1;int cardCount=0,board[12]={},levels[12]={};Card cards[6];
 float x=320,y=0,velocity=0;int jump=0;
 Enemy enemies[8];Shot shots[16];
 unsigned next(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
 void begin(int m,int t,int d,unsigned seed){*this=Run();mode=m;tier=std::max(0,std::min(5,t));day=d;rng=seed?seed:1;foeHp=90*(tier+1);for(int& v:board)v=-1;}
 int choice(int n)const{return cardCount?(int)((rng+turn*17u+n*37u)%cardCount):-1;}
 int power()const{int n=0;for(int i=0;i<12;++i)if(board[i]>=0)n+=cards[board[i]].power*(1<<levels[i]);return n;}
 bool place(int choiceIndex,int cell){
  if(status||mode==GrowthJourney::CastleShooter||choiceIndex<0||choiceIndex>2||cell<0||cell>=12)return false;
  const int c=choice(choiceIndex);if(c<0)return false;
  if(board[cell]<0){board[cell]=c;levels[cell]=0;}
  else if(board[cell]==c&&levels[cell]<3)++levels[cell];else return false;
  ++turn;next();if(turn%6==0)hp-=8+tier;if(hp<=0||turn>=48)status=2;return true;
 }
 bool attack(){
  if(status||mode==GrowthJourney::CastleShooter||power()<=0)return false;
  foeHp-=power();++turn;
  if(foeHp<=0){if(++wave>=3)status=1;else{foeHp=90*(tier+1)*(wave+1);hp=std::min(100,hp+20);}}
  else hp-=6+tier;
  if(!status&&(hp<=0||turn>=48))status=2;return true;
 }
 void step(int move,bool jumpPressed){
  if(status||mode!=GrowthJourney::CastleShooter)return;
  ++age;x=std::max(58.f,std::min(582.f,x+move*3.5f));
  if(jumpPressed&&y<=0){velocity=9;jump=1;}velocity-=.35f;y=std::max(0.f,y+velocity);if(y<=0){velocity=0;jump=0;}
  if(age%(72-4*tier)==1)for(auto& e:enemies)if(!e.hp){e.x=40+(next()%560);e.y=440;e.hp=3+tier;break;}
  if(age%14==0)for(auto& b:shots)if(!b.alive){b={x,65+y,1};break;}
  for(auto& b:shots)if(b.alive){b.y+=9;if(b.y>500)b.alive=0;}
  for(auto& e:enemies)if(e.hp){
   e.y-=1.0f+tier*.12f;
   for(auto& b:shots)if(b.alive&&std::abs(b.x-e.x)<30&&std::abs(b.y-e.y)<32){b.alive=0;e.hp=std::max(0,e.hp-(1+tier));if(!e.hp){++wave;break;}}
   if(e.hp&&std::abs(e.y-(y+35))<67&&std::abs(e.x-x)<68){hp-=20;e.hp=0;}
   if(e.hp&&e.y<0){hp-=10;e.hp=0;}
  }
  if(wave>=15+3*tier)status=1;else if(hp<=0||age>=60*90)status=2;
 }
 std::string encode()const{
  std::ostringstream o;o<<std::setprecision(9)<<"JC1 "<<mode<<' '<<tier<<' '<<hp<<' '<<wave<<' '<<foeHp<<' '<<turn<<' '<<age<<' '<<status<<' '<<day<<' '<<rng<<' '<<cardCount<<' '<<x<<' '<<y<<' '<<velocity<<' '<<jump;
  for(auto c:cards)o<<' '<<c.type<<' '<<c.detail<<' '<<c.grade<<' '<<c.power;
  for(int i=0;i<12;++i)o<<' '<<board[i]<<' '<<levels[i];
  for(auto e:enemies)o<<' '<<e.x<<' '<<e.y<<' '<<e.hp;
  for(auto b:shots)o<<' '<<b.x<<' '<<b.y<<' '<<b.alive;return o.str();
 }
 bool decode(const std::string& text){
  if(text.size()>=GrowthJourney::JournalSize)return false;Run r;std::istringstream in(text);std::string magic;
  if(!(in>>magic)||magic!="JC1"||!(in>>r.mode>>r.tier>>r.hp>>r.wave>>r.foeHp>>r.turn>>r.age>>r.status>>r.day>>r.rng>>r.cardCount>>r.x>>r.y>>r.velocity>>r.jump))return false;
  if(r.mode<0||r.mode>=3||r.tier<0||r.tier>5||r.hp< -100||r.hp>100||r.wave<0||r.wave>100||r.foeHp< -1000000||r.foeHp>10000||r.turn<0||r.turn>48||r.age<0||r.age>5400||r.status<0||r.status>2||r.day<=0||!r.rng||r.cardCount<0||r.cardCount>6||!std::isfinite(r.x)||!std::isfinite(r.y)||!std::isfinite(r.velocity)||r.x<35||r.x>605||r.y<0||r.y>200||std::abs(r.velocity)>20||r.jump<0||r.jump>1)return false;
  if((r.mode==2&&r.cardCount!=0)||(r.mode!=2&&r.cardCount<1))return false;
  for(int n=0;n<6;++n){auto& c=r.cards[n];if(!(in>>c.type>>c.detail>>c.grade>>c.power)||c.detail<0||c.grade<0||c.grade>5||c.power<0||c.power>10000)return false;
   if(n>=r.cardCount){if(c.type!=-1||c.power!=0)return false;}
   else if(r.mode==0){if(c.type<0||c.type>=18||c.detail>34||c.power==0)return false;}
   else if(r.mode==1){if(c.type!=CrewType||c.detail>=64||c.power==0)return false;}
  }
  for(int i=0;i<12;++i)if(!(in>>r.board[i]>>r.levels[i])||r.board[i]< -1||r.board[i]>=r.cardCount||r.levels[i]<0||r.levels[i]>3)return false;
  for(auto& e:r.enemies)if(!(in>>e.x>>e.y>>e.hp)||!std::isfinite(e.x)||!std::isfinite(e.y)||e.x<0||e.x>640||e.y< -10||e.y>620||e.hp<0||e.hp>8)return false;
  for(auto& b:r.shots)if(!(in>>b.x>>b.y>>b.alive)||!std::isfinite(b.x)||!std::isfinite(b.y)||b.x<0||b.x>640||b.y<0||b.y>640||b.alive<0||b.alive>1)return false;
  in>>std::ws;if(!in.eof())return false;*this=r;return true;
 }
};
}
