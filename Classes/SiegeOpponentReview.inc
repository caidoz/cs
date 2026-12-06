#include "QAPvpRedReel.inc"
// Reconstruct the observed long-session board, without touching an owned account.
if(getenv("CS_FOE_OVERLAP_MERGE_REVIEW")){
 static int state=0,frames=0;static Roster fixture;
 if(state==0){
  if(Siege::phase!=0||introActive()||entering()||animation||run.attacking)return;
  const char* account=getenv("CS_QA_ACCOUNT_PATH");if(!account||std::string(account).find("debug-siege-account")==std::string::npos){reviewTrace("FAIL overlap review requires isolated account");return;}
  Siege::startFoeTurn();run.board.clear();run.tray.clear();run.choosing=run.attacking=run.lost=false;
  const bool solo=std::string(getenv("CS_FOE_OVERLAP_MERGE_REVIEW"))=="solo";
  run.setShape(BattleShape(solo?0:18,0));fixture=Roster();fixture.add(3,2,17);run.roster=&fixture;
  // The second board comes from inactive-pvp-1796464954448390100.dmp,
  // including its rotated sword. The old planner dragged armor index 2
  // onto (2,0), where a crew card covered its intended armor target.
  const int maximum[][6]={{1,1,4,1,0,0},{8,1,-1,3,0,0},{5,1,-1,3,1,0},{3,2,17,0,2,0},{4,2,-1,2,0,0},{3,1,6,1,2,0},{9,1,-1,3,2,0},{3,1,5,0,0,0},{7,1,-1,3,3,0},{7,1,-1,0,0,0}};
  const int starter[][6]={{3,2,10,3,0,0},{8,1,-1,0,2,0},{5,1,-1,1,2,0},{0,2,11,1,0,0},{7,1,-1,2,2,0},{9,1,-1,3,2,0},{3,1,6,0,0,0},{6,1,-1,0,3,0},{4,2,-1,1,3,1},{5,1,-1,2,0,0},{0,1,3,2,0,0},{7,1,-1,3,3,0}};
  const auto cards=solo?starter:maximum;const int count=solo?12:10;
  for(int i=0;i<count;++i){const auto& card=cards[i];Block b;b.family=card[0];b.level=card[1];b.crew=card[2];b.x=card[3];b.y=card[4];b.rot=card[5]!=0;run.board.push_back(b);}
  if(solo){Run trial=run;Block preview;
   if(!run.mergedPreview(9,run.board[2],2,preview)||trial.place(false,2,2,0,false)||std::string(trial.lastFail)!="family"){
    reviewTrace("FAIL starter overlap fixture does not reproduce observed family rejection");state=2;return;
   }
   reviewTrace("PASS observed starter armor target is covered by a different crew card");
  }
  int from,tx,ty;const auto rng=run.rng;const bool found=Siege::findMerge(from,tx,ty);Run trial=run;
  if(found&&(!trial.place(false,from,tx,ty,false)||trial.mergeSeq==run.mergeSeq)){
   reviewCapture("opponent-covered-merge-repro");reviewTrace("FAIL opponent plans merge onto a different covering card");state=2;return;
  }
  reviewTrace(run.rng==rng?"PASS opponent merge planning preserves live random stream":"FAIL opponent planning consumes random stream");
  run.enemyHp=run.enemyMax=1000000;Siege::foe.lives=1000000;Siege::mind.consecutiveGrowth=2;state=1;return;
 }
 if(state==1){
  if(++frames>1800){reviewTrace("FAIL opponent overlap arrangement never finishes");state=2;return;}
  if(Siege::phase==0&&!Siege::swapped){
   reviewTrace(Siege::foe.boardResolved()&&Siege::foe.tray.empty()?"PASS observed covered-merge board resolves and returns the turn":"FAIL covered-merge board remains unresolved");
   reviewCapture("opponent-covered-merge-recovered");reviewTrace("DONE opponent overlap review");state=2;
  }
 }
 return;
}
// Synthetic blocked board, separate from observed combat/balance evidence.
if(getenv("CS_FOE_PENDING_REVIEW")){
 static int state=0;static bool shot=false,openShot=false,feedbackShot=false;
 if(state==0){
  if(Siege::phase!=0||introActive()||entering()||animation||run.attacking)return;
  const char* account=getenv("CS_QA_ACCOUNT_PATH");if(!account||std::string(account).find("debug-siege-account")==std::string::npos){reviewTrace("FAIL pending opponent review requires isolated account");return;}
  Siege::startFoeTurn();run.board.clear();run.tray.clear();run.choosing=run.attacking=run.lost=false;
  Shape tiny;tiny.width=tiny.height=1;for(int i=0;i<Height;++i)tiny.rows[i]=i==0?1:0;run.setShape(tiny);
  Block a;a.family=Sword;a.level=1;a.x=a.y=0;run.board.push_back(a);a.family=Armor;run.board.push_back(a);
  a.family=Sword;a.level=MaxLevel;for(int i=0;i<3;++i)run.tray.push_back(a);
  if(Wide(a)<=1&&Tall(a)<=1){reviewTrace("FAIL pending fixture needs oversized actual sword artwork");return;}
  run.enemyHp=run.enemyMax=1000000;Siege::foe.lives=1000000;
  Siege::mind.consecutiveGrowth=2;state=1;reviewTrace("FIXTURE two overlapping board cards and three oversized pending cards");return;
 }
 if(state==1){
  if(!shot&&Siege::step==Siege::Dragging&&Siege::dragDiscard&&Siege::dragFrame>=20){shot=true;reviewCapture("opponent-visible-discard");return;}
  if(!openShot&&Siege::step==Siege::Dragging&&Siege::dragDiscard&&drawnDiscardBin&&drawnDiscardBinOpen&&trashOpenness>.5f){openShot=true;reviewCapture("opponent-bin-open");return;}
  if(!feedbackShot&&Siege::step!=Siege::Dragging&&trashSwallowTicks>0&&drawnDiscardBin&&drawnDiscardBinOpen){feedbackShot=true;reviewCapture("opponent-bin-feedback");return;}
  if(Siege::phase==0&&!Siege::swapped){
   const bool valid=shot&&openShot&&feedbackShot&&Siege::foe.board.size()==1&&Siege::foe.tray.empty()&&Siege::foe.boardResolved()&&Siege::foeDamage>0;
   reviewTrace(openShot&&feedbackShot?"PASS opponent discard target opens and keeps shared release feedback visible":"FAIL opponent discard target visibility");
   reviewTrace(valid?"PASS opponent resolves blocked cards individually then completes legal attack":"FAIL blocked opponent did not recover");
   reviewCapture("opponent-recovered-turn");reviewTrace("DONE opponent pending review");state=2;
  }
 }
 return;
}
