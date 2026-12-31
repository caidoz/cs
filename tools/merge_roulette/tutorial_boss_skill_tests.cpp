#include "../../Classes/TutorialBossSkill.h"
#include <cassert>
#include <fstream>
#include <iterator>
#include <iostream>
using namespace MergeRoulette;
Stats stats(){Stats s;s.weapon=54;s.weaponBy[0]=54;s.realVitals=true;s.crew[3].heroSkill=true;s.crew[3].casterHero=0;s.crew[3].weaponPercentBps=20000;s.crew[3].power=108;return s;}
Run fixture(){Run r;r.choosing=false;r.stage=0;r.wave=2;r.enemyHp=r.enemyMax=520;r.setVitals(67,0);r.lives=24;r.battleEnergy=3;Block sword;sword.family=Sword;sword.x=sword.y=0;Block skill;skill.family=0;skill.crew=3;skill.x=1;skill.y=0;r.board={sword,skill};assert(r.attack(stats()));return r;}
void verify(Run r){const auto hp=r.enemyHp,lives=r.lives;const auto energy=r.battleEnergy;const auto rng=r.rng;assert(TutorialBossSkill::commit(r,3));assert(r.enemyHp==hp&&r.lives==lives&&r.battleEnergy==energy&&r.rng==rng&&r.nextShot==0);int skill=-1;for(int i=0;i<(int)r.shots.size();++i)if(r.shots[i].block.crew==3){skill=i;break;}assert(skill>=0);for(int i=0;i<skill;++i)assert(r.step()&&r.enemyHp>0);const auto before=r.enemyHp;assert(r.planContact(skill)&&r.enemyHp==before&&r.contactDamage==before);const std::string wire=r.encode();Run restored;assert(restored.decode(wire));restored.deliverContact(restored.contactDamage,restored.contactGuard);assert(restored.enemyHp==0&&restored.lives==lives);}
int main(){verify(fixture());{auto current=fixture();current.campaignStage=0;current.prepareEncounterPlan();current.enemyHp=current.enemyMax=current.plannedHealthBudget(2);assert(current.enemyMax==2600);verify(current);}for(int mode=0;mode<5;++mode){Run r=fixture();if(mode==0)r.wave=1;if(mode==1)r.stage=1;if(mode==2)r.nextShot=1;if(mode==3)r.attacking=false;if(mode==4)for(auto& shot:r.shots)if(shot.block.crew==3)shot.skillActive=false;const auto before=r.encode();assert(!TutorialBossSkill::commit(r,3)&&r.encode()==before);}
std::ifstream f("output/tutorial-phone-diagnosis-20261231/run.txt");if(f){std::string wire((std::istreambuf_iterator<char>(f)),{});Run r;assert(r.decode(wire));assert(r.enemyHp==358&&r.lives==24&&r.wave==2);assert(r.attack(stats()));verify(r);}
std::cout<<"PASS tutorial skill defeats boss only at actual contact; exact queued save roundtrip; no HP/energy grant; normal waves and committed actions unchanged; captured phone fight preserved\n";}
