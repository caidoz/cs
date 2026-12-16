#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/MergeWaveCurve.h"
#include "../../Classes/EnemyStatusIdentity.h"
#include <fstream>
#include <set>
#include <string>

// Read-only design export: execute the shipped rules rather than copying their
// roster/period/element logic into the spreadsheet generator.
int main(int argc,char** argv){
 if(argc!=2)return 2;
 const std::string dir=argv[1];std::ofstream waves(dir+"/encounters.tsv"),units(dir+"/monsters.tsv"),matchups(dir+"/matchups.tsv");
 if(!waves||!units||!matchups)return 3;
 waves<<"stage\tregion\twave\tcount\tleader\tescort1\tescort2\tpattern_leader\tpattern_escort1\tpattern_escort2\tstrategy\tboss_tier\thp_reference\tattack_base\tpower_reference\n";
 std::set<int> ids;
 for(int s=0;s<19;++s)for(int w=0;w<15;++w){
  const int n=RegionalEncounter::count(s,w),leader=RegionalEncounter::npc(s,w),e1=n>1?RegionalEncounter::npc(s,w,1):-1,e2=n>2?RegionalEncounter::npc(s,w,2):-1;
  waves<<s<<'\t'<<RegionalEncounter::region(s)<<'\t'<<w+1<<'\t'<<n<<'\t'<<leader<<'\t'<<e1<<'\t'<<e2<<'\t'<<RegionalEncounter::pattern(s,w,leader)<<'\t'<<(e1<0?-1:RegionalEncounter::pattern(s,w,e1))<<'\t'<<(e2<0?-1:RegionalEncounter::pattern(s,w,e2))<<'\t'<<(w==14?BattleStrategy::kind(RegionalEncounter::region(s)):-1)<<'\t'<<MergeWave::bossTier(w)<<'\t'<<MergeWave::waveHp(s,w,MERGE_POWER_BASE)<<'\t'<<MergeWave::waveAttack(s,w)<<'\t'<<MERGE_POWER_BASE<<'\n';
  ids.insert(leader);if(e1>=0)ids.insert(e1);if(e2>=0)ids.insert(e2);
 }
 units<<"npc\tspecies\tcmf\telement\tstatus\tstatus_chance\tweapons\tactions\thits\tdefense_wave1\tdefense_wave5\tdefense_wave10\tdefense_wave15\trecovery_wave15\n";
 matchups<<"npc\tphysical\tfire\tfrost\tthunder\tholy\tdark\n";
 for(int npc:ids){
  const auto l=MonsterParts::loadout(npc,14);const auto status=EnemyStatusIdentity::get(npc);
  units<<npc<<'\t'<<EnemyStatusIdentity::species(npc)<<'\t'<<MonsterParts::enemy(npc)->cmf<<'\t'<<CombatElement::affinity(npc)<<'\t'<<status.status<<'\t'<<status.chancePct<<'\t'<<l.weaponCount<<'\t';
  for(int i=0;i<l.weaponCount;++i){if(i)units<<" / ";units<<MonsterParts::action(npc,i).name;}
  units<<'\t';for(int i=0;i<l.weaponCount;++i){if(i)units<<" / ";units<<MonsterParts::action(npc,i).hits;}
  for(int wave:{0,4,9,14})units<<'\t'<<MonsterParts::defensePct(MonsterParts::loadout(npc,wave));
  units<<'\t'<<l.weight[MonsterParts::Recovery]<<'\n';
  matchups<<npc;for(int e=0;e<CombatElement::Count;++e)matchups<<'\t'<<CombatElement::percent(npc,e);matchups<<'\n';
 }
 return 0;
}
