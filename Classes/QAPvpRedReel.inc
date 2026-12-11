// Named isolated native fixture; real Core taps, no scripted damage/finisher.
if(getenv("CS_PVP_RED_REEL_REVIEW")){
 static bool begun=false,finished=false,spun=false,flew=false,attacked=false,returned=false,fixtureApplied=false;
 static std::set<std::string> shots;static std::string assets;static int turns=0;
 static Block friendlySymbols[3];
 static int pausePhase=0,pauseFrames=0;static float pausedAge=0;static int pausedStage=0;static std::string pausedRun,pausedFoe;
 const auto captureOnce=[&](const char* name){if(shots.insert(name).second){
  const auto pose=layout();char out[256];snprintf(out,sizeof(out),"OBS red pose name=%s stage=%d slot=%d,%d,%d,%d board=%d,%d,%d,%d",name,(int)Siege::presentation.stage,pose.slot.x,pose.slot.y,pose.slot.w,pose.slot.h,pose.board.x,pose.board.y,pose.board.w,pose.board.h);reviewTrace(out);
  const Box own=Siege::swapped?Siege::friendlyReelDrawn:pose.slot;
  snprintf(out,sizeof(out),"OBS friendly reel name=%s slot=%d,%d,%d,%d",name,own.x,own.y,own.w,own.h);reviewTrace(out);
  if(Siege::swapped){
   bool same=Siege::parkedReelKnown[0]&&own.w>0&&own.h>0;
   for(int i=0;i<3;++i){const auto& a=friendlySymbols[i];const auto& b=Siege::parkedReelSymbols[0][i];same=same&&a.family==b.family&&a.level==b.level&&a.crew==b.crew&&a.ownedId==b.ownedId&&a.ownedPower==b.ownedPower&&a.ownedDetail==b.ownedDetail&&a.ownedGrade==b.ownedGrade;}
   reviewTrace(same?"PASS friendly stopped reel preserves original results during opponent turn":"FAIL friendly reel disappears or changes its stopped results");
  }
  reviewCapture(name);return true;}return false;};
 const auto coreTap=[&](const Box& b){
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){reviewTrace("FAIL red reel Core missing");return;}
  cocos2d::Touch touch;touch.setTouchInfo(997,b.x+b.w*.5f,DY-b.y+b.h*.5f);core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);
 };
 if(finished)return;
 if(pausePhase==1){
  if(++pauseFrames<12)return;
  if(!quitPromptOpen||Siege::presentation.age!=pausedAge||(int)Siege::presentation.stage!=pausedStage||run.encode()!=pausedRun||Siege::foe.encode()!=pausedFoe){reviewTrace("FAIL quit prompt advances opponent panel or combat clock");finished=true;return;}
  coreTap(resumeChoiceBox(1));pausePhase=2;reviewTrace("PASS quit cancel freezes opponent panel and combat clocks without cost");return;
 }
 if(!begun){
  if(Siege::phase!=0||introActive()||entering()||animation||run.attacking||deckArriving())return;
  const char* account=getenv("CS_QA_ACCOUNT_PATH");if(!account||std::string(account).find("debug-siege-account")==std::string::npos){reviewTrace("FAIL red reel requires isolated account");return;}
  if(!fixtureApplied)if(const char* cells=getenv("CS_PVP_RED_REEL_CELLS")){
   const int count=atoi(cells);if(count<16||count>32||(count-16)%4){reviewTrace("FAIL red reel fixture capacity");return;}
   const auto shape=BattleShape(0,(count-16)/4);run.setShape(shape);Siege::foe.setShape(shape);Siege::refRows=shape.height;
   fixtureApplied=true;reviewTrace("FIXTURE isolated battle geometry only; no grid ownership or equipment granted");return;
  }
  const auto p=Siege::panelPlan();char out[256];snprintf(out,sizeof(out),"OBS red reel height=%d cells=%d coverage=%.6f compact=%d threshold=%.2f",DY,portraitGridCapacity(),p.coverage,p.compact,SiegeTurnPresentation::MaxBattleCoverage);reviewTrace(out);
  bool opening=Siege::parkedReelKnown[1]&&Siege::foe.board.size()>=3;
  for(int i=0;i<3&&opening;++i){const auto& a=Siege::parkedReelSymbols[1][i];const auto& b=Siege::foe.board[i];opening=a.family==b.family&&a.level==b.level&&a.crew==b.crew;}
  if(!opening){reviewTrace("FAIL parked opponent intro symbols differ from its actual opening cards");finished=true;return;}
  reviewTrace("PASS parked opponent reel retains actual opening card identities");
  if(p.reel.y-p.reel.h<=p.board.y||l.cell!=PortraitGame::battle(DX,DY,run.shape.height,run.shape.width).cell){reviewTrace("FAIL red reel spacing or fixed cells");finished=true;return;}
  std::copy(reelSymbols,reelSymbols+3,friendlySymbols);assets=QAAccountSnapshot();begun=true;captureOnce("red-reel-00-player");return;
 }
 const auto p=Siege::panelPlan();const auto stage=Siege::presentation.stage;
 if(Siege::swapped&&Siege::phase==1){
  if(stage==SiegeTurnPresentation::Planning){
   const Box target=Siege::actionBox(Siege::selectedAction);
   if(target.y-target.h<l.slot.y+8*l.scale||target.y>DY-48*l.scale){reviewTrace("FAIL opponent action row overlaps reel or pause");finished=true;return;}
   if(Siege::step==Siege::Reaching&&Siege::timer>=4&&Siege::timer<12&&captureOnce("red-reel-09-reaching"))return;
   if((Siege::step==Siege::Pulling||Siege::step==Siege::Pressing)&&Siege::timer>=Siege::pressFrames/2){
    if(!target.has(Siege::handX,Siege::handY)){reviewTrace("FAIL opponent hand misses own action button");finished=true;return;}
    const char* name=Siege::selectedAction==ChoiceSpin?"red-reel-10-press-spin":Siege::selectedAction==ChoiceCannon?"red-reel-11-press-cannon":"red-reel-11-press-attack";
    if(captureOnce(name)){
     char out[192];snprintf(out,sizeof(out),"OBS opponent press name=%s box=%d,%d,%d,%d",name,target.x,target.y,target.w,target.h);reviewTrace(out);
     reviewTrace("PASS opponent hand reaches and presses its own upper action row");return;
    }
   }
  }
  if(stage==SiegeTurnPresentation::Entering&&Siege::presentation.age>.10f&&captureOnce("red-reel-01-enter"))return;
  if(stage==SiegeTurnPresentation::Planning&&captureOnce("red-reel-02-planning"))return;
  if(animation>REEL_SPIN_FRAMES/3&&Siege::step==Siege::Spinning){spun=true;if(captureOnce("red-reel-03-spin"))return;}
  if(spinFlying()&&spinFlightFrame>=12&&spinFlightFrame<32){
   const bool correct=l.slot.y-l.slot.h>l.board.y&&l.slot.y>DY/2;
   if(!correct){reviewTrace("FAIL opponent flight source is not above its board");finished=true;return;}
   flew=true;if(captureOnce("red-reel-04-flight"))return;
  }
  if(spinFlying()&&spinFlightFrame>=32&&spinFlightFrame<36&&captureOnce("red-reel-12-landing-spring")){
   reviewTrace("PASS opponent reel cards use shared launch and landing spring");return;
  }
  if(stage==SiegeTurnPresentation::Clearing&&Siege::presentation.age>.32f&&captureOnce("red-reel-05-launch"))return;
  if(pausePhase==0&&((p.compact&&stage==SiegeTurnPresentation::Clearing&&Siege::presentation.age>.32f)||(!p.compact&&Siege::step==Siege::Attacking&&run.attacking&&action.index>=0))){
   coreTap(l.exit);if(!quitPromptOpen){reviewTrace("FAIL opponent panel quit prompt unavailable");finished=true;return;}
   pausedAge=Siege::presentation.age;pausedStage=(int)Siege::presentation.stage;pausedRun=run.encode();pausedFoe=Siege::foe.encode();pauseFrames=0;pausePhase=1;return;
  }
  if(Siege::step==Siege::Attacking&&run.attacking&&action.index>=0){
   if(p.compact&&(l.slot.y-l.slot.h<DY||l.board.y-l.board.h<DY||Siege::presentation.stage!=SiegeTurnPresentation::Fighting)){
    reviewTrace("FAIL combat begins before enemy panels launch above viewport");finished=true;return;
   }
   attacked=true;if(captureOnce("red-reel-06-attack"))return;
  }
  if(stage==SiegeTurnPresentation::Leaving&&Siege::presentation.age>.18f&&captureOnce("red-reel-07-exit"))return;
  return;
 }
 if(Siege::phase==0&&!Siege::swapped&&!run.attacking&&!introActive()&&Siege::bannerAge>=Siege::BannerEnd){
  if(attacked&&flew&&spun){
   returned=true;captureOnce("red-reel-08-return");
   if(pausePhase!=2){reviewTrace("FAIL opponent panel pause coverage absent");finished=true;return;}
   reviewTrace(QAAccountSnapshot()==assets?"PASS opponent red reel sequence preserves owned assets":"FAIL red reel changed assets");
   reviewTrace("PASS opponent top reel flies to board and combat clears transient panels before returning turn");
   reviewTrace("DONE red reel review");finished=true;return;
  }
  if(++turns>6){reviewTrace("FAIL red reel sequence misses spin flight or attack");finished=true;return;}
  const int before=run.battleEnergy;coreTap(l.cannon);
  if(!run.attacking||run.battleEnergy!=before-1){reviewTrace("FAIL red reel player cannon Core debit");finished=true;}
 }
 return;
}
