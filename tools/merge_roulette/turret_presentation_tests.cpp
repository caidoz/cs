#include "../../Classes/TurretAttackPresentation.h"
#include "../../Classes/MergeCombatPresentation.h"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    using namespace TurretAttack;
    assert(kind(0)==Stone && kind(2)==Shell && kind(3)==Mortar && kind(5)==Mortar && kind(6)==Missiles && kind(9)==Rapid && kind(18)==Composite);
    assert(UpgradeVisual(-1).motes==0&&UpgradeVisual(99).level==5);
    for(int lv=0;lv<=5;++lv){
        UpgradeVisual look(lv);
        assert(look.motes>=0&&look.motes<=3&&look.beamScale>=1&&look.beamScale<=1.061f);
        if(lv)assert(look.motes>=UpgradeVisual(lv-1).motes&&look.beamScale>UpgradeVisual(lv-1).beamScale);
        for(int c=0;c<19;++c){Sequence base,up;base.begin(c,0);up.begin(c,lv);
            assert(base.count==up.count&&base.release==up.release&&base.impact()==up.impact()&&base.end()==up.end());}
    }
    for(int castle=0;castle<19;++castle) {
        Sequence shot;shot.begin(castle,5);
        MergeCombat::Timeline time;
        time.begin(shot.end()-14,shot.release,shot.impact()-shot.release,14);
        int hits=0;
        while(!time.finished()) {
            if(time.advance()){++hits;assert(time.elapsed==shot.impact());}
            assert(time.applied==(time.elapsed>=shot.impact()));
        }
        assert(hits==1 && time.end==shot.end());
        assert(shot.count==burstCount(castle));
        for(int i=0;i<shot.count;++i)assert(shot.launch(i)+shot.flight<=time.impact);
    }
    assert(burstCount(6)==3&&burstCount(8)==2&&burstCount(10)==4);
    Sequence final;final.begin(18,0);
    assert(final.count==4&&final.projectile(0)==Missiles&&final.projectile(2)==Missiles&&final.projectile(3)==Magnetic);
    assert(final.launch(3)>final.launch(2));
    Sequence neutron;neutron.begin(14,0);
    assert(neutron.flight>=90&&final.flight>=80);
    assert(neutron.impact()==neutron.launch(0)+neutron.flight);
    for(int c:{12,13,15,16}){
        Sequence energy;energy.begin(c,0);
        const auto look=TurretEnergy::look(c);
        assert(energy.release==look.charge&&energy.release>=60);
        assert(energy.impact()==energy.release+energy.flight+2*look.gap);
        assert(look.width>=48);
    }
    assert(TurretEnergy::look(16).width>TurretEnergy::look(13).width);
    assert(TurretEnergy::look(13).width>TurretEnergy::look(12).width);
    assert(TurretEnergy::look(16).charge>TurretEnergy::look(12).charge);
    Sequence rapid;rapid.begin(9,0);
    assert(rapid.launch(10)-rapid.launch(0)==25); // Ten intervals instead of the old five.
    for(int i=1;i<rapid.count;++i) {
        const int gap=rapid.launch(i)-rapid.launch(i-1);
        assert(gap==2||gap==3);
    }
    Point from{50,100},to{500,110};
    for(Kind type:{Stone,Shell,Missiles,Rapid,Magnetic,Bolt,Mortar}) {
        Point start=position(type,0,from,to,0,1),end=position(type,1,from,to,0,1);
        assert(start.x==from.x&&start.y==from.y&&end.x==to.x&&end.y==to.y);
        auto midpoint=position(type,.5f,from,to,0,1);
        assert(std::isfinite(midpoint.x)&&std::isfinite(midpoint.y));
        if(type==Stone||type==Missiles||type==Mortar)assert(midpoint.y>to.y);
        auto mirrored=position(type,.5f,{590,100},{140,110},0,1);
        assert(std::abs(midpoint.x+mirrored.x-640)<.001f);
        assert(std::abs(midpoint.y-mirrored.y)<.001f);
    }
    for(int c:{6,8,10,17,18})for(int i=0;i<burstCount(c);++i){
        const auto art=missileArt(c);
        assert(art.x>=0&&art.y>=0&&art.x+art.w<=1&&art.y+art.h<=1);
        for(int tick=0;tick<=100;++tick){
            float t=tick/100.f;
            auto p=position(c,Missiles,t,from,to,i,1);
            auto q=position(c,Missiles,t,{590,100},{140,110},i,1);
            assert(std::isfinite(p.x)&&std::isfinite(p.y));
            assert(std::abs(p.x+q.x-640)<.001f&&std::abs(p.y-q.y)<.001f);
            if(!tick)assert(p.x==from.x&&p.y==from.y);
            if(tick==100)assert(p.x==to.x&&p.y==to.y);
            if(c==8)assert(std::abs(p.y-(100+10*t))<.001f);
        }
    }
    assert(position(10,Missiles,.3f,from,to,0,1).y!=position(10,Missiles,.3f,from,to,1,1).y);
    assert(position(3,Mortar,.5f,from,to,0,1).y<position(4,Mortar,.5f,from,to,0,1).y);
    assert(position(4,Mortar,.5f,from,to,0,1).y<position(5,Mortar,.5f,from,to,0,1).y);
    std::cout << "PASS turret types, stage-specific mirrored missile paths, mounted-round crops, and one damage event after final arrival\n";
}
