#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
namespace RealtimeDefense {
struct Enemy {int id=0,npc=0;float x=1.04f,attack=0,hit=0;long long hp=0,maxHp=0;};
struct Model {
 std::vector<Enemy> enemies;
 float time=0,spawn=0,intermission=0,regen=0,cannon=0,hero=0;
 int wave=0,spawned=0,kills=0,nextId=1,totalSpawned=0,castleHits=0;
 long long hp=1,maxHp=1,baseEnemyHp=20,armor=0;
 bool won=false;
 void reset(long long health,long long power,long long defense){*this=Model();hp=maxHp=std::max(1LL,health);baseEnemyHp=std::max(20LL,power*4/5);armor=std::max(0LL,defense);spawn=.8f;}
 Enemy* find(int id){for(auto& e:enemies)if(e.id==id&&e.hp>0)return &e;return nullptr;}
 Enemy* front(){Enemy* result=nullptr;for(auto& e:enemies)if(e.hp>0&&(!result||e.x<result->x))result=&e;return result;}
 bool damage(int id,long long amount){Enemy* e=find(id);if(!e)return false;e->hp=std::max(0LL,e->hp-std::max(0LL,amount));e->hit=.18f;if(e->hp==0)++kills;return true;}
 void advance(float dt,int npc){
  if(hp<=0||won||dt<=0)return;
  time+=dt;regen+=dt;cannon=std::max(0.f,cannon-dt);hero=std::max(0.f,hero-dt);
  enemies.erase(std::remove_if(enemies.begin(),enemies.end(),[](const Enemy& e){return e.hp<=0;}),enemies.end());
  if(intermission>0){intermission=std::max(0.f,intermission-dt);return;}
  spawn-=dt;
  if(spawn<=0&&spawned<8){Enemy e;e.id=nextId++;e.npc=npc;e.maxHp=e.hp=baseEnemyHp*(100+wave*45)/100;e.x=1.04f+(spawned%2)*.035f;enemies.push_back(e);++spawned;++totalSpawned;spawn=1.35f;}
  for(auto& e:enemies){
   e.hit=std::max(0.f,e.hit-dt);
   if(e.x>.66f)e.x=std::max(.66f,e.x-dt*(.042f+wave*.006f));
   else{e.attack-=dt;if(e.attack<=0){const long long raw=std::max(1LL,maxHp*3/100);const long long hit=std::max(1LL,raw*100/(100+std::min(armor,300LL)));hp=std::max(0LL,hp-hit);++castleHits;e.attack=1.25f;}}
  }
  if(spawned==8&&enemies.empty()){
   if(wave==2)won=true;
   else{++wave;spawned=0;intermission=2.5f;spawn=.4f;}
  }
 }
};
}
