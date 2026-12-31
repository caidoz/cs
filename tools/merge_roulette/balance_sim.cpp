// 합성 전투 밸런스 측정: 번개 5개(룰렛·공격·대포 각 1개) 안에 몬스터를 잡는지, 히어로 검 / 동료 / 대포의
// 피해 지분이 어떤지를 실제 Run 모델로 돌려 본다. 적 체력·공격 곡선은 Func_MergeRoulette.cpp 의
// hpFor/waveHp/waveAttack 을 그대로 옮겼다(상수 330 · 1.17). 동료 power 는 crewData STR 의 성급 중앙값이다.
//   cl /EHsc /std:c++14 /utf-8 tools\merge_roulette\balance_sim.cpp /Fe:output\merge-roulette\balance-sim.exe
#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/MergeTreeData.h"
#include "../../Classes/MergeWaveCurve.h"
#include "../../Classes/BalancePacing.h"
#include "../../Classes/Data/CastleTurretProgression.h"
#include "../../Classes/QACannonTactics.h"
#include "../../Classes/HeroPartyBalance.h"
#include "../../Classes/MergeCrewGrowth.h"
#include "../balance/runtime_profiles.h"
#include "../../Classes/Data/RegionCombatRoster.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <cstring>
#include <cassert>
using namespace MergeRoulette;
static int gHpMul=100;   //MERGE_WAVE_HP_PCT 위에 더 곱해 볼 배율(%)
static long long gPower=81;
static bool gStrategyMode=false;
// 검 값(content/equip_value.tsv 앞 35칸). 같은 별 안 x1.25, 별이 바뀔 때 x2. 합성 단계 L = 별 L 의 첫 검.
static const long long SwordValue[35]={10,13,16,20,24,49,61,76,95,119,238,298,373,466,582,1164,1455,1819,2274,2842,3553,4441,8882,11102,13878,17347,21684,27105,33881,67763,84703,105879,132349,165436,206795};
// SIM_LADDER=old 면 옛 식(단계 배율 GearMulOf, 성마다 공격 x1.28)으로 잰다. 새 식과 비교용.
static bool oldLadder(){static const bool v=std::getenv("SIM_LADDER")&&!std::strcmp(std::getenv("SIM_LADDER"),"old");return v;}
// 성 s 에서 히어로가 든 검: 19성을 35자루에 고르게 편다.
static int stageSwordDetail(int stage){return std::min(34,(stage*34+9)/18);}
static int gBuildBias=-1,gExpansion=-1;
static bool gTargeted=false;
static const BalanceQA::NativeProfile* gNativeProfile=nullptr;
static int modelNpc(int stage,int wave){const auto& r=RegionCombat::Rows[RaidRegionScenery::regionForStage(stage)];const int tier=BossTier(wave);const int slot=wave<4?wave/2:wave<9?1+(wave-5)/2:2+(wave-10)/2;return (tier?r.boss[tier-1]:r.normal[std::max(0,std::min(3,slot))])+std::min(2,(stage%10)/4)*51;}
long long waveHp(int stage,int wave){return MergeWave::waveHp(stage,wave,gPower)*gHpMul/100;}
long long waveAttack(int stage,int wave){return MergeWave::waveAttack(stage,wave);}
// crewData STR 의 성급별 중앙값(★1 15~25, ★2 27~60, ★3 64~180, ★4 194~723, ★5 778~1206, ★6 1295~1498)
static const long long StarPower[7]={0,20,40,110,400,1000,1400};
struct Result { int waves=0; long long hero=0,crew=0,cannon=0,periodic=0; int actions=0,highestCrewStar=0,spins=0,discards=0,finalBossActions=0,finalBuild=9; bool died=false,stuck=false; };
static bool preferredBlock(const Block& b){
    const bool companion=b.family<Roles;
    const int c=b.crew;
    const bool heal=companion&&BattleStrategy::healer(c),shield=companion&&BattleStrategy::shielder(c),area=companion&&BattleStrategy::areaCrew(c),dot=companion&&BattleStrategy::dotCrew(c);
    const int trait=companion?MergeTrees::Trait(c):-1;
    return gBuildBias==0&&(DefensiveGear(b.family)||shield)
        ||gBuildBias==1&&heal||gBuildBias==2&&b.family==Sword
        ||gBuildBias==3&&companion&&(trait==Expose||trait==Inspire)
        ||gBuildBias==4&&area||gBuildBias==5&&companion&&trait==Chill
        ||gBuildBias==6&&dot||gBuildBias==7&&companion&&BattleStrategy::engineer(c)
        ||gBuildBias==8&&companion;
}
static double keepValue(const Block& b){
    double value=(double)(1LL<<(b.level-1));
    if(b.family==Boots)value*=2.5;
    if(preferredBlock(b))value*=3.;
    return value;
}
static bool roleCanFeedPreferred(const Run& run,const Block& b,int star){
    if(b.family>=Roles)return preferredBlock(b);
    if(!run.roster)return false;
    for(int level=std::max(1,star);level<=MaxLevel;++level)for(int n=0;n<run.roster->count[b.family][level];++n){
        Block candidate=b;candidate.crew=run.roster->crew[b.family][level][n];candidate.level=level;if(preferredBlock(candidate))return true;
    }return false;
}
static bool targetedMergePlan(const Run& run,Run& out){
    if(!gTargeted||gBuildBias==9){bool tray;int a,b;return run.automaticMergePlan(out,tray,a,b);}
    for(int tray=0;tray<2;++tray){
        const auto& items=tray?run.tray:run.board;
        for(int i=0;i<(int)items.size();++i)for(int j=0;j<(int)run.board.size();++j){
            if(!tray&&i<=j)continue;const auto& a=items[i];const auto& b=run.board[j];if(!run.mergeable(a,b))continue;
            // Keep a settled specialist when its next authored tier cannot
            // retain that role. No random future identity is inspected.
            if(a.family<Roles&&(preferredBlock(a)||preferredBlock(b))&&!roleCanFeedPreferred(run,a,a.level+1))continue;
            Run trial=run;if(!trial.place(tray!=0,i,b.x,b.y,false))continue;out=trial;return true;
        }
    }return false;
}
static bool retainForIntent(const Run& run,const Block& incoming){
    if(!gTargeted||gBuildBias==9||preferredBlock(incoming))return true;
    int swords=0,topSword=0,supply=0,topDefense=0,inspire=0;
    for(const auto& b:run.board){if(b.family==Sword){++swords;topSword=std::max(topSword,b.level);}if(b.family==Boots)supply+=run.bootSupply(b.level);if(DefensiveGear(b.family))topDefense=std::max(topDefense,b.level);if(b.family<Roles&&MergeTrees::Trait(b.crew)==Inspire)++inspire;}
    if(incoming.family==Sword)return !swords||topSword<2;
    if(incoming.family==Boots)return supply<3;
    if(DefensiveGear(incoming.family))return topDefense<2;
    if(gBuildBias==2&&incoming.family<Roles&&MergeTrees::Trait(incoming.crew)==Inspire&&!inspire)return true;
    return incoming.family<Roles&&roleCanFeedPreferred(run,incoming,incoming.level);
}
static void resolveCards(Run& run,Result& res){
    Run plan;bool fromTray=false;int src=-1,dst=-1;
    if(gBuildBias>=0)while(targetedMergePlan(run,plan))run=plan;
    while(!run.tray.empty()){
        if(!retainForIntent(run,run.tray[0])){run.discard(true,0);++res.discards;continue;}
        if(run.autoPlace(0))continue;
        int replace=-1;double gain=0;
        if(gBuildBias>=0)for(int i=0;i<(int)run.board.size();++i){
            const auto& b=run.board[i];
            if(b.family==Sword||b.family==Boots){int count=0;for(const auto& other:run.board)count+=other.family==b.family;if(count<=1)continue;}
            const double delta=keepValue(run.tray[0])-keepValue(b);if(delta<=gain)continue;
            auto trial=run;if(!trial.discard(false,i)||!trial.autoPlace(0))continue;replace=i;gain=delta;
        }
        if(replace>=0){run.discard(false,replace);assert(run.autoPlace(0));}else run.discard(true,0);
        ++res.discards;
    }
    while(targetedMergePlan(run,plan))run=plan;
    for(const auto& b:run.board)if(b.family<Roles)res.highestCrewStar=std::max(res.highestCrewStar,b.level);
}
static void settleDamageShots(Run& run,Result& res){
    while(run.nextShot<(int)run.shots.size()&&run.enemyHp>0){
        const int family=run.shots[run.nextShot].block.family;
        const long long before=run.monsterHealth()+run.enemyGuard;
        if(!run.step())break;
        const long long delivered=std::max(0LL,before-run.monsterHealth()-run.enemyGuard);
        if(family<0)res.cannon+=delivered;else if(family>=Sword)res.hero+=delivered;else res.crew+=delivered;
    }
}
Result simulate(int stage,int maxStar,long long weapon,int cannonPct,unsigned seed,int useCannon){
    Roster roster;for(int c=0;c<64;++c){const int star=MergeTrees::Star(c);if(star>=1&&star<=maxStar)roster.add(MergeTrees::Role(c),star,c);}
    if(!gNativeProfile){
        if(!oldLadder())weapon=27*SwordValue[stageSwordDetail(stage)]/10;   // 성 s 의 검 한 자루가 히어로 평타
    }
    Stats st;st.weapon=weapon;st.realVitals=true;
    if(!gNativeProfile)for(int l=0;l<MaxLevel;++l)st.weaponBy[l]=oldLadder()?(long long)(weapon*MergeBoard::GearMulOf(0,l+1)):27*SwordValue[MergeTrees::GearDetail(4,stageSwordDetail(stage),l+1)]/10;
    for(int c=0;c<64;++c){st.crew[c].power=StarPower[std::max(1,std::min(6,MergeTrees::Star(c)))];st.crew[c].trait=(Trait)MergeTrees::Trait(c);if(gStrategyMode)st.crew[c].cannonSupportPct=BattleStrategy::engineer(c)?8:0;}
    // SIM_PARTY=3 이면 같이 싸우는 히어로 셋의 체력 합(실제 체력통).
    long long health=(long long)(60*std::pow(1.23,stage))*(std::getenv("SIM_PARTY")?std::atoi(std::getenv("SIM_PARTY")):1);
    st.heroHealth=health;st.heroArmor=health;
    for(int g=0;g<GearCount;++g)for(int l=1;l<=MaxLevel;++l)st.armor[g][l-1]=20*l*health/60;
    if(gNativeProfile){assert(stage==gNativeProfile->stage);st=gNativeProfile->stats;health=st.heroHealth;weapon=st.weapon;roster=gNativeProfile->owned;}
    gPower=HeroPartyBalance::difficultyPower(st,roster,0); // Same captain-based calibration as runtime.
    // Ownership gates initial cards and difficulty, not battle-only higher
    // merge results. Complete the authored ladder only after quoting power.
    if(gNativeProfile)roster=gNativeProfile->eligible;else MergeCrewGrowth::complete(roster,7);
    Run run;run.roster=&roster;run.rng=seed|1;run.stage=stage;
    run.setBattleShape(stage,gExpansion>=0?gExpansion:stage>=8?1:0);
    std::vector<int> pool;for(int r=0;r<Roles;++r)if(roster.has(r,1))pool.push_back(r);for(int f=Sword;f<FamilyCount;++f)pool.push_back(f);
    int weights[FamilyCount];for(int f=0;f<FamilyCount;++f)weights[f]=f<Roles?1:4;
    std::vector<Block> opening;if(gNativeProfile)opening=gNativeProfile->opening;else {Block b;b.family=Sword;opening.push_back(b);}
    if(!run.start(pool,weights,false,false,&opening)){std::printf("start failed\n");return {};}
    run.setVitals(health,st.heroArmor);
    run.enemyHp=run.enemyMax=waveHp(stage,0);run.enemyAttack=waveAttack(stage,0);if(gStrategyMode)run.configureMonster(modelNpc(stage,0));
    Result res;
    auto place=[&](){resolveCards(run,res);};
    place();
    int guard=0;
    while(run.wave<WavesPerStage&&run.stage==stage&&!run.lost&&++guard<2000){
        const long long shell=run.cannonQuote(st,gNativeProfile?gNativeProfile->baseCannon:std::max(1LL,weapon*cannonPct/100));
        const long long preview=run.preview(st);
        bool acted=false;
        const bool built=run.board.size()>=(size_t)std::min(8,run.wave+3);
        const long long best=std::max(preview,useCannon?shell:0LL);
        const long long needed=(run.enemyHp+std::max(1LL,best)-1)/std::max(1LL,best);
        if((built&&(preview>=run.enemyHp||(useCannon&&shell>=run.enemyHp)))||(needed<=run.battleEnergy&&needed>=run.battleEnergy-1)||run.battleEnergy==1||!run.canSpin()){
            const bool tactical=useCannon==2&&QACannonTactics::preferCannon(QACannonTactics::forecast(run,st,shell,false),QACannonTactics::forecast(run,st,shell,true));
            if(tactical||(useCannon==1&&shell>preview)){acted=run.fireCannon(st,shell);}
            else {
                const long long before=run.monsterHealth()+run.enemyGuard;
                acted=run.attack(st);
                // Existing damage-over-time and summons settle before the
                // queued shots. Do not pretend they were captain weapon hits.
                if(acted)res.periodic+=std::max(0LL,before-run.monsterHealth()-run.enemyGuard);
            }
            if(!acted){res.stuck=true;break;}
            run.spendBattleEnergy();++res.actions;if(run.wave==14)++res.finalBossActions;
            settleDamageShots(run,res);
            const bool killed=run.enemyHp==0;
            const int hearts=run.finish();
            run.battleEnergy=std::min((int)Run::BattleEnergyMax,run.battleEnergy+hearts);
            if(killed){run.refillBattleEnergy();++res.waves;if(run.stage==stage){run.enemyHp=run.enemyMax=waveHp(stage,run.wave);run.enemyAttack=waveAttack(stage,run.wave);if(gStrategyMode)run.configureMonster(modelNpc(stage,run.wave));}}
            else if(run.battleEnergy<=0){res.stuck=true;break;}
        } else {
            if(!run.spendBattleEnergy()){res.stuck=true;break;}
            ++res.actions;++res.spins;if(run.wave==14)++res.finalBossActions;
            if(!run.spin()){run.battleEnergy++;res.stuck=true;break;}
            place();
            // Runtime endSpinTurn performs the monster's exchange after landing.
            if(!run.passTurn(st)){res.stuck=true;break;}
            while(run.step()){}
            run.finish();
        }
        if(run.lost){res.died=true;break;}
    }
    res.finalBuild=run.buildType(st);return res;
}
int main(int argc,char** argv){
    BalanceQA::configureCaptainShapes();
    const bool profileMode=argc>2&&std::strcmp(argv[1],"--profile")==0;
    BalanceQA::NativeProfile native;
    if(profileMode){native=BalanceQA::loadNativeProfile(argv[2]);native.applyShapes();gNativeProfile=&native;}
    if(profileMode||(argc>1&&(std::strcmp(argv[1],"--strategies")==0||std::strcmp(argv[1],"--strategies-targeted")==0))){
        const int count=profileMode?(argc>3?std::atoi(argv[3]):128):(argc>2?std::atoi(argv[2]):128);assert(count>=1&&count<=10000);gStrategyMode=true;gTargeted=profileMode||std::strcmp(argv[1],"--strategies-targeted")==0;
        std::fprintf(stderr,"Prepared captain-only stats/owned catalog; actual Run draws, merge ladders, shapes, counters and supply. Visible-card preferences never inspect future RNG. Not natural ownership or player win rates.\n");
        std::puts("stage,capacity,preferred_build,seed,won,waves,actions,spins,discards,boss_actions,final_build,highest_crew_star,hero_damage,crew_damage,cannon_damage,periodic_damage,died,stuck,won_within_boss15");
        for(int stage=profileMode?native.stage:0;stage<(profileMode?native.stage+1:19);++stage){
            for(int expansion:{0,1,2,3,4})for(int build=0;build<10;++build)for(int seed=1;seed<=count;++seed){
                gExpansion=expansion;gBuildBias=build;const auto weapon=(long long)(27*std::pow(1.28,stage));
                const auto r=simulate(stage,std::min(6,1+stage/3),weapon,CastleTurrets::Percent(stage,std::min(5,stage/3)),seed*7919u,2);
                std::printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%lld,%lld,%lld,%lld,%d,%d,%d\n",stage,16+4*expansion,build,seed,r.waves==15,r.waves,r.actions,r.spins,r.discards,r.finalBossActions,r.finalBuild,r.highestCrewStar,r.hero,r.crew,r.cannon,r.periodic,r.died,r.stuck,r.waves==15&&r.finalBossActions<=15);
            }
            std::fprintf(stderr,"DONE stage %d\n",stage);std::fflush(stdout);
        }return 0;
    }
    gStrategyMode=argc>3&&std::atoi(argv[3])!=0;
    const int cannonPct=argc>1?std::atoi(argv[1]):0;gHpMul=argc>2?std::atoi(argv[2]):100;
    struct Case{const char* name;int stage;int maxStar;long long weapon;};
    const Case cases[]={{"1성 · ★1~2 동료 · 공격 27",0,2,27},{"1성 · ★1~4 동료 · 공격 27",0,4,27},
                        {"3성 · ★1~4 동료 · 공격 60",2,4,60},{"5성 · ★1~6 동료 · 공격 120",4,6,120}};
    std::printf("HeroGearPct=%d cannon override=%d%% curve=%d%% x%d%% powerBase=%d (100 seeds; model fixture, not live inventory)\n",(int)Run::HeroGearPct,cannonPct,(int)MERGE_WAVE_HP_PCT,gHpMul,(int)MERGE_POWER_BASE);
    if(gStrategyMode)std::puts("STRATEGY: authored regional NPC parts, owned-only difficulty and eligible battle-only merge tiers, support utilities and cannon quote; prepared progression model, not natural account acquisition");
    std::vector<Case> probes(std::begin(cases),std::end(cases));
    for(int stage=1;stage<19;++stage)probes.push_back({"progression",stage,std::min(6,1+stage/3),(long long)(27*std::pow(1.28,stage))});
    for(const Case& c:probes)for(int useCannon=0;useCannon<3;++useCannon){
        double waves=0,hero=0,crew=0,cannon=0,periodic=0,actions=0;int died=0,stuck=0;const int N=100;
        const int turret=cannonPct?cannonPct:CastleTurrets::Percent(c.stage,std::min(5,c.stage/3));
        for(unsigned s=1;s<=N;++s){Result r=simulate(c.stage,c.maxStar,c.weapon,turret,s*7919u,useCannon);
            waves+=r.waves;hero+=r.hero;crew+=r.crew;cannon+=r.cannon;periodic+=r.periodic;actions+=r.actions;died+=r.died;stuck+=r.stuck;}
        const double total=std::max(1.0,hero+crew+cannon+periodic);
        std::printf("%-28s stage=%02d turret=%d%% %s | 웨이브 %.1f/15  행동 %.0f  실제 피해 지분 히어로 %2.0f%% 동료 %2.0f%% 대포 %2.0f%% 지속/소환 %2.0f%%  사망 %d 교착 %d / %d\n",
            c.name,c.stage+1,turret,useCannon==2?"대포 전술":useCannon?"대포 O":"대포 X",waves/N,actions/N,100*hero/total,100*crew/total,100*cannon/total,100*periodic/total,died,stuck,N);
    }
    return 0;
}
