#include "../../Classes/QACannonTactics.h"
#include "../../Classes/Data/CastleTurretProgression.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run board(int swords,bool supply=false){
 Run r;r.choosing=false;r.enemyHp=r.enemyMax=100000;r.enemyAttack=1;
 r.setBattleShape(0,0);r.setVitals(10000,0);
 for(int i=0;i<swords;++i){Block b;b.family=Sword;b.level=1;b.x=i;b.y=0;r.board.push_back(b);}
 if(supply){Block b;b.family=Boots;b.level=1;b.x=3;b.y=0;r.board.push_back(b);}return r;
}
int main(){
 for(int g=0;g<GearCount;++g)for(int lv=1;lv<=MaxLevel;++lv)MergeBoard::SetGearShape(g,lv,1,1);
 Stats st;st.weapon=100;st.realVitals=true;
 const long long oldShell=200,newShell=CastleTurrets::Percent(0,0);
 assert(newShell==350&&CastleTurrets::Percent(0,5)==850&&CastleTurrets::Percent(18,5)==4815);
 for(int c=0;c<19;++c){for(int lv=1;lv<=5;++lv)assert(CastleTurrets::Percent(c,lv)>CastleTurrets::Percent(c,lv-1));if(c<18)assert(CastleTurrets::Percent(c,5)==CastleTurrets::Percent(c+1,0));}
 auto r=board(1);const auto saved=r.encode();
 auto a=QACannonTactics::forecast(r,st,newShell,false),c=QACannonTactics::forecast(r,st,newShell,true);
 assert(a.damage==300&&c.damage==350&&a.energy==4&&c.energy==4);
 assert(!QACannonTactics::preferCannon(a,QACannonTactics::forecast(r,st,oldShell,true)));
 assert(QACannonTactics::preferCannon(a,c)&&r.encode()==saved);
 std::puts("PASS sparse board: old attack/cannon=300/200, new=300/350; same one supply and one counter, source unchanged");
 r=board(2);a=QACannonTactics::forecast(r,st,newShell,false);c=QACannonTactics::forecast(r,st,newShell,true);
 assert(a.damage==600&&!QACannonTactics::preferCannon(a,c));
 r=board(1);r.enemyGuard=r.enemyGuardMax=1000;
 a=QACannonTactics::forecast(r,st,newShell,false);c=QACannonTactics::forecast(r,st,newShell,true);
 assert(a.damage==300&&c.damage==700&&QACannonTactics::preferCannon(a,c));
 std::puts("PASS developed board favors attack; cannon retains double shield damage");
 r=board(1,true);r.battleEnergy=1;
 a=QACannonTactics::forecast(r,st,newShell,false);c=QACannonTactics::forecast(r,st,newShell,true);
 assert(a.energy==1&&c.energy==0&&!QACannonTactics::preferCannon(a,c));
 r.enemyHp=r.enemyMax=340;
 a=QACannonTactics::forecast(r,st,newShell,false);c=QACannonTactics::forecast(r,st,newShell,true);
 assert(!a.lethal&&c.lethal&&QACannonTactics::preferCannon(a,c));
 r.enemyHp=r.enemyMax=250;a=QACannonTactics::forecast(r,st,newShell,false);c=QACannonTactics::forecast(r,st,newShell,true);
 assert(a.lethal&&c.lethal&&!QACannonTactics::preferCannon(a,c));
 std::puts("PASS supply-aware choice preserves boots recovery, allows last-supply cannon kill, avoids unnecessary cannon on attack kill");
 r=board(1);st.partyAttack[0]=80;st.partyAttack[1]=120;
 assert(r.preview(st)==500);auto exact=r;assert(exact.attack(st));while(exact.step()){}
 assert(r.enemyHp-exact.enemyHp==r.preview(st));
 std::puts("PASS attack preview includes both automatic heroes and matches actual turn contacts");
}
