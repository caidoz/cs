#pragma once
#include <cstdint>
namespace CrewPreset {
constexpr int StateIndex=31;
inline int slots(int collected){return collected>=30?3:collected>=10?2:collected>=1?1:0;}
inline int get(int packed,int slot){return slot>=0&&slot<3?int((uint32_t(packed)>>(slot*7))&127)-1:-1;}
inline int set(int packed,int slot,int crew){
 if(slot<0||slot>=3||crew< -1||crew>=64)return packed;
 const uint32_t mask=127u<<(slot*7);
 return int((uint32_t(packed)&~mask)|(uint32_t(crew+1)<<(slot*7)));
}
}
