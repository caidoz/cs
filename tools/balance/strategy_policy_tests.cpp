#define main previous_balance_sim_main
#include "../merge_roulette/balance_sim.cpp"
#undef main
static Block companion(int id,int x){Block b;b.family=MergeTrees::Role(id);b.level=MergeTrees::Star(id);b.crew=id;b.x=x;b.y=0;return b;}
int main(){
 gTargeted=true;gBuildBias=7;
 Roster eligible;MergeCrewGrowth::complete(eligible,7);Run run;run.roster=&eligible;run.setBattleShape(0,0);run.choosing=false;run.board={companion(36,0),companion(36,2)};assert(run.boardResolved());
 Run blindlyMerged;bool tray;int source,target;assert(run.automaticMergePlan(blindlyMerged,tray,source,target));assert(blindlyMerged.board.size()==1&&blindlyMerged.board[0].crew!=36);
 const auto before=run.encode();Run chosen;assert(!targetedMergePlan(run,chosen)&&run.encode()==before);
 std::puts("PASS intentional engineer policy retains its settled 4-star workshop rather than blindly consuming it into a different role");
 auto starter=companion(2,0);assert(retainForIntent(run,starter));
 Roster hunterLocked;MergeCrewGrowth::complete(hunterLocked,3);Run locked=run;locked.roster=&hunterLocked;assert(!roleCanFeedPreferred(locked,starter,1));
 std::puts("PASS current low-star material is kept only when the actual eligible merge ladder can reach the desired engineer; locked-hero identities are not inferred from another crew in the same bucket");
 gBuildBias=2;assert(!retainForIntent(run,companion(6,0)));
 std::puts("PASS sword preference can discard a visible unwanted role before the board fills; no future reel RNG or inventory grant");
}
