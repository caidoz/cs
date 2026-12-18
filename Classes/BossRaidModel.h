#pragma once
//---- 보스 습격의 규칙 (엔진을 모른다) ----
//
//턴도 판도 없다. 동료와 히어로는 저마다의 쿨타임이 차면 쏘고, 거대 보스 하나가
//오른쪽에 서서 성을 내려치며, 작은 적이 끊임없이 걸어온다.
//  · 졸병은 히어로를 치고, 히어로가 쓰러지면 성까지 와서 친다. 판은 끝나지 않는다.
//  · 보스는 늘 성을 친다. 성 체력이 0 이면 진다. 보스 체력이 0 이면 이긴다.
//step() 한 번의 일은 events 에 남고 화면이 그것을 읽어 보여 준다.
#include <algorithm>
#include <cmath>
#include <vector>
#include "BalancePacing.h"
#include "BattleStrategy.h"
#include "BattleStatusView.h"
#include "BossAttackRules.h"
#include "CounterStrikeBudget.h"
#include "Data/BossRaidRules.h"
#include "Data/BossRaidWaves.h"

namespace BossRaid {

struct Fighter { long long damage = 1; float interval = 3.f, timer = 0.f; int crew=-1,star=1; };
enum EventType { Fire, Hit, Death, Spawn, Windup, CastleHit, HeroHit, HeroDown, Won, Lost, HeartFire, CannonFire, Restored };
constexpr int HeartSource=-2;
constexpr int PeriodicSource=-4; // Scheduled status ticks share the existing saved shot journal.
constexpr int CannonSource=-3;   //성의 대포
constexpr int EnemyBurstSource=-5; // Saved enemy contacts; never friendly projectiles.
//source: 동료 번호(0..) 또는 히어로(-1). 적의 행동이면 적 번호.
struct Event { int type = 0, source = 0, target = 0; long long amount = 0; int group=0; };
struct Enemy {
    int id = 0; bool boss = false; int look = 0,lane=0,attacks=0;
    float age=0;
    float x = 0, attack = 0, windup = 0, speed = 0,stride=1;
    long long hp = 1, maxHp = 1;
    bool walking = false;
};
struct Shot { int id = 0, source = 0, target = 0; float age = 0, flight = 1; long long damage = 0; int affliction=-1; int element=0;int burst=0,attackSlot=-1,attackTurn=0;bool firstContact=false; };
//히어로 셋(총력전). 제 기본 공격이 닿는 곳까지 뛰어가서 친다. x 는 적과 같은 자리 값이다.
struct Hero {
    float x = 0, home = 0, reach = .09f, every = 1.2f, delay = .15f, lasts = .5f;   //delay = 맞는 순간, lasts = 동작 길이
    float timer = 0, busy = 0;
    long long hp = 1, hpMax = 1, damage = 1;
    bool running = false; int facing = 1;
    int weaponElement=0,armorElement=0,immuneMask=0,resistPct=0;
    float debuff[5]={};
};
//쏜 이(Event·Shot 의 source)가 히어로일 때: -10 - 히어로 번호. (-1 = 옛 단일 히어로, -2 = 마왕의 심장)
constexpr int HeroSourceBase = -10;
inline int heroSource(int hero) { return HeroSourceBase - hero; }
inline int heroOf(int source) { return source <= HeroSourceBase ? HeroSourceBase - source : 0; }

struct State {
    float time = 0, spawn = 0, rush = 0, heroTimer = 0;
    int nextId = 1, nextShot = 1, kills = 0, spawned = 0;
    long long castle = 1, castleMax = 1, hero = 1, heroMax = 1, heroDamage = 1, minionHp = 1;
    std::vector<Fighter> fighters;
    std::vector<Enemy> enemies;
    std::vector<Shot> shots;
    std::vector<Event> events;
    bool won = false, lost = false;
    int waveRegion=-1,waveEmitted[3]={0,0,0},currentWave=0;
    //전투 중에 바뀔 수 있는 값. 기본값은 BossRaidRules 그대로이고, 긴 전투(상점)가 바꾼다.
    float heroEvery = BossRaidRules::HeroEvery, bossEvery = BossRaidRules::BossHitEvery;
    float bossPct = BossRaidRules::BossHitPct;
    float minionHeroPct = BossRaidRules::MinionHeroPct, minionCastlePct = BossRaidRules::MinionCastlePct;
    float bossGuard = 0, repair = 0;   //보스 피해 감소 %, 성 초당 수리 %
    double repairStore = 0;
    float cycle = 0, cycleHp = 0;      //증원 목록이 다시 오는 간격(0 = 한 번)과 차수마다 느는 체력
    int waveCycle = 0;
    float enrageAt = 0, enrageStep = 20; //광폭: 이때부터 내려치기가 점점 세진다(0 = 없음)
    //비어 있으면 옛 단일 히어로(자리 0, hero/heroDamage). 있으면 hero/heroMax 는 셋의 합이다.
    std::vector<Hero> party;
    float partyRun = .55f;             //히어로가 뛰는 속도(자리/초)
    float partyLimit = .62f;           //이보다 멀리는 나가지 않는다(증원이 나타나는 곳에 뛰어들지 않는다)
    float partySpacing = 0;           // Runtime viewport spacing; re-derived on load, never serialized.
    float bossHalf = .18f;             //보스 자리(x)에서 앞면까지. 화면이 그림에 맞춰 알려 준다.
    float spawnGap = 0;                //0 보다 크면 정해진 3파 대신 이 간격으로 하나씩 계속 온다
    //0 보다 크면 한 판은 보스 하나 + 졸병 minionTotal 의 한 웨이브다. 모두 잡아야 이긴다.
    int minionTotal = 0;
    int bossNpc=-1,minionNpc[5]={-1,-1,-1,-1,-1};
    float poisonClock=0;
    void cleanseParty(){for(auto& h:party)for(auto& n:h.debuff)n=0;}
    int nativePatternMask=7; // Re-derived from the playable CMF profile.
    BossAttack::Pattern bossPattern(int turn)const{
        int available[3],count=0;for(int i=0;i<3;++i)if((nativePatternMask&(1<<i))&&BossAttack::get(bossNpc,0,i).slot==i)available[count++]=i;
        return BossAttack::get(bossNpc,turn,count?available[std::max(0,turn)%count]:-1);
    }
    int summonerNpc=-1; // C50: spawned bugs are targetable enemies, never transient shots.
    void summonBug(float x,long long health){
        int count=0;for(const auto& e:enemies)count+=!e.boss&&e.look==4&&e.hp>0;
        if(count>=4||minions()>=BossRaidRules::MaxMinions)return;
        Enemy e;e.id=nextId++;e.look=4;e.x=x;e.hp=e.maxHp=std::max(1LL,health);
        e.speed=BossRaidRules::MinionSpeed;e.attack=BossRaidRules::MinionFirstHit;e.walking=true;
        enemies.push_back(e);events.push_back({Spawn,e.id,0,0});
    }
    //보스는 bossStop 까지 bossSpeed 로 앞으로만 걷는다. 멈추지도 물러서지도 않는다.
    float bossStop = BossRaidRules::BossStandX, bossSpeed = BossRaidRules::BossSpeed;
    //자리를 지키는 보스: 처음부터 제자리에 서서 움직이지 않는다.
    void holdBoss() {
        bossStop = BossRaidRules::BossStandX;
        if (Enemy* b = boss()) { b->x = bossStop; b->walking = false; }
    }
    bool bossAlive() const { for (const auto& e : enemies) if (e.boss && e.hp > 0) return true; return false; }
    //성의 대포. cannonEvery 초마다 한 번 쏘고 cannonFlight 초 뒤에 맞는다(충전·비행은 화면이 알려 준다).
    //cannonArea 면 화면에 들어온 적 모두가, 아니면 겨눈 하나만 맞는다.
    float cannonEvery = 0, cannonTimer = 0, cannonFlight = 2.f;
    long long cannonDamage = 0;
    int cannonPercent = 100; // Derived castle condition, refreshed by the runtime; not persistent progression.
    bool cannonArea = true;
    bool onScreen(const Enemy& e) const { return e.hp > 0 && (e.boss ? e.x - (minionTotal > 0 ? bossHalf : 0) <= 1.f : e.x <= BossRaidRules::SpawnX - .02f); }
    //웨이브의 마릿수와 지금까지 잡은 수.
    int waveSize() const { return minionTotal + 1; }
    int slain() const { return kills + (bossAlive() ? 0 : 1); }

    bool over() const { return won || lost; }
    bool heroDown() const { return hero <= 0; }
    float rage() const { return enrageAt > 0 && time > enrageAt ? 1.f + (time - enrageAt) / enrageStep : 1.f; }
    void addFighter(Fighter f) {
        f.damage = std::max(1LL, f.damage); f.interval = std::max(.1f, f.interval);
        f.timer = f.interval * .35f;
        fighters.push_back(f);
    }
    double teamDps() const {
        double dps = party.empty() ? heroDamage / (double)heroEvery : 0;
        for (const auto& h : party) dps += h.damage / (double)std::max(.1f, h.every);
        for (const auto& f : fighters) dps += f.damage / (double)std::max(.1f, f.interval);
        return dps;
    }
    double enemyHealthBasis(long long fallback,bool fortress,int member=-1) const {
        if(waveRegion<0)return (double)fallback;
        const double shares[]={2.6,1.2,1.6};
        return BalancePacing::raidHealth(waveRegion)*(fortress?BossRaidRules::CastleHealthMul:member>=0&&member<3?shares[member]:1.0);
    }
    void begin(const std::vector<Fighter>& team, long long weapon, long long heroHealth, int defenseBonusPct,int region=-1) {
        namespace R = BossRaidRules;
        *this = State();
        waveRegion=region;
        fighters = team;
        for (int i = 0; i < (int)fighters.size(); ++i) {
            Fighter& f = fighters[i];
            f.damage = std::max(1LL, f.damage); f.interval = std::max(.1f, f.interval);
            //한꺼번에 쏘지 않게 첫 발을 흩는다.
            const float phase = (i * .618034f) - (int)(i * .618034f);
            f.timer = f.interval * (.2f + .8f * phase);
        }
        hero = heroMax = std::max(1LL, heroHealth);
        heroDamage = std::max(1LL, weapon * R::HeroDamagePct / 100);
        castle = castleMax = std::max(100LL, heroMax * R::CastleHealthMul * (100 + std::max(0, defenseBonusPct)) / 100);
        heroTimer = R::HeroEvery * .5f;
        spawn = R::SpawnFirst;
        rush = R::RushFirst;
        const double dps = region>=0?BalancePacing::raidWeapon(region)*R::HeroDamagePct/100.0/R::HeroEvery:teamDps();
        minionHp = std::max(1LL, (long long)(dps * R::MinionSeconds));
        if(region>=0)minionHp=std::max(1LL,(long long)(dps*(12.f+BossRaidWaves::Get(region).total*.12f)/BossRaidWaves::Get(region).total));
        Enemy boss;
        boss.id = nextId++; boss.boss = true; boss.x = R::BossStartX; boss.attack = R::BossFirstHit;
        boss.hp = boss.maxHp = std::max(1LL, (long long)(dps * R::BossSeconds));
        enemies.push_back(boss);
    }
    Enemy* find(int id) {
        for (auto& e : enemies) if (e.id == id && e.hp > 0) return &e;
        return nullptr;
    }
    Enemy* boss() {
        for (auto& e : enemies) if (e.boss && e.hp > 0) return &e;
        return nullptr;
    }
    //within 안에서 성에 가장 가까운 졸병.
    Enemy* nearestMinion(float within) {
        Enemy* best = nullptr;
        for (auto& e : enemies) if (!e.boss && e.hp > 0 && e.x <= within && (!best || e.x < best->x)) best = &e;
        return best;
    }
    int minions() const {
        int n = 0;
        for (const auto& e : enemies) if (!e.boss && e.hp > 0) ++n;
        return n;
    }
    bool strategyActive() const {return waveRegion>=0&&minionTotal>0;}
    int strategyKind() const {return BattleStrategy::kind(waveRegion);}
    int strategyTurn() const {return (int)(time/12.f);}
    int engineering() const {int best=0;for(const auto& f:fighters)if(BattleStrategy::engineer(f.crew))best=std::max(best,BattleStrategy::engineeringPct(f.star));return best;}
    int crewGuard() const {int n=0;for(const auto& f:fighters)if(BattleStrategy::shielder(f.crew))n+=2+f.star;return std::min(STRAT_RAID_GUARD_CAP_PCT,n);}
    int crewChill() const {int n=0;for(const auto& f:fighters)if(f.crew>=0&&f.crew<64&&AllyBalance::Profiles[f.crew].action==AllyBalance::Action::Chill)n+=1+f.star;return std::min(STRAT_RAID_CHILL_CAP_PCT,n);}
    void restoreCrew(const Fighter& f){
        // Shared cap on healing throughput: at most 0.5% max HP per second.
        double rate=0;for(const auto& one:fighters)if(BattleStrategy::healer(one.crew))rate+=(1+one.star)/std::max(.1f,one.interval);
        const double pct=(1+f.star)*std::min(1.0,(STRAT_RAID_HEAL_RATE_PCT/.2)/std::max(0.01,rate))*.2;
        const long long old=castle;castle=std::min(castleMax,castle+std::max(1LL,(long long)(castleMax*pct/100)));
        long long amount=castle-old;
        for(auto& h:party)if(h.hp>0){const long long before=h.hp;h.hp=std::min(h.hpMax,h.hp+std::max(1LL,(long long)(h.hpMax*pct/100/(h.debuff[4]>0?2:1))));amount+=h.hp-before;}
        sumParty();if(amount>0)events.push_back({Restored,f.crew,0,amount});
    }
    void step(float dt) {
        namespace R = BossRaidRules;
        events.clear();
        if (over() || dt <= 0) return;
        const int beforePulse=(int)(time/12.f);time += dt;
        poisonClock+=dt;
        const int poisonTicks=(int)poisonClock;poisonClock-=poisonTicks;
        for(int i=0;i<(int)party.size();++i){auto& h=party[i];
            if(h.hp>0&&h.debuff[2]>0&&poisonTicks>0){const int ticks=std::min(poisonTicks,(int)std::ceil(h.debuff[2]));const long long damage=std::min(h.hp,std::max(1LL,h.hpMax*3/100)*ticks);h.hp-=damage;events.push_back({HeroHit,0,i,damage});if(h.hp==0)events.push_back({HeroDown,0,i,0});}
            for(auto& n:h.debuff)n=std::max(0.f,n-dt);
        }
        if(strategyActive()&&(int)(time/12.f)>beforePulse){
            if(strategyKind()==BattleStrategy::Attrition)hitCastle(0,std::max(1LL,castleMax*35/10000));
            if(strategyKind()==BattleStrategy::Summoner&&((int)(time/12.f)%3)==0&&bossAlive())summonBug(.9f,std::max(1LL,minionHp/2));
        }
        if(repair>0&&castle>0&&castle<castleMax){
            repairStore+=castleMax*(double)repair*dt/100;
            if(repairStore>=1){const long long add=(long long)repairStore;repairStore-=add;castle=std::min(castleMax,castle+add);}
        }
        if(waveRegion>=0&&spawnGap>0){
            //하나씩 천천히. 목록의 세 파는 속도와 차례(종류)로만 쓴다.
            const auto& list=BossRaidWaves::Get(waveRegion);
            if(cycle>0)waveCycle=(int)(time/cycle);
            const int phase=cycle>0?std::min(2,(int)(std::fmod(time,cycle)*3/cycle)):0;
            currentWave=phase+1;
            if((spawn-=dt)<=0){
                const auto& wave=list.waves[phase];
                addMinion(R::SpawnX,wave.speed,std::max(1LL,(long long)(minionHp*(double)wave.health*(1.f+cycleHp*waveCycle))),(wave.firstLook+spawned/3)%4);
                spawn+=spawnGap;
            }
        }else if(waveRegion>=0){
            const auto& list=BossRaidWaves::Get(waveRegion);
            if(cycle>0&&(int)(time/cycle)>waveCycle){waveCycle=(int)(time/cycle);currentWave=0;for(int& n:waveEmitted)n=0;}
            const float waveTime=time-waveCycle*cycle;
            const float grow=1.f+cycleHp*waveCycle;
            for(int w=0;w<3;++w){const auto& wave=list.waves[w];
                while(waveEmitted[w]<wave.count&&waveTime>=wave.at+waveEmitted[w]*wave.spacing&&minions()<R::MaxMinions){
                    const int look=(wave.firstLook+waveEmitted[w])%4;
                    addMinion(R::SpawnX+(waveEmitted[w]%5)*.025f,wave.speed,std::max(1LL,(long long)(minionHp*(double)wave.health*grow)),look);
                    ++waveEmitted[w];currentWave=std::max(currentWave,w+1);
                }
            }
        }else{
        spawn -= dt;
        if (spawn <= 0) {
            addMinion(R::SpawnX, R::MinionSpeed, minionHp);
            const float ramp = std::min(1.f, time / R::SpawnRamp);
            spawn += R::SpawnEvery + (R::SpawnFastest - R::SpawnEvery) * ramp;
        }
        if ((rush -= dt) <= 0) {
            const int count = std::min((int)R::RushCount, 1 + (int)fighters.size());
            for (int i = 0; i < count; ++i) addMinion(R::SpawnX + i * .05f, R::RushSpeed, std::max(1LL, minionHp * R::RushHpPct / 100));
            rush += R::RushEvery;
        }
        }
        int frontliners=0;bool bugDue=false;float bugX=0;long long bugHp=1;
        for (auto& e : enemies) {
            if (e.hp <= 0) continue;
            e.age+=dt;
            if (e.boss) {
                if(summonerNpc>=0&&(int)(e.age/14.f)>(int)((e.age-dt)/14.f)){bugDue=true;bugX=e.x-.08f;bugHp=std::max(1LL,e.maxHp/7);}
                //내려치는 동안에도 걸음은 이어진다.
                e.walking = e.x > bossStop;
                if (e.walking) e.x = std::max(bossStop, e.x - bossSpeed * dt);
                if (e.windup > 0) {
                    e.windup -= dt;
                    if (e.windup <= 0) {
                        e.windup = 0; e.attack = bossEvery;
                        const auto pattern=bossPattern(e.attacks);++e.attacks;
                        const long long damage=bossNpc>=3&&pattern.powerPct==0?0:std::max(1LL, (long long)(enemyHealthBasis(castleMax,true) * (double)bossPct * rage() * (100.0 - bossGuard) / 10000.0
                            *(strategyActive()?BattleStrategy::attackPct(strategyKind(),strategyTurn()):100)/100.0*(100-crewGuard())/100.0*(100-crewChill())/100.0*(bossNpc>=3?BOSS_NATIVE_BASIC_PCT*pattern.powerPct/10000.0:1.0)));
                        if(bossNpc>=3&&pattern.hits>1&&damage>0){
                            const int group=nextShot;
                            for(int i=0;i<pattern.hits;++i){Shot contact;contact.id=nextShot++;contact.source=EnemyBurstSource;contact.target=e.id;
                                contact.damage=EnemyStrike::Budget::prefix(damage,i+1,pattern.hits)-EnemyStrike::Budget::prefix(damage,i,pattern.hits);
                                contact.flight=waveRegion==13?.65f:.01f;contact.age=-i*.045f;
                                contact.burst=group;contact.attackSlot=pattern.slot;contact.attackTurn=e.attacks-1;contact.firstContact=i==0;shots.push_back(contact);
                            }
                            if(waveRegion==13)events.push_back({HeartFire,e.id,0,damage,group});
                        }else if(waveRegion==13){
                            Shot bolt;bolt.id=nextShot++;bolt.source=HeartSource;bolt.target=e.id;bolt.damage=damage;bolt.flight=.65f;shots.push_back(bolt);
                            events.push_back({HeartFire,e.id,0,damage});
                        }else hitCastle(e.id,damage);
                    }
                } else if ((e.attack -= dt) <= 0) {
                    e.windup = R::BossWindup;
                    events.push_back({ Windup, e.id, 0, 0 });
                }
                continue;
            }
            float contact = heroDown() ? R::CastleX : R::MeleeX;
            int victim=-1;
            if(!party.empty()){
                //제 왼쪽(성 쪽)에서 가장 가까운 선 히어로 앞에서 멈춘다. 없으면 성까지 간다.
                contact=R::CastleX;
                for(int h=0;h<(int)party.size();++h)if(party[h].hp>0&&party[h].x<=e.x+.02f&&party[h].x+R::MeleeX>contact){contact=party[h].x+R::MeleeX;victim=h;}
            }
            int ahead=0;
            if(waveRegion>=0)for(const auto& other:enemies)if(!other.boss&&other.hp>0&&other.id<e.id&&other.lane==e.lane)++ahead;
            const float stop=contact+(waveRegion>=0?ahead*.05f:0.f);
            e.walking = e.x > stop;
            if (e.walking) { e.x = std::max(stop, e.x - e.speed * dt*e.stride); continue; }
            if(waveRegion>=0&&e.x>contact+.001f)continue;
            if(waveRegion>=0&&frontliners++>=R::MaxFrontliners)continue;
            if(waveRegion>=0){
                if(e.windup>0){e.windup-=dt;if(e.windup>0)continue;e.windup=0;}
                else {if((e.attack-=dt)>0)continue;e.windup=R::MinionWindup;continue;}
            }else if ((e.attack -= dt) > 0) continue;
            e.attack += R::MinionHitEvery;
            ++e.attacks;
            if(!party.empty()){
                if(victim<0){hitCastle(e.id, std::max(1LL, (long long)(enemyHealthBasis(castleMax,true) * (double)minionCastlePct / 100)));continue;}
                Hero& h=party[victim];
                const long long hit = std::min(h.hp, std::max(1LL, (long long)(enemyHealthBasis(h.hpMax,false,victim) * (double)minionHeroPct / 100*CombatElement::matchup(CombatElement::affinity(minionNpc[std::max(0,std::min(4,e.look))]),h.armorElement)/100)));
                if(hit<=0)continue;
                h.hp-=hit;
                events.push_back({ HeroHit, e.id, victim, hit });
                if(h.hp<=0){h.busy=0;h.running=false;events.push_back({ HeroDown, e.id, victim, 0 });}
            } else if (!heroDown()) {
                const long long hit = std::min(hero, std::max(1LL, (long long)(enemyHealthBasis(heroMax,false) * (double)minionHeroPct / 100)));
                hero -= hit;
                events.push_back({ HeroHit, e.id, 0, hit });
                if (hero <= 0) events.push_back({ HeroDown, e.id, 0, 0 });
            } else hitCastle(e.id, std::max(1LL, (long long)(enemyHealthBasis(castleMax,true) * (double)minionCastlePct / 100)));
        }
        if(bugDue)summonBug(bugX,bugHp);
        if(!party.empty()){
            for(int i=0;i<(int)party.size();++i)moveHero(i,dt);
            sumParty();
        } else if (!heroDown() && (heroTimer -= dt) <= 0) {
            Enemy* target = nearestMinion(R::HeroReach);
            const bool close = target != nullptr;
            if (!target) target = boss();
            if (!target) target = nearestMinion(R::SpawnX);
            if (target) {
                shoot(-1, target->id, heroDamage, close ? R::HeroFlightNear : R::HeroFlightFar);
                heroTimer += heroEvery;
            } else heroTimer = 0;
        }
        for (int i = 0; i < (int)fighters.size(); ++i) {
            Fighter& f = fighters[i];
            if ((f.timer -= dt) > 0) continue;
            Enemy* target = nearestMinion(R::GuardX);
            //보스는 화면에 들어온 뒤부터 겨눈다.
            if (!target) { Enemy* b = boss(); if (b && b->x - (minionTotal > 0 ? bossHalf : 0) <= 1.f) target = b; }
            if (!target) target = nearestMinion(R::SpawnX);
            if (!target) { f.timer = 0; continue; }
            if(waveRegion>=0&&BattleStrategy::healer(f.crew))restoreCrew(f);
            if(BattleStrategy::cleanser(f.crew))cleanseParty();
            const bool support=BattleStrategy::healer(f.crew)||BattleStrategy::shielder(f.crew)||BattleStrategy::engineer(f.crew);
            const long long amount=f.damage*(support?STRAT_UTILITY_HIT_PCT:100)/100;
            if(strategyActive()&&BattleStrategy::dotCrew(f.crew)){
                shoot(i,target->id,amount*70/100,R::ShotFlight);
                if(amount>=10)for(int tick=1;tick<=3;++tick){
                    shoot(PeriodicSource,target->id,amount*10/100,R::ShotFlight+tick);
                    const auto action=AllyBalance::Profiles[f.crew].action;
                    shots.back().affliction=action==AllyBalance::Action::Poison?BattleStatusView::Poisoned:action==AllyBalance::Action::Bleed?BattleStatusView::Bleeding:BattleStatusView::Burning;
                }
            }else shoot(i, target->id, amount, R::ShotFlight);
            f.timer += f.interval;
        }
        if (cannonEvery > 0 && (cannonTimer -= dt) <= 0) {
            //성에 가장 가까운 졸병을 겨눈다. 한꺼번에 때리는 포는 보스가 보이면 보스를 겨눈다.
            Enemy* target = nullptr;
            if (cannonArea) { Enemy* b = boss(); if (b && onScreen(*b)) target = b; }
            if (!target) target = nearestMinion(R::SpawnX - .02f);
            if (!target) { Enemy* b = boss(); if (b && onScreen(*b)) target = b; }
            if (target) {
                Shot s; s.id = nextShot++; s.source = CannonSource; s.target = target->id; s.damage = std::max(1LL,cannonDamage*cannonPercent/100*(100+engineering())/100); s.flight = cannonFlight;
                shots.push_back(s);
                events.push_back({ CannonFire, CannonSource, target->id, cannonDamage });
                // Reload starts after flight and the final impact presentation, not
                // at launch. The next launch has no additional charge delay.
                cannonTimer += cannonFlight + 14.f/60.f + cannonEvery;
            } else cannonTimer = 0;
        }
        for (auto& shot : shots) {
            shot.age += dt;
            if (shot.age < shot.flight || won) continue;
            if(shot.source==EnemyBurstSource){hitCastle(shot.target,shot.damage,shot.firstContact,shot.attackSlot,shot.attackTurn,shot.burst);continue;}
            if(shot.source==HeartSource){hitCastle(shot.target,shot.damage);continue;}
            const bool volley=shot.source>=0&&shot.source<(int)fighters.size()&&fighters[shot.source].crew>=0&&fighters[shot.source].crew<64&&BattleStrategy::areaCrew(fighters[shot.source].crew);
            if ((shot.source == CannonSource && cannonArea)||volley) {
                for (auto& e : enemies) if (onScreen(e)) strike(shot.source, e, volley?shot.damage*STRAT_RAID_AREA_PCT/100:shot.damage,shot.element);
                continue;
            }
            Enemy* target = find(shot.target);
            if(shot.source==PeriodicSource&&!target)continue;
            //날아가는 동안 쓰러졌으면 성에 가장 가까운 졸병, 없으면 보스가 받는다.
            if (!target) target = nearestMinion(R::SpawnX);
            if (!target) target = boss();
            if (!target) continue;
            strike(shot.source, *target, shot.damage,shot.element);
        }
        shots.erase(std::remove_if(shots.begin(), shots.end(), [](const Shot& s) { return s.age >= s.flight; }), shots.end());
        enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const Enemy& e) { return e.hp <= 0; }), enemies.end());
        //웨이브: 보스와 졸병이 모두 나와 모두 쓰러지면 끝이다.
        if (!won && minionTotal > 0 && spawned >= minionTotal && enemies.empty()) { won = true; events.push_back({ Won, 0, 0, 0 }); }
        if (won) shots.clear();
        else if (castle <= 0) { lost = true; shots.clear(); events.push_back({ Lost, 0, 0, 0 }); }
    }
    BattleStatusView::List statuses(int target) const {
        BattleStatusView::List list;const Enemy* enemy=nullptr;for(const auto& e:enemies)if(e.id==target&&e.hp>0)enemy=&e;
        if(!enemy)return list;
        for(const auto& q:shots)if(q.source==PeriodicSource&&q.target==target&&q.age>=BossRaidRules::ShotFlight&&q.age<q.flight)
            BattleStatusView::add(list,q.affliction>=0?q.affliction:BattleStatusView::OngoingDamage,std::max(1,(int)std::ceil(q.flight-q.age)),BattleStatusView::Seconds);
        // Existing deployed chill support really mitigates these attacks; it is an aura, not a stun.
        if(enemy->boss&&crewChill()>0)BattleStatusView::add(list,BattleStatusView::Chilled,crewChill(),BattleStatusView::Percent);
        return list;
    }
    //히어로의 합(상태 막대와 "모두 쓰러짐" 판정이 읽는다).
    void sumParty() {
        if (party.empty()) return;
        hero = 0; heroMax = 0;
        for (const auto& h : party) { hero += std::max(0LL, h.hp); heroMax += h.hpMax; }
    }
private:
    void strike(int source, Enemy& target, long long damage,int element=0) {
        if(strategyActive()&&target.boss){
            bool dot=source==PeriodicSource;int expose=0;
            if(source>=0&&source<(int)fighters.size()){
                for(int i=0;i<source;++i){const int c=fighters[i].crew;if(c>=0&&c<64&&AllyBalance::Profiles[c].action==AllyBalance::Action::Expose)expose+=4+fighters[i].star;}
            }
            damage=damage*BattleStrategy::incomingPct(strategyKind(),strategyTurn(),source==CannonSource,dot,expose)/100;
            if(strategyKind()==BattleStrategy::Carapace)damage=std::min(damage,std::max(1LL,target.maxHp/20));

        }
        const int npc=target.boss?bossNpc:minionNpc[std::max(0,std::min(4,target.look))];
        damage=damage*CombatElement::percent(npc,element)/100;
        const long long dealt = std::min(target.hp, damage);
        if (dealt <= 0) return;
        target.hp -= dealt;
        events.push_back({ Hit, source, target.id, dealt });
        if (target.hp > 0) return;
        events.push_back({ Death, source, target.id, target.boss ? 1 : 0 });
        if (target.boss) { if (minionTotal <= 0) { won = true; events.push_back({ Won, 0, target.id, 0 }); } }
        else if(target.look!=4)++kills;
    }
    //가장 가까운 적에게 기본 공격이 닿는 곳까지 뛰어가 친다. 칠 것이 없으면 제자리로 돌아간다.
    void moveHero(int index, float dt) {
        namespace R = BossRaidRules;
        Hero& h = party[index];
        h.running = false;
        if(h.debuff[3]>0)return;
        if (h.hp <= 0) { h.busy = 0; return; }
        if (h.timer > 0) h.timer -= dt;
        const float formationLimit=index>0&&partySpacing>0?party[0].x-partySpacing*index:partyLimit;
        if(index>0&&partySpacing>0&&h.x>formationLimit){
            h.x=std::max(formationLimit,h.x-partyRun*dt);h.running=true;
        }
        if (h.busy > 0) { h.busy -= dt; return; }
        const Enemy* target = nullptr; float best = 1e9f, at = 0;
        for (const auto& e : enemies) {
            if (e.hp <= 0) continue;
            const float where = e.boss ? e.x - bossHalf : e.x;
            if (where > R::SpawnX - .02f) continue;   //화면에 들어온 것만
            const float far_ = std::fabs(where - h.x);
            if (far_ < best) { best = far_; at = where; target = &e; }
        }
        const float step = partyRun * dt;
        if (!target) {
            if (std::fabs(h.x - h.home) > .005f) { h.facing = h.home > h.x ? 1 : -1; h.x += h.facing * std::min(step, std::fabs(h.home - h.x)); h.running = true; }
            else h.facing = 1;
            return;
        }
        h.facing = at >= h.x ? 1 : -1;
        //보스의 몸속으로는 들어가지 않는다. 걸어 들어온 보스에게 밀리면 물러선다.
        float limit = std::min(partyLimit,formationLimit);
        //멀리 치는 사람은 보스에게서 더 떨어져 선다. 앞에서부터 검사 · 부메랑 · 거너다.
        for (const auto& e : enemies) if (e.boss && e.hp > 0) limit = std::min(limit, std::max(.02f, e.x - bossHalf - std::max(.04f, h.reach * .6f)));
        if (h.x > limit + .01f) { h.x = std::max(limit, h.x - step); h.facing = 1; h.running = true; return; }
        if (best > h.reach + .001f) {
            const float next = std::min(limit, h.x + h.facing * std::min(step, best - h.reach * .96f));
            h.running = std::fabs(next - h.x) > .0001f; h.x = next; return;   //앞줄 끝에서는 서서 기다린다
        }
        if (h.timer > 0) return;
        //동작이 간격보다 길면 그만큼 한 번에 더 세다. 초당 화력은 동작 길이와 상관없다.
        const double longer = std::max(1.0, h.lasts / (double)std::max(.1f, h.every));
        const int penalty=(h.debuff[0]>0?80:100)*(h.debuff[1]>0?75:100)/100;
        shoot(heroSource(index), target->id, std::max(1LL, (long long)(h.damage * longer))*penalty/100, h.delay);
        h.busy = h.lasts; h.timer = h.every;
    }
    void addMinion(float x, float speed, long long health,int look=-1) {
        if (minions() >= BossRaidRules::MaxMinions || (minionTotal > 0 && spawned >= minionTotal)) return;
        Enemy e;
        e.id = nextId++; e.x = x; e.speed = speed;e.lane=spawned%8; e.look=look<0?spawned%3:look;++spawned; e.attack = BossRaidRules::MinionFirstHit;
        e.hp = e.maxHp = health; e.walking = true;
        enemies.push_back(e);
        events.push_back({ Spawn, e.id, 0, 0 });
    }
    void hitCastle(int source, long long amount,bool applyStatus=true,int nativeSlot=-1,int attackTurn=-1,int group=0) {
        const Enemy* attacker=nullptr;for(const auto& e:enemies)if(e.id==source&&e.boss)attacker=&e;
        if(applyStatus&&(attacker||nativeSlot>=0)&&amount>0&&bossNpc>=3){const int turn=attackTurn>=0?attackTurn:attacker?std::max(0,attacker->attacks-1):0;const auto p=nativeSlot>=0?BossAttack::get(bossNpc,turn,nativeSlot):bossPattern(turn);
            for(auto& h:party)if(h.hp>0&&p.status>=0&&!(h.immuneMask&(1<<p.status))&&(((turn+1)*37+bossNpc*13)%100)<p.chancePct*(100-h.resistPct)/100)
                h.debuff[p.status]=std::max(h.debuff[p.status],p.status==3?1.f:p.turns*3.f);
        }
        const long long hit = std::min(castle, amount);
        if (hit <= 0) return;
        castle -= hit;
        events.push_back({ CastleHit, source, 0, hit,group });
    }
    void shoot(int source, int target, long long damage, float flight) {
        Shot s;
        s.id = nextShot++; s.source = source; s.target = target; s.damage = damage; s.flight = flight;
        if(source<=HeroSourceBase&&heroOf(source)<(int)party.size())s.element=party[heroOf(source)].weaponElement;
        shots.push_back(s);
        events.push_back({ Fire, source, target, damage });
    }
};
}
