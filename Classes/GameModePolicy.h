#pragma once
#include "Config/BuildConfig.h"
// Keep the two existing persisted IDs stable. Defense is a session/event mode.
enum { DEFENSERPG=2 };
namespace GameModePolicy {
inline bool merge(int mode){return mode==TURNRPG||mode==DEFENSERPG;}
inline int battle(int mode){return mode==DEFENSERPG?DEFENSERPG:TURNRPG;}
inline int persistent(int mode){return mode==ACTIONRPG?ACTIONRPG:TURNRPG;}
}
