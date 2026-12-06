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
#include <cmath>
#include <cstdio>
#include <map>
using namespace MergeRoulette;
static int gHpMul=100;   //MERGE_WAVE_HP_PCT 위에 더 곱해 볼 배율(%)
static long long gPower=81;
long long waveHp(int stage,int wave){return MergeWave::waveHp(stage,wave,gPower)*gHpMul/100;}
long long waveAttack(int stage,int wave){return MergeWave::waveAttack(stage,wave);}
// crewData STR 의 성급별 중앙값(★1 15~25, ★2 27~60, ★3 64~180, ★4 194~723, ★5 778~1206, ★6 1295~1498)
static const long long StarPower[7]={0,20,40,110,400,1000,1400};
struct Result { int waves=0; long long hero=0,crew=0,cannon=0; int actions=0; bool died=false,stuck=false; };
Result simulate(int stage,int maxStar,long long weapon,int cannonPct,unsigned seed,int useCannon){
    Roster roster;for(int c=0;c<64;++c){const int star=MergeTrees::Star(c);if(star>=1&&star<=maxStar)roster.add(MergeTrees::Role(c),star,c);}
    Stats st;st.weapon=weapon;st.realVitals=true;
    for(int c=0;c<64;++c){st.crew[c].power=StarPower[std::max(1,std::min(6,MergeTrees::Star(c)))];st.crew[c].trait=(Trait)MergeTrees::Trait(c);}
    const long long health=(long long)(60*std::pow(1.23,stage));
    st.heroHealth=health;st.heroArmor=health;
    for(int g=0;g<GearCount;++g)for(int l=1;l<=MaxLevel;++l)st.armor[g][l-1]=20*l*health/60;
    gPower=HeroPartyBalance::difficultyPower(st,roster,0); // Same captain-based calibration as runtime.
    Run run;run.roster=&roster;run.rng=seed|1;run.stage=stage;
    run.setBattleShape(stage,stage>=8?1:0);
    std::vector<int> pool;for(int r=0;r<Roles;++r)if(roster.has(r,1))pool.push_back(r);for(int f=Sword;f<FamilyCount;++f)pool.push_back(f);
    int weights[FamilyCount];for(int f=0;f<FamilyCount;++f)weights[f]=f<Roles?1:4;
    if(!run.start(pool,weights)){std::printf("start failed\n");return {};}
    run.setVitals(health,health);
    run.enemyHp=run.enemyMax=waveHp(stage,0);run.enemyAttack=waveAttack(stage,0);
    Result res;
    auto place=[&](){
        while(!run.tray.empty()){if(!run.autoPlace(0))run.tray.erase(run.tray.begin());}
        Run plan;bool fromTray=false;int src=-1,dst=-1;
        while(run.automaticMergePlan(plan,fromTray,src,dst))run=plan;
    };
    place();
    int guard=0;
    while(run.wave<WavesPerStage&&run.stage==stage&&!run.lost&&++guard<2000){
        const long long shell=std::max(1LL,weapon*cannonPct/100);
        const long long preview=run.preview(st);
        bool acted=false;
        const bool built=run.board.size()>=(size_t)std::min(8,run.wave+3);
        const long long best=std::max(preview,useCannon?shell:0LL);
        const long long needed=(run.enemyHp+std::max(1LL,best)-1)/std::max(1LL,best);
        if((built&&(preview>=run.enemyHp||(useCannon&&shell>=run.enemyHp)))||(needed<=run.battleEnergy&&needed>=run.battleEnergy-1)||run.battleEnergy==1||!run.canSpin()){
            const bool tactical=useCannon==2&&QACannonTactics::preferCannon(QACannonTactics::forecast(run,st,shell,false),QACannonTactics::forecast(run,st,shell,true));
            if(tactical||(useCannon==1&&shell>preview)){acted=run.fireCannon(st,shell);if(acted)res.cannon+=std::min(shell,run.enemyHp);}
            else {
                acted=run.attack(st);
                if(acted)for(const Shot& s:run.shots){const long long d=s.damage;if(s.block.family>=Sword)res.hero+=d;else res.crew+=d;}
            }
            if(!acted){res.stuck=true;break;}
            run.spendBattleEnergy();++res.actions;
            while(run.step()){}
            const bool killed=run.enemyHp==0;
            const int hearts=run.finish();
            run.battleEnergy=std::min((int)Run::BattleEnergyMax,run.battleEnergy+hearts);
            if(killed){run.refillBattleEnergy();++res.waves;if(run.stage==stage){run.enemyHp=run.enemyMax=waveHp(stage,run.wave);run.enemyAttack=waveAttack(stage,run.wave);}}
            else if(run.battleEnergy<=0){res.stuck=true;break;}
        } else {
            if(!run.spendBattleEnergy()){res.stuck=true;break;}
            ++res.actions;
            if(!run.spin()){run.battleEnergy++;res.stuck=true;break;}
            place();
            // Runtime endSpinTurn performs the monster's exchange after landing.
            if(!run.passTurn(st)){res.stuck=true;break;}
            while(run.step()){}
            run.finish();
        }
        if(run.lost){res.died=true;break;}
    }
    return res;
}
int main(int argc,char** argv){
    const int widths[]={0,1,2,3,2,5,3},heights[]={0,1,1,1,2,1,2};
    for(int gear=0;gear<GearCount;++gear)for(int lv=1;lv<=MaxLevel;++lv)MergeBoard::SetGearShape(gear,lv,widths[lv],heights[lv]);
    const int cannonPct=argc>1?std::atoi(argv[1]):0;gHpMul=argc>2?std::atoi(argv[2]):100;
    struct Case{const char* name;int stage;int maxStar;long long weapon;};
    const Case cases[]={{"1성 · ★1~2 동료 · 공격 27",0,2,27},{"1성 · ★1~4 동료 · 공격 27",0,4,27},
                        {"3성 · ★1~4 동료 · 공격 60",2,4,60},{"5성 · ★1~6 동료 · 공격 120",4,6,120}};
    std::printf("HeroGearPct=%d cannon override=%d%% curve=%d%% x%d%% powerBase=%d (100 seeds; model fixture, not live inventory)\n",(int)Run::HeroGearPct,cannonPct,(int)MERGE_WAVE_HP_PCT,gHpMul,(int)MERGE_POWER_BASE);
    std::vector<Case> probes(std::begin(cases),std::end(cases));
    for(int stage=1;stage<19;++stage)probes.push_back({"progression",stage,std::min(6,1+stage/3),(long long)(27*std::pow(1.28,stage))});
    for(const Case& c:probes)for(int useCannon=0;useCannon<3;++useCannon){
        double waves=0,hero=0,crew=0,cannon=0,actions=0;int died=0,stuck=0;const int N=100;
        const int turret=cannonPct?cannonPct:CastleTurrets::Percent(c.stage,std::min(5,c.stage/3));
        for(unsigned s=1;s<=N;++s){Result r=simulate(c.stage,c.maxStar,c.weapon,turret,s*7919u,useCannon);
            waves+=r.waves;hero+=r.hero;crew+=r.crew;cannon+=r.cannon;actions+=r.actions;died+=r.died;stuck+=r.stuck;}
        const double total=std::max(1.0,hero+crew+cannon);
        std::printf("%-28s stage=%02d turret=%d%% %s | 웨이브 %.1f/15  행동 %.0f  지분 히어로 %2.0f%% 동료 %2.0f%% 대포 %2.0f%%  사망 %d 교착 %d / %d\n",
            c.name,c.stage+1,turret,useCannon==2?"대포 전술":useCannon?"대포 O":"대포 X",waves/N,actions/N,100*hero/total,100*crew/total,100*cannon/total,died,stuck,N);
    }
    return 0;
}
