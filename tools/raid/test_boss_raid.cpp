// 보스 습격 규칙 검증: tools\raid\test_boss_raid.cmd
#include <cstdio>
#include <vector>
#include "../../Classes/BossRaidModel.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #x); } } while (0)

using namespace BossRaid;

static std::vector<Fighter> team(int n, long long damage) {
    std::vector<Fighter> out;
    for (int i = 0; i < n; ++i) { Fighter f; f.damage = damage + i % 5 * damage / 4; f.interval = 2.6f + (i * 7 % 23) / 10.f; out.push_back(f); }
    return out;
}
struct Result { float time; int castlePct, heroDownAt, kills, maxMinions; bool won; };
static Result play(State& s) {
    Result r = { 0, 0, -1, 0, 0, false };
    for (int frame = 0; frame < 60 * 600 && !s.over(); ++frame) {
        s.step(1.f / 60);
        CHECK(s.castle >= 0 && s.hero >= 0);
        for (const auto& e : s.enemies) CHECK(e.hp > 0 && e.hp <= e.maxHp);
        for (const auto& ev : s.events) if (ev.type == HeroDown) r.heroDownAt = (int)s.time;
        if (s.minions() > r.maxMinions) r.maxMinions = s.minions();
    }
    r.time = s.time; r.castlePct = (int)(s.castle * 100 / s.castleMax); r.kills = s.kills; r.won = s.won;
    return r;
}

int main() {
    namespace R = BossRaidRules;
    CHECK(R::open(0) && R::daysLeft(0) == 0 && R::daysLeft(1) == 2 && R::daysLeft(2) == 1 && R::daysLeft(3) == 0);
    { State s;s.begin({},10,10000,0);s.spawn=s.rush=100000;
      const float start=s.boss()->x;
      for(int i=0;i<600;++i)s.step(1.f/60);
      CHECK(s.boss()&&s.boss()->x<start&&s.boss()->x>start-.09f);
    }
    { State s;s.begin({},10,10000,0,13);s.heroTimer=100000;s.spawn=s.rush=100000;
      s.boss()->windup=.1f;const long long before=s.castle;
      s.step(.11f);CHECK(s.castle==before&&s.shots.size()==1&&s.shots[0].source==HeartSource);
      const long long damage=s.shots[0].damage;s.step(.2f);CHECK(s.castle==before);
      s.step(.4f);CHECK(s.castle==before-damage);int hits=0;for(const auto& e:s.events)hits+=e.type==CastleHit;CHECK(hits==1);
      s.step(.01f);CHECK(s.castle==before-damage&&s.shots.empty());
    }
    const int counts[] = { 0, 1, 2, 5, 12, 30, 64 };
    const long long powers[] = { 20, 400, 100000 };
    for (long long p : powers) for (int n : counts) {
        State s; s.begin(team(n, p), p, p * 3, 0);
        CHECK(s.boss() && s.boss()->hp == s.boss()->maxHp && s.castle == s.castleMax);
        const Result r = play(s);
        std::printf("INFO crew=%2d power=%6lld won=%d time=%5.1fs castle=%3d%% hero_down=%d kills=%d max_minions=%d hero=%d%%\n",
            n, p, r.won ? 1 : 0, r.time, r.castlePct, r.heroDownAt, r.kills, r.maxMinions, (int)(s.hero * 100 / s.heroMax));
        // 시험용 균형: 어느 팀이든 이기되 성은 다치고, 1분에서 3분 안에 끝난다.
        CHECK(r.won && r.time > 55 && r.time < 180 && r.castlePct > 0 && r.castlePct < 90);
    }
    {   // 쿨타임: 동료는 제 간격마다 한 발씩 쏜다.
        std::vector<Fighter> two(2); two[0].interval = 2.f; two[1].interval = 4.f;
        State s; s.begin(two, 10, 100, 0);
        int shots[2] = { 0, 0 };
        for (int i = 0; i < 60 * 40; ++i) { s.step(1.f / 60); for (const auto& e : s.events) if (e.type == Fire && e.source >= 0) ++shots[e.source]; }
        CHECK(shots[0] >= 19 && shots[0] <= 21 && shots[1] >= 9 && shots[1] <= 11);
    }
    {   // 히어로가 쓰러지면 졸병이 성까지 와서 친다. 판은 이어진다.
        State s; s.begin(team(0, 1), 1, 100, 0); s.hero = 0;
        s.boss()->attack = 1000;
        bool reached = false, hitCastle = false;
        for (int i = 0; i < 60 * 30 && !s.over(); ++i) {
            s.step(1.f / 60);
            for (const auto& e : s.enemies) if (!e.boss && e.x < 0) reached = true;
            for (const auto& ev : s.events) { if (ev.type == CastleHit) hitCastle = true; CHECK(ev.type != HeroHit && !(ev.type == Fire && ev.source < 0)); }
        }
        CHECK(reached && hitCastle && s.castle < s.castleMax);
    }
    {   // 보스는 내려치기 전에 알리고, 성이 0 이면 진다. 끝난 뒤에는 아무 일도 없다.
        State s; s.begin(team(0, 1), 1, 100, 50);
        CHECK(s.castleMax == 1500);
        s.boss()->x = R::BossStandX; s.boss()->attack = .1f; s.castle = 1; s.hero = 0;
        bool warned = false;
        for (int i = 0; i < 60 * 3 && !s.over(); ++i) { s.step(1.f / 60); for (const auto& ev : s.events) if (ev.type == Windup) warned = true; }
        CHECK(warned && s.lost && !s.won && s.castle == 0);
        const float t = s.time; s.step(1.f); CHECK(s.time == t && s.events.empty() && s.shots.empty());
    }
    {   // 겨눈 적이 먼저 쓰러져도 날아가던 공격은 버려지지 않는다.
        State s; s.begin(team(2, 1000), 1, 100, 0);
        s.spawn = s.rush = 1000; s.boss()->x = R::BossStandX;
        Enemy m; m.id = 99; m.x = .2f; m.hp = m.maxHp = 1; s.enemies.push_back(m);
        for (auto& f : s.fighters) f.timer = 0;
        const long long before = s.boss()->hp;
        for (int i = 0; i < 60; ++i) s.step(1.f / 60);
        CHECK(s.kills == 1 && s.boss()->hp < before);
    }
    for(int region=0;region<BossRaidWaves::Count;++region){
        const auto& list=BossRaidWaves::Get(region);int expected=0;for(const auto& wave:list.waves){CHECK(wave.count>0&&wave.spacing>0);expected+=wave.count;}
        CHECK(expected==list.total&&expected>=10&&expected<=100);
        State s;s.begin({},100,10000,0,region);s.hero=0;s.boss()->attack=10000;
        for(int tick=0;tick<60*50;++tick){for(auto& e:s.enemies)e.attack=10000;s.step(1.f/60);CHECK(!s.over()&&s.minions()<=100);}
        CHECK(s.spawned==expected&&s.minions()==expected&&s.currentWave==3);
        for(int w=0;w<3;++w)CHECK(s.waveEmitted[w]==list.waves[w].count);
        for(const auto& e:s.enemies)CHECK(e.look>=0&&e.look<4&&e.lane>=0&&e.lane<8);
        const int count=s.spawned;for(int tick=0;tick<600;++tick){for(auto& e:s.enemies)e.attack=10000;s.step(1.f/60);}CHECK(s.spawned==count);
        std::printf("PASS wave region=%d total=%d phases=%d,%d,%d finite no dropped spawns\n",region,expected,list.waves[0].count,list.waves[1].count,list.waves[2].count);
        for(int n:{2,12,64}){State battle;battle.begin(team(n,400),400,1200,0,region);const Result result=play(battle);
            CHECK(battle.over()&&result.time<300&&battle.spawned<=list.total&&battle.minions()<=100);
            std::printf("BALANCE region=%d crew=%d won=%d seconds=%.1f spawned=%d kills=%d\n",region,n,result.won,result.time,battle.spawned,battle.kills);
        }
    }
    std::printf(failures ? "%d FAIL\n" : "PASS boss raid rules\n", failures);
    return failures ? 1 : 0;
}
