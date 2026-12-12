#pragma once
#include "TurretAttackPresentation.h"
namespace TurretAudio {
enum Loop { Silent, Winch, Charge, Beam };
struct Bed {Loop loop;float gain;};
inline bool energy(const TurretAttack::Sequence& q){return q.type==TurretAttack::Laser||q.type==TurretAttack::Magnetic||q.type==TurretAttack::Composite;}
inline Bed bed(const TurretAttack::Sequence& q){
 if(!q.running())return {Silent,0};
 if(q.age<q.release){
  const float t=q.age/(float)std::max(1,q.release);
  if(q.type==TurretAttack::Stone)return {Winch,.16f+.03f*t};
  if(energy(q))return {Charge,.12f+.13f*t};
  if(q.type==TurretAttack::Rapid)return {Charge,.08f+.06f*t};
 }else if(q.type==TurretAttack::Laser){
  const float fade=std::min(1.f,(q.end()-q.age)/14.f);
  return {Beam,.36f*fade};
 }
 return {Silent,0};
}
inline const char* path(Loop loop){
 return loop==Winch?"res/sfx-turret-winch-loop.ogg":loop==Charge?"res/sfx-turret-charge-loop.ogg":loop==Beam?"res/sfx-turret-beam-loop.ogg":"";
}
inline unsigned crossed(const TurretAttack::Sequence& q,int before){
 unsigned mask=0;
 for(int i=0;i<(q.type==TurretAttack::Laser?1:q.count);++i)
  if(before<q.launch(i)&&q.age>=q.launch(i))mask|=1u<<i;
 return mask;
}
}
