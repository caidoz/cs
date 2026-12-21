#include "../../cocos2d/external/json/document.h"
#include "../../Classes/FeatureAvailability.inc"
#include <cassert>
#include <cstdio>

int main(){
 using namespace FeatureAvailability;
 assert(!pvp()&&!shooter()&&!social());
 const char* on=R"({"features":{"schema":1,"pvp":true,"castle_shooter":true,"social_friends":true,"product_features":{"test_pvp_pass":["pvp"],"test_combo":["pvp","social_friends"]}}})";
 assert(acceptStatus(on)&&pvp()&&shooter()&&social());
 assert(productAllowed("test_pvp_pass")&&productAllowed("test_combo")&&productAllowed("coin_01"));
 const double received=state().received;
 assert(enabledAt(Pvp,received+89.99)&&!enabledAt(Pvp,received+90)&&!enabledAt(Pvp,received-1));
 assert(acceptStatus(R"({"features":{"schema":1,"pvp":false,"castle_shooter":true,"social_friends":false,"product_features":{}}})"));
 assert(!pvp()&&shooter()&&!social()&&!productAllowed("test_pvp_pass")&&!productAllowed("test_combo")&&productAllowed("coin_01"));
 assert(!acceptStatus(R"({"features":{"schema":2}})")&&!pvp()&&!shooter()&&!social());
 assert(!productAllowed("test_pvp_pass"));
 assert(!acceptStatus(R"({"features":{"schema":1,"pvp":"true","castle_shooter":true,"social_friends":true,"product_features":{}}})"));
 assert(acceptStatus(on));
 assert(!acceptStatus(R"({"features":{"schema":1,"pvp":true,"castle_shooter":true,"social_friends":true,"product_features":{"bad":["unknown"]}}})"));
 assert(!pvp()&&!shooter()&&!social()&&!productAllowed("test_combo"));
 assert(!acceptStatus("{bad")&&!acceptStatus("{}"));
 assert(acceptStatus(on));
 state().received=FeatureAvailability::clock()-91;assert(!pvp()&&!shooter()&&!social()&&!productAllowed("test_pvp_pass"));
 assert(acceptStatus(on)&&pvp()&&shooter()&&social()&&productAllowed("test_pvp_pass"));
 puts("PASS closed defaults, independent remote gates, malformed/stale closure, related-product dependency, reopen without restart");
}
