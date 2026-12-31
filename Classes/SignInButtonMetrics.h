#pragma once
#include <algorithm>
#include <cmath>
namespace SignInButtonMetrics {
// The viewport selects the face size. Density must not enlarge it a second time.
inline int targetHeight(int requested,float dp){(void)dp;return std::max(48,requested);}
inline int paintHeight(int target,float dp,bool ios){return target;}
inline float aspect(bool ios){return ios?188.f/44.f:4.5f;}
}
