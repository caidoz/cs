#pragma once
#include "Config/BuildConfig.h"
// Opt-in desktop build only. Never modify the generated mobile BuildConfig.
#if defined(CS_STEAM_PC)
#undef DEVELOPMENT
// GAMEDEBUG currently also compiles the canonical castle renderer; hide its UI below.
#undef DEBUGMENU
#undef SKILLTEST
#undef MOVETEST
#undef SCROLLTEST
#ifndef RELEASE
#define RELEASE
#endif
#endif
