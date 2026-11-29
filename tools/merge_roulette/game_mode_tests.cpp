#include "../../Classes/GameModePolicy.h"
#include <cassert>
#include <iostream>
int main(){
 static_assert(TURNRPG==0&&ACTIONRPG==1&&DEFENSERPG==2,"Persisted IDs must remain stable");
 assert(GameModePolicy::merge(TURNRPG)&&GameModePolicy::merge(DEFENSERPG));
 assert(!GameModePolicy::merge(ACTIONRPG)&&!GameModePolicy::merge(255));
 assert(GameModePolicy::battle(DEFENSERPG)==DEFENSERPG&&GameModePolicy::battle(ACTIONRPG)==TURNRPG);
 assert(GameModePolicy::persistent(DEFENSERPG)==TURNRPG&&GameModePolicy::persistent(ACTIONRPG)==ACTIONRPG);
 assert(GameModePolicy::persistent(TURNRPG)==TURNRPG&&GameModePolicy::persistent(255)==TURNRPG);
 std::cout<<"PASS stable game-mode IDs, battle dispatch and session-only defense persistence\n";
}
