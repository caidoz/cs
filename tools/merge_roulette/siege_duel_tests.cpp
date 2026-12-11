#include "../balance/runtime_profiles.h"
#include "../../Classes/SiegeVitals.h"
#include "../../Classes/SiegeOpponentPolicy.h"
#include <cstdio>
#include <vector>
using namespace MergeRoulette;
static void arrange(Run& r){
 for(int pass=0;pass<12;++pass){
  bool merged=false;
  for(int i=0;i<(int)r.board.size()&&!merged;++i)for(int j=0;j<(int)r.board.size()&&!merged;++j)if(i!=j&&r.mergeable(r.board[i],r.board[j])){
   const auto before=r.mergeSeq;if(r.place(false,i,r.board[j].x,r.board[j].y,false)&&r.mergeSeq!=before)merged=true;
  }
  if(!merged)break;
 }
}
static void resolve(Run& r){
 int safety=0;
 while(!r.tray.empty()){
  assert(++safety<100);bool merged=false;
  for(int j=0;j<(int)r.board.size()&&!merged;++j)if(r.mergeable(r.tray.front(),r.board[j]))merged=r.place(true,0,r.board[j].x,r.board[j].y,false);
  if(!merged&&!r.autoPlace(0)){
   int discard=-1;for(int i=0;i<(int)r.board.size();++i)if(DefensiveGear(r.board[i].family)){discard=i;break;}
   if(discard>=0)assert(r.discard(false,discard));else assert(r.discard(true,0));
  }
  arrange(r);
 }
 assert(r.boardResolved());
}
static Run opening(int stage,int grid,unsigned seed,Roster& roster,const std::vector<Block>& weapons){
 Run r;r.stage=stage;r.setBattleShape(stage,grid);r.rng=seed;r.roster=&roster;
 std::vector<int> pool={Sword,Helm,Armor,Gloves,Pants,Boots};for(int role=0;role<Roles;++role)if(roster.has(role,1))pool.push_back(role);
 std::vector<Block> captain;for(const auto& b:weapons)if(b.weaponHero==0)captain.push_back(b);
 assert(captain.size()==1&&r.start(pool,nullptr,false,false,&captain));return r;
}
static void prepare(Run& r,int draws){
 for(int n=0;n<draws;++n){assert(r.spendBattleEnergy());assert(r.spin());resolve(r);}
}
static void perform(Run& r,const Stats& st,long long raw,bool cannon){
 const long long shell=r.cannonQuote(st,SiegeVitals::artillery(raw,r.stage));
 assert(cannon?r.fireCannon(st,shell):r.attack(st));assert(r.spendBattleEnergy());
 while(r.step()){}r.finish(); // PVP discards boots/kill supply recovery.
}
static Stats profile(long long unit,int heroes){
 Stats s;s.realVitals=true;s.weapon=unit;s.heroHealth=unit*8;s.heroArmor=unit;
 for(int h=0;h<2;++h)s.partyAttack[h]=h+1<heroes?unit:0;
 for(int c=0;c<64;++c){s.crew[c].power=unit/2;s.crew[c].trait=(Trait)MergeTrees::Trait(c);s.crew[c].cannonSupportPct=BattleStrategy::engineer(c)?8:0;}
 for(int g=0;g<GearCount;++g)for(int l=0;l<MaxLevel;++l)s.armor[g][l]=unit*(l+1)/2;
 return s;
}
static FILE* duelLog=nullptr;
static void duel(int stage,int grid,int heroes,unsigned seed,Stats st,Roster& owned,const std::vector<Block>& weapons,long long raw){
 Run sides[2]={opening(stage,grid,seed,owned,weapons),opening(stage,grid,seed^0x9E3779B9u,owned,weapons)};
 const long long hit=std::max(st.weapon*Run::HeroGearPct/100,std::max(sides[0].preview(st),sides[1].preview(st)));
 const auto q=SiegeVitals::profile(st.heroHealth,st.heroArmor,stage,stage*2);
 for(auto& r:sides){r.setVitals(q.total(),q.guard);r.enemyHp=r.enemyMax=q.total();r.enemyAttack=0;}
 SiegeOpponent::Mind minds[2];for(int i=0;i<2;++i)minds[i].begin(seed+i*987);
 int actions[2]={},attacks[2]={},draws[2]={},cannons[2]={};
 auto verdict=SiegeVitals::Ongoing;
 for(int turn=0;turn<10&&verdict==SiegeVitals::Ongoing;++turn){
  const int side=turn%2;auto& r=sides[side];auto& other=sides[1-side];
  if(r.battleEnergy<=0)continue;
  r.resting=r.lives<=q.castle;other.resting=other.lives<=q.castle;
  r.enemyHp=other.lives;r.enemyGuard=r.enemyGuardMax=SiegeOpponent::equipmentGuard(other,st);
  arrange(r);
  const long long shell=r.cannonQuote(st,SiegeVitals::artillery(raw,r.stage));
  const long long incoming=SiegeOpponent::incomingDamage(other,st,raw,r,st);
  const auto decision=SiegeOpponent::decide(r,st,shell,incoming,minds[side]);
  const int before=r.battleEnergy;
  if(decision.action==SiegeOpponent::Grow){prepare(r,1);++draws[side];}
  else{perform(r,st,raw,decision.action==SiegeOpponent::Cannon);if(decision.action==SiegeOpponent::Attack)++attacks[side];else ++cannons[side];}
  minds[side].remember(decision.action);assert(r.battleEnergy==before-1);++actions[side];
  other.lives=r.enemyHp;other.enemyHp=r.lives;
  verdict=SiegeVitals::budget(sides[0].lives,sides[0].maxLives,sides[1].lives,sides[1].maxLives,sides[0].battleEnergy,sides[1].battleEnergy);
 }
 assert(verdict!=SiegeVitals::Ongoing&&actions[0]<=5&&actions[1]<=5);
 const int winner=verdict==SiegeVitals::AttackerWin?0:1;
 std::fprintf(duelLog,"%d,%d,%d,%u,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",stage,16+4*grid,heroes,seed,winner,actions[0],actions[1],attacks[0],attacks[1],draws[0],draws[1],cannons[0],cannons[1],sides[0].lives>0&&sides[1].lives>0);
}
static void sample(int stage,int grid,int heroes,unsigned seed,Stats st,Roster& owned,const std::vector<Block>& weapons,long long raw,const char* source){
 auto r=opening(stage,grid,seed,owned,weapons);const auto frozen=r.encode();
 const long long hit=std::max(st.weapon*Run::HeroGearPct/100,r.preview(st));
 const auto q=SiegeVitals::profile(st.heroHealth,st.heroArmor,stage,stage*2);r.setVitals(q.total(),q.guard);r.enemyHp=r.enemyMax=q.total();r.enemyAttack=0;
 const auto defender=r;
 assert(SiegeVitals::artillery(raw*2,stage)>=SiegeVitals::artillery(raw,stage));
 prepare(r,2);assert(r.battleEnergy==3);
 int attacks=0;
 while(r.enemyHp>0&&r.battleEnergy>0){
  auto target=defender;target.resting=r.enemyHp<=q.castle;
  r.enemyGuard=r.enemyGuardMax=SiegeOpponent::equipmentGuard(target,st);
  perform(r,st,raw,false);++attacks;
 }
 assert(r.battleEnergy==3-attacks&&r.boardResolved());
 std::printf("%s,%d,%d,%d,%u,%lld,%lld,%d,%d,%d\n",source,stage,16+grid*4,heroes,seed,hit,q.total(),attacks,r.enemyHp<=0,r.battleEnergy);
}
int main(int argc,char** argv){
 duelLog=std::fopen("output/siege-duel/duels.csv","w");assert(duelLog);
 std::fprintf(duelLog,"castle,cells,heroes,seed,winner,actions0,actions1,attacks0,attacks1,draws0,draws1,cannons0,cannons1,budget_verdict\n");
 assert(SiegeVitals::budget(30,100,20,100,0,0)==SiegeVitals::AttackerWin);
 assert(SiegeVitals::budget(20,100,20,100,0,0)==SiegeVitals::DefenderWin);
 assert(SiegeVitals::budget(40,200,20,100,0,0)==SiegeVitals::DefenderWin);
 assert(SiegeVitals::budget(30,100,20,100,0,1)==SiegeVitals::Ongoing);
 for(int energy:{1,2,3,4,5})for(unsigned seed=1;seed<=100;++seed){
  Run r;r.choosing=false;r.setVitals(1000,0);r.enemyHp=r.enemyMax=10000;r.battleEnergy=energy;
  Block b;b.family=Sword;b.level=1;b.x=b.y=0;r.board={b};Stats s;s.weapon=10;
  SiegeOpponent::Mind mind;mind.begin(seed);if(energy==1)assert(SiegeOpponent::decide(r,s,10,0,mind).action!=SiegeOpponent::Grow);
 }
 std::puts("source,castle,cells,heroes,seed,opening_hit,hp,formation_attacks_after_two_draws,kill,remaining_energy");
 for(int stage=0;stage<19;++stage)for(int grid=0;grid<5;++grid)for(int heroes=1;heroes<=3;++heroes){
  BalanceQA::configureCaptainShapes();const auto s=profile(20+stage*40,heroes);Roster roster;
  for(int c=0;c<64;++c)if(MergeTrees::OwnerHero(c)<heroes)roster.add(MergeTrees::Role(c),MergeTrees::Star(c),c);
  std::vector<Block> weapons;for(int h=0;h<heroes;++h){Block b;b.family=Sword;b.level=1;b.weaponHero=h;weapons.push_back(b);}
  for(unsigned seed=1;seed<=32;++seed)sample(stage,grid,heroes,seed,s,roster,weapons,s.weapon*CastleTurrets::Percent(stage,5)/100,"declared-model");
  for(unsigned seed=1;seed<=16;++seed)duel(stage,grid,heroes,seed,s,roster,weapons,s.weapon*CastleTurrets::Percent(stage,5)/100);
 }
 for(int n=1;n<argc;++n){auto p=BalanceQA::loadNativeProfile(argv[n]);p.applyShapes();
  const int heroes=1+(p.stats.partyAttack[0]>0)+(p.stats.partyAttack[1]>0);
  for(int grid=0;grid<4;++grid)for(unsigned seed=1;seed<=64;++seed)sample(p.stage,grid,heroes,seed,p.stats,p.owned,p.opening,p.baseCannon,"retained-native-profile");
 }
 std::fclose(duelLog);
}
