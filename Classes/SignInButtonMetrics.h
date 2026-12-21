#pragma once
#include <algorithm>
#include <cmath>
namespace SignInButtonMetrics {
inline int targetHeight(int requested,float dp){return std::max(requested,(int)std::ceil(56.f/std::max(.1f,dp)));}
inline int paintHeight(int target,float dp,bool ios){return target;}
inline float aspect(bool ios){return ios?188.f/44.f:4.5f;}
}
