#pragma once
namespace HapticFeedback {
// Wall-clock guard: rapid merge chains never become sustained vibration.
struct Gate {
 double last=-1;
 bool accept(bool enabled,bool supported,double now){
  if(!enabled||!supported)return false;
  if(last>=0&&now-last<.12)return false;
  last=now;return true;
 }
};
}
