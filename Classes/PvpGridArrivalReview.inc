bool pvpGridReviewDrawing=false;
void pvpGridArrivalReviewRun(){
 static int phase=0;static bool initialized=false,done=false;static std::string mine,theirs;
 if(done||reviewCapturePending)return;
 if(!initialized){
  Siege::begin();entryElapsed=-1;introElapsed=-1;Siege::phase=0;animation=0;run.attacking=false;
  if(AdaptiveUi::enabled()){
   run.setShape(BattleShape(18,0));Siege::foe.setShape(BattleShape(18,4));
   reviewTrace("INFO isolated 16/32-cell panel fixture; not paid entitlement proof");
  }
  Siege::expanded=true;mine=run.encode();theirs=Siege::foe.encode();initialized=true;
 }
 const float clocks[]={1.24f,1.48f,1.85f,2.31f,1.48f,2.31f};
 Siege::boardArrival=clocks[phase];
 // Screenshot latency must not allow a decision between controlled clock
 // samples. Timer advancement is tested without allowing an actual attack.
 Siege::thinkRemaining=10000;
 if(phase==4){
  Siege::expanded=false;Siege::swapSides();Siege::phase=1;Siege::timer=0;Siege::step=Siege::Idle;
  Siege::presentation.begin(Siege::panelPlan().compact);
  const int before=Siege::timer;const bool blocked=Siege::advance(1.f/60);
  reviewTrace(blocked&&Siege::timer==before?"PASS opponent AI waits for grid assembly":"FAIL AI ran before grid landed");
 }
 if(phase==5){
  // Tile arrival and the compact panel's mechanical entry are independent.
  for(int i=0;i<7;++i)Siege::presentation.advance(.1f);
  const int before=Siege::timer;Siege::advance(1.f/60);
  reviewTrace(Siege::timer>before?"PASS opponent AI resumes after assembly":"FAIL AI stuck after assembly");
 }
 pvpGridReviewDrawing=true;MergeRouletteDraw();pvpGridReviewDrawing=false;
 if(phase==1){
  const Layout l=layout();Box tile={l.board.x,l.board.y,l.cell,l.cellH};float angle=0;
  const bool drawn=gridArrivalPose(tile,angle,l,0,portraitGridCapacity(),Siege::boardArrival);
  reviewTrace(drawn&&angle!=0?"PASS opponent reuses ally flying rotating tile path":"FAIL static opponent tiles");
 }
 char name[64];std::snprintf(name,sizeof(name),"pvp-grid-%02d",phase+1);reviewCapture(name);
 if(++phase==6){
  reviewTrace(Siege::foe.encode()==mine&&run.encode()==theirs?"PASS grid animation preserves both run snapshots":"FAIL grid animation mutated gameplay");
  reviewTrace("DONE pvp grid arrival review");done=true;
 }
}
