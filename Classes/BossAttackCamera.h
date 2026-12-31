#pragma once
#include <algorithm>
#include <cmath>
// Translation only. Never change actor size, model coordinates or attack RNG.
namespace BossAttackCamera {
inline float downward(float top,float safeTop){return std::min(0.f,safeTop-top);}
inline float keepAbove(float pan,float feet,float safeBottom){return std::max(pan,safeBottom-feet);}
inline float controls(float pan,float gaugeBottom,float margin){return std::max(pan,std::min(0.f,margin-gaugeBottom));}
struct State {
 float y=0,from=0,target=0,bodyTop=0,bodyBottom=0,safeTop=0,baseY=0;int age=0,duration=0;bool attacking=false;
 void clear(){*this=State();}
 void begin(float top,float bottom,float ceiling,float base){bodyTop=top;bodyBottom=bottom;safeTop=ceiling;baseY=base;from=y;target=downward(top+base,ceiling);age=0;duration=12;attacking=true;}
 void release(){if(!attacking)return;attacking=false;from=y;target=0;age=0;duration=18;}
 void advance(){if(age<duration){const float t=++age/(float)duration;const float eased=t*t*(3-2*t);y=from+(target-from)*eased;}else y=target;if(std::abs(y)<.001f)y=0;}
 bool ready()const{return age>=duration||std::abs(y-target)<.001f;}
};
}
