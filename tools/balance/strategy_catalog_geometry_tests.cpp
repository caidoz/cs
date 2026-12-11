// Prepared-layout legality across the authored captain weapon catalog.
// This deliberately makes no natural acquisition or win-rate assertion.
#define main previous_strategy_test_main
#include "../merge_roulette/strategy_tests.cpp"
#undef main
int main(){
 int cases=0;
 for(int detail=0;detail<=34;++detail){
  BalanceQA::configureCaptainShapes(detail);
  for(int stage=0;stage<19;++stage)for(int grid=0;grid<=4;++grid)for(int build=0;build<10;++build){
   const auto st=stats(100);Run r=fixture(build,stage,grid,st);assert(r.boardResolved());
   const auto before=r.encode();Run cold;assert(cold.decode(before)&&cold.boardResolved());
   assert(cold.encode()==before&&cold.preview(st)==r.preview(st)&&r.encode()==before);++cases;
  }
 }
 assert(cases==33250);
 std::printf("PASS %d legal prepared strategy layouts and exact cold model forecasts across captain details 0..34, 19 stages and 16/20/24/28/32 cells; shared native catalog, no owned items granted\n",cases);
}
