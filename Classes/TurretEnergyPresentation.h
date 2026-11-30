#pragma once
namespace TurretEnergy {
struct Look {int charge,gap,color,core;float width;};
inline Look look(int castle){
 switch(castle){
  case 12:return {60,6,0xB87BFF,0xF7ECFF,48};
  case 13:return {72,8,0x9360FF,0xF5E9FF,66};
  case 14:return {84,8,0x68DBE8,0xE5FFFF,64};
  case 15:return {78,6,0x70D9FF,0xFFF0AD,52};
  case 16:return {96,10,0xD48BFF,0xFFF4D4,104};
  case 17:return {66,8,0xFFA955,0xFFF2C9,64};
  case 18:return {78,8,0xFFD16B,0xFFF9D8,80};
  default:return {18,5,0xFFC178,0xFFF3D8,32};
 }
}
}
