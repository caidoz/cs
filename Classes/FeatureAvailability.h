#pragma once
#include <chrono>
#include <map>
#include <string>

// Release switches are server-owned and closed before the first valid status.
// They gate new entries/sales, never an already-paid battle or receipt settlement.
namespace FeatureAvailability {
enum Feature { Pvp=1, CastleShooter=2, SocialFriends=4 };
struct State {
    unsigned enabled=0;
    double received=-1000;
    std::map<std::string,unsigned> products;
};
inline State& state(){static State value;return value;}
inline double clock(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
inline bool enabledAt(Feature feature,double now){const auto& s=state();return now>=s.received&&now-s.received<90&&(s.enabled&feature)!=0;}
inline bool enabled(Feature feature){return enabledAt(feature,clock());}
inline bool pvp(){return enabled(Pvp);}
inline bool shooter(){return enabled(CastleShooter);}
inline bool social(){return enabled(SocialFriends);}
inline unsigned feature(const std::string& key){return key=="pvp"?Pvp:key=="castle_shooter"?CastleShooter:key=="social_friends"?SocialFriends:0;}
inline void close(){state().enabled=0;state().received=-1000;}
inline bool productAllowed(const char* id){
    if(!id||!*id)return false;
    const auto& s=state();const auto it=s.products.find(id);
    if(it==s.products.end())return true;
    if(clock()-s.received>=90||clock()<s.received)return false;
    return (s.enabled&it->second)==it->second;
}
bool acceptStatus(const std::string& text);
}
