#pragma once
// Generated BuildConfig.h contains authoring defaults. Native release builds
// must not inherit development menus, QA transports or developer boot bypasses.
#if defined(NDEBUG) && !defined(_DEBUG) && !defined(CS_NATIVE_QA_BUILD)
#define CS_STORE_RELEASE 1
#undef DEVELOPMENT
#undef GAMEDEBUG
#undef DEBUGMENU
#ifndef RELEASE
#define RELEASE
#endif
#else
#define CS_STORE_RELEASE 0
#endif
