#pragma once
#include <algorithm>
#include <cmath>

// Visual clocks only. These never reserve or delay a paid combat action.
namespace CombatText {
constexpr float Enter=.12f, Hold=.24f, Leave=.14f;
constexpr float Duration=Enter+Hold+Leave;
struct Turn {
 int side=-1; float age=Duration;
 void reset(){side=-1;age=Duration;}
 void show(bool enemy){const int next=enemy?1:0;if(side!=next){side=next;age=0;}}
 void advance(float dt){age=std::min(Duration,age+std::max(0.f,dt));}
 bool visible()const{return side>=0&&age<Duration;}
};
inline float slide(float age){
 if(age<Enter){const float t=1-std::max(0.f,age)/Enter;return t*t*t;}
 if(age<Enter+Hold)return 0;
 const float t=std::min(1.f,(age-Enter-Hold)/Leave);return -t*t*t;
}
inline float alpha(float age){return std::max(0.f,std::min(1.f,std::min(age/.045f,(Duration-age)/.06f)));}
constexpr float PopupLife=1.2f;
inline float popupAlpha(float age){return std::max(0.f,std::min(1.f,std::min(age/.06f,(PopupLife-age)/.24f)));}
// Skill names use elapsed display time, so long motions and hit stops cannot pin them.
struct SkillTitle {
 static constexpr float Life=.65f;
 unsigned long long serial=0;
 float age=Life;
 bool show(unsigned long long next){if(!next||next==serial)return false;serial=next;age=0;return true;}
 void advance(float seconds){age+=std::max(0.f,seconds);if(age>Life)age=Life;}
 void hide(){age=Life;}
 bool visible()const{return age<Life;}
 float opacity()const{return std::max(0.f,std::min(1.f,std::min(age/.08f,(Life-age)/.20f)));}
 float offset()const{return age<.08f?10.f*(1-age/.08f):age>.45f?-8.f*(age-.45f)/.20f:0.f;}
};

}
