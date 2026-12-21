#include "NativeUtf8Copy.h"
#include "AppleNativeBridge.h"
#include "GrowthJourney.h"
#include "CastleConstructionModel.h"
#include "CastleRepairModel.h"
#include <cassert>
#include <cstring>
#include <type_traits>
static_assert(std::is_same<decltype(&CSIapPoll),int(*)(char*,int)>::value,"poll ABI");
static_assert(std::is_same<decltype(&CSIapFinish),void(*)(const char*,bool)>::value,"finish ABI");
static_assert(std::is_same<decltype(GrowthJourney::State::version),std::int32_t>::value,"fixed journey field width");
static_assert(sizeof(GrowthJourney::State)==48 && sizeof(CastleConstruction::State)==44 && sizeof(CastleRepair::State)==269,"fixed save transport");
int main(){
 char out[32];std::memset(out,0x7f,sizeof(out));
 assert(NativeUtf8Copy::copy("hello",out,0)==0 && out[0]==0x7f);
 assert(NativeUtf8Copy::copy("hello",nullptr,6)==0);
 assert(NativeUtf8Copy::copy(nullptr,out,6)==0 && out[0]==0);
 assert(NativeUtf8Copy::copy("hello",out,4)==3 && !std::strcmp(out,"hel"));
 assert(NativeUtf8Copy::copy(u8"별★",out,3)==0 && out[0]==0);
 assert(NativeUtf8Copy::copy(u8"별★",out,4)==3 && !std::strcmp(out,u8"별"));
 assert(NativeUtf8Copy::copy(u8"별★",out,6)==3 && !std::strcmp(out,u8"별"));
 assert(NativeUtf8Copy::copy(u8"별★",out,7)==6 && !std::strcmp(out,u8"별★"));
 assert(NativeUtf8Copy::copy(u8"A🌟Z",out,5)==1 && !std::strcmp(out,"A"));
 assert(NativeUtf8Copy::copy(u8"A🌟Z",out,6)==5 && !std::strcmp(out,u8"A🌟"));
 assert(NativeUtf8Copy::copy("x",out,-1)==0);
 return 0;
}
