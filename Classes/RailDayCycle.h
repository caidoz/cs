#pragma once
#include <cmath>
#include <algorithm>
#include "LobbySkyCycle.h"
namespace RailDayCycle {
inline double wrap(double hour){return std::fmod(std::fmod(hour,24.0)+24.0,24.0);}
inline double preview(double start,double elapsed,double rate){return wrap(start+std::max(0.0,elapsed)*rate/3600.0);}
inline LobbySkyCycle::Palette palette(double hour){return LobbySkyCycle::sample(wrap(hour));}
}
