#pragma once
namespace CelebrationAudio {
// One-shot events follow the presentation clock, never wall-clock rewards.
inline unsigned due(float seconds,unsigned delivered,bool large){
 const float times[]={0.f,.12f,.99f,1.98f,2.97f};
 unsigned result=0;
 for(int i=0;i<(large?5:2);++i)if(seconds>=times[i]&&!(delivered&(1u<<i)))result|=1u<<i;
 return result;
}
}
void PlayCelebrationAudio(float seconds,unsigned& delivered,bool large);
