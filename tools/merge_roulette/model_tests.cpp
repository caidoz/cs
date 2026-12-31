#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/MergeTreeData.h"
#include "../../Classes/MergeOwnedGearPolicy.h"
#include "../../Classes/MergeCrewGrowth.h"
#include "../../Classes/EncounterLoot.h"
#include "legacy_snapshot.h"
#include <cassert>
#include <iostream>
using namespace MergeRoulette;
Block block(int f,int lv,int x=-1,int y=-1,int crew=-1) {
    Block b;b.family=f;b.level=lv;b.x=x;b.y=y;
    b.crew=f<Roles?(crew>=0?crew:MergeTrees::CrewAt(f,lv,0)):-1;return b;
}
void finish(Run& r) {while(r.step()){}r.finish();}
Roster fullRoster() {
    Roster ro;for(int c=0;c<64;++c)assert(ro.add(MergeTrees::Role(c),MergeTrees::Star(c),c));return ro;
}
int main(int argc,char**) {
    {
        for(int hero=0;hero<3;++hero){
            Run r;r.choosing=false;Block weak=block(Sword,1,0,0);weak.weaponHero=hero;
            Block worn=block(Sword,2,1,0);worn.weaponHero=hero;r.board={weak,worn};
            const auto before=r.encode();assert(!r.discard(false,1)&&std::string(r.lastFail)=="equipped_weapon"&&r.encode()==before);
            assert(r.discard(false,0)&&r.board.size()==1);
            const auto only=r.encode();assert(!r.discard(false,0)&&r.encode()==only);
            weak.x=weak.y=-1;weak.visualW=hero?1:0;weak.visualH=hero?2:0;
            r.tray.push_back(weak);assert(r.discard(true,0));
            r.board.clear();r.tray={weak};const auto last=r.encode();
            assert(!r.discard(true,0)&&std::string(r.lastFail)=="last_weapon"&&r.encode()==last);
            Block other=weak;other.weaponHero=(hero+1)%3;other.visualW=other.weaponHero?1:0;other.visualH=other.weaponHero?2:0;r.tray.push_back(other);
            assert(!r.discard(true,0)); // Another weapon class cannot replace this one.
            r.tray.push_back(weak);assert(r.discard(true,0));
            Run restored;assert(restored.decode(r.encode())&&!restored.discard(true,1));
        }
        Run r;r.choosing=false;Block a=block(Sword,2,0,0),b=block(Sword,2,1,0);
        a.ownedPower=30;b.ownedPower=50;r.board={a,b};
        assert(!r.discard(false,1)&&r.discard(false,0));
        r.tray={block(Armor,1)};assert(r.discard(true,0));
        std::cout<<"PASS equipped and last sword/gun/boomerang reject discard without changing save; spare weapons and armor remain discardable\n";
    }

    {
        Run r;r.choosing=false;r.setVitals(100,20);r.lives=100;r.guard=10;
        r.setCastleHealth(200);r.enemyHp=r.enemyMax=1000;r.enemyAttack=150;r.wave=0;
        r.takeCounter();
        assert(r.lives==0&&r.castleHealth==160&&r.heroDown()&&!r.defeated());
        r.chargeGuard();assert(r.guard==0&&r.guardRecovery()==0);
        Stats st;st.realVitals=true;st.weapon=100;st.partyAttack[0]=50;st.partyAttack[1]=60;
        Block sword=block(Sword,1);Effects effects;
        assert(r.evaluate(sword,st,effects).damage==0);
        const std::string saved=r.encode();Run resumed;assert(resumed.decode(saved));
        assert(resumed.heroDown()&&resumed.castleHealth==160&&resumed.encode()==saved);
        resumed.enemyAttack=50;resumed.takeCounter();assert(resumed.castleHealth==110&&resumed.guard==0);
        resumed.receiveHealthDamage(110);assert(resumed.defeated());
        // A surviving castle must allow a real turn to finish after the hero falls.
        r.attacking=true;r.passing=true;r.counterResolved=true;r.nextShot=0;
        r.finish();assert(!r.lost&&r.castleHealth==160);
        Run legacy;legacy.choosing=false;legacy.setVitals(100,20);legacy.lives=75;
        Run migrated;assert(migrated.decode(legacy.encode()));migrated.setCastleHealth(200);
        assert(migrated.lives==75&&migrated.castleHealth==200);
    }
    {
        const Roster roster=fullRoster();
        for(int mask:{1,3,5,7})for(unsigned seed=1;seed<=100;++seed){
            Run r;r.roster=&roster;r.rng=seed;
            std::vector<Block> weapons;
            for(int h=2;h>=0;--h)if(mask&(1<<h)){
                Block b=block(Sword,1);b.weaponHero=h;
                if(h){b.visualW=1;b.visualH=2;}
                weapons.push_back(b);
            }
            assert(r.start({0,1,2,3,Sword,Armor,Boots},nullptr,false,false,&weapons));
            assert(r.board.size()==3&&r.tray.empty());
            for(size_t i=0;i<weapons.size();++i)assert(r.board[i].family==Sword&&r.board[i].weaponHero==weapons[i].weaponHero);
            if(mask==7)for(const auto& b:r.board)assert(b.family==Sword);
            for(size_t i=1;i<weapons.size();++i)assert(!r.mergeable(r.board[0],r.board[i]));
            Run restored;restored.roster=&roster;assert(restored.decode(r.encode())&&restored.encode()==r.encode());
            // Three opening hero weapons must not replace the selected crew
            // lineages used by future paid draws. Keep both gear and eligible
            // companions from the configured fixture roster available after
            // every supported opening hero mask.
            Run future=r;
            assert(std::any_of(future.families,future.families+3,[](int f){return f<Roles;}));
            assert(future.spin()&&future.tray.size()==3);
            bool drewGear=false,drewCrew=false;
            for(const auto& b:future.tray){
                drewGear=drewGear||b.family>=Roles;drewCrew=drewCrew||b.family<Roles;
                if(b.family<Roles){
                    assert(b.crew>=0&&b.crew<64&&MergeTrees::Role(b.crew)==b.family);
                    assert(std::find(future.families,future.families+3,b.family)!=future.families+3);
                }
            }
            assert(drewGear&&drewCrew);
            Stats st;st.weapon=20;st.partyAttack[0]=30;st.partyAttack[1]=40;
            const auto expected=r.preview(st);assert(r.attack(st));
            long long sum=0;for(const auto& shot:r.shots)sum+=shot.damage;assert(sum==expected);
            for(int h=1;h<3;++h)if(mask&(1<<h))assert(std::none_of(r.shots.begin(),r.shots.end(),[&](const Shot& shot){return shot.block.crew==-100-h;}));
            assert(restored.decode(r.encode())&&restored.encode()==r.encode());
        }
        std::cout<<"PASS 1/2/3 hero opening: exactly three results, distinct weapons plus random remainder, save/replay and no duplicate support attack\n";
        std::cout<<"PASS 400 hero-mask/seed fixtures retain configured crew lineages and mixed future gear/crew draws\n";
    }
    {
        Run r;r.choosing=false;r.drafted=true;r.stage=1;r.wave=0;
        r.pendingChest=1;r.pendingRegionClear=true;r.pendingExperience=123;
        Run::PendingCard fragment;fragment.fragmentHero=1;fragment.count=3;r.pendingRewards.push_back(fragment);
        Run restored;assert(restored.decode(r.encode()));assert(restored.encode()==r.encode());
        assert(restored.pendingRegionClear&&restored.pendingRewards[0].fragmentHero==1&&restored.pendingExperience==123);
        r.pendingRewards[0].fragmentHero=3;assert(!restored.decode(r.encode()));
        r.pendingRewards[0].fragmentHero=1;r.wave=1;assert(!restored.decode(r.encode()));
        Run legacy;std::string wire=legacy.encode();wire.replace(0,6,"MR3 22");wire.resize(wire.rfind(" 0 0"));
        assert(restored.decode(wire));assert(!restored.pendingRegionClear&&restored.pendingExperience==0);
        legacy.pendingChest=1;legacy.pendingRewards.push_back(fragment);legacy.pendingRewards[0].fragmentHero=-1;
        wire=legacy.encode();for(int n=0;n<3;++n)wire.erase(wire.find_last_of(' '));wire.replace(4,2,"22");
        assert(restored.decode(wire)&&restored.pendingRewards.size()==1&&restored.pendingRewards[0].count==3);
        assert(!restored.pendingRegionClear&&restored.pendingRewards[0].fragmentHero==-1);
    }
    {
        Roster ladder;MergeCrewGrowth::complete(ladder,7u);
        for(int family=0;family<FamilyCount;++family){
            const int level=family==1?5:MaxLevel;
            Run r;r.roster=&ladder;r.choosing=false;r.shape=BattleShape(0);
            r.board={block(family,level,0,0),block(family,level,2,0)};
            const auto before=r.encode();
            assert(!r.canGrow(family,level)&&!r.mergeable(r.board[0],r.board[1]));
            assert(!r.place(false,0,2,0)&&std::string(r.lastFail)=="grow"&&r.encode()==before);
            assert(!r.drop(false,0,2.5f,1.f)&&std::string(r.lastFail)=="grow"&&r.encode()==before);
            r.tray={block(family,level)};const auto trayBefore=r.encode();
            assert(!r.drop(true,0,.5f,1.f)&&std::string(r.lastFail)=="grow"&&r.encode()==trayBefore);
            // Maximum cards remain movable to real empty cells.
            assert(r.place(false,0,1,2)&&r.board[0].level==level);
        }
        std::cout<<"PASS terminal crew and all six gear families reject board/tray merges without changing cards, RNG, or energy; ordinary moves remain available\n";
    }
    {
        Roster owned;assert(owned.add(MergeTrees::Role(3),1,3));
        MergeCrewGrowth::complete(owned,1u); // Captain only, no owned next-tier crew.
        assert(owned.count[0][1]==1&&!owned.has(1,1)&&!owned.has(2,1)&&!owned.has(3,1));
        for(int star=2;star<=6;++star){
            assert(owned.has(0,star));
            for(int k=0;k<owned.count[0][star];++k)assert(MergeTrees::OwnerHero(owned.crew[0][star][k])==0);
        }
        for(int star=1;star<6;++star){
            Run r;r.roster=&owned;r.choosing=false;r.shape=BattleShape(0);
            const int crew=owned.first(0,star);r.board={block(0,star,0,0,crew),block(0,star,3,0,crew)};
            const int energy=r.battleEnergy,spins=r.spins;
            assert(r.drop(false,0,3.5f,1.f)&&r.board.size()==1&&r.board[0].level==star+1);
            assert(MergeTrees::OwnerHero(r.board[0].crew)==0&&r.battleEnergy==energy&&r.spins==spins);
        }
        std::cout<<"PASS unowned higher-tier battle crew merges, no new base reel families, locked hero exclusion, no action cost\n";
    }
    {
        Run r;r.choosing=false;r.shape=BattleShape(0);
        MergeBoard::SetGearShape(0,2,2,1);MergeBoard::SetGearShape(0,3,3,1);
        r.board={block(Sword,2,0,0),block(Sword,2,2,3)};
        for(int y=0;y<r.shape.height;++y)for(int x=0;x<r.shape.width;++x)if(r.at(x,y)<0)r.board.push_back(block(Armor,1,x,y));
        const auto count=r.board.size();const auto rng=r.rng;const int energy=r.battleEnergy;
        assert(r.drop(false,0,3.f,3.5f)&&r.board.size()==count-1);
        assert(r.board.back().family==Sword&&r.board.back().level==3&&!r.boardResolved());
        assert(std::count_if(r.board.begin(),r.board.end(),[](const Block& b){return b.family==Armor;})==16);
        assert(r.shape.width==5&&r.shape.height==4&&r.battleEnergy==energy&&r.rng==rng);
        assert(!r.canSpin());
        Run copy;assert(copy.decode(r.encode())&&copy.board.size()==r.board.size()&&!copy.boardResolved());
        std::cout<<"PASS crowded growing merge succeeds, retains all other cards and capacity, waits for rearrangement, saves overlap\n";
        MergeBoard::ResetGearShapes();
    }
    {
        Run r;r.choosing=false;r.spinPending=true;
        Run copy;assert(copy.decode(r.encode())&&copy.spinPending&&copy.encode()==r.encode());
        Run invalid=r;invalid.choosing=true;assert(!copy.decode(invalid.encode()));
        invalid=r;invalid.lost=true;assert(!copy.decode(invalid.encode()));
        Stats st;assert(r.passTurn(st)&&!r.spinPending&&r.attacking&&r.passing);
        assert(copy.decode(r.encode())&&!copy.spinPending);
        std::string old=r.encode();for(int n=0;n<3;++n)old.erase(old.find_last_of(' '));old.replace(4,2,"21");
        assert(copy.decode(old)&&!copy.spinPending);
        std::cout<<"PASS paid spin turn persistence, pass commit, invalid flags and v21 migration\n";
    }
    {
        Run r;r.choosing=false;r.enemyHp=r.enemyMax=100000;r.board={block(Sword,1,0,0)};
        Stats st;assert(r.attack(st));assert(r.step());
        // The shot is committed; only a physical-contact budget remains. It
        // must survive a save without allowing another shot/counter to run.
        r.contactShot=0;r.contactDamage=15;r.contactGuard=3;
        Run resumed;assert(resumed.decode(r.encode())&&resumed.encode()==r.encode());
        const auto saved=resumed.encode();assert(!resumed.step()&&!resumed.shouldCounterattack());assert(resumed.encode()==saved);
        Run invalid=r;invalid.contactShot=1;assert(!resumed.decode(invalid.encode()));
        invalid=r;invalid.contactDamage=-1;assert(!resumed.decode(invalid.encode()));
        invalid=r;invalid.counterResolved=true;assert(!resumed.decode(invalid.encode()));
        r.clearContacts();std::string legacy=r.encode();
        for(int i=0;i<6;++i)legacy.erase(legacy.find_last_of(' '));
        legacy.replace(4,2,"20");assert(resumed.decode(legacy)&&resumed.contactShot==-1&&resumed.contactDamage==0&&resumed.contactGuard==0);
    }
    std::cout<<"PASS partial contact budget persistence, single model commit, invalid saves and v20 migration\n";
    for(int mask=0;mask<4;++mask){
        Run r;r.choosing=false;r.enemyHp=r.enemyMax=1000000;
        r.shape.width=Width;r.shape.height=Height;for(int y=0;y<Height;++y)r.shape.rows[y]=(1<<Width)-1;
        r.board={block(Sword,1,0,0),block(Gloves,1,4,0),block(Gloves,1,8,0)};
        Stats st;st.partyAttack[0]=(mask&1)?23:0;st.partyAttack[1]=(mask&2)?31:0;
        assert(r.attack(st));assert(r.shots.size()==1+!!(mask&1)+!!(mask&2));
        for(int n=0;n<(int)r.shots.size();++n){Run restored;assert(restored.decode(r.encode()));assert(restored.encode()==r.encode());assert(r.step());}
        assert(r.damageDone>=st.partyAttack[0]+st.partyAttack[1]);
    }
    std::cout<<"PASS unlocked party attacks, passive glove ordering and every in-flight shot save roundtrip\n";
    {
        Run r;assert(r.battleEnergy==5);
        for(int n=4;n>=0;--n){assert(r.spendBattleEnergy()&&r.battleEnergy==n);Run copy;assert(copy.decode(r.encode())&&copy.battleEnergy==n);}
        assert(!r.spendBattleEnergy()&&r.battleEnergy==0);
        assert(r.finishSupplies()&&r.lost&&r.lives>0);
        Run exhausted;assert(exhausted.decode(r.encode())&&exhausted.lost&&exhausted.battleEnergy==0);
        r.lost=false;r.attacking=true;assert(!r.finishSupplies()&&!r.lost);
        r.attacking=false;
        r.refillBattleEnergy();assert(r.battleEnergy==5);
        std::string v15=r.encode();for(int n=0;n<11;++n)v15.erase(v15.find_last_of(' '));v15.replace(4,2,"15");Run prior;assert(prior.decode(v15)&&prior.battleEnergy==5);
        assert(!r.finishSupplies()&&!r.lost);
        std::string old=v15;old.erase(old.find_last_of(' '));old.replace(4,2,"14");
        Run migrated;assert(migrated.decode(old)&&migrated.battleEnergy==5);
        Run invalid=r;invalid.battleEnergy=6;assert(!migrated.decode(invalid.encode()));
        std::cout<<"PASS five local battle energy spend empty guard refill save and v14 migration\n";
    }

    {
        int counts[7]={};for(unsigned roll=0;roll<MergeOwnedGear::RollScale;++roll)++counts[MergeOwnedGear::starForRoll(roll)];
        assert(counts[0]==944444);
        for(int cap=1;cap<=6;++cap)for(unsigned roll=0;roll<MergeOwnedGear::RollScale;++roll)assert(MergeOwnedGear::cappedStarForRoll(roll,cap)<=cap);for(int star=1;star<=6;++star)assert(counts[star]==MergeOwnedGear::Rate[star-1]);
        Run r;r.choosing=false;Block b=block(Sword,3,0,0);b.ownedId=123456;b.ownedPower=500;b.ownedDetail=12;b.ownedW=1;b.ownedH=2;
        r.board={b};Run restored;assert(restored.decode(r.encode())&&restored.encode()==r.encode());
        Stats st;st.weapon=20;Effects effects;
        assert(r.evaluate(b,st,effects).damage>0);
        r.enemyHp=r.enemyMax=1000000;assert(r.attack(st));
        assert(restored.decode(r.encode())&&restored.shots[0].block.ownedId==b.ownedId&&restored.encode()==r.encode());
        r.attacking=false;r.shots.clear();r.nextShot=0;
        r.board.push_back(block(Sword,3,2,0));Block merged;
        assert(r.mergedPreview(1,b,0,merged)&&merged.ownedId==b.ownedId&&merged.level==4);
        std::cout<<"PASS owned gear exact grade rates, source identity, footprint, merge and attack save roundtrip\n";
    }
    for(int stage=0;stage<25;++stage)for(int upgrade=0;upgrade<=4;++upgrade){
        const Shape shape=BattleShape(stage,upgrade);assert(shape.valid());int cells=0;
        for(int y=0;y<Height;++y)for(int x=0;x<Width;++x)cells+=shape.contains(x,y);
        assert(cells==20+4*upgrade&&shape.width==5+upgrade&&shape.height==4);
    }
    {
        Run old;old.shape.width=9;old.shape.height=4;
        for(int y=0;y<Height;++y)old.shape.rows[y]=y<4?511:0;
        for(int y=0;y<4;++y)for(int x=0;x<9;++x)old.board.push_back(block(Sword,1,x,y));
        assert(old.setBattleShape(19)&&old.board.size()==20&&old.tray.size()==16);
        Run restored;assert(restored.decode(old.encode())&&restored.encode()==old.encode());
        for(int upgrade=1;upgrade<=4;++upgrade){assert(old.setBattleShape(0,upgrade));assert(old.shape.width==5+upgrade);}
        assert(old.board.size()+old.tray.size()==36);
    }
    {
        Run legacy;legacy.choosing=false;legacy.shape.width=4;legacy.shape.height=5;
        for(int y=0;y<Height;++y)legacy.shape.rows[y]=y<5?15:0;
        for(int x=0;x<4;++x){Block item=block(Sword,3,x,0);item.ownedId=700+x;item.ownedPower=900+x;item.ownedDetail=12;item.ownedGrade=3;item.ownedW=1;item.ownedH=5;legacy.board.push_back(item);}
        assert(legacy.setShape(BattleShape(4,1))&&legacy.shape.width==6&&legacy.shape.height==4&&legacy.board.size()==4);
        for(int i=0;i<4;++i)assert(legacy.fits(legacy.board[i],i)&&legacy.board[i].ownedId==700+i&&legacy.board[i].ownedPower==900+i&&legacy.board[i].rot);
        Run saved;assert(saved.decode(legacy.encode())&&saved.encode()==legacy.encode());
        legacy.board.push_back(legacy.board[0]);const auto before=legacy.encode();
        assert(!legacy.boardResolved()&&legacy.setShape(legacy.shape)&&legacy.encode()==before&&!legacy.boardResolved());
        std::cout<<"PASS legacy 4x5 to 5x4 keeps every owned item; no-op shape refresh preserves overlaps\n";
    }
    {
        Run legacy;legacy.shape.width=8;legacy.shape.height=6;
        for(auto& row:legacy.shape.rows)row=255;
        for(int y=0;y<6;++y)for(int x=0;x<8;++x){
            Block b=block(Armor,1,x,y);b.ownedId=1000+y*8+x;b.ownedW=b.ownedH=1;b.ownedDetail=0;b.ownedGrade=0;b.ownedPower=100;
            legacy.board.push_back(b);
        }
        assert(legacy.setBattleShape(18)&&legacy.shape.height==4&&legacy.board.size()==20&&legacy.tray.size()==28);
        bool seen[48]={};for(const auto* list:{&legacy.board,&legacy.tray})for(const Block& b:*list){
            assert(b.ownedId>=1000&&b.ownedId<1048&&!seen[b.ownedId-1000]);seen[b.ownedId-1000]=true;
        }
        Run restored;assert(restored.decode(legacy.encode())&&restored.encode()==legacy.encode());
        assert(restored.tray.size()==28&&!restored.canSpin());
        Run queued;queued.choosing=false;queued.shape=BattleShape(0);queued.board={block(Armor,2,0,0)};
        queued.tray={block(Sword,1),block(Sword,1),block(Sword,1),block(Armor,2)};
        Run merged;bool fromTray=false;int source=-1,target=-1;
        assert(!queued.automaticMergePlan(merged,fromTray,source,target));
        assert(queued.discard(true,0)&&queued.automaticMergePlan(merged,fromTray,source,target)&&fromTray&&source==2);
        std::cout<<"PASS four fixed rows, 20-36 account slots, castle independence and lossless48-item legacy migration\n";
    }
    //---- 장비 칸 모양은 게임이 그림에서 재서 넣는다. 여기는 그림이 없으니 옛
    //표(★1 1×1 · ★2 2×1 · ★3 3×1 · ★4 2×2 · ★5 5×1 · ★6 3×2)를 손으로 넣어
    //합성·배치 규칙이 큰 블록에서도 서는지 본다.
    {static const int w[]={0,1,2,3,2,5,3},h[]={0,1,1,1,2,1,2};
     for(int g=0;g<GearCount;++g)for(int lv=1;lv<=MaxLevel;++lv)MergeBoard::SetGearShape(g,lv,w[lv],h[lv]);}
    const Roster roster=fullRoster();
    {
        Run full;full.roster=&roster;full.choosing=false;full.shape=BattleShape(0);
        full.families[0]=0;full.families[1]=Sword;full.families[2]=Armor;
        for(int y=0;y<full.shape.height;++y)for(int x=0;x<full.shape.width;++x)
            if(full.shape.contains(x,y))full.board.push_back(block(Armor,1,x,y));
        assert(full.freeCells()==0&&full.canSpin()&&full.spin()&&full.tray.size()==3);
        const auto pending=full.encode();assert(!full.spin()&&full.encode()==pending);
        // Overflow/discard fixture uses expendable armor; weapon safety is separate.
        for(auto& b:full.tray)b.family=Armor;
        assert(full.discard(true,0)&&full.tray.size()==2&&!full.canSpin());
        assert(!full.discard(true,99));
        while(!full.tray.empty())assert(full.discard(true,0));
        assert(full.canSpin()&&full.freeCells()==0);
        full.board.push_back(full.board[0]);assert(!full.canSpin());full.board.pop_back();
        assert(full.discard(false,0)&&full.freeCells()==1&&full.canSpin());
        Run restored;restored.roster=&roster;assert(restored.decode(full.encode()));assert(restored.board.size()==19);
    }
    Stats st;
    {
        // All six costume families can start, spin, merge and survive a save roundtrip.
        assert(FamilyCount-Roles==6);
        for(int family=Sword;family<FamilyCount;++family) {
            Run r;r.roster=&roster;r.selected=family;
            assert(r.start({family,Sword,0,1},nullptr,true));
            assert(r.board[0].family==family);
            for(int i=0;i<3;++i) {
                const Block& b=r.board[i];
                assert(b.family==r.families[i]);
                if(b.family<Roles)assert(MergeTrees::Role(b.crew)==b.family);
            }
            Run restored;restored.roster=&roster;
            assert(restored.decode(r.encode())&&restored.encode()==r.encode());
            assert(r.spin()&&r.tray.size()==3);
            Run merged;merged.choosing=false;merged.families[0]=family;
            merged.board={block(family,1,0,0),block(family,1,2,0)};
            assert(merged.place(false,0,2,0)&&merged.board.size()==1&&merged.board[0].level==2);
            merged.enemyHp=merged.enemyMax=100000;
            assert(merged.attack(st));finish(merged);
            assert(MergeTrees::GearDetail(family,0,6)==(family==Sword?30:5));
        }
        Run old;old.choosing=false;old.families[0]=Boots;
        old.board={block(Boots,1,0,0)};
        std::string legacy=legacySnapshotV13(old);Run v13;assert(v13.decode(legacy));
        legacy.replace(4,2,"7");for(int i=0;i<10;++i)legacy.erase(legacy.find_last_of(' ')); // v8-v12 suffix fields
        Run upgraded;assert(upgraded.decode(legacy)&&upgraded.board[0].family==Boots);
        std::cout<<"PASS six costume equipment families, opening identities and v7 migration\n";
    }
    if(argc>1)return 0;
    {
        // 동료는 1×2 다: 꽉 찬 판에서도 둘을 합치면 두 칸이 빈다. 장비 칸은 위의 표대로 큰다.
        Run r;r.roster=&roster;r.choosing=false;r.families[0]=0;r.families[1]=Armor;
        r.board.push_back(block(0,1,0,0,3));r.board.push_back(block(0,1,1,0,7));   // (0,0)-(0,1), (1,0)-(1,1)
        for(int y=0;y<r.shape.height;++y)for(int x=0;x<r.shape.width;++x)
            if(x>1||y>1)r.board.push_back(block(Armor,1,x,y));
        assert(r.freeCells()==0&&r.drop(false,0,2.03f,.5f));
        assert(r.freeCells()==2&&r.board[r.at(1,0)].level==2&&MergeTrees::Star(r.board[r.at(1,0)].crew)==2);
        //못 합치는 자리(갑옷 위)에 떨어뜨리면 겹쳐 놓인다 - 판은 풀기 전까지 미해결이다. 자동 배치는 겹치지 않는다.
        {Run o=r;assert(o.drop(false,o.at(1,0),3.5f,.5f)&&!o.boardResolved()&&o.lastFail==std::string("family"));}
        // 장비 ★1 + ★1 → ★2 는 2칸. 꽉 찬 판이어도 재료 둘이 비켜 준 두 칸에 들어간다(mergedPreview 가 판 전체를 훑는다)
        Run g;g.choosing=false;g.families[0]=Sword;
        for(int y=0;y<g.shape.height;++y)for(int x=0;x<g.shape.width;++x)g.board.push_back(block(Sword,1,x,y));
        assert(g.drop(false,0,1.5f,.5f)&&g.freeCells()==0&&g.board[g.at(0,0)].level==2&&g.at(1,0)==g.at(0,0)&&Wide(g.board[g.at(0,0)])==2);
        // ★2 + ★2 → ★3 은 3칸. 재료 둘이 비킨 네 칸(한 줄)에 3×1 이 서고 한 칸이 남는다
        g.board[g.at(0,0)].level=2;g.board.erase(g.board.begin()+g.at(2,0));g.board.erase(g.board.begin()+g.at(3,0));
        g.board.push_back(block(Sword,2,2,0));   // (0,0)-(1,0) ★2, (2,0)-(3,0) ★2, 나머지 꽉 참
        assert(g.freeCells()==0&&g.drop(false,g.at(2,0),.5f,.5f)&&g.freeCells()==1&&g.board[g.at(0,0)].level==3&&Wide(g.board[g.at(0,0)])==3);
        Run reward;reward.choosing=false;reward.board={block(Sword,1,0,0)};reward.tray={block(Sword,1)};
        assert(reward.autoPlace(0)&&reward.board.size()==2&&reward.board[0].level==1&&reward.board[1].level==1);
        for(int lv=1;lv<=MaxLevel;++lv)assert(Wide(0,lv)==1&&Tall(0,lv)==2&&Wide(Sword,lv)*Tall(Sword,lv)==lv);
        bool pair=false,triple=false;
        for(unsigned seed=1;seed<1000;++seed){
            Run s;s.choosing=false;s.families[0]=Sword;s.families[1]=Armor;s.families[2]=Boots;s.rng=seed;
            //spin 은 칸마다 "장비냐 동료냐"(random(100) < BOARD_GEAR_PCT) 를 먼저 굴리고, 장비면 여섯 부위
            //전부(Sword..Pants) 에서 고른다. 여기는 역할이 없으니 늘 장비다 - 난수를 같은 순서로 되감는다.
            Run expected=s;int reels[3];for(int i=0;i<3;++i){expected.random(100);reels[i]=Sword+(int)expected.random(GearCount);}
            assert(s.spin());
            assert(s.tray.size()==3);
            for(int i=0;i<3;++i)assert(s.tray[i].family==reels[i]&&s.tray[i].level==1);
            const bool all=reels[0]==reels[1]&&reels[1]==reels[2];
            triple|=all;pair|=!all&&(reels[0]==reels[1]||reels[1]==reels[2]||reels[0]==reels[2]);
            while(!s.tray.empty())assert(s.autoPlace(0));
            assert(s.board.size()==3&&s.freeCells()==33);
            for(int i=0;i<3;++i)assert(s.board[i].level==1&&s.board[i].family==reels[i]);
        }
        assert(pair&&triple);
    }
    {
        // 64명이 역할 × ★ 사다리를 이룬다. 포격만 ★6 이 없다.
        int total=0;
        for(int r=0;r<Roles;++r)for(int s=1;s<=6;++s)total+=roster.count[r][s];
        assert(total==64);
        assert(MergeTrees::MaxStar(1)==5&&MergeTrees::MaxStar(0)==6&&MergeTrees::MaxStar(2)==6&&MergeTrees::MaxStar(3)==6);
        assert(MergeTrees::CountAt(0,4)==5&&MergeTrees::CountAt(3,3)==3&&roster.count[1][6]==0);
        assert(MergeTrees::Role(42)==0&&MergeTrees::Star(42)==4&&MergeTrees::Star(63)==6&&MergeTrees::Role(57)==1);
        assert(MergeTrees::GearDetail(Sword,20,3)==32&&MergeTrees::GearDetail(Sword,30,6)==34);
        assert(MergeTrees::GearDetail(Armor,2,6)==7&&MergeTrees::GearDetail(Boots,3,6)==7);
        // 고유 동료: 역할마다 두 히어로가 나눠 갖고, 히어로가 가진 역할은 ★1 부터 끊김 없이 올라간다.
        int per[3]={};for(int c=0;c<64;++c){const int h=MergeTrees::OwnerHero(c);assert(h>=0&&h<3);++per[h];}
        assert(per[0]==18&&per[1]==23&&per[2]==23&&MergeTrees::OwnerHero(64)==-1);
        for(int h=0;h<3;++h)for(int r=0;r<Roles;++r){
            const int top=MergeTrees::MaxStar(r);int last=0;
            for(int sr=1;sr<=6;++sr)if(MergeTrees::OwnedCrewAt(h,r,sr,0)>=0){assert(sr==last+1);last=sr;}
            assert(last==0||last>=top-1);   // 역할을 가졌으면 ★1 이 있고 꼭대기 바로 아래까지 닿는다
            if(last)assert(MergeTrees::OwnedCrewAt(h,r,1,0)>=0);
        }
        assert(MergeTrees::OwnerHero(63)==0&&MergeTrees::OwnerHero(57)==1&&MergeTrees::OwnerHero(61)==0&&MergeTrees::OwnerHero(62)==1);
        assert(MergeTrees::OwnedCrewAt(1,1,1,0)==4&&MergeTrees::OwnedCrewAt(-1,0,1,0)==MergeTrees::CrewAt(0,1,0));
        // 특성: 히어로마다 준비(표식·고무)·타격(강타·연타)·교환(빙결·지속)이 섞인다. 한쪽으로 몰린 히어로가 없다.
        int kind[3][3]={};
        for(int c=0;c<64;++c){const int t=MergeTrees::Trait(c);assert(t>=0&&t<6);++kind[MergeTrees::OwnerHero(c)][t/2];}
        // Visual identity takes precedence over forcing four crowd-control users per hero.
        for(int h=0;h<3;++h)for(int k=0;k<3;++k)assert(kind[h][k]>0);
        assert(MergeTrees::Trait(0)==Volley&&MergeTrees::Trait(63)==Inspire&&MergeTrees::Trait(61)==Strike&&MergeTrees::Trait(54)==Burn);
        // 연타는 적이 하나인 이 전투에서 탄 수가 배수가 된다: ★3 까지 강타 아래, ★4 같고, ★5 부터 위.
        assert(MergeBoard::VolleyPct(1)<MergeBoard::StrikePct(1)&&MergeBoard::VolleyPct(4)==MergeBoard::StrikePct(4)&&MergeBoard::VolleyPct(5)>MergeBoard::StrikePct(5));
        {
            Run v;v.roster=&roster;v.choosing=false;Stats vs;
            // Ordinary crews keep trait damage; hero callers carry a complete tier budget.
            vs.crew[5].power=100;vs.crew[5].trait=Volley;vs.crew[6].power=100;vs.crew[6].trait=Strike;
            Effects e;Block a=block(3,1,0,0,5),b=block(3,1,1,0,6);
            assert(v.evaluate(a,vs,e).damage==CrewSkillTurns::scale(5,100)&&v.evaluate(b,vs,e).damage==CrewSkillTurns::scale(6,130));
            a.level=b.level=5;e=Effects();assert(v.evaluate(a,vs,e).damage==CrewSkillTurns::scale(5,506*250/100)&&v.evaluate(b,vs,e).damage==CrewSkillTurns::scale(6,506*225/100));
        }
    }
    {
        // 합성: 같은 역할·같은 ★ 이면 동료가 달라도 합쳐지고, 결과는 그 역할의 ★+1 중 하나.
        Run r;r.roster=&roster;r.choosing=false;r.families[0]=0;r.families[1]=1;r.families[2]=Sword;
        int a=MergeTrees::CrewAt(0,1,0),b=MergeTrees::CrewAt(0,1,1);assert(a>=0&&b>=0&&a!=b);
        r.board={block(0,1,0,0,a),block(0,1,5,4,b)};
        assert(r.place(false,0,5,4));assert(r.board.size()==1&&r.board[0].level==2);
        assert(MergeTrees::Role(r.board[0].crew)==0&&MergeTrees::Star(r.board[0].crew)==2);
        // 다른 역할끼리는 안 된다
        r.board.push_back(block(1,2,0,0));
        auto before=r.encode();assert(!r.place(false,1,5,4,false));assert(r.encode()==before);   //빈 자리에만 놓으라면 거부
        {Run o=r;assert(o.place(false,1,5,4)&&!o.boardResolved()&&o.board.size()==2);}           //손으로는 겹쳐 놓인다
        // ★ 사다리를 끝까지: 지휘는 ★6 국왕(63)까지, 포격은 ★5 에서 멈춘다
        for(int lv=2;lv<6;++lv) {
            Run s;s.roster=&roster;s.choosing=false;s.families[0]=0;s.families[1]=1;s.families[2]=Sword;
            s.board={block(0,lv,0,0),block(0,lv,3,0)};
            assert(s.mergeable(s.board[0],s.board[1]));assert(s.place(false,0,3,0));
            assert(s.board.size()==1&&s.board[0].level==lv+1&&MergeTrees::Star(s.board[0].crew)==lv+1);
        }
        Run king;king.roster=&roster;king.choosing=false;king.families[0]=0;
        king.board={block(0,6,0,0),block(0,6,3,0)};assert(!king.mergeable(king.board[0],king.board[1]));
        Run art;art.roster=&roster;art.choosing=false;art.families[0]=1;
        art.board={block(1,5,0,0),block(1,5,3,0)};
        before=art.encode();assert(!art.mergeable(art.board[0],art.board[1])&&!art.place(false,0,3,0,false)&&art.encode()==before);
        // 장비는 로스터 없이도 6단까지
        Run gear;gear.choosing=false;gear.families[0]=Sword;
        gear.board={block(Sword,5,0,0),block(Sword,5,0,1)};   // 5×1 둘은 두 줄에 선다
        assert(gear.place(false,0,0,1)&&gear.board[0].level==6&&gear.board[0].crew==-1&&Wide(gear.board[0])==3&&Tall(gear.board[0])==2);
    }
    {
        // 시작·스핀: 역할 블록은 늘 동료를 들고 나온다. ★1 이 없는 역할은 시작할 수 없다.
        Run r;r.roster=&roster;r.rng=12345;
        assert(r.start({0,1,2,3,Sword,Armor,Boots}));
        assert(!r.choosing&&r.board.size()==3&&r.tray.empty());
        for(unsigned seed=1;seed<=5000;++seed){
            Run opening;opening.roster=&roster;opening.rng=seed;
            assert(opening.start({0,1,2,3,Sword,Armor,Boots,Helm,Gloves,Pants}));
            assert(std::any_of(opening.board.begin(),opening.board.end(),[](const Block& b){return b.family==Sword;}));
        }
        Run noWeapon;noWeapon.roster=&roster;assert(!noWeapon.start({0,1,Armor}));
        for(const Block& b:r.board)assert(b.level==1&&(b.family>=Roles||(b.crew>=0&&MergeTrees::Star(b.crew)==1&&MergeTrees::Role(b.crew)==b.family)));
        Roster thin;thin.add(0,2,24);
        Run no;no.roster=&thin;assert(!no.start({0,Sword,Armor}));
        for(int i=0;i<10;++i) {assert(r.spin());assert(!r.spin());
            assert(r.tray.size()==3);
            for(const Block& b:r.tray) {assert(b.level==1);assert(b.family>=Roles||(b.crew>=0&&MergeTrees::Star(b.crew)==b.level));}
            r.tray.clear();}
        assert(r.spins==0&&!r.spin());
        assert(r.lives==r.maxLives);
    }
    {
        // 피해: 동료 = power × 2^(★-1), 장비 = 칸이 느는 단 ×3. 표식 → 고무 → 검 의 타순 효과는 BoardModel 과 같다.
        // 단 차례의 방향이 다르다 - Run 은 오른쪽 열이 전열(ordered: x 큰 쪽 먼저), BoardModel 은 행 우선(x 작은 쪽 먼저).
        // 그래서 같은 줄을 Run 에는 거울로 놓는다.
        Stats d;d.weapon=50;
        d.crew[3].power=100;d.crew[3].trait=Expose;   // 지휘 ★1 원로 촌장
        d.crew[2].power=100;d.crew[2].trait=Inspire;  // 지원 ★1 약초 할머니
        Run r;r.roster=&roster;r.choosing=false;r.enemyHp=r.enemyMax=100000;r.families[0]=0;r.families[1]=2;r.families[2]=Sword;
        r.board={block(0,1,2,0,3),block(2,2,1,0,2),block(Sword,3,0,0)};   // 표식(x=2) → 고무(x=1) → 검(x=0)
        assert(r.preview(d)==75+115+1152);   // 검 Lv3 = 50×300%(HeroGearPct)×9(장비 ×3) ×1.2 ×2
        MergeBoard::Lineage lineages[3]={{LINEAGE_CREW,0,TRAIT_EXPOSE,100,0},{LINEAGE_CREW,2,TRAIT_INSPIRE,100,0},{LINEAGE_SWORD,-1,TRAIT_NONE,50*Run::HeroGearPct/100,0}};   // BoardModel 은 히어로 배율을 모르니 기준값에 미리 곱한다
        MergeBoard::Board source;MergeBoard::Reset(source,lineages,5);
        MergeBoard::Place(source,0,1,0,0);MergeBoard::Place(source,1,2,1,0);MergeBoard::Place(source,2,3,2,0);
        MergeBoard::AttackPlan plan;MergeBoard::PlanAttack(source,plan);
        assert(plan.damage==100+180+1440&&r.preview(d)<plan.damage);
        long long empowered=r.preview(d);assert(r.attack(d));finish(r);
        assert(r.damageDone==empowered&&r.board.size()==3&&r.lives==4&&r.spins==10); // 판은 남고, 적 턴에 목숨 하나
        Run reversed;reversed.roster=&roster;reversed.choosing=false;reversed.families[0]=0;reversed.families[1]=2;reversed.families[2]=Sword;
        reversed.board={block(Sword,3,3,0),block(2,2,2,0,2),block(0,1,0,0,3)};   // 검이 먼저 나가면 버프를 못 받는다
        assert(reversed.preview(d)<empowered);
    }
    {
        // 갑옷·빙결·목걸이. 소환은 ★5 부터.
        Run r;r.roster=&roster;r.choosing=false;r.enemyHp=r.enemyMax=100000;r.wave=9;r.lives=5;
        r.board={block(Armor,4,0,0),block(Sword,1,3,0)};
        assert(r.attack(st));finish(r);assert(r.lives==5);           // Lv4 갑옷: 적 턴 삭제
        r.board={block(Sword,1,0,0)};assert(r.attack(st));finish(r);assert(r.lives==3);   // 보스 2
        r.board={block(Armor,2,0,0)};assert(r.attack(st));finish(r);assert(r.lives==3);   // 절반 1 → 보호 1
        Stats summ=st;summ.crew[57].summon=true;    // 기함 함포선장 ★5
        Run s;s.roster=&roster;s.choosing=false;s.enemyHp=s.enemyMax=100000;s.families[0]=1;
        s.board={block(1,5,0,0,57)};assert(s.attack(summ));finish(s);assert(s.summons.size()==1&&s.summons[0].summonTurns==3);
        Run n;n.roster=&roster;n.choosing=false;n.enemyHp=1;n.enemyMax=330;n.families[0]=Sword;n.families[1]=Boots;
        n.board={block(Sword,1,0,0),block(Boots,2,2,0),block(Boots,5,0,1)};   // 목걸이 Lv5 는 5×1
        assert(n.attack(st));while(n.step()){}int hearts=n.finish();
        assert(hearts==0&&n.spins==SpinLimit&&n.wave==1&&n.reward==10&&n.board.size()==3);
    }
    {
        // 저장: v6 만 읽는다. 동료 번호까지 왕복한다. 공격 중에도.
        Run r;r.roster=&roster;r.choosing=false;r.families[0]=0;r.families[1]=Sword;r.families[2]=Boots;
        r.board={block(0,MaxLevel,0,0,63),block(Sword,2,4,3)};r.tray={block(Boots,3)};
        Run copy;copy.roster=&roster;assert(copy.decode(r.encode()));assert(copy.encode()==r.encode()&&copy.board[0].crew==63);
        auto original=copy.encode();
        assert(!copy.decode("MR3 5 1 0"));assert(!copy.decode("MR3 1 junk"));assert(copy.encode()==original);
        //겹친 판도 저장된다 - 다만 풀기 전엔 돌리기·공격이 안 된다.
        Run overlap=r;overlap.board.push_back(block(0,1,0,0,3));assert(copy.decode(overlap.encode())&&!copy.boardResolved()&&!copy.canSpin());
        {
            //겹쳐 놓기: 다른 종류 위에 놓으면 포개진다. 옮겨 풀면 단추가 돌아온다. 톡 치면 돌아간다.
            Run o;o.roster=&roster;o.choosing=false;o.families[0]=0;o.families[1]=Sword;o.families[2]=Armor;o.enemyHp=o.enemyMax=100;
            o.board={block(Sword,2,0,0),block(0,1,3,0,3)};assert(o.boardResolved()&&Wide(o.board[0])==2&&Tall(o.board[0])==1);
            assert(o.place(false,1,0,0)&&o.board.size()==2&&!o.boardResolved()&&o.lastFail==std::string("family"));
            Stats os;assert(!o.canSpin());   //겹친 채로는 돌리기가 안 된다(공격·대포 단추는 화면이 막는다)
            assert(o.place(false,1,3,0)&&o.boardResolved()&&o.attack(os));
            Run t=o;t.attacking=false;t.shots.clear();
            //돌리거나 옮긴 것은 맨 뒤(맨 위)로 간다 - 번호가 아니라 종류로 찾는다.
            const auto idx=[](const Run& r,int family){for(int i=0;i<(int)r.board.size();++i)if(r.board[i].family==family)return i;return -1;};
            assert(t.rotate(idx(t,Sword))&&idx(t,Sword)==(int)t.board.size()-1);
            {const Block& sw=t.board[idx(t,Sword)];assert(sw.rot&&Wide(sw)==1&&Tall(sw)==2&&t.boardResolved());}
            assert(t.rotate(idx(t,Sword))&&!t.board[idx(t,Sword)].rot);
            assert(t.rotate(idx(t,0))&&t.board[idx(t,0)].rot&&Wide(t.board[idx(t,0)])==2);   //동료(1×2)도 눕는다
            {Run sq=t;sq.board.push_back(block(Armor,1,2,2));assert(!sq.rotate((int)sq.board.size()-1));}   //한 칸짜리는 돌릴 것이 없다
            t.board[idx(t,Sword)].x=t.shape.width-2;assert(t.rotate(idx(t,Sword))&&t.board[idx(t,Sword)].rot&&t.fits(t.board[idx(t,Sword)],idx(t,Sword),-1,true));   //오른끝에서도 판 안에 남는다
            assert(t.rotate(idx(t,Sword))&&!t.board[idx(t,Sword)].rot&&t.board[idx(t,Sword)].x<=t.shape.width-2);
            //겹쳐 놓은 것이 맨 위다: 뒤 번호가 위에 그려지고, 그 칸을 집으면(at) 위의 것이 잡힌다.
            {Run top=o;top.attacking=false;top.shots.clear();assert(top.place(false,idx(top,0),0,0)&&idx(top,0)==(int)top.board.size()-1&&top.at(0,0)==idx(top,0));}
            Run full=o;full.attacking=false;full.shots.clear();for(int y=0;y<full.shape.height;++y)for(int x=0;x<full.shape.width;++x)if(full.shape.contains(x,y)&&full.at(x,y)<0)full.board.push_back(block(Armor,1,x,y));
            assert(full.boardResolved()&&full.freeCells()==0);
            full.tray={block(0,1,-1,-1,7)};assert(!full.autoPlace(0)&&full.tray.size()==1);   //자동 배치는 겹치지 않는다
            assert(full.drop(true,0,.5f,.5f)&&full.tray.empty()&&!full.boardResolved());        //손으로는 겹쳐 놓인다
        }
        overlap=r;overlap.board[0].level=99;assert(!copy.decode(overlap.encode()));
        overlap=r;overlap.board[0].crew=-1;assert(!copy.decode(overlap.encode()));     // 역할 블록은 동료가 있어야
        overlap=r;overlap.board[1].crew=3;assert(!copy.decode(overlap.encode()));      // 장비 블록은 없어야
        assert(!copy.decode(r.encode()+" garbage"));
        Run a;a.roster=&roster;a.choosing=false;a.enemyHp=a.enemyMax=100000;a.drafted=true;a.families[0]=0;a.families[1]=Armor;a.families[2]=Boots;
        a.board={block(0,3,0,0),block(Armor,2,3,0),block(Boots,2,0,2)};   // 동료는 1×2(0,0)-(0,1), 장비 Lv2 는 2×1 — 겹치지 않게
        assert(a.attack(st));
        while(a.step()) {Run resumed;resumed.roster=&roster;assert(resumed.decode(a.encode()));assert(resumed.encode()==a.encode());a=resumed;}
        assert(a.finish()==2&&a.board.size()==3&&a.lives==5);
    }
    {
        // 무작위 배치 5000회: 기하 보존, 실패는 원자적, 저장 왕복.
        Run r;r.roster=&roster;r.choosing=false;r.families[0]=0;r.families[1]=3;r.families[2]=Sword;
        for(int n=0;n<5000;++n) {
            if(r.tray.empty()) {r.spins=10;r.spin();}
            int x=r.random(8)-1,y=r.random(8)-1;auto old=r.encode();
            bool ok=r.place(true,0,x,y,false);if(!ok)assert(r.encode()==old);   //빈 자리에만(겹침 없이) - 기하 보존을 본다
            for(int i=0;i<(int)r.board.size();++i) {assert(r.fits(r.board[i],i));assert(Run::crewOk(r.board[i]));
                if(r.board[i].family<Roles)assert(MergeTrees::Star(r.board[i].crew)==r.board[i].level&&MergeTrees::Role(r.board[i].crew)==r.board[i].family);}
            Run restored;restored.roster=&roster;assert(restored.decode(r.encode()));
            if(n%20==0) {r.board.clear();r.tray.clear();}
        }
    }
    {
        Run r;r.roster=&roster;r.choosing=false;
        Run::PendingCard gold;gold.type=42;gold.count=123456;r.earnedRewards.push_back(gold);
        Run::PendingCard fragment;fragment.fragmentHero=1;fragment.count=5;r.earnedRewards.push_back(fragment);
        Run loaded;loaded.roster=&roster;assert(loaded.decode(r.encode()));
        assert(loaded.earnedRewards.size()==2&&loaded.earnedRewards[0].count==123456&&loaded.earnedRewards[1].fragmentHero==1);
        assert(loaded.encode()==r.encode());
        assert(!loaded.decode(r.encode()+" garbage"));
        r.earnedRewards[0].count=-1;assert(!loaded.decode(r.encode()));
        for(int stage=0;stage<19;++stage)for(int wave=0;wave<15;++wave)for(int roll=0;roll<100;++roll){
            const int star=EncounterLoot::rewardStar(stage,wave,roll);
            assert(star>=1+EncounterLoot::skin(wave)&&star<=4);
            if(EncounterLoot::skin(wave)==0)assert(EncounterLoot::cards(wave)==1&&star==EncounterLoot::star(stage,roll));
        }
        std::cout<<"PASS reward ledger exact totals/fragments, invalid totals rejected; all 28500 chest rarity rolls and small chest single-item limits\n";
    }
    std::cout<<"PASS merge roulette v6: role ladders to star 6 (artillery stops at 5), random next-star crew, geometry, reel budget, row order damage, armor/chill/neck, summons from star 5, board persists, v6 save roundtrip, 5000 random operations\n";
}
