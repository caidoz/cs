#pragma once
#include <algorithm>

namespace RaidBossEntrance {
constexpr float EntrySeconds=3.f;
// Derive the pose from saved model coordinates, so a resumed raid follows the
// same path. A long weapon must not keep the body outside for the whole march.
inline float center(float outside,float visible,float destination,float start,float stop,float speed,float x){
    visible=std::max(destination,visible);
    if(x<=stop)return destination;
    if(x>=start)return outside;
    const float entered=std::max(stop,start-std::max(.0001f,speed)*EntrySeconds);
    if(x>entered){
        float t=(start-x)/std::max(.0001f,start-entered);
        t=t*t*(3.f-2.f*t);
        return outside+(visible-outside)*t;
    }
    const float t=(entered-x)/std::max(.0001f,entered-stop);
    return visible+(destination-visible)*t;
}
}
