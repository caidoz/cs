#include "../../Classes/RailStoryModel.h"
#include "../../Classes/RailDayCycle.h"
#include <cassert>
int main(){
 using namespace RailStoryModel;
 assert(!active(Legacy)&&active(Ruins)&&!active(Complete));
 assert(beginOnLobby(Legacy,true,false));
 assert(!beginOnLobby(Legacy,false,false)&&!beginOnLobby(Legacy,true,true));
 assert(!beginOnLobby(Camp,true,false)&&!beginOnLobby(Complete,true,false));
 assert(next(Ruins)==Rails&&next(Evening)==Warning&&next(Warning)==Battle);
 assert(resumeStep(Camp)==Warning&&resumeStep(CampReply)==Warning);
 assert(resumeStep(Warning)==Warning&&resumeStep(Complete)==Complete&&resumeStep(Equip)==Equip);
 assert(!dialogue(Camp)&&!dialogue(Warning)&&!dialogue(AfterBattle)&&!dialogue(Finish));
 assert(!notice(AfterBattle)&&notice(Finish)&&next(AfterBattle)==AfterBattle);
 assert(next(Equipment)==Equipment&&next(Equip)==Equip&&next(CastleConfirm)==CastleConfirm&&next(FreeChest)==FreeChest);
 assert(next(Finish)==Complete);
 assert(RailDayCycle::wrap(-1)==23&&RailDayCycle::wrap(25)==1);
 assert(RailDayCycle::preview(23,2,3600)==1&&RailDayCycle::preview(12,20,0)==12);
 assert(RailDayCycle::palette(0).night>.99&&RailDayCycle::palette(12).night==0);
 assert(RailDayCycle::palette(16).top.b>RailDayCycle::palette(16).top.r*2);
 assert(RailDayCycle::palette(18).horizon.r>RailDayCycle::palette(18).horizon.b*2);
}
