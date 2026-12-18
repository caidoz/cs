#include "../../Classes/EquipmentFootprint.h"
#include <cstdio>
int main(){for(int t=0;t<18;++t)for(int d=0;d<(t<3?35:8);++d){auto s=EquipmentFootprint::of(t,d);std::printf("%d %d %d %d %u\n",t,d,s.w,s.h,s.cells);}}
