// Controlled role and pressure comparisons using the actual turn model.
// Prepared cards are explicitly not inventory acquisition or physical play.
#define main previous_strategy_test_main
#include "../merge_roulette/strategy_tests.cpp"
#undef main
int main(){
 BalanceQA::configureCaptainShapes();
 std::puts("boss,stage,pressure,capacity,build,policy,won,actions,cannon,hp_before_finish_pct,healing,damage,starting_cards,engineering_pct,base_cannon,final_hp_pct,min_hp_pct,died,supply_stop,budget_stop");
 for(int boss=0;boss<10;++boss){
  int stage=-1;for(int s=0;s<19;++s)if(RaidRegionScenery::regionForStage(s)==boss){stage=s;break;}assert(stage>=0);
  for(int pressure:{100,250,500,1000})for(int grid:{0,4})for(int baseCannon:{850,2500,4800})for(int build=0;build<10;++build)for(int policy=0;policy<3;++policy){
   auto st=stats(100);auto r=fixture(build,stage,grid,st);
   // Same captain and reference boss budget across kinds. Only authored kind
   // health and attack modifiers, NPC actions and selected build differ.
   r.enemyHp=r.enemyMax=30000LL*BattleStrategy::boss(boss).health/100;
   r.enemyAttack=100LL*pressure/100;
   r.lives=st.heroHealth;const int startStage=r.stage,cells=(int)r.board.size();
   int actions=0,cannon=0;long long hp=r.lives,minHp=r.lives,healing=0,damage=0;
   while(r.stage==startStage&&!r.lost&&actions<15&&r.battleEnergy>0){
    const auto shell=r.cannonQuote(st,baseCannon);
    auto a=QACannonTactics::forecast(r,st,shell,false),c=QACannonTactics::forecast(r,st,shell,true);
    bool fire=policy==2||(policy==0&&QACannonTactics::preferCannon(a,c));
    if(!(fire?r.fireCannon(st,shell):r.attack(st)))break;
    assert(r.spendBattleEnergy());long long before=r.monsterHealth();while(r.step()){}
    damage+=before-r.monsterHealth();healing+=std::min(r.effects.healing,r.maxLives-r.lives);hp=r.lives;
    int supply=r.finish();r.battleEnergy=std::min((int)Run::BattleEnergyMax,r.battleEnergy+supply);r.finishSupplies();minHp=std::min(minHp,r.lives);++actions;cannon+=fire;
   }
   const bool unfinished=r.stage==startStage;
   std::printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%lld,%lld,%lld,%d,%d,%d,%lld,%lld,%d,%d,%d\n",boss,stage,pressure,16+grid*4,build,policy,!unfinished,actions,cannon,hp*100/r.maxLives,healing,damage,cells,r.cannonSupport(st),baseCannon,r.lives*100/r.maxLives,minHp*100/r.maxLives,unfinished&&r.lives==0,unfinished&&r.battleEnergy==0,unfinished&&!r.lost&&actions==15);
  }
 }
}
