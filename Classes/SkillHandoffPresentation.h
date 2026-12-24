#pragma once
#include <algorithm>
#include <cmath>

// Presentation only; all contact and utility clocks start after Arrival.
namespace SkillHandoff {
enum { Rise=14, Flight=24, Arrival=36, HeroStart=Rise+Flight+Arrival };
struct Point {float x=0,y=0;};
struct Pose {Point at;float zoom=1,flash=0;int stage=0;};
inline float unit(float t){return std::max(0.f,std::min(1.f,t));}
inline Pose pose(int frame,Point source,Point target,float scale){
    Pose p;frame=std::max(0,frame);
    if(frame<Rise){
        const float t=unit(frame/(float)Rise),ease=1-(1-t)*(1-t);
        p.at={source.x,source.y+18*scale*ease};p.stage=0;
        p.zoom=.65f+.35f*ease;p.flash=1-t*.5f;
    }else if(frame<Rise+Flight){
        const float t=unit((frame-Rise)/(float)Flight),ease=t*t*(3-2*t);
        const float height=std::max(28*scale,std::min(72*scale,std::abs(target.x-source.x)*.25f));
        p.at={source.x+(target.x-source.x)*ease,
              source.y+18*scale+(target.y-source.y-18*scale)*ease+4*height*t*(1-t)};
        p.stage=1;p.zoom=1;p.flash=.25f;
    }else{
        const int age=frame-Rise-Flight;p.at=target;p.stage=2;
        p.flash=std::max(0.f,1-age/(float)Arrival);
        p.zoom=1+.2f*std::sin(unit(age/(float)Arrival)*3.14159265f);
        if(age>=Arrival){p.zoom=1+.035f*std::sin(age*.35f);p.flash=.2f;}
    }
    return p;
}
}
