#include "../../Classes/Config/BuildConfig.h"
#include "../../Classes/Config/ReleasePolicy.h"
#include "../../Classes/Config/NetConfig.h"
#include "../../Classes/Data/BossRaidRules.h"
#include <cstdio>
#if defined(NDEBUG)
#if defined(GAMEDEBUG) || defined(DEBUGMENU) || defined(DEVELOPMENT)
#error Store release still exposes development policy
#endif
#else
#ifndef GAMEDEBUG
#error Debug QA profile unexpectedly disabled
#endif
#endif
int main(){
 if(NET_SKIP_TERMS||NET_SKIP_LOGIN||NET_FORCE_LOGIN_CHOICE_TEST)return 1;
#if defined(NDEBUG)
 if(!CS_STORE_RELEASE||BossRaidRules::TestAlwaysOpen||BossRaidRules::open(1)||!BossRaidRules::open(3))return 2;
#else
 if(CS_STORE_RELEASE||BossRaidRules::TestAlwaysOpen||BossRaidRules::open(1)||!BossRaidRules::open(3))return 3;
#endif
 std::puts("PASS actual build profile: consent, remembered login, debug menus and raid calendar");
}
