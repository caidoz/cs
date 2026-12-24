#pragma once
#include <cmath>
// Presentation only: an independent drifting layer, never castle/rail travel.
namespace LobbyCloudMotion {
inline double speed(int layer){return -8.0-layer*1.5;} // Leftward; twice the approved previous drift.
inline double left(int layer,double seconds,double width,double unit){
 const double at[3]={.16,.53,.87};
 const double scale=width/640.0,span=width+18*unit;
 const double phase=width*at[layer]+10*unit+seconds*speed(layer)*scale;
 return std::fmod(std::fmod(phase,span)+span,span)-18*unit;
}
}
