#pragma once
// Dependencies must retain the platform ABI even when this model is included
// from a packed save declaration. ARM64 libc++ std::function is 16-byte aligned;
// parsing it under pack(8) changes Cocos Node/RenderTexture field offsets.
#pragma pack(push)
#pragma pack()
// TURNRPG run state. No engine globals, persistent equipment or ACTIONRPG data.
//
// 합성은 6단 = 성급이다. 계열(family)은 역할군 4 + 코스튬 장비 6.
// 같은 역할·같은 ★ 블록 둘을 합치면 그 역할의 ★+1 동료 중 하나가 무작위로
// 나온다(운빨존많겜 식). 어느 동료가 나올 수 있는지는 Roster 가 들고 있고,
// 피해·특성은 Stats 가 동료 번호로 들고 있다. 판은 공격해도 비지 않는다.
#include <algorithm>
#include <functional>
#include <cmath>
#include <cstdint>
#include <vector>
#include <sstream>
#include <string>
#include "BoardModel.h"
#include "EquipmentFootprint.h"
#include "CompactEquipmentPolicy.h"
#include "MonsterPartsModel.h"
#include "FieldBattleModel.h"
#include "BattleStrategy.h"
#include "Data/CrewHeroCallTiers.h"
#include "Data/HeroSkillStrength.h"
#include "RaidRegionScenery.h"
#include "Def/EnemyDef.h"
#include "RegionalEncounterPlan.h"
#include "Data/AdventureEncounters.h"
#include "EnemyStatusIdentity.h"
#include "CombatElementRules.h"
#include "BossAttackRules.h"
#include "CounterStrikeBudget.h"
#include "Data/CrewSkillTurns.h"
#include "Data/CombatEffectTiming.h"
#include "DeckLinkBalance.h"
#include "HeroCallBalance.h"
#pragma pack(pop)

#pragma pack(push, 8)

namespace MergeRoulette {
enum { Width=12, Height=6, Cells=Width*Height, MaxLevel=BLOCK_LV_MAX, SpinLimit=BOARD_SPINS,
       Roles=4, Sword=4, Armor=5, Boots=6, Helm=7, Gloves=8, Pants=9, FamilyCount=10, GearCount=6, WavesPerStage=15, RosterCell=8, SaveVersion=38 };
inline int BossTier(int wave) {return wave==4?1:wave==9?2:wave==14?3:0;}
inline bool DefensiveGear(int family) {return family==Armor||family==Helm||family==Pants;}
struct Shape {
    int width=BOARD_W,height=BOARD_H;
    unsigned rows[Height]={63,63,63,63,63,63};
    bool valid() const {
        if(width<1||width>Width||height<1||height>Height)return false;
        int count=0;
        for(int y=0;y<Height;++y) {if(rows[y]>>width || (y>=height&&rows[y]))return false;count+=rows[y]!=0;}
        return count>0;
    }
    bool contains(int x,int y) const {return x>=0&&y>=0&&x<width&&y<height&&(rows[y]&(1u<<x));}
};
enum Trait { Expose, Inspire, Strike, Volley, Chill, Burn };
// Castle appearance never changes capacity. Four paid columns unlock independently.
inline Shape BattleShape(int stage,int expansion=0) {
    Shape out;for(auto& row:out.rows)row=0;
    out.width=5+std::max(0,std::min(4,expansion));out.height=4;
    for(int y=0;y<4;++y)out.rows[y]=(1u<<out.width)-1;
    return out;
}
struct Block {
    int skillCooldown=-1; // -1 imports the legacy kind-wide cooldown until this instance casts.
    int family=-1, level=1, crew=-1, x=-1, y=-1;   // crew: 역할 계열이면 동료 번호, 장비면 -1
    //눕혔는가. 장비는 ★5 가 5x1 이라 세로로 눕혀야 들어가는 자리가 많다.
    //동료는 1x1 이라 눕히나 마나 같다.
    bool rot=false;
    long long ownedId=0,ownedPower=0;
    int ownedDetail=-1,ownedGrade=0,ownedW=0,ownedH=0;
    // Ephemeral remote-profile geometry; ordinary saved runs leave these zero.
    int visualW=0,visualH=0;
 unsigned cells=0;bool geometryExplicit=false;int turns=-1;
    int weaponHero=0; // 0: captain gear, 1/2: opening support hero weapon.
    bool placed() const { return x>=0 && y>=0; }
};
// 동료 블록은 ★ 에 상관없이 1×2. 장비 블록의 칸 모양은 그림이 정한다 -
// configure() 가 GridGearPart 로 재서 MergeBoard::SetGearShape 에 넣는다(계열
// 줄 = family-Sword). 그래서 무기만 크고 투구·갑옷·목걸이는 1×1 에 머문다.
inline int Wide(int family,int level) { return family<Roles?MergeBoard::BlockWOf(LINEAGE_CREW,level):MergeBoard::GearW(family-Sword,level); }
inline int Tall(int family,int level) { return family<Roles?MergeBoard::BlockHOf(LINEAGE_CREW,level):MergeBoard::GearH(family-Sword,level); }
//눕힌 블록은 가로세로가 바뀐다. 크기를 묻는 곳이 전부 이 둘을 거치므로
//여기 두 줄이면 판정·그리기·저장이 같이 따라온다.
inline int QuarterTurns(const Block& b){if(b.turns<0||b.rot!=((b.turns&1)!=0))return b.rot?1:0;return b.turns;}
inline void SetTurns(Block& b,int turns){b.turns=(turns%4+4)%4;b.rot=(b.turns&1)!=0;}
inline int Wide(const Block& b) { const int w=b.ownedId?b.ownedW:b.visualW?b.visualW:Wide(b.family,b.level),h=b.ownedId?b.ownedH:b.visualH?b.visualH:Tall(b.family,b.level);return QuarterTurns(b)&1?h:w; }
inline int Tall(const Block& b) { const int w=b.ownedId?b.ownedW:b.visualW?b.visualW:Wide(b.family,b.level),h=b.ownedId?b.ownedH:b.visualH?b.visualH:Tall(b.family,b.level);return QuarterTurns(b)&1?w:h; }
inline EquipmentFootprint::Shape Footprint(const Block& b){
 const int w=b.ownedId?b.ownedW:b.visualW?b.visualW:Wide(b.family,b.level),h=b.ownedId?b.ownedH:b.visualH?b.visualH:Tall(b.family,b.level);
 EquipmentFootprint::Shape shape={w,h,b.geometryExplicit?b.cells:b.family>=Sword?MergeBoard::GearMask(b.family-Sword,b.level):0};
 for(int n=0;n<QuarterTurns(b);++n)shape=EquipmentFootprint::turn(shape);return shape;
}
inline bool Occupies(const Block& b,int x,int y){return EquipmentFootprint::at(Footprint(b),x,y);}
inline bool UniqueOrientation(const Block& b,int turn){Block now=b;SetTurns(now,turn);const auto n=Footprint(now);for(int i=0;i<turn;++i){Block old=b;SetTurns(old,i);const auto p=Footprint(old);if(n.w==p.w&&n.h==p.h&&n.cells==p.cells)return false;}return true;}
inline bool Rotatable(const Block& b){return Wide(b)!=Tall(b)||Footprint(b).cells!=0;}
inline int OverlapCells(const Block& a,const Block& b){int n=0;for(int y=0;y<Tall(a);++y)for(int x=0;x<Wide(a);++x)if(Occupies(a,x,y)&&Occupies(b,a.x+x-b.x,a.y+y-b.y))++n;return n;}
inline float OverlapArea(const Block& a,float left,float top,const Block& b){
 float n=0;for(int y=0;y<Tall(a);++y)for(int x=0;x<Wide(a);++x)if(Occupies(a,x,y))
 for(int by=0;by<Tall(b);++by)for(int bx=0;bx<Wide(b);++bx)if(Occupies(b,bx,by))
  n+=std::max(0.f,std::min(left+x+1,b.x+bx+1.f)-std::max(left+x,b.x+bx+0.f))*std::max(0.f,std::min(top+y+1,b.y+by+1.f)-std::max(top+y,b.y+by+0.f));
 return n;
}

// 동료마다 한 방의 세기와 특성. 레벨(=★)은 블록이 들고 있으므로 여기엔 없다.
struct CrewStats {
    long long power=20;
    long long weaponPercentBps=-1; // Derived coefficient; negative only for legacy/external explicit-power fixtures.
    int cannonSupportPct=0; // Derived from owned crew; never saved or granted.
    Trait trait=Strike;
    bool summon=false;     // SKILL3 가 소환 계열이면 ★5·6 블록이 소환수를 남긴다
    int element=0,status=-1;
    bool fire=false,piercing=false,area=false;
    bool heroSkill=false;  // Read-only native action metadata for strategic onboarding; not serialized.
    int casterHero=-1;
};
struct Stats {
    CrewStats crew[64];
    long long armor[GearCount][MaxLevel]={};
    bool realVitals=false;
    long long heroHealth=0,heroArmor=0;
    int weaponHero=0,partyWeaponDetail[2]={-1,-1};
    int equippedWeaponElement=0,heroElement=0,heroWeaponElement[3]={}; // Derived from real worn gear, not serialized.
    int weaponDetail[MaxLevel]={-1,-1,-1,-1,-1,-1};
    int weaponPiercePct=0,weaponStunPct=0,weaponProc[5]={};
    bool weaponPiercing=false;
    long long weapon=20;   // 검 블록 Lv1 한 방 = 히어로 평타
    // 검 한 자루가 단독으로 낼 히어로 평타. 합성 단계 배율은 쓰지 않는다 - 센 검은 검 자체가 세다.
    long long weaponBy[MaxLevel]={};                       // 단계별 기본 검(몽둥이→…)
    std::vector<std::pair<long long,long long>> ownedWeaponDamage;   // 보유 검 id → 평타
    struct WeaponTierQuote {long long id=0;int level=1,detail=0;long long damage=0;};
    std::vector<WeaponTierQuote> ownedWeaponTiers; // Derived live quotes; one physical lineage can have several battle tiers.
    long long weaponDamageOf(const Block& b) const {
        if(b.ownedId)for(const auto& p:ownedWeaponTiers)if(p.id==b.ownedId&&p.level==b.level&&p.damage>0)return p.damage;
        if(b.ownedId)for(const auto& p:ownedWeaponDamage)if(p.first==b.ownedId&&p.second>0)return p.second;
        if(!b.ownedId){const int l=std::max(1,std::min((int)MaxLevel,b.level))-1;if(weaponBy[l]>0)return weaponBy[l];}
        return weapon;
    }
    long long partyAttack[2]={}; // Unlocked gunner/hunter join every attack exchange.
};
// 역할 × ★ 에 어떤 동료가 설 수 있는가(보유 기준). 합성 결과·릴 결과가 여기서 뽑힌다.
struct Roster {
    int count[Roles][MaxLevel+1]={};
    int crew[Roles][MaxLevel+1][RosterCell]={};
    bool add(int role,int star,int id) {
        if(role<0||role>=Roles||star<1||star>MaxLevel||id<0||id>=64||count[role][star]>=RosterCell)return false;
        for(int k=0;k<count[role][star];++k)if(crew[role][star][k]==id)return true;
        crew[role][star][count[role][star]++]=id;return true;
    }
    bool has(int role,int star) const {return role>=0&&role<Roles&&star>=1&&star<=MaxLevel&&count[role][star]>0;}
    int first(int role,int star) const {return has(role,star)?crew[role][star][0]:-1;}
};
struct Shot { int linkX=-1,linkY=-1; Block block; long long damage=0; int summonTurns=0; long long dot=0; int dotTurns=0; bool fire=false,piercing=false; int element=0,status=-1; int dotKind=-1;bool dotApplied=false;bool skillActive=true; bool statusApplied=false,area=false; int statusTargets=0; };   //dot: 눈금 전투에서 맞은 적에게 남는 지속 피해
struct Effects {
    int controlPct=0;
    std::vector<Block> crewCasts;
    int dotKind=-1,dotTarget=-1;
    std::uint64_t crewUsed=0;
    long long healing=0; // Consumed once before the counter; checkpointed in v25.
    int expose=0, inspire=1, skip=0;
    long long protect=0;   //이번 턴 판 위 방어구 블록 값의 합(표시·옛 목숨 모드용)
    long long charge=0;    //그 방어구들이 한 턴에 방어막을 채우는 양(= 블록 값 그대로)
    bool half=false;
    long long dot=0;
    int dotTurns=0;
};
struct Run {
    bool spatialCrewOrder=false; // v37 queues keep companions at their own board turn.
    bool equipmentLinks=false; // New queues freeze their recipient metadata in MR3 v36.
    int dotKind=-1,dotTarget=-1;
    int crewCooldown[64]={};
    // Legacy waits remain in the save for compatibility; placement now gates casts.
    bool crewReady(int crew)const{return crew>=0&&crew<64;}
    int cooldown(const Block&)const{return 0;}
    static bool touching(const Block& a,const Block& b){
        if(!a.placed()||!b.placed())return false;
        for(int y=0;y<Tall(a);++y)for(int x=0;x<Wide(a);++x)if(Occupies(a,x,y))
            for(int d=0;d<4;++d){const int dx[]={1,-1,0,0},dy[]={0,0,1,-1};
                if(Occupies(b,a.x+x+dx[d]-b.x,a.y+y+dy[d]-b.y))return true;}
        return false;
    }
    static int linkFamily(int crew){
        return Sword+BattleStrategy::linkedEquipment(crew);
    }
    static bool primary(int family){return family==Sword||family==Armor;}
    static int targetFamily(const Block& source){return source.family<Roles?linkFamily(source.crew):source.family==Gloves?Sword:Armor;}
    bool linkedTo(const Block& source,const Block& target)const{
        return (source.family>=0&&source.family<Roles||source.family==Gloves||source.family==Helm||source.family==Pants||source.family==Boots)
            &&target.family==targetFamily(source)&&touching(source,target);
    }
    int linkCount(const Block& source)const{int n=0;for(const auto& g:board)n+=linkedTo(source,g);return n;}
    const Block* linkedGear(const Block& source)const{
        const Block* best=nullptr;for(const auto& gear:board)if(linkedTo(source,gear))
            if(!best||gear.x>best->x||(gear.x==best->x&&gear.y<best->y))best=&gear;
        return best;
    }
    bool crewReady(const Block& b)const{if(!crewReady(b.crew))return false;for(const auto& g:board)if(linkedTo(b,g)&&heroAlive(g.weaponHero))return true;return false;}
    int gearSupport(const Block& target,int family,int cap)const{
        int result=0;for(const auto& b:board)if(b.family==family&&linkedTo(b,target))
            result+=family==Gloves?DeckLinkBalance::glovePct(b.level):family==Helm?DeckLinkBalance::helmPct(b.level):family==Pants?DeckLinkBalance::pantsPct(b.level):DeckLinkBalance::bootsPct(b.level);
        return std::min(cap,result);
    }
    int minorBasePct(int family,int cap)const{int pct=0;for(const auto& b:board)if(b.family==family&&b.placed())pct+=DeckLinkBalance::minorBasePct(b.level);return std::min(cap,pct);}
    int armorMitigation()const{int pct=0;for(const auto& b:board)if(b.family==Armor)pct=std::max(pct,gearSupport(b,Pants,DeckLinkBalance::MitigationCap));return heroDown()?0:pct;}
    long long mitigated(long long damage)const{return damage*(100-std::min(35,armorMitigation()+effects.controlPct))/100;}
    void reserveCrewSkills(const Effects&){ }
    void finishCrewTurn(){for(auto& left:crewCooldown)if(left>0)--left;for(auto* list:{&board,&tray})for(auto& b:*list)if(b.skillCooldown>0)--b.skillCooldown;}

    const int* visualGearShapes=nullptr; // [6][6][2], presentation profile only
    const unsigned* visualGearMasks=nullptr;
    void (*growGear)(Block&)=nullptr; // Native tier identity/footprint, derived again on entry; never serialized.
    bool (*sameGear)(const Block&,const Block&)=nullptr; // Actual displayed native identity, rebound on entry.
    void stampGeometry(Block& b)const{
     if(b.family<Roles||b.family>=FamilyCount||b.level<1||b.level>MaxLevel||b.ownedId||b.weaponHero)return;
     int g=b.family-Sword,l=b.level-1,at=(g*MaxLevel+l)*2;
     b.visualW=visualGearShapes?visualGearShapes[at]:Wide(b.family,b.level);b.visualH=visualGearShapes?visualGearShapes[at+1]:Tall(b.family,b.level);
     b.cells=visualGearMasks?visualGearMasks[g*MaxLevel+l]:MergeBoard::GearMask(g,b.level);b.geometryExplicit=true;
    }
    struct PendingCard {int type=0,detail=0,grade=0,lv=1;long long count=1;int fragmentHero=-1;};
    std::vector<PendingCard> pendingRewards;
    std::vector<PendingCard> earnedRewards; // Presentation ledger; never grants inventory.
    int pendingChest=-1;
    bool pendingTutorial=false;
    bool pendingRegionClear=false;
    long long pendingExperience=0;
    //---- 거리 눈금 전투 ----
    //
    //active 면 몬스터 한 마리 대신 0(성문)~8 눈금 위의 여러 적과 싸운다(FieldBattleModel.h). 꺼져 있으면
    //(튜토리얼·공성전·성 방어·옛 시험) 아래의 단일 몬스터 규칙 그대로다. 켜진 동안 enemyHp 는 남은 적 전부의
    //체력 합이라 "0 이면 처치" 가 그대로 통한다.
    FieldBattle::State field;
    //눈금 전투에서만 히어로가 쓰러져도 판이 이어진다. 장비는 멈추고 동료·대포는 계속 쓰며, 성문이 무너지면 진다.
    bool resting=false;   //공성전: 이 편의 영웅이 쓰러졌다(성만 남았다). 저장하지 않는다
    long long castleHealth=0,castleHealthMax=0;
    // Runtime siege context: reconstructed from the frozen sides, never a save migration.
    unsigned livingHeroMask=7;
    int siegeDamageMultiplier=1;
    //같이 선 히어로의 체력 몫. 체력통은 대장 · 디아나 · 맥스 순으로 쌓여 있고 맨 뒤(맥스)부터 쓰러진다 -
    //남은 체력이 그 앞사람들 몫의 합 이하가 되면 그 히어로는 쓰러진 것이다. 0 이면 몫을 따로 두지 않는다.
    long long partyFloor[2]={0,0};
    bool heroAlive(int h) const {return h>=0&&h<3&&(livingHeroMask&(1u<<h))&&!heroDown()&&(h==0||partyFloor[h-1]<=0||lives>partyFloor[h-1]);}
    bool heroDown() const {return resting||((field.active||castleHealthMax>0)&&lives<=0);}
    bool defeated() const {return field.active?field.castle<=0:castleHealthMax>0?castleHealth<=0:lives<=0;}
    void setCastleHealth(long long maximum) {
        maximum=std::max(1LL,std::min(1000000000000000LL,maximum));
        if(castleHealthMax==0)castleHealth=maximum;
        else castleHealth=std::min(maximum,castleHealth);
        castleHealthMax=maximum;
    }
    void receiveHealthDamage(long long damage) {
        damage=std::max(0LL,damage);const long long hit=std::min(lives,damage);
        lives-=hit;damage-=hit;
        if(castleHealthMax>0)castleHealth=std::max(0LL,castleHealth-damage);
        if(heroDown())guard=0;
    }
    void syncField() {
        if(!field.active)return;
        enemyHp=field.totalHp();enemyMax=std::max(std::max(1LL,enemyMax),enemyHp);
    }
    // Preserve a resumed run when retiring the distance-ruler prototype.
    void useSingleEnemy(long long full,long long attack) {
        if(!field.active)return;
        const long long remaining=std::max(0LL,enemyHp),maximum=std::max(1LL,enemyMax);
        field=FieldBattle::State();enemyMax=std::max(1LL,full);
        enemyHp=std::min(enemyMax,std::max(remaining>0?1LL:0LL,(long long)(enemyMax*(remaining/(long double)maximum))));
        enemyAttack=std::max(1LL,attack);monsterNpc=-1;monsterObjects.clear();
    }
    //지금 웨이브의 적을 눈금에 세운다. 성문 체력은 눈금 전투가 처음 켜질 때 채우고 웨이브 사이에는 그대로 간다.
    void beginField(long long monsterHp,long long bossHp,long long attack,int defenseBonusPct) {
        if(!field.active) {field.castleMax=field.castle=FieldBattle::State::castleFor(defenseBonusPct);}
        field.begin(wave,monsterHp,bossHp,attack);
        enemyAttack=std::max(1LL,attack);monsterNpc=-1;monsterObjects.clear();dot=0;dotTurns=skipTurns=0;enemyGuard=enemyGuardMax=0;
        enemyMax=1;syncField();
    }
    Shape shape;
    unsigned rng=1;
    int families[3]={Sword,Armor,Boots};
    int selected=Sword, spins=SpinLimit;
    enum { BattleEnergyMax=5 };
    // Basic weapons use 100%. Native skill total budgets are independent.
    enum { HeroGearPct=100 };
    int battleEnergy=BattleEnergyMax;
    // PVP restarts from a frozen defense on cold resume; this mode flag is
    // transient and must never reinterpret ordinary MR3 supply receipts.
    bool unlimitedActions=false;
    bool hasBattleEnergy()const{return unlimitedActions||battleEnergy>0;}
    bool spendBattleEnergy(){if(unlimitedActions)return true;if(battleEnergy<=0)return false;--battleEnergy;return true;}
    void refillBattleEnergy(){battleEnergy=BattleEnergyMax;}
    // Settle the last action first: a kill or equipment can still refill supply.
    bool finishSupplies(){if(attacking||hasBattleEnergy()||lost)return false;lost=true;return true;}
    bool canRewardedContinue() const {return lost&&!choosing&&!attacking&&!counterContacts.active()&&(defeated()||battleEnergy<=0);}
    bool continueAfterRewardedAd(){
        if(!canRewardedContinue())return false;
        lives=maxLives;guard=guardMax;resting=false;
        if(castleHealthMax>0)castleHealth=castleHealthMax;
        if(field.active)field.castle=field.castleMax;
        refillBattleEnergy();lost=false;return true;
    }
    //눈금 전투: 이번 행동에서 적을 잡았으면 번개를 다시 채운다.
    bool fieldFed() const {return field.active&&field.kills>field.killMark;}
    long long lives=5, maxLives=5;
    bool realVitals=false;
    long long baseArmor=0,enemyAttack=1;
    //상대의 방어막. 공성전에서 맞는 쪽(성주 또는 나)의 갑옷 블록 몫이다. 피해가
    //여기부터 깎이고, 바닥나면 체력으로 간다. 일반 웨이브의 몬스터는 0 이라 그대로.
    //세이브에는 넣지 않는다 - 공성전 상태는 어차피 세션 안에서만 산다.
    long long enemyGuard=0,enemyGuardMax=0;
    //---- 내 방어막 통 ----
    //
    // Guard is a damage pool capped at native hero HP. Equipment restores it once
    // at attack/cannon start (worn armor + board defensive gear), never after
    // a counter or supply/pass. Stage completion retains the existing full refill.
    static const int ShieldPct=100;
    static long long shieldFor(long long hp) {return std::max(0LL,std::min(2000000000000000LL,hp*ShieldPct/100));}
    long long guard=0,guardMax=0;
    bool attackGuardRecovery=true; // Legacy already-paid actions retain their original end-turn settlement.
    void setVitals(long long hp,long long armor) {
        hp=std::max(1LL,std::min(1000000000000000LL,hp));
        const long double ratio=std::min(1.0L,lives/(long double)std::max(1LL,maxLives));
        lives=lives>0?std::max(1LL,(long long)std::llround(hp*ratio)):0;
        //통은 체력에 비례한다. 체력이 바뀌면(장비·레벨) 남은 비율을 지켜 다시 잰다. 처음 들어오면 가득.
        const long double guardRatio=guardMax>0?guard/(long double)guardMax:1.0L;
        maxLives=hp;baseArmor=std::max(0LL,std::min(1000000000000000LL,armor));realVitals=true;
        guardMax=shieldFor(hp);
        guard=std::max(0LL,std::min(guardMax,(long long)std::llround(guardMax*guardRatio)));
        if(heroDown())guard=0;
    }
    //통의 최대치는 히어로 몫뿐이다. 방어구 블록은 최대치를 바꾸지 않는다 - 공격·대포·턴 넘기기가 모은 뒤
    //불러 범위만 지킨다(옛 판에서는 여기서 블록 값을 최대치에 더했다).
    void settleGuard() {
        if(!realVitals)return;
        if(heroDown()){guard=0;return;}
        guardMax=shieldFor(maxLives);guard=std::max(0LL,std::min(guard,guardMax));
    }
    // Attack/cannon start restores worn + board armor once, before enemy damage.
    // Passing/supplying does not restore guard. Legacy paid actions settle as saved.
    long long guardRecovery() const {return heroDown()?0:std::max(0LL,std::min(1000000000000000LL,baseArmor+effects.charge));}
    void chargeGuard() {
        if(!realVitals||guardMax<=0||guard>=guardMax)return;
        guard=std::min(guardMax,guard+guardRecovery()*(tactical()&&heroDebuff[4]>0?75:100)/100);
    }
    long long armorOf(const Block& block,const Stats& st) const {
        if(!DefensiveGear(block.family))return 0;
        const long long normal=st.realVitals?st.armor[block.family-Sword][std::max(0,std::min(MaxLevel-1,block.level-1))]:MergeBoard::ArmorGuards(block.level);
        const bool ordinary=monsterNpc>=0&&!field.active;
        // Body tiers previously all occupied two cells: keep their authored
        // 1.5 growth independent of the new compact/large footprint boundary.
        const double multiplier=CompactEquipment::bodyTier(block.level);
        const long long value=block.ownedId?std::max(normal,(long long)(block.ownedPower*multiplier)):normal;
        if(block.family!=Armor)return value*DeckLinkBalance::MinorStandalonePct/100;
        if(!ordinary)return value*(100+gearSupport(block,Helm,DeckLinkBalance::ArmorSupportCap))/100;
        const bool compact=EquipmentFootprint::count(Footprint(block))==1;
        long long result=compact?CompactEquipment::effect(value):value;
        // A merge can turn a large armor tier into a compact tier. Freeing
        // its cell must not lower the defense already provided by that lineage.
        for(int level=1;level<block.level;++level){
            const long long prior=st.realVitals?st.armor[block.family-Sword][level-1]:MergeBoard::ArmorGuards(level);
            const long long raw=block.ownedId?std::max(prior,(long long)(block.ownedPower*CompactEquipment::bodyTier(level))):prior;
            const bool priorCompact=block.ownedId?compact:MergeBoard::GearCells(block.family-Sword,level)==1;
            result=std::max(result,priorCompact?CompactEquipment::effect(raw):raw);
        }
        return result*(100+gearSupport(block,Helm,DeckLinkBalance::ArmorSupportCap))/100;
    }

    //---- 막 합쳐진 자리 ----
    //
    //그리는 쪽이 연출을 걸 자리다. 저장하지 않는다 - 불러오자마자
    //터지는 연출은 거짓말이다.
    //
    //seq 는 볼 때마다 오르는 번호다. 그리는 쪽이 제가 본 번호와 다르면
    //"새로 합쳐졌다" 로 읽고 연출을 시작한다. 같은 자리에서 연달아
    //합쳐도 번호가 달라 놓치지 않는다.
    int mergeX=-1,mergeY=-1,mergeW=0,mergeH=0,mergeLevel=0;
    unsigned mergeSeq=0;
    Block mergeInputs[2],mergeResult; // Presentation event only; never restored from a save.

    //TODO(diag) 합성이 왜 안 되는지. 원인 잡으면 지운다.
    //마지막으로 시도한 합성이 어디서 걸렸는가.
    const char* lastFail="";
    int wave=0, stage=0, skipTurns=0, dotTurns=0, nextShot=0;
    // The model commits a shot once, while its physical contacts deliver the
    // result over time. Persist only the still-undelivered HP/guard budget.
    int contactShot=-1;
    long long contactDamage=0,contactGuard=0;
    bool planningContact=false; // Temporary probe, never serialized.
    std::vector<long long> contactDisplayTargets; // Full post-mitigation hit values, independent of remaining HP.
    std::vector<long long> contactTargets; // per add, then boss; remaining physical-contact budgets
    void clearContacts(){contactShot=-1;contactDamage=contactGuard=0;contactTargets.clear();contactDisplayTargets.clear();
        monsterObjects.erase(std::remove_if(monsterObjects.begin(),monsterObjects.end(),[](const DurableEnemy& e){return e.hp<=0;}),monsterObjects.end());
        if(enemyHp<=0){for(auto& n:enemyDebuff)n=0;enemyDebuffFresh=0;}
        if(dotTurns>0&&!dotTargetAlive(dotTarget)){dot=0;dotTurns=0;dotKind=dotTarget=-1;}}
    void deliverContact(long long damage,long long shield,const std::vector<long long>* targetShares=nullptr) {
        long long delivered=damage;const long long leaderBefore=enemyHp;std::vector<long long> memberBefore;for(const auto& e:monsterObjects)memberBefore.push_back(e.hp);
        if(ship.active&&contactTargets.size()==5){
            delivered=0;for(int part=0;part<5;++part){const long long share=targetShares&&targetShares->size()==5?(*targetShares)[part]:std::min(damage,contactTargets[part]);const auto hit=ship.hitPart(part,std::min(contactTargets[part],std::max(0LL,share)));contactTargets[part]-=hit;delivered+=hit;if(!targetShares)damage-=hit;}
            enemyHp=ship.health();if(contactShot>=0&&contactShot<(int)shots.size()){if(cleanserShot(shots[contactShot]))cleanseHero();if(delivered>0)applyLandedEffects(shots[contactShot]);}enemyGuard=std::max(0LL,enemyGuard-shield);contactDamage=std::max(0LL,contactDamage-delivered);contactGuard=std::max(0LL,contactGuard-shield);return;
        }
        if(targetShares&&targetShares->size()==contactTargets.size()){
            delivered=0;for(size_t i=0;i<contactTargets.size();++i){
                const long long hit=std::min(contactTargets[i],std::max(0LL,(*targetShares)[i]));contactTargets[i]-=hit;delivered+=hit;
                if(i<monsterObjects.size())monsterObjects[i].hp=std::max(0LL,monsterObjects[i].hp-hit);
                else hurtMonster(hit,true);
            }
        }else if(contactTargets.empty())hurtMonster(damage);
        else {for(size_t i=0;i<contactTargets.size()&&damage>0;++i){
            const long long hit=std::min(damage,contactTargets[i]);contactTargets[i]-=hit;damage-=hit;
            if(i<monsterObjects.size())monsterObjects[i].hp=std::max(0LL,monsterObjects[i].hp-hit);
            else hurtMonster(hit,true);
        }}
        if(contactShot>=0&&contactShot<(int)shots.size()){
            if(cleanserShot(shots[contactShot]))cleanseHero();
            if(enemyHp<leaderBefore)applyLandedEffects(shots[contactShot]);
            for(size_t i=0;i<monsterObjects.size()&&i<memberBefore.size();++i)if(monsterObjects[i].hp<memberBefore[i])applyLandedEffects(shots[contactShot],monsterObjects[i].steps);
        }
        enemyGuard=std::max(0LL,enemyGuard-shield);contactDamage=std::max(0LL,contactDamage-delivered);contactGuard=std::max(0LL,contactGuard-shield);
    }
    bool spinPending=false; // Paid reel results still owe their one turn/counter.
    Block lastReels[3];bool hasLastReels=false; // Presentation only; fixed storage adds no forecast allocations.
    void captureReelDisplay(bool replace=false){
        if(!replace&&hasLastReels)return;
        for(int i=0;i<3;++i){
            Block b;
            if(tray.size()==2){const int match=tray[0].level>=tray[1].level?0:1;b=tray[i<2?match:1-match];}
            else if(!tray.empty())b=tray[std::min(i,(int)tray.size()-1)];
            else if(!board.empty())b=board[std::min(i,(int)board.size()-1)];
            else b.family=families[i]>=Roles&&families[i]<FamilyCount?families[i]:(int)Sword;
            b.x=b.y=-1;SetTurns(b,0);lastReels[i]=b;
        }
        hasLastReels=true;
    }
    long long enemyHp=330, enemyMax=330, dot=0, reward=0, damageDone=0;
    int monsterNpc=-1,monsterActionTurn=0,monsterStage=-1,monsterWave=-1;
    // v28: old interrupted encounters keep their old rules until the next wave.
    int statusImmuneMask=0,statusResistPct=0;
    int heroElement=0,nativeBossSlot=-1; // Re-derived from landed equipment/native CMF on resume.
    EnemyStrike::Budget counterContacts;
    bool bossPatternActive()const{return tactical()&&memberBoss(0)&&enemyHp>0&&(equipmentLinks||enemyDebuff[3]==0);}
    BossAttack::Pattern bossPattern()const{return BossAttack::get(monsterNpc,monsterActionTurn,nativeBossSlot);}
    void cleanseHero(){for(auto& n:heroDebuff)n=0;debuffFresh=0;}
    bool cleanserShot(const Shot& shot)const{return shot.skillActive&&shot.block.family>=0&&shot.block.family<Roles&&BattleStrategy::cleanser(shot.block.crew);}
    bool areaShot(const Shot& s)const{return monsterNpc>=0&&(s.area||s.block.family<0||(s.block.family>=0&&s.block.family<Roles&&s.block.crew>=0&&s.block.crew<64&&BattleStrategy::areaCrew(s.block.crew)));}
    int encounterRules=0,heroDebuff[5]={},enemyDebuff[5]={},debuffFresh=0,enemyDebuffFresh=0;
    bool tactical()const{return encounterRules==1&&monsterNpc>=0&&!field.active;}
    unsigned cataloguedKills=0;
    unsigned defeatedMonsterMask()const{
        unsigned mask=enemyHp<=0?1u:0u;
        for(int seat=1;seat<groupCount;++seat){bool alive=false;for(const auto& e:monsterObjects)if(e.steps==seat&&e.hp>0)alive=true;if(!alive)mask|=1u<<seat;}
        return mask;
    }
    int memberNpc(int steps=0)const{return tactical()&&steps&&!broodBoss()?encounterNpc(wave,steps):monsterNpc;}
    RegionalEncounter::Pattern encounterPattern(int npc=-1)const{
        const int type=npc<0?monsterNpc:npc;
        if(tactical()&&campaignStage>=0){
            const int r=AdventureCampaign::region(campaignStage),base=type>=3?3+(type-3)%51:type;
            if(base==AdventureCampaign::basic(r,0)||base==AdventureCampaign::basic(r,1))
                return base==ENEMY_TREE?RegionalEncounter::Timber:RegionalEncounter::Ordinary;
        }
        return tactical()?RegionalEncounter::pattern(encounterScene(),wave,type):RegionalEncounter::Ordinary;
    }
    bool shellClosed()const{return tactical()&&RegionalEncounter::closed(encounterPattern(),monsterActionTurn);}
    const char* encounterHint()const{return RegionalEncounter::hint(encounterPattern(),monsterActionTurn);}
    static int counterWeight(const int* status,bool links=false){return status[3]>0?(links?65:0):(status[0]>0?80:100)*(status[1]>0?75:100)/100;}
    int counterUnitsPct()const{if(!tactical())return livingMonsters()*100;int total=enemyHp>0?counterWeight(enemyDebuff,equipmentLinks):0;if(ship.active&&ship.target()<4){int guns=0;for(auto hp:ship.cannon)guns+=hp>0;total=total*guns/4;}if(groupCount>1||broodBoss())for(const auto& e:monsterObjects)if(e.hp>0)total+=counterWeight(e.debuff,equipmentLinks);if(broodBoss()&&groupCount==1)total/=3;return total;}
    bool dotTargetAlive(int member)const{if(member<0)return monsterHealth()>0;if(member==0)return enemyHp>0;for(const auto& e:monsterObjects)if(e.steps==member)return e.hp>0;return false;}
    void recordDot(Shot& shot,int member=0){
        if(shot.dotApplied||!shot.skillActive||shot.dot<=0||shot.dotTurns<=0||!dotTargetAlive(member))return;
        shot.dotApplied=true;
        if(shot.dot>=effects.dot){effects.dot=shot.dot;effects.dotTurns=shot.dotTurns;effects.dotKind=shot.dotKind;effects.dotTarget=member;}
    }
    void applyLandedEffects(Shot& shot,int member=0){applyShotStatus(shot,member);recordDot(shot,member);}
    void tickOngoing(){
        if(!field.active&&dotTurns>0){
            if(!dotTargetAlive(dotTarget)){dot=0;dotTurns=0;dotKind=dotTarget=-1;}
            else{long long amount=dot;
                if(tactical()&&dotKind==2){if(dotTarget==0&&enemyDebuff[2]>0)amount=std::max(amount,enemyMax*3/100);else for(const auto& e:monsterObjects)if(e.steps==dotTarget&&e.debuff[2]>0)amount=std::max(amount,e.maxHp*3/100);}
                if(dotTarget<0)hurtMonster(amount);else if(dotTarget==0)hurtMonster(amount,true);else for(auto& e:monsterObjects)if(e.steps==dotTarget)e.hp=std::max(0LL,e.hp-amount);
                if(--dotTurns==0){dot=0;dotKind=dotTarget=-1;}}
        }
        for(auto& summon:summons){if(field.active)field.gridHit(summon.damage);else hurtMonster(summon.damage);--summon.summonTurns;}
        if(field.active)syncField();
        summons.erase(std::remove_if(summons.begin(),summons.end(),[](const Shot& shot){return shot.summonTurns<=0;}),summons.end());
    }
    void beginTacticsAction(){
        const int poisonCovered=dotTurns>0&&dotKind==2&&dotTargetAlive(dotTarget)?dotTarget:-2;
        tickOngoing();
        debuffFresh=enemyDebuffFresh=0;
        for(auto& e:monsterObjects)e.fresh=0;
        if(!tactical())return;
        if(enemyDebuff[2]>0&&enemyHp>0&&poisonCovered!=0)hurtMonster(std::max(1LL,enemyMax*3/100),true);
        for(auto& e:monsterObjects)if(e.debuff[2]>0&&e.hp>0&&poisonCovered!=e.steps)e.hp=std::max(0LL,e.hp-std::max(1LL,e.maxHp*3/100));
    }
    void applyShotStatus(Shot& shot,int member=0){
        if(!tactical()||shot.status<0||shot.status>=5||member<0||member>3||(shot.statusTargets&(1<<member)))return;
        int* status=enemyDebuff;int* fresh=&enemyDebuffFresh;bool alive=enemyHp>0;
        if(member){alive=false;for(auto& e:monsterObjects)if(e.steps==member){status=e.debuff;fresh=&e.fresh;alive=e.hp>0;break;}}
        if(!alive)return;
        const int k=shot.status;status[k]=std::max(status[k],CombatEffectTiming::statusTurns(k));*fresh|=1<<k;shot.statusApplied=true;shot.statusTargets|=1<<member;
    }
    void finishDebuffs(){
        if(!tactical())return;
        if(heroDown())cleanseHero();
        if(monsterHealth()<=0){for(auto& n:heroDebuff)n=0;for(auto& n:enemyDebuff)n=0;debuffFresh=enemyDebuffFresh=0;return;}
        if(heroDebuff[2]>0&&!(debuffFresh&(1<<2)))receiveHealthDamage(std::max(1LL,maxLives*3/100));
        for(int i=0;i<5;++i)if(heroDebuff[i]>0&&!(debuffFresh&(1<<i)))--heroDebuff[i];
        for(int i=0;i<5;++i)if(enemyDebuff[i]>0&&CombatEffectTiming::enemyAges(i,(enemyDebuffFresh&(1<<i))!=0))--enemyDebuff[i];
        for(auto& e:monsterObjects){for(int i=0;i<5;++i)if(e.debuff[i]>0&&CombatEffectTiming::enemyAges(i,(e.fresh&(1<<i))!=0))--e.debuff[i];e.fresh=0;}
        debuffFresh=enemyDebuffFresh=0;
    }
    int campaignStage=-1; // Frozen at entry; -1 retains legacy paid runs.
    CampaignEncounters::Stage encounterPlan;
    bool hasEncounterPlan()const{return campaignStage>=0&&encounterPlan.count>0;}
    void bindEncounterPlan(const CampaignEncounters::Stage& source){
        encounterPlan=source;
        // Source arrays mark the boss explicitly; native playback reserves its
        // leader slot for that marked body, regardless of source-array order.
        for(int i=0;i<encounterPlan.count;++i){auto& w=encounterPlan.waves[i];for(int m=1;m<w.count;++m)if(w.bossMask&(1<<m)){if(!(w.bossMask&1)){std::swap(w.npc[0],w.npc[m]);w.bossMask=(w.bossMask&~(1<<m))|1;}break;}}
    }
    void prepareEncounterPlan(){if(campaignStage>=0)bindEncounterPlan(CampaignEncounters::at(campaignStage));}
    int waveLimit()const{return hasEncounterPlan()?encounterPlan.count:(int)WavesPerStage;}
    bool memberBoss(int member=0,int w=-1)const{if(w<0)w=wave;return hasEncounterPlan()?CampaignEncounters::boss(encounterPlan,w,member):member==0&&RegionalEncounter::boss(w);}
    bool bossWave(int w=-1)const{if(w<0)w=wave;return hasEncounterPlan()?w>=0&&w<waveLimit()&&encounterPlan.waves[w].bossMask!=0:RegionalEncounter::boss(w);}
    int bossTier(int w=-1)const{if(w<0)w=wave;if(!hasEncounterPlan())return BossTier(w);if(!bossWave(w))return 0;if(w==waveLimit()-1)return 3;int n=0;for(int i=0;i<=w;++i)n+=bossWave(i);return std::min(3,n);}
    int rewardWave(int w)const{return !hasEncounterPlan()?w:bossTier(w)==3?14:bossTier(w)==2?9:bossTier(w)==1?4:std::min(3,w);}
    long long plannedHealth(int w,int member)const{return CampaignEncounters::health(encounterPlan,w,member);}
    long long plannedHealthBudget(int w)const{return CampaignEncounters::healthBudget(encounterPlan,w);}
    long long plannedAttack(int w,int member)const{return CampaignEncounters::attack(encounterPlan,w,member);}
    int encounterScene()const{return campaignStage>=0?AdventureCampaign::scene(campaignStage):stage;}
    int encounterNpc(int w,int member=0)const{return hasEncounterPlan()&&w>=0&&w<waveLimit()&&member>=0&&member<encounterPlan.waves[w].count?encounterPlan.waves[w].npc[member]:RegionalEncounter::npc(stage,w,member,campaignStage);}
    int encounterCount()const{return hasEncounterPlan()?encounterPlan.waves[std::max(0,std::min(waveLimit()-1,wave))].count:RegionalEncounter::count(stage,wave,campaignStage);}
    int groupCount=1; // Initial formation size; fallen members never refill the attack budget.
    BossAttack::ShipProgress ship;
    bool broodBoss()const{return BossAttack::species(monsterNpc)==ENEMY_CASTLE_BOSS3;}
    long long groupHealthBudget=0;
    struct DurableEnemy {long long hp=1,maxHp=1;int steps=0,debuff[5]={},fresh=0;};
    std::vector<DurableEnemy> monsterObjects;
    void normalizeMonsterSeats(){
        if(groupCount!=1)return;unsigned used=0;
        for(auto& e:monsterObjects){if(e.steps>=1&&e.steps<=2&&!(used&(1u<<e.steps)))used|=1u<<e.steps;else e.steps=0;}
        for(auto& e:monsterObjects)if(e.steps==0){for(int seat=1;seat<=2;++seat)if(!(used&(1u<<seat))){e.steps=seat;used|=1u<<seat;break;}}
    }
    long long monsterHealth() const {long long total=enemyHp;for(const auto& e:monsterObjects)total+=e.hp;return total;}
    long long monsterMaxHealth() const {if(groupCount>1)return groupHealthBudget;long long total=enemyMax;for(const auto& e:monsterObjects)total+=e.maxHp;return total;}
    int livingMonsters() const {int n=enemyHp>0?1:0;for(const auto& e:monsterObjects)if(e.hp>0)++n;return n;}
    int frontMonsterIndex()const{int result=-1;for(int i=0;i<(int)monsterObjects.size();++i)if(monsterObjects[i].hp>0&&(result<0||((groupCount>1||broodBoss())&&monsterObjects[i].steps>monsterObjects[result].steps)))result=i;return result;}
    int frontMonsterSeat()const{const int i=frontMonsterIndex();return i>=0?monsterObjects[i].steps:0;}
    unsigned collisionTargets=~0u; // Temporary native collision eligibility, never an account grant or saved state.
    void hurtMonster(long long damage,bool leaderOnly=false){
        if(ship.active){ship.hit(damage);enemyHp=ship.health();return;}
        if(leaderOnly){enemyHp=std::max(0LL,enemyHp-std::max(0LL,damage));return;}
        if(groupCount>1||broodBoss()){
            const int front=frontMonsterIndex();
            if(front>=0){auto& e=monsterObjects[front];e.hp=std::max(0LL,e.hp-std::max(0LL,damage));
                if(!planningContact)monsterObjects.erase(std::remove_if(monsterObjects.begin(),monsterObjects.end(),[](const DurableEnemy& e){return e.hp<=0;}),monsterObjects.end());return;}
            enemyHp=std::max(0LL,enemyHp-std::max(0LL,damage));return;
        }
        for(auto& e:monsterObjects){const long long hit=std::min(std::max(0LL,damage),e.hp);e.hp-=hit;damage-=hit;}
        if(!planningContact)monsterObjects.erase(std::remove_if(monsterObjects.begin(),monsterObjects.end(),[](const DurableEnemy& e){return e.hp<=0;}),monsterObjects.end());
        enemyHp=std::max(0LL,enemyHp-std::max(0LL,damage));
    }
    void configureMonster(int npc) {
        if(!MonsterParts::enemy(npc))npc=-1;
        // Replace a retired ordinary boss identity at a safe turn boundary only.
        // Retain the paid run's HP, counter index, statuses, board and escorts.
        if(campaignStage<0&&!attacking&&npc>=0&&npc!=monsterNpc&&monsterStage==stage&&monsterWave==wave
           &&!RegionalEncounter::boss(wave)&&RegionalEncounter::bossOnly(monsterNpc)
           &&npc==RegionalEncounter::npc(stage,wave))monsterNpc=npc;
        if(monsterNpc!=npc||monsterStage!=stage||monsterWave!=wave){cataloguedKills=0;encounterRules=npc>=0?1:0;monsterActionTurn=0;monsterObjects.clear();groupCount=1;groupHealthBudget=0;ship=BossAttack::ShipProgress();if(BossAttack::species(npc)==ENEMY_SHIP&&enemyMax>0)ship.reset(enemyMax,enemyHp);}
        monsterNpc=npc;monsterStage=stage;monsterWave=wave;nativeBossSlot=-1;
    }
    void configureGroup(int npc,int count){
        const bool fresh=monsterNpc!=npc||monsterStage!=stage||monsterWave!=wave;
        configureMonster(npc);
        if(hasEncounterPlan()&&fresh&&!field.active&&!attacking&&enemyHp==enemyMax){
            const long long admittedMax=enemyMax;
            groupCount=encounterCount();groupHealthBudget=groupCount>1?plannedHealthBudget(wave):0;
            // Existing tutorial caps may already be committed before native identity setup.
            enemyHp=enemyMax=groupCount==1?std::min(plannedHealth(wave,0),admittedMax):plannedHealth(wave,0);monsterObjects.clear();
            if(ship.active)ship.reset(enemyMax,enemyHp);
            for(int i=1;i<groupCount;++i){DurableEnemy e;e.hp=e.maxHp=plannedHealth(wave,i);e.steps=i;monsterObjects.push_back(e);}return;
        }
        // These bosses own the encounter's component/summon slots themselves.
        if(ship.active||broodBoss())count=1;
        if(!fresh||npc<0||field.active||attacking||enemyHp!=enemyMax||count<=1)return;
        groupCount=std::max(1,std::min(3,count));
        groupCount=(int)std::min((long long)groupCount,enemyMax);
        if(groupCount<=1)return;
        const long long full=enemyMax,share=full/groupCount;
        groupHealthBudget=full;
        enemyHp=enemyMax=full-share*(groupCount-1);
        if(ship.active)ship.reset(enemyMax,enemyHp);
        for(int i=1;i<groupCount;++i){DurableEnemy e;e.hp=e.maxHp=share;e.steps=groupCount-i;monsterObjects.push_back(e);}
    }
    MonsterParts::Loadout monsterLoadout() const {return MonsterParts::loadout(monsterNpc,wave);}
    const MonsterParts::ActionDef& monsterAction() const {return MonsterParts::action(monsterNpc,0);}
    bool strategyBoss() const {return !field.active&&monsterNpc>=0&&(hasEncounterPlan()?memberBoss(0)&&wave==waveLimit()-1:wave==14);}
    int strategyKind() const {return BattleStrategy::kind(RaidRegionScenery::regionForStage(encounterScene()));}
    int strategyAttackPct() const {const int base=strategyBoss()?BattleStrategy::attackPct(strategyKind(),monsterActionTurn)*std::min(160,100+std::max(0,monsterActionTurn-14)*4)/100:100;return base*RegionalEncounter::attackPct(encounterPattern(),monsterActionTurn)/100;}
    long long monsterHealing() const {if(tactical()&&(enemyDebuff[4]>0||enemyDebuff[3]>0))return 0;return enemyHp>0?(encounterPattern()==RegionalEncounter::Regrowth?RegionalEncounter::healing(encounterPattern(),enemyHp,enemyMax):MonsterParts::healing(enemyHp,enemyMax,monsterLoadout(),monsterActionTurn))/(tactical()&&enemyDebuff[2]>0?2:1):0;}
    void gatherSupport(Effects& e) const {
        if(monsterNpc<0||field.active||!realVitals)return;
        int heal=0,shield=0;
        for(const auto& b:board)if(b.family>=0&&b.family<Roles&&b.placed()&&crewReady(b)){
            if(BattleStrategy::healer(b.crew)||BattleStrategy::shielder(b.crew))e.crewCasts.push_back(b);
            for(const auto& armor:board)if(linkedTo(b,armor)){
                const int share=DeckLinkBalance::perTargetPct(linkCount(b));
                if(BattleStrategy::healer(b.crew))heal+=DeckLinkBalance::healBps(b.level)*share/100*(100+gearSupport(armor,Boots,DeckLinkBalance::RecoverySupportCap))/100;
                if(BattleStrategy::shielder(b.crew))shield+=DeckLinkBalance::shieldBps(b.level)*share/100;
            }
            if(BattleStrategy::healer(b.crew)||BattleStrategy::shielder(b.crew))e.crewUsed|=std::uint64_t(1)<<b.crew;
        }
        if(lives>0&&!heroDown())e.healing=maxLives*std::min(DeckLinkBalance::HealCapBps,heal)/10000;
        const long long ward=maxLives*std::min(DeckLinkBalance::ShieldCapBps,shield)/10000;e.charge+=ward;e.protect+=ward;
    }
    void settleHealing(){if(lives>0&&realVitals)lives=std::min(maxLives,lives+effects.healing/(tactical()&&heroDebuff[4]>0?2:1));effects.healing=0;}
    int buildType(const Stats& st) const {
        int score[10]={};
        for(const auto& b:board){
            // A merge preserves its two source cards' investment. Linear
            // level sums would shrink 3+3 into 4 and mislabel the same build.
            const int weight=1<<(std::max(1,std::min((int)MaxLevel,b.level))-1);
            if(DefensiveGear(b.family))score[0]+=weight;
            if(b.family==Sword)score[2]+=weight;
            if(b.family>=0&&b.family<Roles&&b.crew>=0&&b.crew<64){
                if(BattleStrategy::healer(b.crew))score[1]+=weight*2;
                if(st.crew[b.crew].trait==Expose)score[3]+=weight*2;
                if(st.crew[b.crew].trait==Volley)score[4]+=weight*2;
                if(st.crew[b.crew].trait==Chill)score[5]+=weight*2;
                if(st.crew[b.crew].trait==Burn)score[6]+=weight*2;
                if(st.crew[b.crew].cannonSupportPct)score[7]+=weight*3;
                score[8]+=weight;
            }
        }
        int best=9,top=0,second=0;for(int i=0;i<9;++i)if(score[i]>top){second=top;top=score[i];best=i;}else second=std::max(second,score[i]);
        return top==0||second*4>=top*3?9:best;
    }
    long long ordinaryElementDamage(long long value) const {
        if(!tactical()||value<=0)return value;
        int weighted=enemyHp>0?counterWeight(enemyDebuff)*CombatElement::matchup(CombatElement::affinity(monsterNpc),heroElement):0;
        if(groupCount>1)for(const auto& e:monsterObjects)if(e.hp>0)weighted+=counterWeight(e.debuff)*CombatElement::matchup(CombatElement::affinity(memberNpc(e.steps)),heroElement);
        const int units=counterUnitsPct(),denominator=std::max(1,units*100);
        // Preserve the shared regional attack budget; only each living body's
        // elemental contribution changes. A leader never recolours its escorts.
        return value/denominator*weighted+(value%denominator)*weighted/denominator;
    }
    long long plannedMemberHit(int seat)const{
        const int* status=enemyDebuff;bool alive=enemyHp>0;
        if(seat){alive=false;for(const auto& e:monsterObjects)if(e.steps==seat){alive=e.hp>0;status=e.debuff;break;}}
        if(!alive)return 0;
        int weight=counterWeight(status,equipmentLinks);
        if(seat==0&&ship.active&&ship.target()<4){int guns=0;for(auto hp:ship.cannon)guns+=hp>0;weight=weight*guns/4;}
        const int type=memberNpc(seat);const bool boss=memberBoss(seat);
        const long long budget=(seat<encounterPlan.waves[wave].count?plannedAttack(wave,seat):enemyAttack)*weight/100;
        long long hit=MonsterParts::attackDamage(budget,MonsterParts::loadout(type,wave));
        const auto pattern=encounterPattern(type);const int strategy=seat==0?strategyAttackPct():RegionalEncounter::attackPct(pattern,monsterActionTurn);
        hit=hit*strategy/100;
        if(boss){const auto p=BossAttack::get(type,monsterActionTurn,seat==0?nativeBossSlot:-1);hit=hit*p.powerPct/100;
            int reference=0;for(int t=0;t<12;++t)reference+=(seat==0&&strategyBoss()?BattleStrategy::attackPct(strategyKind(),t):100)*RegionalEncounter::attackPct(pattern,t)/100*BossAttack::get(type,t).powerPct;
            hit=(long long)(hit*10000.0L/std::max(1,reference/12));
            hit=hit*CombatElement::matchup(p.element,heroElement)/100;
        }else hit=hit*CombatElement::matchup(CombatElement::affinity(type),heroElement)/100;
        return std::max(0LL,hit);
    }
    long long plannedCounterHit()const{long long hit=plannedMemberHit(0);for(const auto& e:monsterObjects)if(e.hp>0)hit+=plannedMemberHit(e.steps);return equipmentLinks?mitigated(effects.half?(hit+1)/2:hit):(effects.half?(hit+1)/2:hit);}
    long long monsterWeaponDamage(int weapon) const {
        if(hasEncounterPlan()){
            const auto l=monsterLoadout();if(weapon<0||weapon>=l.weaponCount)return 0;
            const long long total=plannedCounterHit();int power=0;for(int i=0;i<l.weaponCount;++i)power+=MonsterParts::action(monsterNpc,i).powerPct;
            long long rounded=0;for(int i=0;i<l.weaponCount;++i)rounded+=total*MonsterParts::action(monsterNpc,i).powerPct/std::max(1,power);
            return total*MonsterParts::action(monsterNpc,weapon).powerPct/std::max(1,power)+(weapon==0?total-rounded:0);
        }
        const auto l=monsterLoadout();const long long base=enemyAttack*(BossTier(wave)?2:1)*(tactical()?counterUnitsPct():100*(groupCount>1?livingMonsters():1))/(100*groupCount);
        const long long value=ordinaryElementDamage(MonsterParts::weaponDamage(base,l,weapon)*strategyAttackPct()/100);
        if(!effects.half)return equipmentLinks?mitigated(value):value;
        long long rounded=0,total=0;for(int i=0;i<l.weaponCount;++i){const long long share=ordinaryElementDamage(MonsterParts::weaponDamage(base,l,i)*strategyAttackPct()/100);rounded+=share/2;total+=share;}
        const auto result=value/2+(weapon==0?(total+1)/2-rounded:0);return equipmentLinks?mitigated(result):result;
    }
    long long monsterAbsorption(unsigned hitMask=~0u,int powerPct=100) const {
        if(heroDown())return 0;
        const long long budget=counterHit(hitMask)*powerPct/100;if(budget<=0)return 0;
        if(monsterNpc<0)return std::min(guard,budget);
        if(bossPatternActive())return std::min(guard,budget-budget*(strategyBoss()&&strategyKind()==BattleStrategy::Attrition?15:0)/100);
        const auto l=monsterLoadout();long long available=guard,total=0;
        for(int i=0;i<l.weaponCount;++i){const long long hit=monsterWeaponDamage(i)*powerPct/100;
            if(!(hitMask&(1u<<i)))continue;
            const long long amount=std::min(available,hit-hit*std::min(50,MonsterParts::piercePct(l,MonsterParts::action(monsterNpc,i))+(strategyBoss()&&strategyKind()==BattleStrategy::Attrition?15:0))/100);
            available-=amount;total+=amount;
        }return std::min(budget,total);
    }
    bool choosing=true, attacking=false, lost=false, drafted=false, counterResolved=false;
    //공격 없이 턴만 넘기는 중(돌리기). 적의 반격만 받고 finish 가 가볍게 끝낸다. 세이브에는 안 넣는다.
    bool passing=false;
    std::vector<Block> board, tray;
    std::vector<Shot> shots, summons;
    Effects effects;
    const Roster* roster=nullptr;   // 저장하지 않는다. 들어올 때 다시 꽂는다.
    unsigned random(unsigned count) {
        rng^=rng<<13; rng^=rng>>17; rng^=rng<<5;
        return count?rng%count:0;
    }
    // 역할 계열의 ★level 동료 하나를 뽑는다. 없으면 -1. 장비 계열은 -1(동료 없음)이 정상.
    int pickCrew(int family,int level) {
        if(family<0||family>=Roles||!roster||!roster->has(family,level))return -1;
        return roster->crew[family][level][random((unsigned)roster->count[family][level])];
    }
    bool canGrow(int family,int level) const {
        if(level>=MaxLevel)return false;
        if(family>=Roles)return true;
        return roster&&roster->has(family,level+1);
    }
    //판 안에 들어가고(allowOverlap 이면 여기까지) 다른 블록과 겹치지 않는가.
    //
    //겹쳐 놓는 것은 허용한다 - 출정 준비의 가방과 같다. 자리를 만들려고 잠깐 포개 두고
    //돌리고 옮기는 것이 배치다. 다만 겹친 채로는(boardResolved 가 거짓) 돌리기(canSpin)가 안 되고,
    //화면은 공격·대포 단추도 막는다(Func_MergeRoulette). 저장도 겹친 채로 된다 - 이어서 풀면 된다.
    bool fits(const Block& b,int ignore=-1,int ignore2=-1,bool allowOverlap=false) const {
        if(b.family<0 || b.family>=FamilyCount || b.level<1 || b.level>MaxLevel
           || b.x<0 || b.y<0 || b.x+Wide(b)>shape.width || b.y+Tall(b)>shape.height) return false;
        for(int y=b.y;y<b.y+Tall(b);++y)for(int x=b.x;x<b.x+Wide(b);++x)if(Occupies(b,x-b.x,y-b.y)&&!shape.contains(x,y))return false;
        if(allowOverlap)return true;
        for(int i=0;i<(int)board.size();++i) {
            if(i==ignore||i==ignore2)continue;
            const Block& a=board[i];
            if(OverlapCells(b,a))return false;
        }
        return true;
    }
    // Repack legacy rectangular saves without losing or combining any blocks.
    bool setShape(const Shape& wanted) {
        if(!wanted.valid()||attacking)return false;
        bool same=wanted.width==shape.width&&wanted.height==shape.height;
        for(int y=0;y<Height;++y)same=same&&wanted.rows[y]==shape.rows[y];
        if(same)return true; // Intentional overlaps must survive a no-op configuration refresh.
        const bool keepOverlap=!boardResolved();
        Run next=*this;next.shape=wanted;
        //판은 가운데서 좌우로 자란다(BattleShape). 폭이 바뀌면 블록을 그 차이의
        //반만큼 옮겨야 같은 자리에 남는다. 다 들어가면 그대로 쓰고, 아니면 아래의
        //되놓기로 간다.
        const int dx=(wanted.width-shape.width)/2,dy=wanted.height-shape.height;
        if(dx!=0||dy!=0) {
            Run shifted=next;
            for(Block& b:shifted.board){b.x+=dx;b.y+=dy;}
            bool ok=true;
            for(int i=0;i<(int)shifted.board.size()&&ok;++i)if(!shifted.fits(shifted.board[i],i,-1,keepOverlap))ok=false;
            if(ok){*this=shifted;return true;}
        }
        bool fitsAll=true;
        for(int i=0;i<(int)board.size();++i)if(!next.fits(board[i],i,-1,keepOverlap))fitsAll=false;
        if(!fitsAll) {
            next.board.clear();
            for(Block b:board) {
                bool placed=false;
                for(int y=0;y<wanted.height&&!placed;++y)for(int x=0;x<wanted.width&&!placed;++x) {
                    b.x=x;b.y=y;if(next.fits(b)){next.board.push_back(b);placed=true;}
                }
                if(!placed){
                    SetTurns(b,QuarterTurns(b)+1);
                    for(int y=0;y<wanted.height&&!placed;++y)for(int x=0;x<wanted.width&&!placed;++x){
                        b.x=x;b.y=y;if(next.fits(b)){next.board.push_back(b);placed=true;}
                    }
                }
                if(!placed){
                    // A full legacy 4x5 board can always transpose into 5x4,
                    // including saved overlaps and multi-cell item identities.
                    Run turned=*this;turned.shape=wanted;
                    for(Block& item:turned.board){std::swap(item.x,item.y);SetTurns(item,QuarterTurns(item)+1);}
                    bool valid=true;
                    for(int i=0;i<(int)turned.board.size();++i)valid=valid&&turned.fits(turned.board[i],i,-1,keepOverlap);
                    if(valid){*this=turned;return true;}
                    return false; // Keep the original state intact if no lossless arrangement fits.
                }
            }
        }
        *this=next;return true;
    }
    //그 칸의 블록. 겹쳐 있으면 맨 위(뒤 번호)를 준다 - 보이는 것이 집히고, 보이는 것 위에 합쳐진다.
    // Shrinking old six-row saves keeps every excess item in the existing result
    // queue. The three visible slots advance as items are placed or discarded.
    bool setBattleShape(int castleStage,int expansion=0) {
        const Shape wanted=BattleShape(castleStage,expansion);
        if(setShape(wanted))return true;
        if(attacking)return false;
        Run next=*this;next.shape=wanted;next.board.clear();
        auto items=board;
        std::stable_sort(items.begin(),items.end(),[](const Block& a,const Block& b){return Wide(a)*Tall(a)>Wide(b)*Tall(b);});
        for(Block b:items){
            bool placed=false;
            if(next.fits(b)){next.board.push_back(b);continue;}
            for(int turn=0;turn<2&&!placed;++turn){
                for(int y=0;y<wanted.height&&!placed;++y)for(int x=0;x<wanted.width&&!placed;++x){
                    b.x=x;b.y=y;if(next.fits(b)){next.board.push_back(b);placed=true;}
                }
                if(!placed)SetTurns(b,QuarterTurns(b)+1);
            }
            if(!placed){b.x=b.y=-1;next.tray.push_back(b);}
        }
        if(next.tray.size()>Cells+3)return false;
        *this=next;return true;
    }
    int at(int x,int y) const {
        for(int i=(int)board.size()-1;i>=0;--i) {
            const Block& b=board[i];
            if(Occupies(b,x-b.x,y-b.y))return i;
        }
        return -1;
    }
    // Gear also requires the same actual native design, not merely family/star.
    bool mergeable(const Block& a,const Block& b) const {
        if(a.family!=b.family||a.weaponHero!=b.weaponHero||a.level!=b.level||!canGrow(a.family,a.level))return false;
        if(a.family<Sword)return true;
        if(sameGear)return sameGear(a,b);
        if((a.ownedId&&a.ownedDetail<0)||(b.ownedId&&b.ownedDetail<0))return false;
        const int ad=a.ownedId?a.ownedDetail:MergeTrees::GearDetail(a.family,0,a.level,a.weaponHero);
        const int bd=b.ownedId?b.ownedDetail:MergeTrees::GearDetail(b.family,0,b.level,b.weaponHero);
        return ad==bd&&a.ownedGrade==b.ownedGrade;
    }
    // 합친 결과(자리·크기·동료)를 미리 본다. 안 들어가면 false. rng 는 건드리지 않는다.
    bool mergedPreview(int target,const Block& moving,int ignore,Block& out) const {
        if(target<0||target>=(int)board.size())return false;
        const Block& t=board[target];
        if(!mergeable(t,moving))return false;
        out=t;
        if(moving.ownedId&&moving.ownedPower>out.ownedPower){out=moving;out.x=t.x;out.y=t.y;out.rot=t.rot;out.turns=t.turns;}
        ++out.level;
        if(growGear&&out.family>=Sword)growGear(out);else stampGeometry(out);
        // Same edge-inward placement policy as the existing BoardModel.
        out.x=std::min(out.x,shape.width-Wide(out));
        out.y=std::min(out.y,shape.height-Tall(out));
        if(fits(out,target,ignore)) return true;

        //---- 그 자리에 안 들어가면 다른 자리를 찾는다 ----
        //
        //여기서 자리 하나만 보고 실패를 돌려주고 있었다. 장비는 ★ 마다
        //칸이 늘어서(★4 2x2 -> ★5 5x1) 합친 결과가 재료가 있던 자리에
        //그대로 들어가는 일이 드물다. 그래서 판이 텅 비어 있어도 합치기가
        //조용히 실패했다 - "동료는 합쳐지는데 검은 안 합쳐진다" 가 이것이다.
        //(동료는 ★ 과 무관하게 1x1 이라 늘 제자리에 들어간다.)
        //
        //재료 둘이 비켜 준 칸까지 포함해 판 전체를 훑는다. 원래 자리에서
        //가까운 쪽을 고른다 - 합친 것이 판 반대편으로 튀면 어디로 갔는지
        //눈으로 쫓을 수가 없다.
        //재료 둘이 덮고 있던 한가운데. 합친 것이 그 자리를 중심으로 앉아야
        //눈으로 쫓을 수 있다 - 판 반대편으로 튀면 어디로 갔는지 모른다.
        const float cx=t.x+Wide(t)*.5f,cy=t.y+Tall(t)*.5f;
        Block best=out,crowded=out;float bestScore=-1.0f,crowdedScore=-1.0f;

        //눕혀도 본다. ★5 는 5x1 이라 가로로는 안 들어가도 세로로는 들어가는
        //자리가 많다.
        for(int turn=0;turn<4;++turn) {
            Block form=out;SetTurns(form,turn);if(!UniqueOrientation(out,turn))continue;
            if(turn&&!Rotatable(form))continue;   //정사각은 눕혀도 같다

            for(int y=0;y<shape.height;++y) for(int x=0;x<shape.width;++x) {
                Block cand=form;cand.x=x;cand.y=y;
                const float dx=x+Wide(cand)*.5f-cx,dy=y+Tall(cand)*.5f-cy;
                //가운데에서 먼 만큼 벌점. 눕힌 쪽은 아주 조금 뒤로 민다 -
                //같은 거리면 세워 둔 모양이 읽기 쉽다.
                const float score=dx*dx+dy*dy+(turn?0.25f:0.0f);

                if(!fits(cand,target,ignore)){
                    if(!fits(cand,target,ignore,true))continue;
                    int overlap=0;
                    for(int i=0;i<(int)board.size();++i){
                        if(i==target||i==ignore)continue;
                        const auto& b=board[i];
                        overlap+=OverlapCells(cand,b);
                    }
                    const float cost=overlap*10000.f+score;
                    if(crowdedScore<0||cost<crowdedScore){crowdedScore=cost;crowded=cand;}
                    continue;
                }

                if(bestScore<0.0f||score<bestScore) {bestScore=score;best=cand;}
            }
        }

        // A crowded board may require rearranging after a successful merge.
        // Retain every other card and the owned board shape; never clear cards
        // or grant capacity merely to make room for a growing result.
        if(bestScore<0.0f&&crowdedScore<0.0f)return false;
        out=bestScore>=0?best:crowded;
        return true;
    }
    // Validate first: a failed merge/move never loses or changes either block.
    //놓는다. 같은 종류·같은 단계 위에 놓으면 합치고, 못 합치는 자리면 겹쳐서라도 놓는다
    //(allowOverlap). 자동 배치(autoPlace)만 빈 자리에만 놓는다.
    bool place(bool fromTray,int index,int x,int y,bool allowOverlap=true,int intendedTarget=-1) {
        if(choosing || attacking || lost) return false;
        std::vector<Block>& source=fromTray?tray:board;
        if(index<0 || index>=(int)source.size()) return false;
        Block moving=source[index]; moving.x=x; moving.y=y;
        int target=intendedTarget;
        if(target>=0){
            if(target>=(int)board.size()||(!fromTray&&target==index)){lastFail="spot";return false;}
        }else for(int n=(int)board.size()-1;n>=0;--n)if((fromTray||n!=index)&&OverlapCells(moving,board[n])){target=n;break;}
        if(target>=0) {
            Block combined;
            const Block& t=board[target];
            bool merged=false;
            if(t.family!=moving.family) lastFail="family";
            else if(t.level!=moving.level) lastFail="level";
            else if(!canGrow(t.family,t.level)) {lastFail="grow";return false;}
            else if(!mergeable(t,moving)) lastFail="family";
            else if(!mergedPreview(target,moving,fromTray?-1:index,combined)) lastFail="room";
            else if(combined.family<Roles&&(combined.crew=pickCrew(combined.family,combined.level))<0) lastFail="crew";
            else merged=true;
            if(merged) {
                lastFail="";
                mergeInputs[0]=moving;mergeInputs[1]=t;
                if(combined.family<Roles&&combined.crew>=0)combined.skillCooldown=std::max(cooldown(moving),cooldown(t));
                mergeResult=combined;
                board[target]=combined;
                source.erase(source.begin()+index);
                const int resultIndex=target-(!fromTray&&index<target?1:0);
                if(!fits(board[resultIndex],resultIndex)){
                    board.erase(board.begin()+resultIndex);board.push_back(combined);
                }

                //연출이 걸릴 자리를 남긴다(그리는 쪽이 읽는다).
                mergeX=combined.x;mergeY=combined.y;
                mergeW=Wide(combined);mergeH=Tall(combined);
                mergeLevel=combined.level;++mergeSeq;
                return true;
            }
            if(!allowOverlap) return false;
            //못 합치면 겹쳐 놓는다 - 까닭은 남겨 두되(lastFail) 놓는 것은 된다.
        }
        if(!fits(moving,fromTray?-1:index,-1,allowOverlap)) {lastFail="spot";return false;}
        if(target<0)lastFail="";
        //방금 놓은 것이 맨 위다 - 판은 번호 순서로 그려지므로 맨 뒤로 보낸다(겹쳤을 때 보이는 쪽).
        if(fromTray) { board.push_back(moving); tray.erase(tray.begin()+index); }
        else { board.erase(board.begin()+index); board.push_back(moving); }
        return true;
    }
    // Plan one merge without changing the live board or its random stream.
    bool automaticMergePlan(Run& out,bool& fromTray,int& source,int& target) const {
        if(choosing||attacking||lost)return false;
        for(int trayPass=0;trayPass<2;++trayPass){
            const auto& items=trayPass?tray:board;
            for(int i=0;i<(int)items.size()&&(!trayPass||i<3);++i)for(int j=0;j<(int)board.size();++j){
                if(!trayPass&&i<=j)continue;
                if(!mergeable(items[i],board[j]))continue;
                Run trial=*this;
                if(!trial.place(trayPass!=0,i,board[j].x,board[j].y,false))continue;
                out=trial;fromTray=trayPass!=0;source=i;target=j;return true;
            }
        }
        return false;
    }
    //톡 치면 돌린다(가로·세로 바꿈). 판 밖으로 나가면 안쪽으로 당겨 넣고, 겹치는 것은 둔다.
    bool rotate(int index) {
        if(choosing || attacking || lost || index<0 || index>=(int)board.size()) return false;
        Block b=board[index];
        if(!Rotatable(b))return false;
        SetTurns(b,(QuarterTurns(b)+1)%(b.family<Roles?2:4));
        b.x=std::min(b.x,shape.width-Wide(b));b.y=std::min(b.y,shape.height-Tall(b));
        if(b.x<0||b.y<0) return false;
        //모양(사다리꼴)에 안 들어가면 가까운 자리를 찾는다. 겹침은 허용.
        if(!fits(b,index,-1,true)) {
            int bestX=-1,bestY=-1,bestScore=0;
            for(int y=0;y<shape.height;++y)for(int x=0;x<shape.width;++x) {
                Block cand=b;cand.x=x;cand.y=y;
                if(!fits(cand,index,-1,true))continue;
                const int dx=x-b.x,dy=y-b.y,score=dx*dx+dy*dy;
                if(bestX<0||score<bestScore){bestScore=score;bestX=x;bestY=y;}
            }
            if(bestX<0) return false;
            b.x=bestX;b.y=bestY;
        }
        board.erase(board.begin()+index);board.push_back(b);return true;   //돌린 것도 맨 위로
    }
    bool autoPlace(int index) {
        if(choosing||attacking||lost||index<0||index>=(int)tray.size())return false;
        // Automatic placement never merges, including when its origin is a hole.
        for(int y=0;y<shape.height;++y)for(int x=0;x<shape.width;++x){Block candidate=tray[index];candidate.x=x;candidate.y=y;
         if(fits(candidate)){board.push_back(candidate);tray.erase(tray.begin()+index);return true;}
        }
        return false;
    }
    // Spin rewards still land on a crowded board; the player resolves overlaps.
    bool scatterPlace(int index) {
        if(autoPlace(index))return true;
        if(choosing||attacking||lost||index<0||index>=(int)tray.size())return false;
        Block best;int bestScore=-1;
        for(int turn=0;turn<4;++turn)for(int y=0;y<shape.height;++y)for(int x=0;x<shape.width;++x){
            Block b=tray[index];b.x=x;b.y=y;SetTurns(b,QuarterTurns(b)+turn);
            if(!fits(b,-1,-1,true))continue;
            int score=0;
            for(const Block& old:board){
                const int w=std::max(0,std::min(b.x+Wide(b),old.x+Wide(old))-std::max(b.x,old.x));
                const int h=std::max(0,std::min(b.y+Tall(b),old.y+Tall(old))-std::max(b.y,old.y));
                score+=OverlapCells(b,old);
            }
            if(bestScore<0||score<bestScore){best=b;bestScore=score;}
        }
        if(bestScore<0)return false;
        board.push_back(best);tray.erase(tray.begin()+index);return true;
    }
    bool drop(bool fromTray,int index,float centerX,float centerY){
        const auto& source=fromTray?tray:board;
        if(index<0||index>=(int)source.size())return false;
        // The dragged sprite is centered on the pointer. Resolve its visible
        // overlap before attempting an empty-cell move, including edge drops.
        const Block& m=source[index];const float mw=(float)Wide(m),mh=(float)Tall(m);
        int target=-1;float best=.20f;
        for(int i=0;i<(int)board.size();++i){
            // Include terminal pairs so dropping one on the other rejects the
            // merge without falling through to an overlapping placement.
            if((!fromTray&&i==index)||board[i].family!=m.family||board[i].level!=m.level)continue;
            const float w=std::max(0.f,std::min(centerX+mw/2,board[i].x+(float)Wide(board[i]))-std::max(centerX-mw/2,(float)board[i].x));
            const float h=std::max(0.f,std::min(centerY+mh/2,board[i].y+(float)Tall(board[i]))-std::max(centerY-mh/2,(float)board[i].y));
            const float occupied=OverlapArea(m,centerX-mw/2,centerY-mh/2,board[i]);
            if(occupied>best){best=occupied;target=i;}
        }
        //---- 합칠 상대를 정조준했으면 거기서 끝낸다 ----
        //
        //전에는 합치기가 실패하면 곧바로 "빈 칸에 놓기" 를 다시 시도했다.
        //그 두 번째 시도가 엉뚱한 블록 위에 떨어지면 거기서 또 실패하는데,
        //실패 이유가 그쪽 것으로 덮어써진다 - 자리가 없어서 못 합친 것을
        //"다른 종류끼리는 못 합칩니다" 로 읽게 된다.
        //
        //위에서 고른 target 은 이미 "합쳐지는 상대" 다(mergeable 로 걸렀다).
        //거기를 겨눴는데 안 되면 그 까닭을 그대로 돌려준다. 몰래 다른 칸에
        //옮겨 놓지도 않는다 - 합치려고 끈 것이 엉뚱한 데 가 있으면 더
        //헷갈린다.
        // The visible drop already selected the target by occupied silhouette.
        // Its origin can be an empty hole, or another card can occupy that hole.
        // Preserve this target instead of reselecting by origin-aligned overlap.
        if(target>=0) return place(fromTray,index,board[target].x,board[target].y,false,target);

        const int wantX=(int)std::floor(centerX-(mw-1)/2),wantY=(int)std::floor(centerY-(mh-1)/2);
        if(place(fromTray,index,wantX,wantY)) return true;

        //---- 릴에서 꺼낸 것만 가까운 빈 자리로 ----
        //
        //릴에서 막 나온 조각은 돌아갈 자리가 없다. 손이 조금 빗나갔다고
        //트레이에 도로 얹으면 매번 다시 끌어야 한다 - 가장 가까운 빈 칸에
        //넣어 준다.
        //
        //판에 이미 놓인 블록은 다르다. 합치려다 안 되면 **있던 자리로
        //돌아가야** 한다. 엉뚱한 칸으로 옮겨 놓으면 판이 제멋대로 흐트러지고,
        //무엇을 집었다 놓았는지가 안 읽힌다.
        //(place 가 실패하면 아무것도 안 바꾸므로, false 를 돌려주는 것이
        // 곧 제자리로 돌아가는 것이다.)
        if(!fromTray) {lastFail="spot";return false;}
        {
            const Block& b=source[index];
            int bestX=-1,bestY=-1,bestScore=0;

            for(int y=0;y<shape.height;++y) for(int x=0;x<shape.width;++x) {
                Block cand=b;cand.x=x;cand.y=y;
                if(!fits(cand,fromTray?-1:index)) continue;

                const int dx=x-wantX,dy=y-wantY,score=dx*dx+dy*dy;

                if(bestX<0||score<bestScore) {bestScore=score;bestX=x;bestY=y;}
            }

            if(bestX>=0) return place(fromTray,index,bestX,bestY);
        }

        lastFail="full";
        return false;
    }
    //시작 계열 셋을 고른다. 역할(동료)부터 채우고, 남는 자리에 검, 그다음 장비.
    //
    //전에는 역할과 장비를 한 주머니에서 뽑았는데 장비 가중치가 4 라 세 자리가 전부 장비로
    //잡히는 판이 절반이 넘었다 - 릴을 아무리 돌려도 동료가 안 나왔다(spin 은 families 의
    //역할에서만 동료를 뽑는다). 장비는 어차피 여섯 부위 전부에서 나오므로(spin) 시작 계열이
    //정할 것은 "어느 역할의 동료가 나오는가" 뿐이다. 그래서 역할 둘 + 검이 기본이다.
    void choose(const std::vector<int>& pool,const int* weights=nullptr) {
        drafted=true;
        families[0]=selected;
        std::vector<int> roles,gears;
        for(int f:pool) if(f!=selected) {
            std::vector<int>& bag=f<Roles?roles:gears;
            if(std::find(bag.begin(),bag.end(),f)==bag.end()) bag.push_back(f);
        }
        const auto draw=[&](std::vector<int>& bag)->int{
            unsigned total=0;for(int f:bag)total+=weights?(unsigned)std::max(0,weights[f]):1;
            unsigned pick=random(total);int j=0;
            if(total)for(;j+1<(int)bag.size();++j) {
                unsigned weight=weights?(unsigned)std::max(0,weights[bag[j]]):1;
                if(pick<weight)break;pick-=weight;
            }
            const int f=bag[j];bag.erase(bag.begin()+j);return f;
        };
        for(int i=1;i<3;++i) {
            const auto sword=std::find(gears.begin(),gears.end(),(int)Sword);
            if(!roles.empty()) families[i]=draw(roles);
            else if(sword!=gears.end()) {families[i]=Sword;gears.erase(sword);}
            else if(!gears.empty()) families[i]=draw(gears);
            else families[i]=i==1?Armor:Boots;
        }
    }
    Block starter(int family) {
        Block b;b.family=family;b.level=1;b.crew=pickCrew(family,1);stampGeometry(b);return b;
    }
    // Search actual rectangular footprints and both rotations; keep reel order.
    bool packOpening(const std::vector<Block>& input){
        if(!board.empty()||input.size()>6)return false;
        std::vector<int> order;for(int i=0;i<(int)input.size();++i)order.push_back(i);
        std::stable_sort(order.begin(),order.end(),[&](int a,int b){return Wide(input[a])*Tall(input[a])>Wide(input[b])*Tall(input[b]);});
        std::vector<Block> result(input.size());
        std::function<bool(int)> place=[&](int depth){
            if(depth==(int)order.size())return true;
            const int index=order[depth];Block block=input[index];
            for(int rotation=0;rotation<4;++rotation){if(!UniqueOrientation(input[index],rotation))continue;SetTurns(block,rotation);
                if(rotation&&!Rotatable(block))continue;
                for(int y=0;y<shape.height;++y)for(int x=0;x<shape.width;++x){
                    block.x=x;block.y=y;if(!fits(block))continue;
                    board.push_back(block);result[index]=block;
                    if(place(depth+1))return true;
                    board.pop_back();
                }
            }
            return false;
        };
        if(!place(0)){board.clear();return false;}
        board=result;return true;
    }
    // Free opening draw: three distinct random lineages, one Lv1 of each.
    // Commit as one state so reloading during the presentation cannot duplicate it.
    bool start(const std::vector<int>& pool,const int* weights=nullptr,bool fixedFirst=false,bool keepDraft=false,const std::vector<Block>* openingWeapons=nullptr,const std::vector<Block>* openingCrew=nullptr,const std::vector<Block>* preparedBoard=nullptr,const std::vector<Block>* preparedTray=nullptr) {
        if(!choosing || !board.empty() || !tray.empty() || attacking || lost)return false;
        std::vector<int> unique;
        for(int f:pool) {
            if(f<0 || f>=FamilyCount)return false;
            if(f<Roles&&!(roster&&roster->has(f,1)))return false;   // ★1 이 없는 역할은 시작할 수 없다
            if(std::find(unique.begin(),unique.end(),f)==unique.end())unique.push_back(f);
        }
        if(unique.size()<3||std::find(unique.begin(),unique.end(),Sword)==unique.end())return false;
        Run next=*this;
        if(fixedFirst) {if(std::find(unique.begin(),unique.end(),next.selected)==unique.end())return false;}
        else {
            //첫 릴도 역할부터 - 시작 계열은 동료의 역할을 정하는 자리다(choose 참고).
            std::vector<int> firsts;for(int f:unique)if(f<Roles)firsts.push_back(f);
            if(firsts.empty())firsts=unique;
            next.selected=firsts[next.random((unsigned)firsts.size())];
        }
        if(!keepDraft||!next.drafted)next.choose(unique,weights);
        else for(int f:next.families)if(std::find(unique.begin(),unique.end(),f)==unique.end())return false;
        // Keep the selected first reel, but always start with an attack weapon.
        // 검이 없으면 역할이 아닌 자리(장비)를 먼저 내주고, 그런 자리가 없으면 셋째 자리다.
        if(std::find(next.families,next.families+3,Sword)==next.families+3) {
            int slot=2;for(int i=1;i<3;++i)if(next.families[i]>=Roles){slot=i;break;}
            next.families[slot]=Sword;
        }
        next.choosing=false;
        // A confirmed supply formation replaces the free opening draw. Never
        // merge, repack or reroll the player's chosen cards on scene transition.
        if(preparedBoard){
            next.board=*preparedBoard;
            if(preparedTray)next.tray=*preparedTray;
            bool weapon=false;
            for(const auto* list:{&next.board,&next.tray})for(const auto& b:*list){
                if(b.family<0||b.family>=FamilyCount||b.level<1||b.level>MaxLevel)return false;
                if(b.family<Roles&&(!(next.roster)||b.crew<0||b.crew>=64||
                   MergeTrees::Role(b.crew)!=b.family||MergeTrees::Star(b.crew)!=b.level))return false;
                weapon|=b.family==Sword;
            }
            if(!weapon||!next.boardResolved())return false;
            *this=next;return true;
        }
        if(openingWeapons){
            if(openingWeapons->empty()||openingWeapons->size()>3)return false;
            for(const auto& b:*openingWeapons){if(b.family!=Sword||b.level!=1||b.weaponHero<0||b.weaponHero>2)return false;next.tray.push_back(b);}
            for(int i=(int)openingWeapons->size();i<3;++i)next.tray.push_back(next.starter(openingCrew?(i==1?Armor:Boots):next.families[i]));
        }else for(int f:next.families) next.tray.push_back(next.starter(f));
        if(openingCrew){
            if(openingCrew->size()>3)return false;
            for(const auto& b:*openingCrew){if(b.family<0||b.family>=Roles||b.crew<0||b.crew>=64||b.level<1||b.level>MaxLevel)return false;next.tray.push_back(b);}
            if(next.packOpening(next.tray))next.tray.clear();
            else {for(int i=0;i<(int)next.tray.size();)if(!next.autoPlace(i))++i;}
        }else while(!next.tray.empty())if(!next.autoPlace(0))return false;
        *this=next;return true;
    }
    int freeCells() const {
        int count=0;
        for(int y=0;y<shape.height;++y)for(int x=0;x<shape.width;++x)if(shape.contains(x,y)&&at(x,y)<0)++count;
        return count;
    }
    bool restoreFootprints(const std::function<EquipmentFootprint::Shape(const Block&)>& authored){
        if(attacking||choosing||lost||spinPending)return false;
        bool changed=false;Run next=*this;
        const auto update=[&](Block& b){if(b.family<Roles)return;const auto shape=authored(b);Block native=b;SetTurns(native,0);const auto old=Footprint(native);
         if(old.w==shape.w&&old.h==shape.h&&old.cells==shape.cells)return;
         if(b.ownedId){b.ownedW=shape.w;b.ownedH=shape.h;}else {b.visualW=shape.w;b.visualH=shape.h;}
         b.cells=shape.cells;b.geometryExplicit=true;changed=true;
        };
        for(auto& b:next.tray)update(b);
        const auto previous=next.board;next.board.clear();
        for(auto b:previous){update(b);
         if(!next.fits(b,-1,-1,true)){
          bool placed=false;const int oldX=b.x,oldY=b.y;
          for(int overlap=0;overlap<2&&!placed;++overlap){int best=-1;Block candidate;
           for(int y=0;y<shape.height;++y)for(int x=0;x<shape.width;++x){Block p=b;p.x=x;p.y=y;if(!next.fits(p,-1,-1,overlap!=0))continue;int distance=(x-oldX)*(x-oldX)+(y-oldY)*(y-oldY);if(best<0||distance<best){best=distance;candidate=p;}}
           if(best>=0){b=candidate;placed=true;}
          }
          if(!placed){b.x=b.y=-1;next.tray.push_back(b);continue;}
         }
         next.board.push_back(b);
        }
        if(changed)*this=next;return changed;
    }
    bool boardResolved() const {
        for(int i=0;i<(int)board.size();++i)if(!fits(board[i],i))return false;
        return true;
    }
    const char* discardBlockReason(bool fromTray,int index) const {
        if(choosing||attacking||lost)return "busy";
        const auto& source=fromTray?tray:board;
        if(index<0||index>=(int)source.size())return "index";
        const Block& held=source[index];
        if(held.family!=Sword)return nullptr;
        // weaponHero separates captain swords, gunner guns and hunter boomerangs.
        // Match the same stable tier/power/first-index choice used by costumes.
        int equipped=-1,count=0;
        for(int i=0;i<(int)board.size();++i){const Block& b=board[i];
            if(b.family!=Sword||b.weaponHero!=held.weaponHero)continue;
            ++count;
            if(equipped<0||b.level>board[equipped].level||
               (b.level==board[equipped].level&&b.ownedPower>board[equipped].ownedPower))equipped=i;
        }
        for(const auto& b:tray)if(b.family==Sword&&b.weaponHero==held.weaponHero)++count;
        if(!fromTray&&index==equipped)return "equipped_weapon";
        if(count<=1)return "last_weapon";
        return nullptr;
    }
    bool discard(bool fromTray,int index){
        if(const char* reason=discardBlockReason(fromTray,index)){lastFail=reason;return false;}
        auto& source=fromTray?tray:board;
        source.erase(source.begin()+index);return true;
    }
    bool canSpin() const { return !choosing && !attacking && !lost && spins>0 && tray.empty() && boardResolved(); }
    // Boots use native maximum-health equipment stats. Keep these legacy
    // query signatures for old saved shots/callers; they grant no resources.
    int bootSupply(int /*level*/) const {return 0;}
    int bootSupply(const Block& /*b*/)const{return 0;}
    int bootSpins(const Block& /*b*/)const{return 0;}
    bool spin() {
        if(!canSpin()) return false;
        --spins;
        //---- 장비와 동료의 비율을 먼저 정한다 ----
        //
        //전에는 릴 세 줄에서 고르게 뽑았다(random(3)). 그러면 비율이 계열
        //뽑기에 끌려다닌다 - 세 줄이 전부 동료 계열로 잡힌 판에서는 아무리
        //돌려도 장비가 안 나와 합성 트리가 통째로 멈춘다.
        //
        //한 칸마다 "장비냐 동료냐" 를 BOARD_GEAR_PCT 로 먼저 정하고, 그다음
        //그쪽 계열 중에서 고른다. 한쪽이 릴에 없으면 반대쪽으로 간다 -
        //빈손으로 돌아가는 칸은 만들지 않는다.
        //
        //---- 장비는 여섯 부위 전부 ----
        //
        //전에는 시작 슬롯이 정한 계열 셋 안에서만 뽑았다. 장비가 그중 둘이면
        //열 번을 돌려도 같은 두 가지만 나와 빤했고, 같은 것끼리 바로바로
        //합쳐지니 칸이 모자란 느낌도 없었다(2026-11-12). 이제 장비는 검·갑옷·
        //장화·투구·장갑·바지 여섯 부위에서 고르게 뽑는다. 동료는 시작 슬롯이
        //정한 역할 그대로다.
        //
        //릴 차례와 칸 수는 그대로다(쌍·삼중도 그대로 나온다).
        int gear[GearCount],gn=0,role[3],rn=0;

        for(int f=Sword;f<FamilyCount;++f) gear[gn++]=f;
        for(int k=0;k<3;++k) if(families[k]<Roles) role[rn++]=families[k];
        const bool ordinary=monsterNpc>=0&&!field.active;
        const auto drawGear=[&](){
            if(!ordinary)return gear[random((unsigned)gn)];
            int total=0;for(int i=0;i<gn;++i)total+=CompactEquipment::weight(gear[i],MergeBoard::GearCells(gear[i]-Sword,1));
            int pick=(int)random((unsigned)total);
            for(int i=0;i<gn;++i){const int weight=CompactEquipment::weight(gear[i],MergeBoard::GearCells(gear[i]-Sword,1));if(pick<weight)return gear[i];pick-=weight;}
            return gear[gn-1];
        };

        //---- 세 칸에 장비와 동료가 하나씩은 선다 ----
        //
        //칸마다 독립으로 동전을 던지면 70:30 이라도 셋 다 장비(34%)·셋 다 동료(3%) 가 흔해서
        //"장비만 몰려 나온다 / 동료만 몰려 나온다" 로 읽혔다. 동전은 그대로 던지되(난수 순서 보존),
        //셋이 한쪽으로 쏠리면 가장 애매했던 칸 하나를 반대쪽으로 돌린다 - 역할이 하나라도 있을 때만.
        if(!rn){   //역할이 없으면 전부 장비 - 옛 난수 순서(동전, 부위, 동전, 부위…)를 그대로 지킨다
            for(int i=0;i<3;++i){random(100);tray.push_back(starter(drawGear()));}
            return true;
        }
        int coin[3];bool wantGear[3];
        for(int i=0;i<3;++i){coin[i]=(int)random(100);wantGear[i]=coin[i]<(ordinary?CompactEquipment::GearPercent:BOARD_GEAR_PCT);}
        {
            int gears=0;for(int i=0;i<3;++i)gears+=wantGear[i]?1:0;
            if(gears==3&&!ordinary){int flip=0;for(int i=1;i<3;++i)if(coin[i]>coin[flip])flip=i;wantGear[flip]=false;}   // Legacy modes keep their guaranteed companion.
            else if(gears==0){int flip=0;for(int i=1;i<3;++i)if(coin[i]<coin[flip])flip=i;wantGear[flip]=true;}   //동전이 가장 작았던 칸
        }
        for(int i=0;i<3;++i) {
            int family;
            if(wantGear[i]) family=drawGear();
            else family=role[random((unsigned)rn)];
            tray.push_back(starter(family));
        }
        return true;
    }
    //릴 띠에 도는 계열. spin() 이 고르는 집합과 같다 - 장비 여섯 + 시작 슬롯의 역할.
    int reelFamilies(int* out) const {
        int n=0;
        for(int k=0;k<3;++k) if(families[k]<Roles) out[n++]=families[k];
        for(int f=Sword;f<FamilyCount;++f) out[n++]=f;
        return n;
    }
    Shot evaluate(const Block& b,const Stats& st,Effects& e,const Block* recipient=nullptr) const {
        Shot s; s.block=b;
        if(b.family>=0&&b.family<Roles){
            if(!crewReady(b)){s.skillActive=false;return s;}
            const auto* target=recipient?recipient:linkedGear(b);
            if(target){s.linkX=target->x;s.linkY=target->y;}
            e.crewCasts.push_back(b);
            e.crewUsed|=std::uint64_t(1)<<b.crew;
        }
        int lv=b.level;
        if(b.family==Boots||b.family==Gloves) return s;
        if(DefensiveGear(b.family)) {
            const long long value=armorOf(b,st);
            if(!heroAlive(0))return s;   //쓰러진 히어로의 장비는 아무것도 하지 않는다
            e.protect+=value;
            if(st.realVitals)e.charge+=value;   //블록 값이 곧 턴당 회복량. 옛 목숨 모드는 통이 없다(세이브 검사와 맞춘다)
            // Final bosses suppress armor's skipped counters. Keep the existing
            // level-2 mitigation after a merge so a stronger defensive block
            // cannot expose more HP damage than its lower-level source.
            return s;
        }
        long long raw;Trait trait=Strike;bool summon=false,recipientScaled=false;
        if(b.family<Roles) {
            const CrewStats& c=st.crew[b.crew<0||b.crew>=64?0:b.crew];
            if(c.heroSkill&&c.casterHero>=0&&!heroAlive(c.casterHero)){s.skillActive=false;return s;}
            raw=c.heroSkill?c.power:(long long)(c.power*MergeBoard::CrewMul(lv));
            if(c.weaponPercentBps>=0){
                const Block* target=recipient?recipient:linkedGear(b);
                if(!target||target->family!=Sword||!heroAlive(target->weaponHero)){s.skillActive=false;return s;}
                Effects weaponEffects;const auto weaponHit=evaluate(*target,st,weaponEffects);
                raw=HeroCallBalance::damage(weaponHit.damage,c.weaponPercentBps);recipientScaled=true;
                if(!c.heroSkill)raw=(long long)(raw*MergeBoard::CrewMul(lv));
            }
            trait=c.trait;summon=c.summon;
              const bool heroCall=c.heroSkill||CrewHeroCallTiers::contains(b.crew);
              if(!heroCall&&monsterNpc>=0&&!field.active&&(BattleStrategy::healer(b.crew)||BattleStrategy::shielder(b.crew)||BattleStrategy::engineer(b.crew)))raw=raw*STRAT_UTILITY_HIT_PCT/100;
            if(trait==Chill) {
                  if(field.active){if(!heroCall)raw+=raw*FieldRules::ChillBonusPct(lv)/100;}   // Skill tier owns its direct damage.
                else e.controlPct=std::max(e.controlPct,DeckLinkBalance::controlPct(lv));
            }
              if(!heroCall&&trait==Strike)raw+=raw*MergeBoard::StrikePct(lv)/100;
              if(!heroCall&&trait==Volley)raw+=raw*MergeBoard::VolleyPct(lv)/100;
        } else if(!heroAlive(b.weaponHero)) {s.skillActive=false;return s;}
        else if(b.weaponHero>0)raw=std::max(0LL,st.partyAttack[b.weaponHero-1]);
        else raw=(long long)(st.weaponDamageOf(b)*HeroGearPct/100);
        if(b.family<Roles&&!st.crew[b.crew<0||b.crew>=64?0:b.crew].heroSkill)raw=CrewSkillTurns::scale(b.crew,raw);
        if(b.family>=0&&b.family<Roles){
            // Hero-skill power already contains its complete authored budget.
            // Keep recipient sharing, without a second generic crew penalty.
            raw=st.crew[b.crew<0||b.crew>=64?0:b.crew].heroSkill?raw*DeckLinkBalance::perTargetPct(linkCount(b))/100:DeckLinkBalance::cast(raw,linkCount(b));
            if(BattleStrategy::linkedEquipment(b.crew)==1)raw=0;
        }
        s.damage=raw*(100+e.expose)/100*(e.inspire>=100?e.inspire:e.inspire*100)/100;e.inspire=1;
        if(b.family==Sword){
            int expose=0,inspire=0;
            for(const auto& crew:board)if(crew.family>=0&&crew.family<Roles){
                if(!linkedTo(crew,b)||!crewReady(crew))continue;
                const auto trait=st.crew[crew.crew].trait;
                if(trait==Expose)expose=std::max(expose,(int)DeckLinkBalance::exposePct(crew.level)*DeckLinkBalance::perTargetPct(linkCount(crew))/100);
                if(trait==Inspire)inspire=std::max(inspire,(int)DeckLinkBalance::inspirePct(crew.level)*DeckLinkBalance::perTargetPct(linkCount(crew))/100);
            }
            s.damage=s.damage*(100+std::min(30,expose)+std::min(40,inspire)+gearSupport(b,Gloves,DeckLinkBalance::WeaponSupportCap))/100;
        }
        if(b.family==Sword){int detail=b.ownedId?b.ownedDetail:b.weaponHero?st.partyWeaponDetail[b.weaponHero-1]:st.weaponDetail[std::max(0,std::min(MaxLevel-1,lv-1))];if(b.ownedId)for(const auto& q:st.ownedWeaponTiers)if(q.id==b.ownedId&&q.level==b.level){detail=q.detail;break;}s.element=CombatElement::weapon(b.weaponHero?b.weaponHero:st.weaponHero,detail);s.fire=s.element==CombatElement::Fire;s.piercing=st.weaponPiercing;s.status=s.element==CombatElement::Dark?4:s.element==CombatElement::Holy?1:s.element==CombatElement::Frost?0:-1;}
        if(b.family>=0&&b.family<Roles){const int c=std::max(0,std::min(63,b.crew));s.area=st.crew[c].area;s.element=st.crew[c].heroSkill?(st.crew[c].casterHero>=0&&st.crew[c].casterHero<3?st.heroWeaponElement[st.crew[c].casterHero]:st.equippedWeaponElement):st.crew[c].element;s.status=st.crew[c].status;s.fire=s.element==CombatElement::Fire;s.piercing=st.crew[c].piercing||trait==Expose;}
        if(tactical()&&!recipientScaled){
            if(heroDebuff[0]>0)s.damage=s.damage*80/100;
            if(heroDebuff[1]>0)s.damage=s.damage*75/100;
            if(heroDebuff[3]>0&&b.family==Sword)s.damage=0;
        }
        if(!recipientScaled)s.damage*=siegeDamageMultiplier;
        if(b.family<Roles) {
            // Weapon buffs were resolved on this companion's linked weapon.
            if(trait==Burn) {
                s.dot=s.damage*MergeBoard::BurnPct(lv)/100;
                const auto action=AllyBalance::Profiles[b.crew].action;
                s.dotKind=action==AllyBalance::Action::Poison?2:action==AllyBalance::Action::Bleed?3:1;
                s.dotTurns=CombatEffectTiming::dotTurns(s.dotKind);
                e.dot+=s.dot;e.dotTurns=std::max(e.dotTurns,s.dotTurns);
            }
            if(summon && lv>=5) s.summonTurns=CombatEffectTiming::Duration[CombatEffectTiming::Summon];
        }
        if(monsterNpc>=0&&!tactical()){s.fire=s.piercing=s.area=false;s.element=0;s.status=-1;}
        return s;
    }
    void rollWeaponEffects(Shot& shot,const Stats& st){
        if(!tactical()||shot.block.family!=Sword||shot.block.weaponHero||shot.damage<=0)return;
        const int pierce=std::max(0,std::min(100,st.weaponPiercePct));
        if(pierce>0&&(pierce==100||random(100)<(unsigned)pierce))shot.piercing=true;
        const int stun=std::max(0,std::min(100,st.weaponStunPct));
        if(stun>0&&(stun==100||random(100)<(unsigned)stun))shot.status=3;
        int best=-1;for(int i=0;i<5;++i)if(st.weaponProc[i]>0&&(best<0||st.weaponProc[i]>st.weaponProc[best]))best=i;
        if(best>=0&&(st.weaponProc[best]>=100||random(100)<(unsigned)st.weaponProc[best])){
            // Existing rolled equipment options still supply their elemental
            // proc. The skill animation itself never supplies an element.
            const int procElement=best+1;shot.element=procElement;shot.fire=shot.element==CombatElement::Fire;
            if(shot.status!=3&&procElement==CombatElement::Frost)shot.status=0;
            if(shot.status!=3&&procElement==CombatElement::Holy)shot.status=1;
            if(shot.status!=3&&procElement==CombatElement::Dark)shot.status=4;
        }
    }
    //---- 치는 차례 ----
    //
    //판의 오른쪽이 전열이다. 적이 오른쪽에 있고 데크의 줄도 오른쪽이
    //앞이므로, 판·데크·적이 한 방향으로 읽힌다.
    //
    //차례는 연출만이 아니다. 표식(Expose)·고무(Inspire)·갑옷은 제 뒤에
    //오는 블록에만 걸리므로, "오른쪽 열에 버퍼를 세우면 뒤가 세진다" 가
    //곧 배치 전술이다. 그래서 규칙은 한 문장으로 외워져야 한다.
    //
    //같은 열은 위에서 아래로 - 한 열 안에서도 순서가 흔들리지 않는다.
    std::vector<Block> ordered(bool natural=false) const {
        std::vector<Block> sorted=board;
        std::stable_sort(sorted.begin(),sorted.end(),[](const Block& a,const Block& b){return a.x==b.x?a.y<b.y:a.x>b.x;});
        std::vector<Block> linked;
        if(natural||spatialCrewOrder){
            for(const auto& b:sorted){
                if(b.family>=Roles){linked.push_back(b);continue;}
                for(const auto& gear:sorted)if(primary(gear.family)&&linkedTo(b,gear))linked.push_back(b);
                if(!linkedGear(b))linked.push_back(b);
            }
            return linked;
        }
        for(const auto& gear:sorted)if(gear.family>=Roles){
            linked.push_back(gear);
            if(primary(gear.family))for(const auto& crew:sorted)if(crew.family>=0&&crew.family<Roles&&linkedTo(crew,gear))linked.push_back(crew);
        }
        for(const auto& crew:sorted)if(crew.family>=0&&crew.family<Roles&&!linkedGear(crew))linked.push_back(crew);
        return linked;
    }
    //---- 지금 공격하면 생길 효과 ----
    //
    //방어(갑옷) 표시가 쓰는 값이다. 전에는 패가 maxLives-3 을 방어라고
    //보여 줬는데, 그건 방어와 아무 상관이 없어서 늘 0 이었다.
    //
    //진짜 방어는 갑옷 블록이 공격 때 내놓는 e.protect 다. 공격 전에도
    //같은 셈을 미리 돌려, 갑옷을 올리면 바로 눈금이 오르게 한다.
    Effects forecast(const Stats& st) const {
        Effects e;
        for(const Block& b:ordered()) evaluate(b,st,e);
        gatherSupport(e);
        return e;
    }
    bool hasPartyWeapon(int h) const {for(const auto& b:board)if(b.family==Sword&&b.weaponHero==h)return true;return false;}
    std::vector<Shot> queuedBoardActions(const Stats& st,Effects& e) const {
        std::vector<Shot> result;
        const auto sorted=ordered(true);
        for(const Block& b:sorted)if(b.family!=Gloves){
            const Block* recipient=nullptr;
            if(b.family>=0&&b.family<Roles){
                int occurrence=0;for(const auto& previous:result)if(previous.block.family==b.family&&previous.block.crew==b.crew&&previous.block.x==b.x&&previous.block.y==b.y)++occurrence;
                for(const auto& gear:sorted)if(primary(gear.family)&&linkedTo(b,gear)&&occurrence--==0){recipient=&gear;break;}
            }
            result.push_back(evaluate(b,st,e,recipient));
        }
        // A linked hero call takes its weapon's normal attack, at the caller's
        // existing queue slot. Keep an inert weapon entry for stable save/seat
        // identities, but never animate or deliver a second ordinary attack.
        for(auto& weapon:result)if(weapon.block.family==Sword&&weapon.skillActive){
            bool called=false;
            for(const auto& source:result)if(source.block.family>=0&&source.block.family<Roles&&
                source.block.crew>=0&&source.block.crew<64&&source.skillActive&&source.damage>0&&
                st.crew[source.block.crew].heroSkill&&CrewHeroCallTiers::contains(source.block.crew)&&source.linkX==weapon.block.x&&source.linkY==weapon.block.y){called=true;break;}
            if(called){const Block b=weapon.block;weapon=Shot();weapon.block=b;weapon.skillActive=false;}
        }
        return result;
    }
    long long preview(const Stats& st) const {
        if(monsterNpc>=0||tactical()||groupCount>1){Run probe=*this;probe.choosing=false;
            const long long before=probe.monsterHealth();if(!probe.attack(st))return 0;
            while(probe.step()){}return before-probe.monsterHealth();}
        Effects e; long long result=dotTurns>0?dot:0;
        for(const auto& summon:summons) result+=summon.damage;
        for(const auto& shot:queuedBoardActions(st,e))result+=shot.damage;
        if(!board.empty())for(int h=0;h<2;++h)if(heroAlive(h+1)&&!hasPartyWeapon(h+1))result+=std::max(0LL,st.partyAttack[h])*siegeDamageMultiplier;
        return result;
    }
    bool attack(const Stats& st) {
        if(choosing || attacking || lost || board.empty()||!boardResolved()) return false;
        heroElement=st.heroElement;equipmentLinks=true;spatialCrewOrder=true;beginTacticsAction();clearContacts();shots.clear(); nextShot=0; effects=Effects(); damageDone=0;counterResolved=false;
        debuffFresh=0;field.killMark=field.kills;
        equipmentLinks=true;
        shots=queuedBoardActions(st,effects);
        for(auto& shot:shots)if(shot.skillActive)rollWeaponEffects(shot,st);
        for(int h=0;h<2;++h)if(heroAlive(h+1)&&!hasPartyWeapon(h+1)&&st.partyAttack[h]>0){Shot s;s.block.family=Sword;s.block.level=1;s.block.crew=-101-h;s.block.x=s.block.y=-1;s.damage=st.partyAttack[h]*siegeDamageMultiplier;s.element=CombatElement::weapon(h+1,st.partyWeaponDetail[h]);s.fire=s.element==CombatElement::Fire;shots.push_back(s);}
        effects.dot=0;effects.dotTurns=0; // Forecasts do not apply DoT before physical contact.
        gatherSupport(effects);reserveCrewSkills(effects);
        attacking=true; settleGuard(); attackGuardRecovery=true;chargeGuard(); return true;
    }
    //---- 성의 대포 ----
    //
    //판 밖에서 쏘는 한 발. 블록이 아니라 성의 것이라 shots 에는 계열 없는
    //블록(family -1)으로 선다. 공격과 같은 교환이다 - 반격을 받고 finish 로 끝난다.
    //판이 비어 있어도 쏠 수 있다. 공성 무기라 상대 방어막에는 두 배로 들어간다(step).
    bool fireCannon(long long damage,bool deferGuardRecovery=false) {
        if(choosing || attacking || lost || damage<=0||!boardResolved()) return false;
        equipmentLinks=true;beginTacticsAction();clearContacts();shots.clear(); nextShot=0; effects=Effects(); damageDone=0;counterResolved=false;
        Shot s;s.block.family=-1;s.block.level=0;s.damage=damage;shots.push_back(s);
        field.killMark=field.kills;
        attacking=true; settleGuard();attackGuardRecovery=true;if(!deferGuardRecovery)chargeGuard(); return true;
    }
    // Engineers must occupy board space. Only the strongest workshop applies;
    // merging improves it without making duplicate low-star cards optimal.
    int cannonSupport(const Stats& st) const {
        int best=0;
        for(const auto& b:board)if(b.placed()&&b.family>=0&&b.family<Roles&&b.crew>=0&&b.crew<64&&crewReady(b))
            best=std::max(best,std::min(DeckLinkBalance::CannonCap,DeckLinkBalance::cannonPct(b.level)*std::min(150,linkCount(b)*DeckLinkBalance::perTargetPct(linkCount(b)))/100));
        return best;
    }
    long long cannonQuote(const Stats& st,long long base) const {
        return std::max(0LL,base)+std::max(0LL,base)/100*cannonSupport(st)
            +(std::max(0LL,base)%100)*cannonSupport(st)/100;
    }
    //판의 갑옷·투구·바지가 주는 보호를 effects 에 모은다. 공격 때는 evaluate 가 차례로
    //모으지만, 대포만 쏘거나 돌리기로 턴을 넘길 때도 반격은 오므로 따로 모아야 한다.
    void gatherDefense(const Stats& st) {
        heroElement=st.heroElement;effects=Effects();
        for(const Block& b:ordered()) if(DefensiveGear(b.family)) evaluate(b,st,effects);
        gatherSupport(effects);
    }
    long long nextCounterQuote(const Stats& st) const {
        // Idle HUD quotes use the current board, not the previous action's
        // effects. Preserve the already queued counter during an action.
        if(attacking||lost||!bossPatternActive())return counterHit();
        Run quote=*this;quote.gatherDefense(st);return quote.counterHit();
    }
    bool fireCannon(const Stats& st,long long damage) {
        if(!fireCannon(damage,true)) return false;
        gatherDefense(st);
        for(const auto& b:board)if(b.family>=0&&b.family<Roles&&crewReady(b)&&BattleStrategy::engineer(b.crew)){effects.crewUsed|=std::uint64_t(1)<<b.crew;effects.crewCasts.push_back(b);}
        reserveCrewSkills(effects);settleGuard();chargeGuard(); return true;
    }
    //눈금 전투의 포격: 줄을 고른다. area 면 그 줄 전부(밀지 않음), 아니면 맨 앞 하나(살아남으면 한 칸 밀림).
    //적이 없는 줄에는 쏘지 않는다.
    bool fireCannon(const Stats& st,long long damage,int row,bool area) {
        if(!field.active||!field.frontOfRow(row)||!fireCannon(st,damage)) return false;
        shots[0].block.x=row;shots[0].block.y=area?1:0;return true;
    }
    //---- 턴 넘기기 ----
    //
    //돌리기도 한 턴이다. 공격 없이 적의 반격만 받는다. 공격과 같은 길(attacking →
    //shouldCounterattack → finish)을 타되, finish 는 보상·돌리기 횟수 초기화를 하지 않는다.
    bool passTurn(const Stats& st) {
        if(choosing || attacking || lost||!boardResolved()) return false;
        spinPending=false;
        heroElement=st.heroElement;equipmentLinks=true;beginTacticsAction();clearContacts();shots.clear(); nextShot=0; damageDone=0; counterResolved=false;
        field.killMark=field.kills;
        gatherDefense(st);reserveCrewSkills(effects); settleGuard();
        attacking=true; passing=true;attackGuardRecovery=true; return true;
    }
    // One block at a time, in board order, so the adapter can animate every shot.
    bool step() {
        if(!attacking || contactShot>=0 || monsterHealth()<=0 || nextShot>=(int)shots.size()) return false;
        Shot s=shots[nextShot++];
        if(!s.skillActive)return true;
        if(!planningContact&&cleanserShot(s))cleanseHero();
        const long long healthBefore=monsterHealth();
        damageDone+=s.damage;
        if(field.active) {
            field.events.clear();
            if(s.block.family<0) {
                const FieldBattle::Enemy* nearest=field.front();
                const int row=s.block.x>=0?s.block.x:nearest?nearest->row:0;
                field.cannon(row,s.damage,s.block.y==1);
            } else if(!(heroDown()&&s.block.family>=Roles)) field.gridHit(s.damage,s.dot,s.dotTurns);
            syncField();
            if(s.summonTurns>0) summons.push_back(s);
            return true;
        }
        if(planningContact)contactDisplayTargets.assign(ship.active?5:monsterObjects.size()+1,0);
        long long dmg=s.damage;
        if(monsterNpc>=0&&groupCount<=1&&!ship.active&&!s.piercing&&!tactical())dmg=MonsterParts::incomingDamage(dmg,monsterLoadout());
        if(strategyBoss()&&!s.piercing&&!tactical()){
            dmg=dmg*BattleStrategy::incomingPct(strategyKind(),monsterActionTurn,s.block.family<0,false,effects.expose)/100;
            if(strategyKind()==BattleStrategy::Carapace)dmg=std::min(dmg,std::max(1LL,enemyMax/8));
        }
        const bool area=areaShot(s);
        if(ship.active){
            const bool exposed=ship.target()==4;const int target=ship.target();unsigned mask=collisionTargets;
            if(mask==~0u)mask=area&&!exposed?15u:1u<<target;
            if(!exposed)mask&=15u;
            if(!s.piercing){dmg=MonsterParts::incomingDamage(dmg,monsterLoadout());const auto blocked=std::min(enemyGuard,dmg);enemyGuard-=blocked;dmg-=blocked;}
            const auto before=ship.health();dmg=dmg*CombatElement::percent(monsterNpc,s.element)/100;
            for(int part=0;part<5;++part)if(mask&(1u<<part)){if(planningContact&&(part==4?ship.hull:ship.cannon[part])>0)contactDisplayTargets[part]=dmg;ship.hitPart(part,dmg);}
            enemyHp=ship.health();if(!planningContact&&enemyHp<before)applyLandedEffects(shots[nextShot-1]);return true;
        }
        if(tactical()||groupCount>1){
            const auto dealt=[&](int type,long long raw){
                if(!s.piercing){raw=MonsterParts::incomingDamage(raw,MonsterParts::loadout(type,wave));if(type==monsterNpc&&strategyBoss()){raw=raw*BattleStrategy::incomingPct(strategyKind(),monsterActionTurn,s.block.family<0,false,effects.expose)/100;if(strategyKind()==BattleStrategy::Carapace)raw=std::min(raw,std::max(1LL,enemyMax/8));}}
                const auto p=encounterPattern(type);const long long value=RegionalEncounter::damage(p,monsterActionTurn,raw,s.fire,s.piercing);if(RegionalEncounter::closed(p,monsterActionTurn)&&!s.piercing)return value;return value*CombatElement::percent(type,s.element)/100;};
            const long long leaderBefore=enemyHp;std::vector<long long> memberBefore;for(const auto& e:monsterObjects)memberBefore.push_back(e.hp);
            if(!s.piercing){if(s.block.family<0){const long long hit=std::min(enemyGuard,dmg*2);enemyGuard-=hit;dmg-=hit/2;}const long long absorbed=std::min(enemyGuard,dmg);enemyGuard-=absorbed;dmg-=absorbed;}
            const bool physical=collisionTargets!=~0u;
            const int front=frontMonsterIndex();
            for(int i=0;i<(int)monsterObjects.size();++i){auto& e=monsterObjects[i];
                if(e.hp<=0||(physical?!(collisionTargets&(1u<<e.steps)):(!area&&i!=front)))continue;
                const auto full=dealt(memberNpc(e.steps),dmg);if(planningContact)contactDisplayTargets[i]=full;
                e.hp=std::max(0LL,e.hp-full);
            }
            if(enemyHp>0&&(physical?(collisionTargets&1u)!=0:area||front<0)){const auto full=dealt(monsterNpc,dmg);if(planningContact)contactDisplayTargets.back()=full;hurtMonster(full,true);}
            if(!planningContact){
                if(enemyHp<leaderBefore)applyLandedEffects(shots[nextShot-1]);
                for(size_t i=0;i<monsterObjects.size()&&i<memberBefore.size();++i)if(monsterObjects[i].hp<memberBefore[i])applyLandedEffects(shots[nextShot-1],monsterObjects[i].steps);
                monsterObjects.erase(std::remove_if(monsterObjects.begin(),monsterObjects.end(),[](const DurableEnemy& e){return e.hp<=0;}),monsterObjects.end());
            }
            if(s.summonTurns>0)summons.push_back(s);return true;
        }
        if(area&&!monsterObjects.empty()){
            // Each visible reinforcement receives 55% splash; boss keeps the main hit.
            for(size_t i=0;i<monsterObjects.size();++i){auto& e=monsterObjects[i];const auto full=dmg*STRAT_SPLASH_PCT/100;if(planningContact&&e.hp>0)contactDisplayTargets[i]=full;e.hp=std::max(0LL,e.hp-full);}
            if(!planningContact)monsterObjects.erase(std::remove_if(monsterObjects.begin(),monsterObjects.end(),[](const DurableEnemy& e){return e.hp<=0;}),monsterObjects.end());
        }
        if(s.block.family<0) {   //대포: 방어막은 두 배로 깎고, 남은 몫만 체력으로
            const long long guardHit=std::min(enemyGuard,dmg*2);
            enemyGuard-=guardHit; dmg-=guardHit/2;
        }
        const long long absorbed=std::min(enemyGuard,dmg);
        enemyGuard-=absorbed;
        if(planningContact){
            long long left=dmg-absorbed;
            if(!area)for(size_t i=0;i<monsterObjects.size()&&left>0;++i){if(monsterObjects[i].hp<=0)continue;const auto share=std::min(left,monsterObjects[i].hp);contactDisplayTargets[i]=enemyHp>0?share:left;left-=share;}
            if(enemyHp>0)contactDisplayTargets.back()=area?dmg-absorbed:left;
        }
        if(area)hurtMonster(dmg-absorbed,true);else hurtMonster(dmg-absorbed);
        if(s.summonTurns>0) summons.push_back(s);
        if(!planningContact&&monsterHealth()<healthBefore)recordDot(shots[nextShot-1]);
        return true;
    }
    bool planContact(int index,unsigned targets=~0u) {
        const auto before=monsterObjects;const auto beforeShip=ship;const long long hp=enemyHp,shield=enemyGuard;
        const auto oldTargets=collisionTargets;collisionTargets=targets;
        planningContact=true;const bool ok=step();planningContact=false;collisionTargets=oldTargets;if(!ok)return false;
        contactTargets.clear();
        if(ship.active){for(int i=0;i<4;++i)contactTargets.push_back(beforeShip.cannon[i]-ship.cannon[i]);contactTargets.push_back(beforeShip.hull-ship.hull);}
        else {for(size_t i=0;i<before.size();++i)contactTargets.push_back(before[i].hp-monsterObjects[i].hp);contactTargets.push_back(hp-enemyHp);}
        contactDamage=0;for(auto n:contactTargets)contactDamage+=n;
        contactGuard=shield-enemyGuard;contactShot=index;
        enemyHp=hp;enemyGuard=shield;monsterObjects=before;ship=beforeShip;return true;
    }
    //눈금 전투의 적 차례: 아군의 행동이 다 끝난 뒤 한 번. 반격 대신 전진·성문 공격·고정형 능력이 돈다.
    bool fieldTurnPending() const {return field.active&&attacking&&nextShot>=(int)shots.size()&&enemyHp>0&&!counterResolved;}
    bool fieldTurn() {
        if(!fieldTurnPending())return false;
        field.events.clear();
        long long g=guard,h=lives;field.enemyPhase(g,h,effects.half);guard=g;lives=h;
        counterResolved=true;syncField();return true;
    }
    bool shouldCounterattack() const {
        if(counterContacts.active())return attacking&&!counterResolved&&nextShot==(int)shots.size();
        if(field.active)return false;
        return attacking&&contactShot<0&&nextShot==(int)shots.size()&&monsterHealth()>0&&!counterResolved&&skipTurns+effects.skip<=0&&(!tactical()||counterUnitsPct()>0);
    }
    //---- 반격이 얼마나 들어오는가 ----
    //
    //실제 수치(realVitals)에서는 방어막 통(guard)이 먼저 받고 남은 것이 체력으로 간다 -
    //본편 3-2 와 같은 규칙이다. 옛 다섯 목숨 모드는 "보호 1 = 한 방" 그대로.
    int campaignBossReferencePct()const{
        int total=0;
        for(int turn=0;turn<12;++turn){
            const int strategy=strategyBoss()?BattleStrategy::attackPct(strategyKind(),turn):100;
            total+=strategy*RegionalEncounter::attackPct(encounterPattern(),turn)/100*BossAttack::get(monsterNpc,turn).powerPct;
        }
        return std::max(1,total/12);
    }
    long long counterHit(unsigned hitMask=~0u) const {
        if(field.active||monsterHealth()<=0||skipTurns+effects.skip>0||(tactical()&&counterUnitsPct()==0))return 0;
        if(hasEncounterPlan()){
            if(hitMask==0)return 0;
            if(bossPatternActive()||hitMask==~0u)return plannedCounterHit();
            long long hit=0;const auto l=monsterLoadout();for(int i=0;i<l.weaponCount;++i)if(hitMask&(1u<<i))hit+=monsterWeaponDamage(i);return hit;
        }
        if(bossPatternActive()){
            if(hitMask==0)return 0;
            const long long base=enemyAttack*(BossTier(wave)?2:1)*counterUnitsPct()/(100*groupCount);
            long long hit=MonsterParts::attackDamage(base,monsterLoadout())*strategyAttackPct()/100;
            hit=std::max(1LL,hit*(campaignStage>=0?100:BOSS_NATIVE_BASIC_PCT)/100)*bossPattern().powerPct/100*CombatElement::matchup(bossPattern().element,heroElement)/100;
            // Species keep their native action ratios, contacts and ailments;
            // their average power shares the campaign's wave difficulty budget.
            if(campaignStage>=0)hit=(long long)(hit*10000.0L/campaignBossReferencePct());
            return equipmentLinks?mitigated(effects.half?(hit+1)/2:hit):(effects.half?(hit+1)/2:hit);
        }
        if(hitMask!=~0u&&monsterNpc>=0){const auto l=monsterLoadout();if(hitMask!=((1u<<l.weaponCount)-1)){long long hit=0;for(int i=0;i<l.weaponCount;++i)if(hitMask&(1u<<i))hit+=monsterWeaponDamage(i);return hit;}}
        long long hit=enemyAttack*(BossTier(wave)?2:1)*(tactical()?counterUnitsPct():100*(groupCount>1?livingMonsters():1))/(100*groupCount);
        if(monsterNpc>=0){const auto l=monsterLoadout();hit=0;for(int i=0;i<l.weaponCount;++i)hit+=monsterWeaponDamage(i);return hit;}
        if(effects.half)hit=(hit+1)/2;
        return equipmentLinks?mitigated(hit):hit;
    }
    long long counterDamage(unsigned hitMask=~0u,int powerPct=100) const {
        const long long hit=counterHit(hitMask)*powerPct/100;
        if(realVitals)return std::max(0LL,hit-monsterAbsorption(hitMask,powerPct));
        return std::max(0LL,hit-baseArmor-effects.protect);
    }
    //반격을 실제로 받는다: 통을 깎고 남은 것이 체력을 깎는다.
    void takeCounter(unsigned hitMask=~0u,int powerPct=100) {
        settleHealing();
        const long long hit=counterHit(hitMask)*powerPct/100,beforeHp=lives;
        if(realVitals){const long long absorbed=monsterAbsorption(hitMask,powerPct);guard-=absorbed;receiveHealthDamage(hit-absorbed);}
        else receiveHealthDamage(counterDamage(hitMask,powerPct));
        applyCounterAilments(hitMask,powerPct,beforeHp,hit);
        completeCounterEffects();
    }
    void applyCounterAilments(unsigned hitMask,int powerPct,long long beforeHp,long long hit){
        if(tactical()&&(lives<beforeHp||(bossPatternActive()&&lives>0&&hit>0))){
            for(int member=0;member<groupCount;++member){
                bool alive=member==0?enemyHp>0&&(equipmentLinks||enemyDebuff[3]==0):false;for(const auto& e:monsterObjects)if(e.steps==member&&e.hp>0&&(equipmentLinks||e.debuff[3]==0))alive=true;if(!alive)continue;
                const int type=memberNpc(member);const auto profile=EnemyStatusIdentity::get(type);
                const bool boss=member==0&&bossPatternActive();const auto pattern=bossPattern();
                const int status=boss?pattern.status:profile.status,chance=boss?pattern.chancePct:profile.chancePct;
                // A boss ailment belongs to actual contact, including a shielded
                // hit. Immunity/resistance/cleansing counter it; idle bodies do not.
                const bool due=boss||(monsterActionTurn+1)%3==0;
                if(hitMask&&powerPct>0&&status>=0&&status<5&&due&&!(statusImmuneMask&(1<<status))&&(((boss?monsterActionTurn:monsterActionTurn/3)*37+type*13)%100)<chance*(100-statusResistPct)/100){const int k=status;heroDebuff[k]=std::max(heroDebuff[k],boss?pattern.turns:CombatEffectTiming::statusTurns(k));debuffFresh|=1<<k;}
            }
        }
    }
    void completeCounterEffects(){
        if(monsterNpc>=0){if(ship.active){ship.heal(monsterHealing());enemyHp=ship.health();}else enemyHp+=monsterHealing();++monsterActionTurn;nativeBossSlot=-1;
            if(groupCount>1)for(auto& e:monsterObjects)if(e.hp>0&&e.debuff[3]==0&&e.debuff[4]==0)e.hp+=MonsterParts::healing(e.hp,e.maxHp,MonsterParts::loadout(memberNpc(e.steps),wave),monsterActionTurn-1)/(e.debuff[2]>0?2:1);
            if(broodBoss()&&groupCount==1&&enemyHp>0){
                monsterObjects.erase(std::remove_if(monsterObjects.begin(),monsterObjects.end(),[](const DurableEnemy& e){return e.hp<=0;}),monsterObjects.end());
                normalizeMonsterSeats();
                while(monsterObjects.size()<2){DurableEnemy e;e.hp=e.maxHp=std::max(1LL,enemyMax/(strategyBoss()?20:7));e.steps=1;for(const auto& living:monsterObjects)if(living.steps==1)e.steps=2;monsterObjects.push_back(e);}
            }else {
                if(enemyHp>0&&groupCount==1&&strategyBoss()&&strategyKind()==BattleStrategy::Summoner&&monsterActionTurn%3==0&&monsterObjects.size()<2){DurableEnemy e;e.hp=e.maxHp=std::max(1LL,enemyMax/20);monsterObjects.push_back(e);}
                normalizeMonsterSeats();
            }
        }
    }
    bool counterattack(unsigned hitMask=~0u,int powerPct=100) {
        if(counterContacts.active())return false;
        if(!shouldCounterattack())return false;
        takeCounter(hitMask,powerPct);counterResolved=true;
        return true;
    }
    bool beginCounterContacts(const std::vector<int>& frames,unsigned mask=~0u,int powerPct=100){
        if(counterContacts.active())return true;
        if(!shouldCounterattack()||frames.empty()||frames.size()>120)return false;
        settleHealing();EnemyStrike::Budget budget;
        budget.frames=frames;budget.count=(int)frames.size();budget.mask=mask;budget.powerPct=powerPct;budget.slot=nativeBossSlot;
        budget.blocked=realVitals?monsterAbsorption(mask,powerPct):0;
        budget.raw=counterDamage(mask,powerPct)+budget.blocked;
        budget.piercePct=bossPatternActive()&&strategyBoss()&&strategyKind()==BattleStrategy::Attrition?15:0;
        budget.castleTarget=heroDown();counterContacts=budget;return true;
    }
    bool deliverCounterContact(bool landed=true){
        if(!counterContacts.active())return false;
        const auto hit=counterContacts.next(landed);const long long before=lives;
        guard=std::max(0LL,guard-hit.guard);receiveHealthDamage(hit.damage);
        if(!counterContacts.statusApplied&&hit.raw>0){
            nativeBossSlot=counterContacts.slot;
            applyCounterAilments(counterContacts.mask,counterContacts.powerPct,before,hit.raw);
            counterContacts.statusApplied=true;
        }
        if(hit.last){completeCounterEffects();counterResolved=true;}
        return true;
    }
    int finishField() {
        if(!attacking || (enemyHp>0 && nextShot<(int)shots.size())) return 0;
        fieldTurn();
        const bool onlyPass=passing&&enemyHp>0;
        int hearts=0, extraSpins=0;
        if(!onlyPass&&!heroDown()) for(const Shot& s:shots) if(s.block.family==Boots) {
            hearts+=bootSupply(s.block);extraSpins+=bootSpins(s.block);
        }
        if(fieldFed()) {refillBattleEnergy();field.killMark=field.kills;}
        if(enemyHp>0) {if(!attackGuardRecovery&&!heroDown())chargeGuard();}
        else {
            reward+=10LL*(stage+1)*(bossTier()?10:1);
            if(++wave==waveLimit()) {wave=0;++stage;lives=maxLives;guard=guardMax;field.castle=field.castleMax;}   //성을 넘기면 히어로와 성문이 다 찬다
            else if(!attackGuardRecovery&&!heroDown())chargeGuard();
            field.enemies.clear();summons.clear();dot=0;dotTurns=skipTurns=0;
        }
        finishCrewTurn();clearContacts();shots.clear();attacking=false;nextShot=0;counterResolved=false;passing=false;
        if(!onlyPass)spins=std::min(100,SpinLimit+extraSpins);
        lost=field.castle<=0;
        return hearts;
    }
    int finish() {
        if(counterContacts.active())return 0;
        if(field.active)return finishField();
        if(!attacking || (monsterHealth()>0 && nextShot<(int)shots.size())) return 0;
        settleHealing();
        if(passing && monsterHealth()>0) {
            //턴만 넘긴 것: 반격만 정산한다. 돌리기 횟수·보상·지속 피해는 그대로.
            if(monsterHealth()>0) {
                if(skipTurns>0) --skipTurns;
                else if(!counterResolved) takeCounter();
            }
            if(!attackGuardRecovery)chargeGuard();finishDebuffs();
            finishCrewTurn();clearContacts();shots.clear();attacking=false;nextShot=0;counterResolved=false;passing=false;
            lost=defeated(); return 0;
        }
        // Resolve equipment effects only once, after the presentation completes.
        int hearts=0, extraSpins=0;
        for(const Shot& s:shots) if(s.block.family==Boots) {
            hearts+=bootSupply(s.block);extraSpins+=bootSpins(s.block);
        }
        if(effects.dot>0&&dotTargetAlive(effects.dotTarget)) {
            if(dotTurns<=0||dotTarget!=effects.dotTarget||effects.dot>=dot){dot=effects.dot;dotKind=effects.dotKind;dotTarget=effects.dotTarget;}
            dotTurns=std::max(dotTurns,effects.dotTurns);
        }
        skipTurns=std::max(skipTurns,effects.skip);
        if(monsterHealth()>0) {
            if(skipTurns>0) --skipTurns;
            else if(!counterResolved)takeCounter();
            if(!attackGuardRecovery)chargeGuard();
        } else {
            reward+=10LL*(stage+1)*(bossTier()?10:1);
            if(++wave==waveLimit()) {wave=0;++stage;lives=maxLives;guard=guardMax;castleHealth=castleHealthMax;}   //지역 완료 시 회복
            else if(!attackGuardRecovery)chargeGuard();
            ship=BossAttack::ShipProgress();cataloguedKills=0;monsterActionTurn=0;monsterObjects.clear();monsterStage=monsterWave=-1;groupCount=1;groupHealthBudget=0;encounterRules=1;for(auto& n:heroDebuff)n=0;for(auto& n:enemyDebuff)n=0;
            dot=0;dotTurns=skipTurns=0;dotKind=dotTarget=-1;summons.clear();
        }
        finishDebuffs();finishCrewTurn();clearContacts();shots.clear();attacking=false;nextShot=0;counterResolved=false;passing=false;
        spins=std::min(100,SpinLimit+extraSpins); lost=defeated();
        return hearts;
    }
    // Versioned sidecar; validation is performed before any state is installed.
    // v6: 계열 = 역할 4 + 장비 3, 블록마다 동료 번호. 그 전 판은 읽지 않는다(새 런).
    std::string encode() const {
        std::ostringstream o;
        int version=23;for(const auto* list:{&board,&tray})for(const auto& b:*list)if(b.weaponHero)version=24;
        if(effects.inspire>=100)version=34;
        if(effects.healing||!contactTargets.empty())version=34;
        if(groupCount>1||cataloguedKills||defeatedMonsterMask())version=34;
        if(castleHealthMax>0)version=34;
        if(encounterRules||!earnedRewards.empty()||counterContacts.active())version=34;
        for(const auto* list:{&board,&tray})for(const auto& b:*list)
            if(b.family<Roles&&std::find(families,families+3,b.family)==families+3)version=34;
        for(int left:crewCooldown)if(left)version=34;
        if(effects.crewUsed||dotKind>=0||dotTarget>=0||effects.dotKind>=0)version=34;
        for(const auto& shot:shots)if(!shot.skillActive||shot.dotKind>=0||shot.dotApplied)version=34;
        for(const auto* list:{&board,&tray})for(const auto& b:*list)if(b.geometryExplicit||QuarterTurns(b)>=2||(b.family>=Roles&&MergeBoard::GearMask(b.family-Sword,b.level)))version=35;
        if(campaignStage>=0)version=35;
        if(MergeBoard::HasLegacyGearShapes())version=35; // Runtime saves freeze current geometry even for rectangular implicit blocks.
        if(equipmentLinks)version=36;
        if(equipmentLinks&&spatialCrewOrder)version=37;
        for(const auto& shot:shots)if(shot.block.family==Sword&&!shot.skillActive)version=37;
        if(!contactDisplayTargets.empty()&&equipmentLinks&&spatialCrewOrder)version=38;
        o<<"MR3 "<<version<<' '<<rng<<' '<<selected<<' '<<spins<<' '<<lives<<' '<<maxLives<<' '
         <<wave<<' '<<stage<<' '<<enemyHp<<' '<<enemyMax<<' '<<dot<<' '<<dotTurns<<' '
         <<skipTurns<<' '<<choosing<<' '<<lost<<' '<<drafted;
        for(int f:families) o<<' '<<f;
        o<<' '<<shape.width<<' '<<shape.height;for(unsigned row:shape.rows)o<<' '<<row;
        for(const auto* list:{&board,&tray}) {
            o<<' '<<list->size(); for(const auto& b:*list) {o<<' '<<b.family<<' '<<b.level<<' '<<b.crew<<' '<<b.x<<' '<<b.y<<' '<<(version>=35?QuarterTurns(b):(b.rot?1:0))
                <<' '<<b.ownedId<<' '<<b.ownedPower<<' '<<b.ownedDetail<<' '<<b.ownedGrade<<' '<<b.ownedW<<' '<<b.ownedH;
                if(version>=24)o<<' '<<b.weaponHero<<' '<<(b.weaponHero?b.visualW:0)<<' '<<(b.weaponHero?b.visualH:0);
                if(version>=35){Block upright=b;SetTurns(upright,0);const auto shape=Footprint(upright);o<<' '<<shape.w<<' '<<shape.h<<' '<<shape.cells;}}
        }
        o<<' '<<summons.size();
        for(const auto& s:summons) o<<' '<<s.block.family<<' '<<s.block.level<<' '<<s.block.crew<<' '<<s.damage<<' '<<s.summonTurns;
        o<<' '<<attacking<<' '<<nextShot<<' '<<reward<<' '<<damageDone
         <<' '<<effects.expose<<' '<<effects.inspire<<' '<<effects.skip<<' '<<effects.protect
         <<' '<<effects.half<<' '<<effects.dot<<' '<<effects.dotTurns<<' '<<shots.size();
        for(const Shot& s:shots)o<<' '<<s.block.family<<' '<<s.block.level<<' '<<s.block.crew<<' '<<s.block.x<<' '<<s.block.y<<' '<<s.damage<<' '<<s.summonTurns;
        o<<' '<<counterResolved<<' '<<realVitals<<' '<<baseArmor<<' '<<enemyAttack;
        o<<' '<<guard<<' '<<guardMax<<' '<<effects.charge;   //v11: 방어막 통 (v13: 최대치 = 체력×ShieldPct, 장비는 회복)
        o<<' '<<monsterNpc<<' '<<monsterActionTurn<<' '<<passing; //v12: action cycle and spin counter turns
        o<<' '<<battleEnergy; //v15: local battle supply, separate from admission energy
        //v17: 거리 눈금 전투. 꺼져 있으면 아무것도 덧붙이지 않는다.
        field.encode(o);if(field.active)for(const Shot& s:shots)o<<' '<<s.dot<<' '<<s.dotTurns;
        o<<' '<<monsterObjects.size();for(const auto& e:monsterObjects)o<<' '<<e.hp<<' '<<e.maxHp<<' '<<e.steps;
        o<<' '<<pendingChest<<' '<<pendingTutorial<<' '<<pendingRewards.size();
        for(const auto& e:pendingRewards)o<<' '<<e.type<<' '<<e.detail<<' '<<e.grade<<' '<<e.lv<<' '<<e.count;
        o<<' '<<contactShot<<' '<<contactDamage<<' '<<contactGuard;
        o<<' '<<spinPending;
        o<<' '<<pendingRegionClear<<' '<<pendingExperience;
        for(const auto& e:pendingRewards)o<<' '<<e.fragmentHero;
        if(version>=25){o<<' '<<effects.healing<<' '<<contactTargets.size();for(auto n:contactTargets)o<<' '<<n;}
        if(version>=26)o<<' '<<groupCount<<' '<<groupHealthBudget;
        if(version>=27)o<<' '<<castleHealth<<' '<<castleHealthMax;
        if(version>=28){o<<' '<<encounterRules<<' '<<debuffFresh<<' '<<statusImmuneMask<<' '<<statusResistPct;for(auto n:heroDebuff)o<<' '<<n;o<<' '<<enemyDebuffFresh;for(auto n:enemyDebuff)o<<' '<<n;for(const auto& shot:shots)o<<' '<<shot.fire<<' '<<shot.piercing<<' '<<shot.element<<' '<<shot.status<<' '<<shot.statusApplied<<' '<<shot.area<<' '<<shot.statusTargets;for(const auto& e:monsterObjects){o<<' '<<e.fresh;for(auto n:e.debuff)o<<' '<<n;}}
        if(version>=29){o<<' '<<earnedRewards.size();for(const auto& e:earnedRewards)o<<' '<<e.type<<' '<<e.detail<<' '<<e.grade<<' '<<e.lv<<' '<<e.count<<' '<<e.fragmentHero;}
        if(version>=31){for(int left:crewCooldown)o<<' '<<left;o<<' '<<effects.crewUsed;for(const auto& shot:shots)o<<' '<<shot.skillActive;}
        if(version>=32){o<<' '<<dotKind<<' '<<dotTarget<<' '<<effects.dotKind<<' '<<effects.dotTarget;for(const auto& shot:shots)o<<' '<<shot.dotKind<<' '<<shot.dotApplied<<' '<<shot.dot<<' '<<shot.dotTurns;}
        if(version>=33)o<<' '<<cataloguedKills;
        if(version>=36){o<<' '<<equipmentLinks<<' '<<effects.controlPct;for(const auto& shot:shots)o<<' '<<shot.linkX<<' '<<shot.linkY;}
        bool instanceCooldowns=false;for(const auto* list:{&board,&tray})for(const auto& b:*list)if(b.skillCooldown>=0)instanceCooldowns=true;
        if(instanceCooldowns){o<<" INSTANCECOOLDOWN1";for(const auto* list:{&board,&tray})for(const auto& b:*list)o<<' '<<b.skillCooldown;}
        if(campaignStage>=0)o<<" CAMPAIGN1 "<<campaignStage;
        if(ship.active){o<<" SHIP1 "<<ship.hull<<' '<<ship.hullMax;for(int i=0;i<4;++i)o<<' '<<ship.cannon[i]<<' '<<ship.maximum[i];}
        if(version>=38){o<<" DISPLAY1 "<<contactDisplayTargets.size();for(auto n:contactDisplayTargets)o<<' '<<n;}
        if(counterContacts.active()){
            const auto& q=counterContacts;o<<" COUNTER1 "<<q.raw<<' '<<q.blocked<<' '<<q.count<<' '<<q.delivered<<' '<<q.landedRaw<<' '<<q.piercePct<<' '<<q.slot<<' '<<q.clock<<' '<<q.mask<<' '<<q.powerPct<<' '<<q.statusApplied<<' '<<q.castleTarget<<' '<<q.originX<<' '<<q.originY;
            for(int frame:q.frames)o<<' '<<frame;
        }
        if(hasEncounterPlan()){
            o<<" ENCOUNTERPLAN1 "<<encounterPlan.count<<' '<<encounterPlan.difficulty<<' '<<encounterPlan.health<<' '<<encounterPlan.attack;
            for(int i=0;i<encounterPlan.count;++i){const auto& w=encounterPlan.waves[i];o<<' '<<w.count<<' '<<w.bossMask<<' '<<w.healthPct<<' '<<w.attackPct;for(int n:w.npc)o<<' '<<n;}
        }
        if(hasLastReels){
            o<<" REELS1 3";
            for(const auto& b:lastReels){Block upright=b;SetTurns(upright,0);const auto shape=Footprint(upright);
                o<<' '<<b.family<<' '<<b.level<<' '<<b.crew<<' '<<b.weaponHero<<' '<<b.ownedId<<' '<<b.ownedPower<<' '<<b.ownedDetail<<' '<<b.ownedGrade<<' '<<b.ownedW<<' '<<b.ownedH<<' '<<shape.w<<' '<<shape.h<<' '<<shape.cells;}
        }
        if(attackGuardRecovery)o<<" GUARDPHASE1";
        return o.str();
    }
    static bool crewOk(const Block& b) {
        return b.family<Roles?(b.crew>=0&&b.crew<64):b.crew==-1;
    }
    bool decode(const std::string& text) {
        Run r; r.roster=roster;r.attackGuardRecovery=false; std::istringstream in(text); std::string magic;int version;
        // v7's accessory family (6) becomes boots, preserving the run and utility effects.
        if(!(in>>magic>>version)||magic!="MR3"||(version!=SaveVersion&&version!=37&&version!=36&&version!=35&&version!=34&&version!=33&&version!=32&&version!=31&&version!=30&&version!=29&&version!=28&&version!=27&&version!=26&&version!=25&&version!=24&&version!=23&&version!=22&&version!=21&&version!=20&&version!=19&&version!=18&&version!=17&&version!=16&&version!=15&&version!=14&&version!=13&&version!=12&&version!=11&&version!=10&&version!=9&&version!=8&&version!=7)) return false;
        r.spatialCrewOrder=version>=37;
        if(!(in>>r.rng>>r.selected>>r.spins>>r.lives>>r.maxLives>>r.wave>>r.stage>>r.enemyHp>>r.enemyMax
             >>r.dot>>r.dotTurns>>r.skipTurns>>r.choosing>>r.lost>>r.drafted)) return false;
        if(!r.rng || r.selected<0 || r.selected>=FamilyCount || r.spins<0 || r.spins>100
           || r.maxLives<1 || r.maxLives>(version>=10?1000000000000000LL:20LL) || r.lives<0 || r.lives>1000000000000000LL
           || r.wave<0 || r.wave>=WavesPerStage || r.stage<0 || r.stage>100000
           || r.enemyMax<1 || r.enemyMax>1000000000000000LL || r.enemyHp<0 || r.enemyHp>r.enemyMax
           || r.dot<0 || r.dot>1000000000000000LL || r.dotTurns<0 || r.dotTurns>4 || r.skipTurns<0 || r.skipTurns>100) return false;
        // Earlier skipped counters could heal above the cap. Keep the battle
        // and its rewards/progress when loading it, while normalizing HP only.
        r.lives=std::min(r.lives,r.maxLives);
        for(int& f:r.families) if(!(in>>f)||f<0||f>=FamilyCount) return false;
        if(!(in>>r.shape.width>>r.shape.height))return false;
        for(unsigned& row:r.shape.rows)if(!(in>>row))return false;
        if(!r.shape.valid())return false;
        for(int list=0;list<2;++list) {
            int count;if(!(in>>count)||count<0||count>(list?(version>=35?2*Cells+3:version>=16?Cells+3:3):Cells)) return false;
            for(int i=0;i<count;++i) {
                Block b;int rot=0;if(!(in>>b.family>>b.level>>b.crew>>b.x>>b.y>>rot)||b.family<0||b.family>=FamilyCount||b.level<1||b.level>MaxLevel||!crewOk(b)) return false;b.rot=rot!=0;if(version>=35){if(rot<0||rot>3||(b.family<Roles&&rot>1))return false;SetTurns(b,rot);}
                if(version>=14){
                    if(!(in>>b.ownedId>>b.ownedPower>>b.ownedDetail>>b.ownedGrade>>b.ownedW>>b.ownedH))return false;
                    if(b.ownedId<0||b.ownedPower<0||b.ownedPower>100000000LL)return false;
                    if(!b.ownedId&&(b.ownedPower||b.ownedDetail!=-1||b.ownedGrade||b.ownedW||b.ownedH))return false;
                    if(b.ownedId&&(b.family<Roles||b.ownedDetail<0||b.ownedDetail>(b.family==Sword?34:7)||b.ownedGrade<0||b.ownedGrade>5||b.ownedW<1||b.ownedW>8||b.ownedH<1||b.ownedH>8))return false;
                }
                //장비는 여섯 부위 어느 것이든 판에 설 수 있다. 역할 블록만 시작 슬롯의 역할이어야 한다.
                if(version>=24){
                    if(!(in>>b.weaponHero>>b.visualW>>b.visualH)||b.weaponHero<0||b.weaponHero>2)return false;
                    if(b.weaponHero&&(b.family!=Sword||b.ownedId||b.visualW<1||b.visualW>8||b.visualH<1||b.visualH>8))return false;
                    if(!b.weaponHero&&(b.visualW||b.visualH))return false;
                }
                if(version>=35){
                 int w,h;unsigned mask;if(!(in>>w>>h>>mask)||w<1||w>8||h<1||h>8||mask>65535||(mask&&(w>4||h>4)))return false;
                 unsigned allowed=0;for(int y=0;y<std::min(h,4);++y)for(int x=0;x<std::min(w,4);++x)allowed|=1u<<(y*4+x);
                 if(mask&~allowed)return false;
                 if(b.family<Roles&&(w!=1||h!=2||mask))return false;
                 if(b.ownedId&&(w!=b.ownedW||h!=b.ownedH))return false;
                 b.visualW=w;b.visualH=h;b.cells=mask;b.geometryExplicit=true;
                }else if(b.family>=Roles&&MergeBoard::HasLegacyGearShapes()){
                 // Freeze old rectangles beneath saved paid actions and contacts.
                 if(!b.ownedId&&!b.weaponHero){auto& old=MergeBoard::HasLegacyGearShapes()?MergeBoard::LegacyGearShapes():MergeBoard::GearShapes();b.visualW=old.w[b.family-Sword][b.level];b.visualH=old.h[b.family-Sword][b.level];}
                 b.cells=0;b.geometryExplicit=true;
                }
                if(version<30&&b.family<Roles&&std::find(r.families,r.families+3,b.family)==r.families+3) return false;
                if(!list) {if(!r.fits(b,-1,-1,true)) return false;r.board.push_back(b);}   //겹친 채로도 저장된다
                else {if(b.x!=-1||b.y!=-1) return false;r.tray.push_back(b);}
            }
        }
        int count;if(!(in>>count)||count<0||count>Cells*3) return false;
        for(int i=0;i<count;++i) {
            Shot s;if(!(in>>s.block.family>>s.block.level>>s.block.crew>>s.damage>>s.summonTurns)
                ||s.block.family<0||s.block.family>=Roles||s.block.level<5||s.block.level>MaxLevel||!crewOk(s.block)
                ||s.damage<0||s.damage>1000000000000000LL||s.summonTurns<1||s.summonTurns>3) return false;
            r.summons.push_back(s);
        }
        if(!(in>>r.attacking>>r.nextShot>>r.reward>>r.damageDone
             >>r.effects.expose>>r.effects.inspire>>r.effects.skip>>r.effects.protect
             >>r.effects.half>>r.effects.dot>>r.effects.dotTurns>>count))return false;
        if(count<0||count>(version>=36?Cells*6+2:Cells+2)||r.nextShot<0||r.nextShot>count||r.reward<0||r.reward>1000000000000LL
           ||r.damageDone<0||r.damageDone>1000000000000000LL||r.effects.expose<0||r.effects.expose>9000
           ||r.effects.inspire<1||(r.effects.inspire>5&&(version<34||r.effects.inspire<100||r.effects.inspire>500))||r.effects.skip<0||r.effects.skip>200
           ||r.effects.protect<0||r.effects.protect>(version>=10?Cells*1000000000000000LL:Cells*2LL)||r.effects.dot<0||r.effects.dot>1000000000000000LL
           ||r.effects.dotTurns<0||r.effects.dotTurns>4)return false;
        std::vector<Shot> savedShots;int partyCount=0;
        for(int i=0;i<count;++i){
            Shot s;if(!(in>>s.block.family>>s.block.level>>s.block.crew>>s.block.x>>s.block.y>>s.damage>>s.summonTurns)
                ||s.damage<0||s.damage>1000000000000000LL||s.summonTurns<0||s.summonTurns>3)return false;
            if(version>=20&&s.block.family==Sword&&(s.block.crew==-101||s.block.crew==-102))++partyCount;
            savedShots.push_back(s);
        }
        if(partyCount>2)return false;
        auto sorted=version>=36?r.ordered():r.board;
        // Compare board turns separately: two party turns can otherwise conceal two passive gloves.
        if(count-partyCount!=(int)sorted.size())sorted.erase(std::remove_if(sorted.begin(),sorted.end(),[](const Block& b){return b.family==Gloves;}),sorted.end());
        bool cannonShot=false;int lastParty=-100;std::vector<bool> matched(sorted.size(),false);
        for(int i=0;i<count;++i) {
            Shot s=savedShots[i];
            if(count==1&&s.block.family==-1) {   //날아가는 중인 포탄 한 발
                if(s.block.level!=0||s.block.x<-1||s.block.x>FieldRules::MapLength||s.block.y<-1||s.block.y>1)return false;
                cannonShot=true;r.shots.push_back(s);continue;
            }
            if(version>=20&&i>=(int)sorted.size()&&s.block.family==Sword&&s.block.level==1&&s.block.x==-1&&s.block.y==-1&&s.block.crew>=-102&&s.block.crew<=-101&&s.block.crew<lastParty&&s.summonTurns==0){lastParty=s.block.crew;r.shots.push_back(s);continue;}
            if(i>=(int)sorted.size())return false;
            int found=-1;
            for(int j=0;j<(int)sorted.size();++j){const auto& b=sorted[j];
                if(!matched[j]&&s.block.family==b.family&&s.block.level==b.level&&s.block.crew==b.crew&&s.block.x==b.x&&s.block.y==b.y){found=j;break;}}
            if(found<0)return false;
            matched[found]=true;const Block& b=sorted[found];
            s.block=b;r.shots.push_back(s);
        }
        if(r.attacking?((count-partyCount!=(int)sorted.size()&&!cannonShot&&!(version>=12&&count==0))||r.choosing||r.lost):(count!=0||r.nextShot!=0))return false;
        if(version>=9&&!(in>>r.counterResolved))return false;
        if(version>=10) {
            if(!(in>>r.realVitals>>r.baseArmor>>r.enemyAttack)||r.baseArmor<0||r.baseArmor>1000000000000000LL||r.enemyAttack<1||r.enemyAttack>1000000000000000LL)return false;
            if(!r.realVitals&&(r.maxLives>20||r.baseArmor!=0||r.enemyAttack!=1))return false;
        }
        if(version>=11) {
            if(!(in>>r.guard>>r.guardMax>>r.effects.charge)||r.guardMax<0||r.guardMax>2000000000000000LL||r.guard<0||r.guard>r.guardMax
               ||r.effects.charge<0||r.effects.charge>r.effects.protect)return false;
            if(!r.realVitals&&(r.guard!=0||r.guardMax!=0||r.effects.charge!=0))return false;
        } else if(r.realVitals) {
            //v10 까지는 방어를 한 방에서 뺐다. 이어 하는 판은 통을 찬 채로 시작한다.
            r.guardMax=r.baseArmor+r.effects.protect;r.guard=r.guardMax;
        }
        if(version<13&&r.realVitals) {
            //v12 까지는 최대치가 장비 합이었다. 체력 비례 통으로 바꿔 찬 채로 잇는다. 블록 회복량도 100% 로.
            r.guardMax=shieldFor(r.maxLives);r.guard=r.guardMax;r.effects.charge=r.effects.protect;
        }
        if(version>=12){
            if(!(in>>r.monsterNpc>>r.monsterActionTurn>>r.passing)||r.monsterActionTurn<0||r.monsterActionTurn>1000000
               ||(r.monsterNpc!=-1&&!MonsterParts::enemy(r.monsterNpc)))return false;
            r.monsterStage=r.stage;r.monsterWave=r.wave;
            if(r.passing?(!r.attacking||count!=0||r.nextShot!=0):(r.attacking&&count-partyCount!=(int)sorted.size()&&!cannonShot))return false;
        }
        if(version>=15&&(!(in>>r.battleEnergy)||r.battleEnergy<0||r.battleEnergy>BattleEnergyMax))return false;
        in>>std::ws;
        if(version>=17&&!in.eof()) {
            if(!r.field.decode(in,version>=18)||(version==17&&!r.field.active))return false;
            if(r.field.active)for(Shot& s:r.shots)if(!(in>>s.dot>>s.dotTurns)||s.dot<0||s.dot>1000000000000000LL||s.dotTurns<0||s.dotTurns>100)return false;
        }
        if(version>=18){int n;if(!(in>>n)||n<0||n>3)return false;for(int i=0;i<n;++i){DurableEnemy e;if(!(in>>e.hp>>e.maxHp>>e.steps)||e.hp<(version>=25?0:1)||e.maxHp<1||e.hp>e.maxHp||e.maxHp>1000000000000000LL||e.steps<0||e.steps>3)return false;r.monsterObjects.push_back(e);}}
        if(version>=19){int n;if(!(in>>r.pendingChest>>r.pendingTutorial>>n)||n<0||n>64||r.pendingChest< -1||r.pendingChest>1024||(n==0)!=(r.pendingChest==-1))return false;
            for(int i=0;i<n;++i){PendingCard e;if(!(in>>e.type>>e.detail>>e.grade>>e.lv>>e.count)||e.type<0||e.type>255||e.detail<0||e.detail>1000000||e.grade<0||e.grade>255||e.lv<0||e.lv>100000||e.count<1||e.count>1000000000000000LL)return false;r.pendingRewards.push_back(e);}}
        if(version>=21){
            if(!(in>>r.contactShot>>r.contactDamage>>r.contactGuard)||r.contactShot< -1||r.contactDamage<0||r.contactGuard<0||r.contactDamage>1000000000000000LL||r.contactGuard>1000000000000000LL)return false;
            if(r.contactShot<0){if(r.contactDamage||r.contactGuard)return false;}
            else if(!r.attacking||r.counterResolved||r.field.active||r.contactShot>=count||r.contactShot+1!=r.nextShot||r.shots[r.contactShot].block.family==Gloves)return false;
        }
        if(version>=22&&(!(in>>r.spinPending)||(r.spinPending&&(r.choosing||r.attacking||r.lost))))return false;
        if(version>=23){
            if(!(in>>r.pendingRegionClear>>r.pendingExperience)||r.pendingExperience<0||r.pendingExperience>1000000000000000LL)return false;
            for(auto& e:r.pendingRewards)if(!(in>>e.fragmentHero)||e.fragmentHero< -1||e.fragmentHero>2)return false;
            if(r.pendingRegionClear&&(r.pendingRewards.empty()||r.attacking||r.wave!=0))return false;
            if(!r.pendingRegionClear&&r.pendingExperience)return false;
        }
        if(version>=25){
            int targets=0;if(!(in>>r.effects.healing>>targets)||r.effects.healing<0||r.effects.healing>r.maxLives||targets<0||targets>(BossAttack::species(r.monsterNpc)==ENEMY_SHIP?5:4))return false;
            long long sum=0;for(int i=0;i<targets;++i){long long n;if(!(in>>n)||n<0||n>1000000000000000LL)return false;r.contactTargets.push_back(n);sum+=n;}
            if(targets&&(((size_t)targets!=r.monsterObjects.size()+1&&!(BossAttack::species(r.monsterNpc)==ENEMY_SHIP&&targets==5))||r.contactShot<0||sum!=r.contactDamage))return false;
        }
        if(version>=26){
            if(!(in>>r.groupCount>>r.groupHealthBudget)||r.groupCount<1||r.groupCount>3||r.groupHealthBudget<0||r.groupHealthBudget>1000000000000000LL)return false;
            if(r.groupCount>1&&(r.field.active||r.monsterNpc<0||r.monsterObjects.size()>2||r.groupHealthBudget<r.enemyMax||r.monsterHealth()>r.groupHealthBudget))return false;
            if(r.groupCount==1&&r.groupHealthBudget!=0)return false;
        }
        if(version>=27){
            if(!(in>>r.castleHealth>>r.castleHealthMax)||r.castleHealth<0||r.castleHealthMax<0||r.castleHealthMax>1000000000000000LL||r.castleHealth>r.castleHealthMax)return false;
        }
        r.encounterRules=0;
        if(version>=28){
            if(!(in>>r.encounterRules>>r.debuffFresh>>r.statusImmuneMask>>r.statusResistPct)||r.statusImmuneMask<0||r.statusImmuneMask>31||r.statusResistPct<0||r.statusResistPct>100||r.encounterRules<0||r.encounterRules>1||r.debuffFresh<0||r.debuffFresh>31)return false;
            for(auto& n:r.heroDebuff)if(!(in>>n)||n<0||n>2)return false;
            if(!(in>>r.enemyDebuffFresh)||r.enemyDebuffFresh<0||r.enemyDebuffFresh>31)return false;
            for(auto& n:r.enemyDebuff)if(!(in>>n)||n<0||n>2)return false;
            for(auto& shot:r.shots)if(!(in>>shot.fire>>shot.piercing>>shot.element>>shot.status>>shot.statusApplied>>shot.area>>shot.statusTargets)||shot.element<0||shot.element>=CombatElement::Count||shot.status< -1||shot.status>4||shot.statusTargets<0||shot.statusTargets>15)return false;
            for(auto& e:r.monsterObjects){if(!(in>>e.fresh)||e.fresh<0||e.fresh>31)return false;for(auto& n:e.debuff)if(!(in>>n)||n<0||n>2)return false;}
        }
        if(version>=29){int n;if(!(in>>n)||n<0||n>128)return false;for(int i=0;i<n;++i){PendingCard e;if(!(in>>e.type>>e.detail>>e.grade>>e.lv>>e.count>>e.fragmentHero)||e.type<0||e.type>255||e.detail<0||e.detail>1000000||e.grade<0||e.grade>255||e.lv<0||e.lv>100000||e.count<1||e.count>1000000000000000LL||e.fragmentHero< -1||e.fragmentHero>2)return false;r.earnedRewards.push_back(e);}}
        if(version>=31){for(auto& left:r.crewCooldown)if(!(in>>left)||left<0||left>6)return false;if(!(in>>r.effects.crewUsed))return false;for(auto& shot:r.shots){if(!(in>>shot.skillActive))return false;if(!shot.skillActive&&(shot.damage||shot.dot||shot.summonTurns||shot.block.family<0||(shot.block.family>=Roles&&!(version>=37&&shot.block.family==Sword))))return false;}}
        if(version>=32){if(!(in>>r.dotKind>>r.dotTarget>>r.effects.dotKind>>r.effects.dotTarget)||r.dotKind< -1||r.dotKind>3||r.dotTarget< -1||r.dotTarget>3||r.effects.dotKind< -1||r.effects.dotKind>3||r.effects.dotTarget< -1||r.effects.dotTarget>3)return false;
            for(auto& shot:r.shots)if(!(in>>shot.dotKind>>shot.dotApplied>>shot.dot>>shot.dotTurns)||shot.dotKind< -1||shot.dotKind>3||shot.dot<0||shot.dot>1000000000000000LL||shot.dotTurns<0||shot.dotTurns>4)return false;}
        if(version>=33){if(!(in>>r.cataloguedKills)||r.cataloguedKills>7u)return false;}
        else r.cataloguedKills=r.defeatedMonsterMask(); // Old saves never retroactively grant kills.
        if(version>=36){if(!(in>>r.equipmentLinks>>r.effects.controlPct)||!r.equipmentLinks||r.effects.controlPct<0||r.effects.controlPct>18)return false;
            for(auto& shot:r.shots){if(!(in>>shot.linkX>>shot.linkY)||shot.linkX< -1||shot.linkY< -1)return false;
                if(shot.linkX<0||shot.linkY<0){if(shot.linkX!=-1||shot.linkY!=-1)return false;continue;}
                bool valid=false;for(const auto& g:r.board)if(g.x==shot.linkX&&g.y==shot.linkY&&r.linkedTo(shot.block,g))valid=true;
                if(!valid)return false;
            }
        }
        in>>std::ws;
        if(!in.eof()&&in.peek()=='I'){
            std::string tag;if(!(in>>tag)||tag!="INSTANCECOOLDOWN1")return false;
            for(auto* list:{&r.board,&r.tray})for(auto& b:*list)if(!(in>>b.skillCooldown)||b.skillCooldown< -1||b.skillCooldown>6||(b.family>=Roles&&b.skillCooldown!=-1))return false;
            in>>std::ws;
        }
        if(!in.eof()&&in.peek()=='C'){
            const auto position=in.tellg();std::string tag;in>>tag;
            if(tag=="CAMPAIGN1"){if(!(in>>r.campaignStage)||r.campaignStage<0||r.campaignStage>=AdventureCampaign::TotalStages)return false;in>>std::ws;}
            else {in.clear();in.seekg(position);}
        }
        if(!in.eof()&&in.peek()=='S'){
            std::string tag;if(!(in>>tag)||tag!="SHIP1"||BossAttack::species(r.monsterNpc)!=ENEMY_SHIP||!(in>>r.ship.hull>>r.ship.hullMax)||r.ship.hull<0||r.ship.hullMax<r.ship.hull)return false;
            long long total=r.ship.hullMax;for(int i=0;i<4;++i){if(!(in>>r.ship.cannon[i]>>r.ship.maximum[i])||r.ship.cannon[i]<0||r.ship.maximum[i]<r.ship.cannon[i]||r.ship.maximum[i]>r.enemyMax)return false;total+=r.ship.maximum[i];}
            r.ship.active=true;if(r.ship.health()!=r.enemyHp||total!=r.enemyMax)return false;in>>std::ws;
        }
        if(version>=38){
            std::string tag;int targets=0;if(!(in>>tag>>targets)||tag!="DISPLAY1"||r.contactShot<0||targets!=(int)r.contactTargets.size())return false;
            for(int i=0;i<targets;++i){long long n;if(!(in>>n)||n<r.contactTargets[i]||n>1000000000000000LL)return false;r.contactDisplayTargets.push_back(n);}in>>std::ws;
        }
        if(!in.eof()&&in.peek()=='C'){
            std::string tag;auto& q=r.counterContacts;
            if(!(in>>tag)||tag!="COUNTER1"||version<29||!(in>>q.raw>>q.blocked>>q.count>>q.delivered>>q.landedRaw>>q.piercePct>>q.slot>>q.clock>>q.mask>>q.powerPct>>q.statusApplied>>q.castleTarget>>q.originX>>q.originY))return false;
            if(q.raw<0||q.raw>2000000000000000000LL||q.blocked<0||q.blocked>q.raw||q.count<1||q.count>120||q.delivered<0||q.delivered>=q.count||q.piercePct<0||q.piercePct>50||q.slot< -1||q.slot>2||q.clock<0||q.powerPct<0||q.powerPct>1000||!std::isfinite(q.originX)||!std::isfinite(q.originY)||std::abs(q.originX)>10000||std::abs(q.originY)>10000||!r.attacking||r.counterResolved||r.field.active||r.contactShot>=0||r.nextShot!=count)return false;
            if(q.landedRaw<0||q.landedRaw>EnemyStrike::Budget::prefix(q.raw,q.delivered,q.count))return false;
            for(int i=0;i<q.count;++i){int frame;if(!(in>>frame)||frame<0||frame>10000||(!q.frames.empty()&&frame<q.frames.back()))return false;q.frames.push_back(frame);}
            r.nativeBossSlot=q.slot;
        }
        in>>std::ws;
        if(!in.eof()&&in.peek()=='E'){
            std::string tag;auto& p=r.encounterPlan;
            if(!(in>>tag>>p.count>>p.difficulty>>p.health>>p.attack)||tag!="ENCOUNTERPLAN1"||r.campaignStage<0||p.count<1||p.count>15||p.difficulty<0||p.difficulty>1||p.health<1||p.attack<1||p.health>1000000000000LL||p.attack>1000000000000LL)return false;
            for(int i=0;i<p.count;++i){auto& w=p.waves[i];if(!(in>>w.count>>w.bossMask>>w.healthPct>>w.attackPct)||w.count<1||w.count>3||w.bossMask<0||w.bossMask>=(1<<w.count)||w.healthPct<1||w.healthPct>1000||w.attackPct<1||w.attackPct>1000)return false;for(int m=0;m<3;++m)if(!(in>>w.npc[m])||(m<w.count?!MonsterParts::enemy(w.npc[m]):w.npc[m]!=-1))return false;}
            if(r.wave>=p.count)return false;
        }
        in>>std::ws;
        if(!in.eof()&&in.peek()=='R'){
            std::string tag;int size=0;
            if(!(in>>tag>>size)||tag!="REELS1"||size!=3)return false;
            for(int i=0;i<size;++i){
                Block b;int w,h;unsigned mask;
                if(!(in>>b.family>>b.level>>b.crew>>b.weaponHero>>b.ownedId>>b.ownedPower>>b.ownedDetail>>b.ownedGrade>>b.ownedW>>b.ownedH>>w>>h>>mask))return false;
                if(b.family<0||b.family>=FamilyCount||b.level<1||b.level>MaxLevel||!crewOk(b)||b.weaponHero<0||b.weaponHero>2||b.ownedId<0||b.ownedPower<0||b.ownedPower>100000000LL||w<1||w>8||h<1||h>8||mask>65535||(mask&&(w>4||h>4)))return false;
                if(!b.ownedId&&(b.ownedPower||b.ownedDetail!=-1||b.ownedGrade||b.ownedW||b.ownedH))return false;
                if(b.ownedId&&(b.family<Roles||b.ownedDetail<0||b.ownedDetail>(b.family==Sword?34:7)||b.ownedGrade<0||b.ownedGrade>5||b.ownedW<1||b.ownedW>8||b.ownedH<1||b.ownedH>8||w!=b.ownedW||h!=b.ownedH))return false;
                if(b.weaponHero&&(b.family!=Sword||b.ownedId))return false;
                if(b.family<Roles&&(w!=1||h!=2||mask))return false;
                unsigned allowed=0;for(int y=0;y<std::min(h,4);++y)for(int x=0;x<std::min(w,4);++x)allowed|=1u<<(y*4+x);
                if(mask&~allowed)return false;
                b.visualW=w;b.visualH=h;b.cells=mask;b.geometryExplicit=true;SetTurns(b,0);r.lastReels[i]=b;
            }
            r.hasLastReels=true;
        }
        in>>std::ws;
        if(!in.eof()&&in.peek()=='G'){std::string tag;if(!(in>>tag)||tag!="GUARDPHASE1")return false;r.attackGuardRecovery=true;}
        if(r.pendingRegionClear&&r.pendingTutorial&&!r.hasEncounterPlan())return false;
        if(r.counterResolved&&(!r.attacking||r.nextShot!=count||(!r.field.active&&r.monsterHealth()<=0)))return false;
        // Earlier builds allowed one boss plus three bugs. Keep every HP point
        // and pending contact, but combine two identical bugs into one body.
        if(r.monsterObjects.size()>2){
            auto& keep=r.monsterObjects[1];const auto& extra=r.monsterObjects[2];
            keep.hp+=extra.hp;keep.maxHp+=extra.maxHp;keep.steps=std::max(keep.steps,extra.steps);
            r.monsterObjects.erase(r.monsterObjects.begin()+2);
            if(r.contactTargets.size()==4){r.contactTargets[1]+=r.contactTargets[2];r.contactTargets.erase(r.contactTargets.begin()+2);}
            if(r.contactDisplayTargets.size()==4){r.contactDisplayTargets[1]+=r.contactDisplayTargets[2];r.contactDisplayTargets.erase(r.contactDisplayTargets.begin()+2);}
        }
        in>>std::ws;if(!in.eof()) return false;
        if(r.field.active) {
            if(r.lost&&r.field.castle>0&&r.battleEnergy>0)return false;
            if(r.field.castle==0&&!r.lost&&!r.attacking)return false;
        } else {
            if(r.lost&&!r.defeated()&&r.battleEnergy>0)return false;
            if(r.defeated()&&!r.lost&&!(r.attacking&&(r.counterResolved||r.counterContacts.active())))return false;
        }
        int passiveBefore=0;
        if(version>=37)for(const auto& weapon:r.shots)if(weapon.block.family==Sword&&!weapon.skillActive&&r.heroAlive(weapon.block.weaponHero)){
            bool caller=false;
            for(const auto& source:r.shots)if(source.block.family>=0&&source.block.family<Roles&&
                source.skillActive&&source.damage>0&&CrewHeroCallTiers::contains(source.block.crew)&&
                source.linkX==weapon.block.x&&source.linkY==weapon.block.y)caller=true;
            if(!caller)return false;
        }
        for(int i=0;i<r.nextShot;++i)if(r.shots[i].block.family==Gloves)++passiveBefore;
        r.shots.erase(std::remove_if(r.shots.begin(),r.shots.end(),[](const Shot& shot){return shot.block.family==Gloves;}),r.shots.end());
        r.nextShot-=passiveBefore;
        if(r.contactShot>=0)r.contactShot-=passiveBefore;
        *this=r;return true;
    }
};
}
#pragma pack(pop)
