#pragma once
#include "Data/CrewChestUnlocks.h"
namespace CrewChestUnlock {
enum { Version=1, WireSize=2 };
// Existing accounts retain the entire previously available chest catalog.
// Hero ownership remains a separate condition in the runtime predicate.
struct State { int version=0; int legacyCatalog=0; };
inline void fresh(State& s){s.version=Version;s.legacyCatalog=0;}
inline void migrate(State& s){if(s.version!=Version){s.version=Version;s.legacyCatalog=1;}}
inline bool castleAllows(const State& s,int crew,int castle){return crew>=0&&crew<64&&(s.legacyCatalog==1||castle>=RequiredCastle[crew]);}
inline int byte(const State& s,int n){return n==0?s.version:n==1?s.legacyCatalog:0;}
inline void read(State& s,int n,int v){if(n==0&&v==Version)s.version=v;else if(n==1&&(v==0||v==1))s.legacyCatalog=v;}
}
