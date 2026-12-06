// 보스 습격 상점·중간 저장 검증과 난이도 측정: tools\raid\test_raid_shop.cmd
#include <cmath>
#include <cstdio>
#include <set>
#include <vector>
#include "../../Classes/BossRaidShop.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #x); } } while (0)

using namespace BossShop;
namespace C = BossRaidShopRules;

//동료 64명과 장비. 실제 표처럼 별이 낮을수록 많다. owned(i) 로 보유를 정한다.
static int allyStar(int id) { return id < 8 ? 1 : id < 20 ? 2 : id < 35 ? 3 : id < 53 ? 4 : id < 61 ? 5 : 6; }
enum Account { Nothing, Beginner, Middle, Everything };
static std::vector<Item> pool(Account account) {
    std::vector<Item> out;
    for (int id = 0; id < 64; ++id) {
        Item i; i.kind = Ally; i.id = id; i.star = allyStar(id);
        i.intervalMs = 2600 + (id * 7 % 23) * 100; i.percent = 80 + (id * 13 % 36); i.level = 1;
        i.owned = account == Everything || (account == Middle && id % 3 == 0) || (account == Beginner && (id == 0 || id == 1 || id == 5 || id == 9));
        out.push_back(i);
    }
    for (int slot = 0; slot < SlotCount; ++slot) for (int d = 0; d < 8; ++d) {   //히어로 셋의 부위와 목걸이·반지
        Item i; i.kind = Gear; i.id = slot * 1000 + d; i.slot = slot; i.star = std::min(6, 1 + d * 6 / 8);
        i.owned = account == Everything || (account == Middle && d < 4) || (account == Beginner && d == 0);
        out.push_back(i);
    }
    return out;
}
static int seatsFor(int castle) { return castle ? 24 : 16; }

enum Style { Saver, Cheap, Nobody };
struct Result { float time; bool won; int castle, purchases, allies, trials, first, heroDown; long long left; int bossLeft, boss, minion; };
//Saver: 3초 안에 살 수 있는 것까지 보고 값 대비 센 것을 고른다. Cheap: 살 수 있으면 가장 싼 것.
static int choose(const Shop& p, const BossRaid::State& s, Style style) {
    int best = -1; double score = -1;
    for (int i = 0; i < 3; ++i) {
        const Item& o = p.offers[i];
        if (!o.valid() || !p.eligible(o)) continue;
        double value;
        if (style == Cheap) value = 1.0 / p.price(o);
        else {
            if (o.kind == Ally) value = C::StarPowerPct[starIndex(o.star)] * o.percent / 100.0;
            else {
                const int part = partOf(o.slot), who = wearer(o.slot);
                const bool fallen = who >= 0 && s.party[who].hp <= 0;
                //히어로 하나에게 걸치는 것은 팀 전체의 몫보다 작다.
                value = C::StarPowerPct[starIndex(o.star)] * (part == Ring ? .6 : part == Weapon || part == Boots ? .35 : part == Armor && fallen ? 2.0 : part == Pants || part == Helm ? .3 : .22);
            }
            value /= p.price(o);
            if (p.price(o) > p.coins + 60) value *= .35;
        }
        if (value > score) { score = value; best = i; }
    }
    return best;
}
static Result play(Account account, Style style, int region, int castle, unsigned seed) {
    // Compare ownership/strategy at the encounter's reference progression.
    // A fixed 1000-attack account is now deliberately overpowered in region 0.
    BossRaid::State s; s.begin({}, (long long)BalancePacing::raidWeapon(region), (long long)BalancePacing::raidHealth(region), 0, region);
    Shop p; p.begin(s, pool(account), seatsFor(castle), seed);
    Result r = { 0, false, 0, 0, 0, 0, -1, -1, 0, 0, 0, 0 };
    long long byBoss = 0, byMinion = 0; const int bossId = s.boss()->id;
    int think = 0;
    for (int frame = 0; frame < 60 * 900 && !s.over(); ++frame) {
        s.step(1.f / 60); p.earn(s, 1.f / 60);
        for (const auto& ev : s.events) { if (ev.type == BossRaid::HeroDown && r.heroDown < 0) r.heroDown = (int)s.time; if (ev.type == BossRaid::CastleHit) (ev.source == bossId ? byBoss : byMinion) += ev.amount; }
        CHECK(p.coins >= 0 && (int)p.team.size() <= p.seats && p.team.size() == s.fighters.size());
        if (style == Nobody || ++think < 45) continue;
        think = 0;
        const int pick = choose(p, s, style);
        if (pick >= 0 && !s.over() && p.canBuy(pick)) { if (r.first < 0) r.first = (int)s.time; CHECK(p.buy(pick, s)); }
        else if (pick < 0) p.reroll(s);
    }
    if (s.won) CHECK(s.slain() == 100 && s.spawned == 99);
    r.time = s.time; r.won = s.won; r.castle = (int)(s.castle * 100 / s.castleMax); r.purchases = p.purchases; r.allies = (int)p.team.size();
    r.trials = (int)p.trials.size(); r.left = p.coins; r.bossLeft = s.boss() ? (int)(s.boss()->hp * 100 / s.boss()->maxHp) : 0;
    CHECK(s.over());
    r.boss = (int)(byBoss * 100 / s.castleMax); r.minion = (int)(byMinion * 100 / s.castleMax);
    return r;
}

static void rules() {
    BossRaid::State s; s.begin({}, 1000, 5000, 0, 0);
    Shop p; p.begin(s, pool(Middle), 16, 7);
    CHECK(s.fighters.empty() && p.team.empty() && p.coins == C::StartCoins);
    //처음에는 ★1 하나 값만 있다. 비싼 것은 바로 살 수 없다.
    for (int i = 0; i < 3; ++i) { CHECK(p.offers[i].valid()); if (p.offers[i].star >= 2) CHECK(!p.canBuy(i)); }
    //세 칸은 서로 다르고, 가장 싼 축이 하나는 있다.
    CHECK(!p.offers[0].same(p.offers[1]) && !p.offers[1].same(p.offers[2]) && !p.offers[0].same(p.offers[2]));
    CHECK(p.offers[0].star <= 2 || p.offers[1].star <= 2 || p.offers[2].star <= 2);
    //산 것은 다시 나오지 않고, 장비는 더 높은 별만 나온다.
    std::set<long long> got;
    for (int n = 0; n < 120; ++n) {
        p.coins = 1000000; s.time = (float)n * 4;
        int at = -1; for (int i = 0; i < 3; ++i) if (p.canBuy(i)) { at = i; break; }
        if (at < 0) { if (!p.reroll(s)) break; continue; }
        const Item item = p.offers[at]; const int before = item.kind == Gear ? p.gearStar(item.slot) : 0;
        CHECK(!got.count(item.key())); got.insert(item.key());
        if (item.kind == Gear) CHECK(item.star > before);
        CHECK(p.buy(at, s));
        for (int i = 0; i < 3; ++i) if (p.offers[i].valid()) CHECK(!got.count(p.offers[i].key()));
        std::set<int> ids; for (const auto& m : p.team) ids.insert(m.id);
        CHECK(ids.size() == p.team.size() && (int)p.team.size() <= 16 && s.fighters.size() == p.team.size());
    }
    CHECK(p.team.size() == 16 && got.size() > 20);
    //보유하지 않은 것은 보유분이 모자랄 때 나온다.
    {
        BossRaid::State b; b.begin({}, 1000, 5000, 0, 0);
        Shop q; q.begin(b, pool(Nothing), 16, 3);
        for (const auto& o : q.offers) { CHECK(o.valid() && !o.owned); if (o.star >= 2) CHECK(q.price(o) > q.coins); }
        CHECK(q.offers[0].star <= 2);
        Item same = q.offers[0], mine = same; mine.owned = true;
        CHECK(q.price(same) == q.price(mine) * C::TrialPricePct / 100);
    }
    //보유분이 넉넉하면 미획득은 행운 한 번뿐이다.
    {
        int lucky = 0;
        for (unsigned seed = 1; seed <= 200; ++seed) {
            BossRaid::State b; b.begin({}, 1000, 5000, 0, 0);
            Shop q; q.begin(b, pool(Middle), 16, seed);
            std::set<long long> unowned;
            for (int n = 0; n < 12; ++n) { q.coins = 100000; CHECK(q.reroll(b)); for (const auto& o : q.offers) if (o.valid() && !o.owned) unowned.insert(o.key()); }
            CHECK(unowned.size() <= 1);
            lucky += (int)unowned.size();
        }
        CHECK(lucky > 5 && lucky < 100);
    }
    //갑옷을 사면 쓰러진 히어로가 일어선다.
    {
        BossRaid::State b; b.begin({}, 1000, 5000, 0, 0);
        Shop q; q.begin(b, pool(Everything), 16, 5);
        Item armor; for (const auto& i : q.pool) if (i.kind == Gear && i.slot == slotOf(1, Armor) && i.star == 2) { armor = i; break; }
        q.offers[0] = armor; q.coins = 100000; b.party[1].hp = 0; b.party[0].hp = 10; b.sumParty();
        CHECK(q.buy(0, b) && b.party[1].hp == b.party[1].hpMax && b.party[1].hpMax == 5000LL * C::HeroHpPct[1] / 100 * 160 / 100 && b.party[0].hp == 10 && b.party[2].hpMax == 5000LL * C::HeroHpPct[2] / 100);
    }
    //값이 모자라면 못 사고, 다시 돌리기 값은 점점 오른다.
    {
        BossRaid::State b; b.begin({}, 1000, 5000, 0, 0);
        Shop q; q.begin(b, pool(Middle), 16, 11);
        q.coins = 0; CHECK(!q.buy(0, b) && !q.reroll(b));
        q.coins = 1000; const long long first = q.rerollCost(); CHECK(q.reroll(b) && q.rerollCost() > first && q.coins == 1000 - first);
    }
}

//중간 저장: 이어서 한 전투는 끊기지 않은 전투와 똑같이 흘러간다.
static void resume() {
    BossRaid::State a; a.begin({}, 1000, 5000, 20, 3);
    Shop p; p.begin(a, pool(Middle), 24, 99);
    const auto drive = [](BossRaid::State& s, Shop& shop, int frames) {
        for (int i = 0; i < frames && !s.over(); ++i) {
            s.step(1.f / 60); shop.earn(s, 1.f / 60);
            if (i % 45 == 0) { const int at = choose(shop, s, Saver); if (at >= 0 && shop.canBuy(at)) shop.buy(at, s); }
        }
    };
    drive(a, p, 60 * 140);
    Meta meta; meta.castle = 4; meta.region = 3; meta.hero = 2;
    BossRaid::Shot hostile;hostile.id=a.nextShot++;hostile.source=BossRaid::HeartSource;hostile.target=a.boss()?a.boss()->id:1;hostile.damage=55;hostile.flight=.65f;hostile.age=.2f;a.shots.push_back(hostile);
    const std::string text = save(a, p, meta);
    BossRaid::State b; Shop q; q.pool = pool(Middle); Meta got;
    CHECK(load(text, b, q, got));
    CHECK(got.castle == 4 && got.region == 3 && got.hero == 2);
    CHECK(save(b, q, got) == text);
    CHECK(b.time == a.time && b.castle == a.castle && q.coins == p.coins && q.team.size() == p.team.size() && !p.team.empty());
    drive(a, p, 60 * 100); drive(b, q, 60 * 100);
    CHECK(save(a, p, meta) == save(b, q, got));
    //깨진 저장은 읽지 않고, 있던 값을 건드리지 않는다.
    const float time = b.time;
    CHECK(!load("", b, q, got) && !load("BR1 1 2", b, q, got) && !load(text.substr(0, text.size() / 2), b, q, got));
    std::string wrong = text; wrong.replace(0, 3, "BR9");
    CHECK(!load(wrong, b, q, got) && b.time == time);
}

//한 판은 보스 하나 + 졸병 99 의 한 웨이브다. 보스는 앞으로만 간다.
static void wave() {
    BossRaid::State s; s.begin({}, 1000, 5000, 0, 0);
    Shop p; p.begin(s, pool(Middle), 16, 5);
    CHECK(s.minionTotal == 99 && s.waveSize() == 100 && s.slain() == 0 && s.boss() && s.boss()->x == BossRaidRules::BossStartX);
    //성을 지킨 채로 걸음만 본다. 대포는 잠시 멈춘다.
    for (auto& h : s.party) h.hp = 0;
    s.sumParty();
    s.cannonEvery = 0;
    float last = s.boss()->x, reached = 0; bool back = false, stood = false;
    for (int frame = 0; frame < 60 * 420; ++frame) {
        s.castle = s.castleMax; s.step(1.f / 60);
        const float x = s.boss()->x;
        back |= x > last; stood |= x >= last && x > s.bossStop + .001f; last = x;
        if (!reached && x <= s.bossStop + .0001f) reached = s.time;
    }
    CHECK(!back && !stood);   //내려치는 동안에도 물러서거나 멈추지 않는다
    CHECK(reached > C::BossArriveSeconds - 2 && reached < C::BossArriveSeconds + 2);
    CHECK(s.spawned == 99 && s.minions() == 99 && !s.over());
    //보스를 먼저 잡아도 졸병이 남으면 끝나지 않는다.
    BossRaid::Shot kill; kill.id = s.nextShot++; kill.source = 0; kill.target = s.boss()->id; kill.damage = s.boss()->hp; kill.flight = .001f; s.shots.push_back(kill);
    s.step(1.f / 60);
    CHECK(!s.boss() && !s.won && s.slain() == 1);
    //보스가 없는 동안에도 저장하고 잇는다.
    Meta meta; const std::string text = save(s, p, meta);
    BossRaid::State again; Shop q; q.pool = p.pool;
    CHECK(load(text, again, q, meta) && !again.boss() && again.minionTotal == 99 && again.spawned == 99);
    for (auto& e : s.enemies) { BossRaid::Shot one; one.id = s.nextShot++; one.source = 0; one.target = e.id; one.damage = e.hp; one.flight = .001f; s.shots.push_back(one); }
    s.step(1.f / 60);
    CHECK(s.won && !s.lost && s.slain() == 100);
    //졸병을 다 잡아도 아직 나올 것이 있으면 이어진다.
    BossRaid::State early; early.begin({}, 1000, 5000, 0, 0); Shop r; r.begin(early, pool(Middle), 16, 6);
    BossRaid::Shot first; first.id = early.nextShot++; first.source = 0; first.target = early.boss()->id; first.damage = early.boss()->hp; first.flight = .001f; early.shots.push_back(first);
    early.step(1.f / 60);
    CHECK(!early.won && early.spawned < 99);
    //자리를 지키는 보스는 처음부터 제자리다.
    BossRaid::State held; held.begin({}, 1000, 5000, 0, 2); Shop h; h.begin(held, pool(Middle), 16, 7);
    held.holdBoss();
    for (int frame = 0; frame < 60 * 30; ++frame) { held.castle = held.castleMax; held.step(1.f / 60); CHECK(held.boss()->x == BossRaidRules::BossStandX); }
    //졸병 수가 정해지기 전의 저장(BR2)은 지금 규칙의 한 웨이브로 읽는다.
    BossRaid::State fresh; fresh.begin({}, 1000, 5000, 0, 0); Shop f; f.begin(fresh, pool(Middle), 16, 8);
    std::string old = save(fresh, f, meta);
    {const size_t metaEnd=old.find('\n',4),maskEnd=old.find('\n',metaEnd+1);old.erase(metaEnd+1,maskEnd-metaEnd);} // Remove BR7 ownership mask.
    const size_t head = old.find('\n', 4), tail = old.find('\n', head + 1);   //셋째 줄(웨이브)을 뺀다
    const size_t afterSummoner=old.find('\n',tail+1); // BR6 added a summoner line; BR2 has neither line.
    old.erase(head + 1, afterSummoner - head);
    old.replace(0, 3, "BR2");
    BossRaid::State loaded; Shop l; l.pool = f.pool;
    CHECK(load(old, loaded, l, meta) && loaded.minionTotal == 99 && loaded.bossStop == C::BossStopX && loaded.cannonEvery == C::CannonEvery && loaded.cannonDamage > 0);
    BossRaid::State damaged;damaged.begin({},1000,5000,0,0);
    damaged.boss()->x=.5f;damaged.boss()->walking=false;
    damaged.cannonEvery=10;damaged.cannonTimer=0;damaged.cannonFlight=5;damaged.cannonDamage=1000;damaged.cannonPercent=50;
    damaged.step(.01f);bool scaled=false;for(const auto& q:damaged.shots)if(q.source==BossRaid::CannonSource)scaled=q.damage==500;
    CHECK(scaled);
}

//성의 대포: 첫 발의 때, 범위와 직사, 맞는 때, 저장.
static void cannon() {
    const auto field = [](bool area) {
        BossRaid::State s; s.begin({}, 1000, 5000, 0, 0);
        Shop p; p.begin(s, pool(Middle), 16, 9);
        for (auto& h : s.party) h.hp = 0;
        s.sumParty();
        s.spawnGap = 0; s.waveRegion = -1; s.spawn = s.rush = 100000;
        s.boss()->x = .9f; s.boss()->attack = 100000; s.cannonArea = area; s.cannonFlight = 1.f;
        for (int n = 0; n < 3; ++n) { BossRaid::Enemy e; e.id = 100 + n; e.x = .4f + n * .1f; e.hp = e.maxHp = 1000000; e.attack = 100000; s.enemies.push_back(e); }
        BossRaid::Enemy away; away.id = 200; away.x = 1.2f; away.hp = away.maxHp = 1000000; away.attack = 100000; s.enemies.push_back(away);   //화면 밖
        return s;
    };
    for (int area = 0; area < 2; ++area) {
        BossRaid::State s = field(area != 0);
        CHECK(s.cannonDamage > 0 && s.cannonEvery == C::CannonEvery);
        const long long boss = s.boss()->hp, damage = s.cannonDamage;
        float fired = 0, landed = 0; int hits = 0, volleys = 0;
        for (int frame = 0; frame < 60 * 12; ++frame) {
            s.step(1.f / 60);
            for (const auto& ev : s.events) {
                if (ev.type == BossRaid::CannonFire) { fired = s.time; ++volleys; }
                if (ev.type == BossRaid::Hit && ev.source == BossRaid::CannonSource) { landed = s.time; ++hits; }
            }
        }
        CHECK(volleys == 1 && std::fabs(fired - C::CannonFirst) < .1f && std::fabs(landed - fired - 1.f) < .1f);
        CHECK(hits == (area ? 4 : 1) && s.boss()->hp == boss - (area ? damage : 0));
        for (const auto& e : s.enemies) if (e.id == 200) CHECK(e.hp == e.maxHp);
    }
    //날아가는 포탄까지 저장하고 잇는다. 대포가 없던 저장에는 달아 준다.
    BossRaid::State s; s.begin({}, 1000, 5000, 0, 0);
    Shop p; p.begin(s, pool(Middle), 16, 10);
    for (int frame = 0; frame < 60 * 9; ++frame) s.step(1.f / 60);
    Meta meta; const std::string text = save(s, p, meta);
    BossRaid::State b; Shop q; q.pool = p.pool;
    CHECK(load(text, b, q, meta) && save(b, q, meta) == text && b.cannonDamage == s.cannonDamage && b.shots.size() == s.shots.size());
}

int main() {
    for(int mask:{1,3,5,7}){
        BossRaid::State state;state.begin({},100,1000,0,0);Shop shop;shop.begin(state,{},16,123,mask);
        for(int h=0;h<3;++h)CHECK((state.party[h].hp>0)==!!(mask&(1<<h)));
        BossRaid::State loaded;Shop resumed;Meta meta;CHECK(load(save(state,shop,meta),loaded,resumed,meta)&&resumed.heroMask==mask);
        resumed.apply(loaded);for(int h=0;h<3;++h)CHECK((loaded.party[h].hpMax>0)==!!(mask&(1<<h)));
        for(int h=0;h<3;++h){Item item;item.kind=Gear;item.id=100;item.slot=slotOf(h,Weapon);item.star=1;CHECK(shop.eligible(item)==!!(mask&(1<<h)));}
    }
    std::puts("PASS raid unlocked hero masks, disabled gear offers and saved ownership roundtrip");
    rules();
    resume();
    wave();
    cannon();
    const char* accounts[] = { "none", "beginner", "middle", "all" };
    const char* styles[] = { "saver", "cheap", "nobuy" };
    for (int style = 0; style < 3; ++style) for (int account = 0; account < 4; ++account) {
        float low = 10000, high = 0, sum = 0; int wins = 0, n = 0, buys = 0, castle = 0, allies = 0, boss = 0, down = 0, dmgBoss = 0, dmgMinion = 0;
        for (int region : { 0, 4, 8, 13 }) for (unsigned seed : { 1u, 22u, 333u }) {
            const Result r = play((Account)account, (Style)style, region, region ? 1 : 0, seed + region);
            low = std::min(low, r.time); high = std::max(high, r.time); sum += r.time; wins += r.won; ++n; buys += r.purchases; castle += r.won ? r.castle : 0; allies += r.allies; boss += r.bossLeft; down += r.heroDown < 0 ? (int)r.time : r.heroDown; dmgBoss += r.boss; dmgMinion += r.minion;
            if (std::getenv("CS_RAID_SHOP_VERBOSE")) std::printf("  %s %s region=%2d seed=%3u won=%d time=%3.0f buys=%2d allies=%2d boss_left=%2d%% castle=%2d%% hero_down=%d boss=%d%% minion=%d%% coins=%lld\n",
                styles[style], accounts[account], region, seed, r.won, r.time, r.purchases, r.allies, r.bossLeft, r.castle, r.heroDown, r.boss, r.minion, r.left);
            //어떤 판도 10분을 크게 넘기지 않는다. 안 사면 진다.
            CHECK(r.time <= 630);
            if (style == Nobody) CHECK(!r.won);
            if (style == Saver) CHECK(r.time >= 300);
        }
        //모아 사는 사람은 거의 이긴다.
        if (style == Saver) CHECK(wins >= n - 1);
        std::printf("BALANCE %-5s %-8s wins=%2d/%d time=%3.0f..%3.0f avg=%3.0f buys=%2d allies=%2d castle=%2d%% boss_left=%2d%% hero_down=%3d dmg boss=%d%% minion=%d%%\n",
            styles[style], accounts[account], wins, n, low, high, sum / n, buys / n, allies / n, wins ? castle / wins : 0, boss / n, down / n, dmgBoss / n, dmgMinion / n);
    }
    std::printf(failures ? "%d FAIL\n" : "PASS boss raid shop\n", failures);
    return failures ? 1 : 0;
}
