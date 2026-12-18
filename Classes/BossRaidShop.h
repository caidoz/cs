#pragma once
//---- 보스 습격의 3칸 룰렛 상점 (엔진을 모른다) ----
//
//히어로 혼자 시작한다. 맞힐 때마다 코인이 쌓이고, 3칸에 나온 동료·장비 가운데
//하나를 사면 곧바로 다시 돈다. 전투는 멈추지 않는다.
//  · 이번 전투에서 산 것은 다시 나오지 않는다. 장비는 부위마다 더 높은 별만 나온다.
//  · 보유분이 모자라 겹칠 것 같으면, 보유하지 않은 더 높은 별을 대신 내보낸다(이번 전투만).
//  · 성의 자리가 가득 차면 가장 낮은 동료보다 높은 동료만 나오고, 사면 그 자리와 교대한다.
//중간 저장(save/load)은 전투와 상점을 한 덩어리로 담는다.
#include <algorithm>
#include "HeroFragmentGrowth.h"
#include <cmath>
#include <locale>
#include <sstream>
#include <string>
#include <vector>
#include "BossRaidModel.h"
#include "Data/BossRaidShopRules.h"

namespace BossShop {

enum Kind { Ally = 0, Gear = 1 };
//부위. 앞의 여섯은 히어로마다 따로 걸친다(전투판의 장비 계열과 같은 순서). 목걸이·반지는 함께 쓴다.
//방패는 표에 품목이 없어 뺐다.
enum Part { Weapon, Armor, Boots, Helm, Gloves, Pants, Neck, Ring, PartCount };
//칸: 히어로 h 의 몸 부위 = h*6 + part (0~17), 목걸이 18, 반지 19.
enum { BodyParts = 6, Heroes = BossRaidShopRules::HeroCount, NeckSlot = Heroes * BodyParts, RingSlot, SlotCount };
inline int slotOf(int hero, int part) { return part < BodyParts ? hero * BodyParts + part : NeckSlot + part - Neck; }
inline int partOf(int slot) { return slot < NeckSlot ? slot % BodyParts : Neck + slot - NeckSlot; }
inline int wearer(int slot) { return slot < NeckSlot ? slot / BodyParts : -1; }

struct Item {
    int kind = Ally;
    int id = -1;               //동료 번호, 장비는 종류*1000 + 품목
    int slot = -1, star = 1, level = 1;
    int percent = 100, intervalMs = 3500;   //동료의 공격 비율과 간격
    bool owned = true;
    bool valid() const { return id >= 0; }
    bool same(const Item& o) const { return valid() && kind == o.kind && id == o.id; }
    long long key() const { return (long long)kind * 10000000LL + id; }
};

inline int starIndex(int star) { return std::max(1, std::min(6, star)) - 1; }

struct Shop {
    std::vector<Item> pool;    //저장하지 않는다. 계정에서 다시 만든다.
    long long coins = 0;
    double fraction = 0;
    unsigned seed = 1;
    int seats = 1, purchases = 0, rerolls = 0, spins = 0;
    int heroMask=7; // Legacy runs retain their original three heroes.
    int heroLevels[3]={1,1,1}; // Runtime account quote; training is blocked during a live run.
    bool luckyUsed = false;
    long long baseDamage = 1, baseHeroHp = 1, baseCastle = 1;
    Item offers[3];
    std::vector<Item> team;    //앉은 동료. 순서 = State::fighters
    Item gear[SlotCount];      //걸친 장비
    std::vector<long long> bought;
    std::vector<Item> trials;  //이번 전투에서 써 본 미획득

    //s 는 동료 없이 begin() 을 마친 전투다. 긴 전투의 수치를 얹는다.
    void begin(BossRaid::State& s, const std::vector<Item>& items, int seatCount, unsigned randomSeed,int unlockedHeroes=7,const int* levels=nullptr) {
        namespace C = BossRaidShopRules;
        *this = Shop();
        if(levels)std::copy(levels,levels+3,heroLevels);
        heroMask=(unlockedHeroes|1)&7;
        pool = items;
        seats = std::max(1, seatCount);
        seed = randomSeed ? randomSeed : 1;
        coins = C::StartCoins;
        baseDamage = s.heroDamage; baseHeroHp = s.heroMax; baseCastle = s.castleMax;
        s.heroEvery = BossRaidRules::HeroEvery;
        s.bossEvery = C::BossEvery; s.bossPct = C::BossPct;
        s.minionHeroPct = C::MinionHeroPct; s.minionCastlePct = C::MinionCastlePct;
        s.cycle = C::CycleSeconds; s.cycleHp = C::CycleHpGrowth;
        s.enrageAt = C::EnrageAt; s.enrageStep = C::EnrageStep;
        //한 판은 보스 하나와 졸병 99 의 한 웨이브다. 졸병은 정해진 시간에 걸쳐 고르게 나온다.
        s.minionTotal = C::Minions;
        s.spawnGap = C::SpawnSeconds / C::Minions;
        s.bossStop = C::BossStopX;
        s.bossSpeed = (BossRaidRules::BossStartX - C::BossStopX) / C::BossArriveSeconds;
        s.cannonEvery = C::CannonEvery; s.cannonTimer = C::CannonFirst;
        s.cannonDamage = std::max(1LL, (long long)(baseDamage / (double)BossRaidRules::HeroEvery * C::CannonSeconds));
        const double crowd = std::max((double)C::MinionCrowdLow, std::min((double)C::MinionCrowdHigh, C::MinionCountBase / (double)(C::CycleSeconds / s.spawnGap)));
        const double enemyDamage=s.waveRegion>=0?BalancePacing::raidWeapon(s.waveRegion)*BossRaidRules::HeroDamagePct/100.0:baseDamage;
        s.minionHp = std::max(1LL, (long long)(enemyDamage * (double)C::MinionHpHits * crowd));
        if (BossRaid::Enemy* boss = s.boss())
            boss->hp = boss->maxHp = std::max(1LL, (long long)(enemyDamage / BossRaidRules::HeroEvery * C::BossHpSeconds*(s.waveRegion>=0?BattleStrategy::boss(s.strategyKind()).health:100)/100));
        //히어로 셋이 함께 선다.
        s.party.clear();
        for (int h = 0; h < Heroes; ++h) {
            BossRaid::Hero one;
            one.home = one.x = C::HeroHomeOf[h]; one.reach = C::HeroReachOf[h]; one.every = C::HeroEveryOf[h];
            one.delay = C::HeroDelayOf[h]; one.lasts = C::HeroLastsOf[h];
            one.timer = .3f * h;
            one.hp = one.hpMax = (heroMask&(1<<h))?std::max(1LL, baseHeroHp * C::HeroHpPct[h] / 100):0;
            s.party.push_back(one);
        }
        apply(s);
        for(auto& one:s.party)one.hp=one.hpMax;
        s.sumParty();
        roll(0);
    }
    double heroDps() const { return baseDamage / (double)BossRaidRules::HeroEvery; }

    //---- 효과 ----
    int gearStar(int slot) const { return gear[slot].valid() ? gear[slot].star : 0; }
    int gearPct(int slot, const int (&table)[6]) const { return gearStar(slot) ? table[starIndex(gearStar(slot))] : 0; }
    //세 히어로의 같은 부위를 더한 값(성에 주는 효과는 3 으로 나눠 쓴다).
    int partSum(int part, const int (&table)[6]) const { int n = 0; for (int h = 0; h < Heroes; ++h) n += gearPct(slotOf(h, part), table); return n; }
    BossRaid::Fighter fighter(const Item& item) const {
        namespace C = BossRaidShopRules;
        BossRaid::Fighter f;f.crew=item.id;f.star=item.star;
        f.interval = std::max(100, item.intervalMs) / 1000.f;
        const double dps = heroDps() * C::AllyUnitPct / 100.0 * C::StarPowerPct[starIndex(item.star)] / 100.0
            * std::max(1, item.percent) / 100.0 * (100 + C::AllyLevelPct * std::max(0, item.level - 1)) / 100.0
            * (100 + gearPct(NeckSlot, C::NeckPct)) / 100.0;
        f.damage = std::max(1LL, (long long)(dps * (std::max(100, item.intervalMs) / 1000.0)));
        return f;
    }
    double tacticalValue(const Item& item,const BossRaid::State& s) const {
        const auto f=fighter(item);const bool utility=BattleStrategy::healer(item.id)||BattleStrategy::shielder(item.id)||BattleStrategy::engineer(item.id);
        double value=f.damage/std::max(.1f,f.interval)*(utility?STRAT_UTILITY_HIT_PCT/100.0:1.0);
        const double missing=1.0-s.castle/(double)std::max(1LL,s.castleMax);
        if(BattleStrategy::healer(item.id))value+=heroDps()*(.15+missing*1.5);
        if(BattleStrategy::shielder(item.id))value+=heroDps()*(.12+missing);
        if(BattleStrategy::engineer(item.id))value+=s.cannonDamage/std::max(1.f,s.cannonEvery+s.cannonFlight)*std::max(0,BattleStrategy::engineeringPct(item.star)-s.engineering())/100.0;
        if(BattleStrategy::areaCrew(item.id))value*=1.0+.35*std::min(3,s.minions());
        if(s.waveRegion>=0&&s.strategyKind()==BattleStrategy::Armored&&item.id>=0&&item.id<64&&AllyBalance::Profiles[item.id].action==AllyBalance::Action::Expose)value*=1.3;
        return value;
    }
    void apply(BossRaid::State& s) const {
        namespace C = BossRaidShopRules;
        s.heroDamage = baseDamage;
        for (int h = 0; h < (int)s.party.size() && h < Heroes; ++h) {
            BossRaid::Hero& one = s.party[h];
            const Item& weapon=gear[slotOf(h,Weapon)];const Item& armor=gear[slotOf(h,Armor)];
            if(weapon.valid())one.weaponElement=CombatElement::equipment(weapon.id/1000,weapon.id%1000);
            if(armor.valid())one.armorElement=CombatElement::equipment(armor.id/1000,armor.id%1000);
            if(!(heroMask&(1<<h))){one.hp=one.hpMax=one.damage=0;one.busy=0;continue;}
            one.every = C::HeroEveryOf[h] * (100 - gearPct(slotOf(h, Gloves), C::GlovePct)) / 100.f;
            one.damage = std::max(1LL, (long long)(heroDps() * C::HeroEveryOf[h] * C::HeroSharePct / 100.0 * (100 + gearPct(slotOf(h, Weapon), C::WeaponPct)) / 100.0));
            one.hpMax = std::max(1LL, baseHeroHp * C::HeroHpPct[h] / 100 * (100 + gearPct(slotOf(h, Armor), C::ArmorPct)) / 100);
            one.damage=std::max(1LL,HeroFragmentGrowth::rebase(one.damage,heroLevels[0],heroLevels[h]));
            one.hpMax=std::max(1LL,HeroFragmentGrowth::rebase(one.hpMax,heroLevels[0],heroLevels[h]));
            one.hp = std::min(one.hp, one.hpMax);
        }
        s.sumParty();
        const long long castle = std::max(1LL, baseCastle * (100 + partSum(Helm, C::HelmPct) / Heroes) / 100);
        if (castle > s.castleMax) s.castle += castle - s.castleMax;
        s.castleMax = castle; s.castle = std::min(s.castle, s.castleMax);
        s.bossGuard = (float)(partSum(Pants, C::PantsPct) / Heroes);
        float repair = 0;
        for (int h = 0; h < Heroes; ++h) { const int star = gearStar(slotOf(h, Helm)); if (star) repair += C::HelmRepairPct[starIndex(star)] / Heroes; }
        s.repair = repair;
        for (int i = 0; i < (int)team.size() && i < (int)s.fighters.size(); ++i)
            {const auto derived=fighter(team[i]);s.fighters[i].damage=derived.damage;s.fighters[i].crew=derived.crew;s.fighters[i].star=derived.star;}
    }

    //---- 코인 ----
    //사건 하나가 벌어 주는 코인(화면의 동전도 이 몫을 들고 난다).
    double value(const BossRaid::Event& ev) const {
        if(ev.type==BossRaid::Hit&&ev.source==BossRaid::PeriodicSource)return 0;
        namespace C = BossRaidShopRules;
        double gain = 0;
        if (ev.type == BossRaid::Hit)
            gain = ev.source < 0 && ev.source != BossRaid::CannonSource ? C::HeroHitCoins * (100 + gearPct(slotOf(BossRaid::heroOf(ev.source), Boots), C::BootsPct)) / 100.0 : (double)C::AllyHitCoins;
        else if (ev.type == BossRaid::Death && ev.amount == 0) gain = C::KillCoins;
        return gain * (100 + gearPct(RingSlot, C::RingPct)) / 100.0;
    }
    //성의 생산 설비가 초당 만드는 코인(반지의 몫이 붙는다).
    double production() const {
        namespace C = BossRaidShopRules;
        return C::ProductionCoins * (100 + gearPct(RingSlot, C::RingPct)) / 100.0;
    }
    //step() 직후에 부른다.
    void earn(const BossRaid::State& s, float dt) {
        double gain = 0;
        for (const auto& ev : s.events) gain += value(ev);
        if (!s.over()) gain += production() * dt;
        fraction += gain;
        const long long whole = (long long)fraction;
        coins += whole; fraction -= whole;
    }
    long long price(const Item& item) const {
        namespace C = BossRaidShopRules;
        if (!item.valid()) return 0;
        long long value = (long long)C::Price[starIndex(item.star)] * (100 + C::PriceRisePct * purchases) / 100;
        if (!item.owned) value = value * C::TrialPricePct / 100;
        if (item.kind == Gear) value = value * C::GearPricePct / 100;
        return value;
    }
    long long rerollCost() const { return BossRaidShopRules::RerollBase + (long long)BossRaidShopRules::RerollStep * rerolls; }

    //---- 무엇이 나올 수 있는가 ----
    bool full() const { return (int)team.size() >= seats; }
    int weakest() const {
        int at = -1;
        for (int i = 0; i < (int)team.size(); ++i)
            if (at < 0 || team[i].star < team[at].star || (team[i].star == team[at].star && team[i].percent < team[at].percent)) at = i;
        return at;
    }
    bool wasBought(const Item& item) const { return std::find(bought.begin(), bought.end(), item.key()) != bought.end(); }
    bool eligible(const Item& item) const {
        if (!item.valid() || wasBought(item)) return false;
        if (item.kind == Gear) return item.slot >= 0 && item.slot < SlotCount && (item.slot>=NeckSlot||(heroMask&(1<<wearer(item.slot)))) && item.star > gearStar(item.slot);
        for (const auto& member : team) if (member.id == item.id) return false;
        if (!full()) return true;
        const int at = weakest();
        return at >= 0 && item.star > team[at].star;
    }

    //---- 룰렛 ----
    unsigned random(unsigned count) {
        seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
        return count ? seed % count : 0;
    }
    void roll(float time) {
        namespace C = BossRaidShopRules;
        const Item before[3] = { offers[0], offers[1], offers[2] };
        for (auto& offer : offers) offer = Item();
        for (int i = 0; i < 3; ++i) {
            const int allyChance = full() ? C::AllyChanceFullPct : C::AllyChancePct;
            const int first = (int)random(100) < allyChance ? Ally : Gear;
            //보유분(방금 본 것 빼고 → 포함) → 다른 갈래의 보유분 → 미획득 상위.
            Item found;
            for (int pass = 0; pass < 4 && !found.valid(); ++pass) {
                const int kind = pass < 2 ? first : 1 - first;
                found = pick(kind, true, time, pass % 2 == 0 ? before : nullptr);
            }
            if (!found.valid()) found = pickHigher(first, time);
            if (!found.valid()) found = pickHigher(1 - first, time);
            offers[i] = found;
        }
        //비싼 것만 서면 고를 것이 없다. 셋 가운데 하나는 가장 싼 축이어야 한다.
        if (spins > 0 || purchases == 0) keepOneCheap(time);
        //아주 운이 좋으면 미획득 고급품이 한 칸에 끼어든다. 전투당 한 번.
        if (!luckyUsed && spins > 0 && (int)random(1000) < C::LuckyPerMille) {
            std::vector<Item> rare;
            for (const auto& item : pool) if (!item.owned && item.star >= C::LuckyMinStar && eligible(item) && !offered(item)) rare.push_back(item);
            if (!rare.empty()) { offers[1 + random(2)] = weighted(rare, time); luckyUsed = true; }
        }
        ++spins;
    }
    bool canBuy(int i) const { return i >= 0 && i < 3 && offers[i].valid() && eligible(offers[i]) && coins >= price(offers[i]); }
    //산 동료가 앉은 자리를 seat 에 돌려준다(장비면 -1).
    bool buy(int i, BossRaid::State& s, int* seat = nullptr) {
        if (seat) *seat = -1;
        if (s.over() || !canBuy(i)) return false;
        const Item item = offers[i];
        coins -= price(item);
        ++purchases;
        bought.push_back(item.key());
        if (!item.owned) trials.push_back(item);
        if (item.kind == Ally) {
            if (!full()) {
                team.push_back(item); s.addFighter(fighter(item));
                if (seat) *seat = (int)team.size() - 1;
            } else {
                const int at = weakest();
                team[at] = item;
                BossRaid::Fighter f = fighter(item); f.timer = f.interval * .35f;
                s.fighters[at] = f;
                if (seat) *seat = at;
            }
        } else gear[item.slot] = item;
        apply(s);
        //갑옷을 새로 걸치면 체력이 가득 차고, 쓰러졌던 히어로가 일어선다.
        const int who = item.kind == Gear ? wearer(item.slot) : -1;
        if (who >= 0 && who < (int)s.party.size() && partOf(item.slot) == Armor) {
            BossRaid::Hero& one = s.party[who];
            if (one.hp <= 0) { one.x = one.home; one.timer = one.every * .5f; }
            one.hp = one.hpMax; s.sumParty();
        }
        roll(s.time);
        return true;
    }
    bool reroll(const BossRaid::State& s) {
        if (s.over() || coins < rerollCost()) return false;
        coins -= rerollCost(); ++rerolls;
        roll(s.time);
        return true;
    }

private:
    bool offered(const Item& item) const { for (const auto& o : offers) if (o.same(item)) return true; return false; }
    int weight(int star, float time) const {
        namespace C = BossRaidShopRules;
        const float t = std::max(0.f, std::min(1.f, time / C::LateAt));
        return std::max(1, (int)((C::EarlyWeight[starIndex(star)] * (1 - t) + C::LateWeight[starIndex(star)] * t) * 100));
    }
    //별 비중은 후보 수와 상관없게: 별의 몫을 그 별의 후보끼리 나눠 갖는다.
    Item weighted(const std::vector<Item>& list, float time) {
        if (list.empty()) return Item();
        int count[6] = {};
        for (const auto& item : list) ++count[starIndex(item.star)];
        std::vector<unsigned> share; unsigned total = 0;
        for (const auto& item : list) {
            const unsigned w = (unsigned)std::max(1, weight(item.star, time) / count[starIndex(item.star)]);
            share.push_back(w); total += w;
        }
        unsigned at = random(total);
        for (size_t i = 0; i < list.size(); ++i) { if (at < share[i]) return list[i]; at -= share[i]; }
        return list.back();
    }
    Item pick(int kind, bool owned, float time, const Item* skip) {
        std::vector<Item> list;
        for (const auto& item : pool) {
            if (item.kind != kind || item.owned != owned || !eligible(item) || offered(item)) continue;
            bool seen = false;
            if (skip) for (int k = 0; k < 3; ++k) seen |= skip[k].same(item);
            if (!seen) list.push_back(item);
        }
        return weighted(list, time);
    }
    //지금 데리고 있는 동료의 평균 별(내림). 미획득 동료는 이보다 낮은 것을 내지 않는다.
    int floorStar(int kind) const {
        if (kind != Ally || team.empty()) return 1;
        int sum = 0;
        for (const auto& item : team) sum += item.star;
        return std::max(1, sum / (int)team.size());
    }
    //보유분이 모자랄 때: 미획득 가운데 지금 수준 이상. 그마저 없으면 미획득 아무거나.
    Item pickHigher(int kind, float time) {
        std::vector<Item> list, any;
        for (const auto& item : pool) {
            if (item.kind != kind || item.owned || !eligible(item) || offered(item)) continue;
            any.push_back(item);
            if (item.star >= floorStar(kind)) list.push_back(item);
        }
        return weighted(list.empty() ? any : list, time);
    }
    void keepOneCheap(float time) {
        //보유분에 살 것이 있으면 보유분에서, 없으면 미획득에서 가장 싼 축을 하나 세운다.
        for (int owned = 1; owned >= 0; --owned) {
            const auto usable = [&](const Item& item) { return item.owned == (owned != 0) && eligible(item) && (owned || item.star >= floorStar(item.kind)); };
            int low = 7;
            for (const auto& item : pool) if (usable(item)) low = std::min(low, item.star);
            if (low == 7) continue;
            for (const auto& o : offers) if (o.valid() && o.star <= low + 1) return;
            std::vector<Item> list;
            for (const auto& item : pool) if (item.star <= low + 1 && usable(item) && !offered(item)) list.push_back(item);
            if (!list.empty()) offers[0] = weighted(list, time);
            return;
        }
    }
};

//---- 중간 저장 ----
struct Meta { int castle = 0, region = 0, hero = 0; };

namespace detail {
inline void put(std::ostream& o, const Item& i) {
    o << i.kind << ' ' << i.id << ' ' << i.slot << ' ' << i.star << ' ' << i.level << ' ' << i.percent << ' ' << i.intervalMs << ' ' << (i.owned ? 1 : 0) << '\n';
}
inline bool get(std::istream& in, Item& i) {
    int owned = 0;
    if (!(in >> i.kind >> i.id >> i.slot >> i.star >> i.level >> i.percent >> i.intervalMs >> owned)) return false;
    i.owned = owned != 0;
    return (i.kind == Ally || i.kind == Gear) && i.slot >= -1 && i.slot < SlotCount && i.star >= 0 && i.star <= 6;
}
}

inline std::string save(const BossRaid::State& s, const Shop& p, const Meta& m) {
    std::ostringstream o;
    o.imbue(std::locale::classic());
    o.precision(17);
    o << "BR7\n" << m.castle << ' ' << m.region << ' ' << m.hero << '\n';
    o << p.heroMask << '\n';
    o << s.minionTotal << ' ' << s.bossStop << ' ' << s.bossSpeed << ' ' << s.cannonEvery << ' ' << s.cannonTimer << ' ' << s.cannonFlight << ' ' << s.cannonDamage << ' ' << s.cannonArea << '\n';
    o << s.summonerNpc << '\n';
    o << s.time << ' ' << s.spawn << ' ' << s.rush << ' ' << s.heroTimer << ' ' << s.nextId << ' ' << s.nextShot << ' ' << s.kills << ' ' << s.spawned << '\n';
    o << s.castle << ' ' << s.castleMax << ' ' << s.hero << ' ' << s.heroMax << ' ' << s.heroDamage << ' ' << s.minionHp << '\n';
    o << s.heroEvery << ' ' << s.bossEvery << ' ' << s.bossPct << ' ' << s.minionHeroPct << ' ' << s.minionCastlePct << ' ' << s.bossGuard << ' ' << s.repair << ' ' << s.repairStore << '\n';
    o << s.cycle << ' ' << s.cycleHp << ' ' << s.waveCycle << ' ' << s.enrageAt << ' ' << s.enrageStep << ' ' << s.waveRegion << ' ' << s.waveEmitted[0] << ' ' << s.waveEmitted[1] << ' ' << s.waveEmitted[2] << ' ' << s.currentWave << '\n';
    o << s.partyRun << ' ' << s.spawnGap << ' ' << s.party.size() << '\n';
    for (const auto& h : s.party)
        o << h.x << ' ' << h.home << ' ' << h.reach << ' ' << h.every << ' ' << h.delay << ' ' << h.lasts << ' ' << h.timer << ' ' << h.busy << ' ' << h.hp << ' ' << h.hpMax << ' ' << h.damage << ' ' << h.facing << '\n';
    o << s.fighters.size() << '\n';
    for (const auto& f : s.fighters) o << f.damage << ' ' << f.interval << ' ' << f.timer << '\n';
    o << s.enemies.size() << '\n';
    for (const auto& e : s.enemies)
        o << e.id << ' ' << (e.boss ? 1 : 0) << ' ' << e.look << ' ' << e.lane << ' ' << e.attacks << ' ' << e.age << ' ' << e.x << ' ' << e.attack << ' ' << e.windup << ' ' << e.speed << ' ' << e.stride << ' ' << e.hp << ' ' << e.maxHp << ' ' << (e.walking ? 1 : 0) << '\n';
    o << s.shots.size() << '\n';
    for (const auto& q : s.shots) o << q.id << ' ' << q.source << ' ' << q.target << ' ' << q.age << ' ' << q.flight << ' ' << q.damage << '\n';
    o << p.coins << ' ' << p.fraction << ' ' << p.seed << ' ' << p.seats << ' ' << p.purchases << ' ' << p.rerolls << ' ' << p.spins << ' ' << (p.luckyUsed ? 1 : 0) << ' ' << p.baseDamage << ' ' << p.baseHeroHp << ' ' << p.baseCastle << '\n';
    for (const auto& i : p.offers) detail::put(o, i);
    o << p.team.size() << '\n';
    for (const auto& i : p.team) detail::put(o, i);
    for (const auto& i : p.gear) detail::put(o, i);
    o << p.bought.size() << '\n';
    for (long long k : p.bought) o << k << '\n';
    o << p.trials.size() << '\n';
    for (const auto& i : p.trials) detail::put(o, i);
    o << "STATUS1 " << s.shots.size() << '\n';
    for(const auto& q:s.shots)o<<q.id<<' '<<q.affliction<<'\n';
    o << "ATTR1 " << s.poisonClock << ' ' << s.party.size() << '\n';
    for(const auto& h:s.party){o<<h.weaponElement<<' '<<h.armorElement<<' '<<h.immuneMask<<' '<<h.resistPct;for(auto n:h.debuff)o<<' '<<n;o<<'\n';}
    o<<s.shots.size()<<'\n';for(const auto& q:s.shots)o<<q.id<<' '<<q.element<<'\n';
    if(std::any_of(s.shots.begin(),s.shots.end(),[](const BossRaid::Shot& q){return q.source==BossRaid::EnemyBurstSource;})){
        o<<"BURST1 "<<s.shots.size()<<'\n';for(const auto& q:s.shots)o<<q.id<<' '<<q.burst<<' '<<q.attackSlot<<' '<<q.attackTurn<<' '<<q.firstContact<<'\n';
    }
    o << "END\n";
    return o.str();
}

//실패하면 s·p·m 은 그대로다. pool 은 부르는 쪽이 채운다.
inline bool load(const std::string& text, BossRaid::State& state, Shop& shop, Meta& meta) {
    std::istringstream in(text);
    in.imbue(std::locale::classic());
    std::string tag;
    if (!(in >> tag) || (tag != "BR2" && tag != "BR5" && tag != "BR6" && tag != "BR7")) return false;
    const bool older = tag == "BR2";   //tag 는 끝 표시를 읽을 때 다시 쓴다
    BossRaid::State s; Shop p; Meta m;
    if (!(in >> m.castle >> m.region >> m.hero)) return false;
    if(tag=="BR7"&&(!(in>>p.heroMask)||p.heroMask<1||p.heroMask>7||!(p.heroMask&1)))return false;
    if (!older) {
        if (!(in >> s.minionTotal >> s.bossStop >> s.bossSpeed >> s.cannonEvery >> s.cannonTimer >> s.cannonFlight >> s.cannonDamage >> s.cannonArea)) return false;
        if (s.minionTotal < 1 || s.minionTotal > 1000 || !(s.bossSpeed >= 0) || !(s.cannonEvery >= 0) || !(s.cannonFlight > 0) || s.cannonDamage < 0) return false;
    } else {   //BR2: 졸병 수가 정해지기 전의 저장. 지금 규칙의 한 웨이브로 잇는다.
        namespace C = BossRaidShopRules;
        s.minionTotal = C::Minions; s.bossStop = C::BossStopX;
        s.bossSpeed = (BossRaidRules::BossStartX - C::BossStopX) / C::BossArriveSeconds;
    }
    if((tag=="BR6"||tag=="BR7")&&(!(in>>s.summonerNpc)||s.summonerNpc < -1||s.summonerNpc>=360))return false;
    if (!(in >> s.time >> s.spawn >> s.rush >> s.heroTimer >> s.nextId >> s.nextShot >> s.kills >> s.spawned)) return false;
    if (!(in >> s.castle >> s.castleMax >> s.hero >> s.heroMax >> s.heroDamage >> s.minionHp)) return false;
    if (!(in >> s.heroEvery >> s.bossEvery >> s.bossPct >> s.minionHeroPct >> s.minionCastlePct >> s.bossGuard >> s.repair >> s.repairStore)) return false;
    if (!(in >> s.cycle >> s.cycleHp >> s.waveCycle >> s.enrageAt >> s.enrageStep >> s.waveRegion >> s.waveEmitted[0] >> s.waveEmitted[1] >> s.waveEmitted[2] >> s.currentWave)) return false;
    size_t n = 0;
    if (!(in >> s.partyRun >> s.spawnGap >> n) || n != Heroes) return false;
    s.party.resize(n);
    for (auto& h : s.party) {
        if (!(in >> h.x >> h.home >> h.reach >> h.every >> h.delay >> h.lasts >> h.timer >> h.busy >> h.hp >> h.hpMax >> h.damage >> h.facing)) return false;
        if (!(h.every > 0) || h.hp < 0 || h.hp > h.hpMax) return false;
    }
    if (!(in >> n) || n > 64) return false;
    s.fighters.resize(n);
    for (auto& f : s.fighters) if (!(in >> f.damage >> f.interval >> f.timer) || !(f.interval > 0)) return false;
    if (!(in >> n) || n > 256) return false;
    s.enemies.resize(n);
    for (auto& e : s.enemies) {
        int boss = 0, walking = 0;
        if (!(in >> e.id >> boss >> e.look >> e.lane >> e.attacks >> e.age >> e.x >> e.attack >> e.windup >> e.speed >> e.stride >> e.hp >> e.maxHp >> walking)) return false;
        e.boss = boss != 0; e.walking = walking != 0;
        if (e.hp <= 0 || e.hp > e.maxHp) return false;
    }
    if (!(in >> n) || n > 512) return false;
    s.shots.resize(n);
    for (auto& q : s.shots) if (!(in >> q.id >> q.source >> q.target >> q.age >> q.flight >> q.damage) || q.source >= (int)s.fighters.size()) return false;
    int lucky = 0;
    if (!(in >> p.coins >> p.fraction >> p.seed >> p.seats >> p.purchases >> p.rerolls >> p.spins >> lucky >> p.baseDamage >> p.baseHeroHp >> p.baseCastle)) return false;
    p.luckyUsed = lucky != 0;
    for (auto& i : p.offers) if (!detail::get(in, i)) return false;
    if (!(in >> n) || n > 64) return false;
    p.team.resize(n);
    for (auto& i : p.team) if (!detail::get(in, i) || i.kind != Ally || i.id < 0 || i.id >= 64) return false;
    for (auto& i : p.gear) if (!detail::get(in, i)) return false;
    if (!(in >> n) || n > 4096) return false;
    p.bought.resize(n);
    for (auto& k : p.bought) if (!(in >> k)) return false;
    if (!(in >> n) || n > 4096) return false;
    p.trials.resize(n);
    for (auto& i : p.trials) if (!detail::get(in, i)) return false;
    if(!(in>>tag))return false;
    if(tag=="STATUS1"){
        size_t count=0;if(!(in>>count)||count!=s.shots.size())return false;
        for(size_t i=0;i<count;++i){int id=0,kind=-1;if(!(in>>id>>kind)||id!=s.shots[i].id||(kind!=-1&&!BattleStatusView::dotKind(kind)))return false;
            if(kind>=0&&s.shots[i].source!=BossRaid::PeriodicSource)return false;s.shots[i].affliction=kind;}
        if(!(in>>tag))return false;
    }
    if(tag=="ATTR1"){
        size_t count=0;if(!(in>>s.poisonClock>>count)||!std::isfinite(s.poisonClock)||s.poisonClock<0||s.poisonClock>=1||count!=s.party.size())return false;
        for(auto& h:s.party){if(!(in>>h.weaponElement>>h.armorElement>>h.immuneMask>>h.resistPct)||h.weaponElement<0||h.weaponElement>=CombatElement::Count||h.armorElement<0||h.armorElement>=CombatElement::Count||h.immuneMask<0||h.immuneMask>31||h.resistPct<0||h.resistPct>100)return false;
            for(auto& n:h.debuff)if(!(in>>n)||!std::isfinite(n)||n<0||n>6)return false;}
        if(!(in>>count)||count!=s.shots.size())return false;
        for(auto& q:s.shots){int id=0;if(!(in>>id>>q.element)||id!=q.id||q.element<0||q.element>=CombatElement::Count)return false;}
        if(!(in>>tag))return false;
    }
    if(tag=="BURST1"){
        size_t contacts=0;if(!(in>>contacts)||contacts!=s.shots.size())return false;
        for(auto& q:s.shots){int id=0;if(!(in>>id>>q.burst>>q.attackSlot>>q.attackTurn>>q.firstContact)||id!=q.id||q.burst<0||q.attackSlot< -1||q.attackSlot>2||q.attackTurn<0||q.attackTurn>1000000)return false;
            if(q.source==BossRaid::EnemyBurstSource){if(q.burst<1||q.attackSlot<0||!std::isfinite(q.age)||!std::isfinite(q.flight)||q.flight<=0)return false;}
            else if(q.burst||q.attackSlot!=-1||q.attackTurn||q.firstContact)return false;}
        if(!(in>>tag))return false;
    }
    if(tag!="END")return false;
    if (p.team.size() != s.fighters.size() || p.seats < 1 || (int)p.team.size() > p.seats) return false;
    if (s.castle <= 0 || s.castle > s.castleMax || s.hero < 0 || s.hero > s.heroMax || !(s.heroEvery > 0) || (!s.boss() && older)) return false;
    if (older) {   //대포가 없던 저장에도 지금의 대포를 단다.
        namespace C = BossRaidShopRules;
        s.cannonEvery = C::CannonEvery; s.cannonTimer = C::CannonFirst;
        s.cannonDamage = std::max(1LL, (long long)(s.heroDamage / (double)BossRaidRules::HeroEvery * C::CannonSeconds));
    }
    p.pool = shop.pool;
    for(size_t i=0;i<p.team.size();++i){s.fighters[i].crew=p.team[i].id;s.fighters[i].star=p.team[i].star;}
    state = s; shop = p; meta = m;
    return true;
}
}
