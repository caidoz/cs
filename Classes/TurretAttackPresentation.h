#pragma once
#include <algorithm>
#include <cmath>
#include "Data/CastleTurretProgression.h"
#include "TurretEnergyPresentation.h"

namespace TurretAttack {
struct UpgradeVisual {
    int level,motes;
    float beamScale;
    explicit UpgradeVisual(int grade):level(std::max(0,std::min(5,grade))),motes(level?1+(level-1)/2:0),beamScale(1.f+level*.012f){}
};
inline Kind kind(int castle) {
    return CastleTurrets::Of(castle).kind;
}
inline int burstCount(int castle) {
    return CastleTurrets::Of(castle).shots;
}
struct Sequence {
    Kind type=Stone;
    int castle=0,grade=0,age=-1,count=1,release=18,flight=40,spacing=8;
    void begin(int c,int g) {
        castle=c;grade=std::max(0,std::min(5,g));type=kind(c);age=0;
        count=burstCount(c);
        release=(type==Composite||type==Laser||type==Magnetic)?TurretEnergy::look(c).charge:18;
        flight=type==Magnetic?100:type==Laser?(c==15?6:12):type==Composite?84:type==Missiles?42:type==Stone||type==Mortar?42:28;
        spacing=type==Rapid?5:8;
    }
    int launch(int index) const {return release+(type==Laser?0:type==Rapid?index*spacing/2:index*spacing);}
    Kind projectile(int index) const {return type==Composite?(index<count-1?Missiles:castle==18?Magnetic:Shell):type;}
    int impact() const {return type==Laser?release+flight+2*TurretEnergy::look(castle).gap:launch(count-1)+flight;}
    int end() const {return impact()+14;}
    bool running() const {return age>=0&&age<end();}
    float recoil() const {
        float value=0;
        for(int i=0;i<count;++i){const int t=age-launch(i);if(t>=0&&t<12)value=std::max(value,std::sin(t/12.f*3.14159265f));}
        return value;
    }
};
struct Point {float x,y;};
// Normalized crops of the exposed loaded round, from the mounted turret itself.
// Keep the nose, casing and palette identical instead of substituting a crew rocket.
struct MissileArt {float x,y,w,h,tilt;};
inline MissileArt missileArt(int castle) {
    switch(castle) {
    case 6:return {.66f,0.f,.31f,.205f,-22.f};
    case 8:return {.67f,.02f,.30f,.16f,-12.f};
    case 10:return {.76f,.01f,.23f,.145f,0.f};
    case 17:return {.36f,.51f,.12f,.105f,0.f};
    default:return {.20f,.56f,.065f,.07f,0.f};
    }
}
inline Point position(Kind type,float t,Point from,Point to,int index,float scale) {
    t=std::max(0.f,std::min(1.f,t));
    if(type==Missiles) {
        // Diana's launch first turns upward, then accelerates toward its target.
        const float a=1-t;
        const float direction=to.x>=from.x?1.f:-1.f;
        const Point c1={from.x+24*scale*direction,from.y+(90+index*22)*scale};
        const Point c2={to.x-65*scale*direction,to.y+(65+index*12)*scale};
        return {a*a*a*from.x+3*a*a*t*c1.x+3*a*t*t*c2.x+t*t*t*to.x,
                a*a*a*from.y+3*a*a*t*c1.y+3*a*t*t*c2.y+t*t*t*to.y};
    }
    // Only the catapult lobs its load; conventional cannons fire straight.
    const float rise=type==Stone?130.f:type==Mortar?85.f:0.f;
    return {from.x+(to.x-from.x)*t,from.y+(to.y-from.y)*t+rise*scale*4*t*(1-t)};
}
inline Point position(int castle,Kind type,float t,Point from,Point to,int index,float scale) {
    if(type==Mortar){
        t=std::max(0.f,std::min(1.f,t));
        const float rise=castle==3?60.f:castle==4?100.f:145.f;
        return {from.x+(to.x-from.x)*t,from.y+(to.y-from.y)*t+rise*scale*4*t*(1-t)};
    }
    if(type!=Missiles)return position(type,t,from,to,index,scale);
    t=std::max(0.f,std::min(1.f,t));
    if(t<=0)return from;if(t>=1)return to;
    const float direction=to.x>=from.x?1.f:-1.f;
    const float envelope=std::sin(t*3.14159265f);
    if(castle==8) // Twin heavy rockets: immediate horizontal thrust.
        return {from.x+(to.x-from.x)*t,from.y+(to.y-from.y)*t};
    if(castle==10) { // Four guided rounds spiral apart, then gather at the target.
        const float phase=t*6.2831853f+index*1.5707963f;
        const float orbit=envelope*(1-t)*scale;
        return {from.x+(to.x-from.x)*t+std::sin(phase)*32*orbit*direction,
                from.y+(to.y-from.y)*t+105*scale*envelope+std::cos(phase)*44*orbit};
    }
    if(castle>=17) { // Crystal darts: a low, tight weaving salvo below the main gun.
        return {from.x+(to.x-from.x)*t,
                from.y+(to.y-from.y)*t+std::sin(t*12.5663706f+index*2.094395f)*18*scale*envelope};
    }
    return position(type,t,from,to,index,scale);
}
}
