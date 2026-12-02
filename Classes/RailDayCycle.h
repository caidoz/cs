#pragma once
#include <cmath>
#include <algorithm>
#include "LobbySkyCycle.h"
namespace RailDayCycle {
inline double wrap(double hour){return std::fmod(std::fmod(hour,24.0)+24.0,24.0);}
inline double preview(double start,double elapsed,double rate){return wrap(start+std::max(0.0,elapsed)*rate/3600.0);}
inline LobbySkyCycle::Palette palette(double hour){
 struct Key {double hour;LobbySkyCycle::Palette p;};
 // Afternoon stays blue. Warm horizons are confined to sunrise and sunset.
 static const Key keys[]={
  {0,{{4,10,29},{16,30,54},{74,92,145},1}},
  {5,{{9,19,42},{63,63,78},{94,102,129},.95f}},
  {6,{{37,64,99},{211,137,89},{181,163,151},.55f}},
  {8,{{64,142,205},{178,213,224},{250,250,254},0}},
  {12,{{42,126,199},{162,207,227},{250,250,254},0}},
  {16,{{53,130,192},{186,208,205},{250,245,231},.03f}},
  {18,{{48,66,100},{234,143,82},{222,171,144},.45f}},
  {19.5,{{18,29,59},{92,65,69},{122,116,143},.85f}},
  {21,{{6,13,34},{19,31,54},{74,92,145},1}},
  {24,{{4,10,29},{16,30,54},{74,92,145},1}}
 };
 const double h=wrap(hour);
 for(int i=1;i<(int)(sizeof(keys)/sizeof(keys[0]));++i)if(h<=keys[i].hour){
  const auto &a=keys[i-1],&b=keys[i];const float t=LobbySkyCycle::smooth((float)((h-a.hour)/(b.hour-a.hour)));
  return {LobbySkyCycle::mix(a.p.top,b.p.top,t),LobbySkyCycle::mix(a.p.horizon,b.p.horizon,t),LobbySkyCycle::mix(a.p.land,b.p.land,t),a.p.night+(b.p.night-a.p.night)*t};
 }
 return keys[0].p;
}
}
