namespace CrewStrategyGuide {
using CrewStrategyTutorial::Plan;
static Plan shown;
static bool deferred=false,visible=false,armed=false,acknowledged=false;
static int acknowledgeFinger=-1;
static long long owner=-1;
static std::chrono::steady_clock::time_point appeared;
static std::chrono::steady_clock::time_point plannedAt;
static Plan cached;
static Box card={0,0,0,0},confirm={0,0,0,0},acknowledgeBox={0,0,0,0};
static void qa();
static void freeActionQa();
void reset(){shown=cached=Plan();plannedAt=std::chrono::steady_clock::time_point();deferred=visible=armed=acknowledged=false;acknowledgeFinger=-1;owner=gNetUserId;}
void resolved(){
 if(!armed||shown.lesson<0||run.passing)return;
 bool performed=false;int recipients=0;
 const Block* source=shown.source>=0&&shown.source<(int)run.board.size()?&run.board[shown.source]:nullptr;
 for(int i=0;i<run.nextShot&&i<(int)run.shots.size();++i){
  const auto& shot=run.shots[i];
  if(!shot.skillActive)continue;
  if(shown.lesson==CrewStrategyTutorial::EquipmentLesson){performed|=source&&run.linkedTo(*source,shot.block);continue;}
  const bool own=source&&shot.block.x==source->x&&shot.block.y==source->y&&shot.block.crew==shown.actor;
  if(own&&shot.linkX>=0)++recipients;
  performed|=shown.lesson==CrewStrategyTutorial::CannonLesson?shot.block.family<0:own;
 }
 if(shown.lesson==CrewStrategyTutorial::MultiLinkLesson)performed=recipients>=2;
 armed=false;
 if(!performed){shown=cached=Plan();plannedAt=std::chrono::steady_clock::time_point();return;}
 if(review)gCastleTutorialHints|=CrewStrategyTutorial::bit(shown.lesson);
 else {CastleTutorialHintMark(CrewStrategyTutorial::bit(shown.lesson));NetCheckpoint();}
 deferred=true;visible=false;
}
static bool available(){
 if(!review||!getenv("CS_CREW_STRATEGY_REVIEW"))return false;
 const bool ownPreparation=!siegeActive||(!Siege::swapped&&Siege::phase==0&&Siege::bannerAge>=Siege::BannerEnd);
 return active&&ownPreparation&&!defenseOn()&&!run.field.active&&gCastleTutorialStep>=CastleTutorial::Done&&
  !run.lost&&!run.attacking&&!run.choosing&&!entering()&&!introActive()&&!startEventActive()&&
  !spinFlying()&&!deckArriving()&&!automaticMerge.active()&&!waveTransition.active()&&combatHudEntry<0&&!pendingPass&&animation==0&&
  !quitPromptOpen&&!RewardPopup::open()&&!IsTurnPhaseAnnouncementActive()&&!combatTurnText.visible()&&!bossArrivalVisible()&&run.battleEnergy>1&&popUpCnt==0&&!isDemo&&
  (!review||getenv("CS_CREW_STRATEGY_REVIEW"));
}
void draw(){
 if(review&&getenv("CS_TUTORIAL_FREE_ACTION_REVIEW")){freeActionQa();return;}
 if(review&&getenv("CS_CREW_STRATEGY_REVIEW"))qa();
 if(owner!=gNetUserId)reset();
 visible=false;
 if(deferred||!available())return;
 // Wait until the player's release is committed before choosing or completing a lesson.
 if(finger>=0||picked>=0)return;
 const auto now=std::chrono::steady_clock::now();
 if(std::chrono::duration<float>(now-plannedAt).count()>=.15f){
  cached=CrewStrategyTutorial::choose(run,stats,gCastleTutorialHints);plannedAt=now;
 }
 const Plan next=cached;
 if(next.lesson<0){shown=cached=Plan();armed=false;return;} // No eligible action: do not trap a changed formation or mark it learned.
 if(next.source<0||next.source>=(int)run.board.size()){plannedAt=std::chrono::steady_clock::time_point();return;}
 if(shown.lesson>=0&&next.lesson!=shown.lesson){shown=next;appeared=now;} // An edited formation must retain a usable guide.
 if(shown.lesson<0){shown=next;appeared=std::chrono::steady_clock::now();}
 else shown=next;
 const float age=std::chrono::duration<float>(std::chrono::steady_clock::now()-appeared).count();
 if(age<.65f)return;
 const auto l=layout();const float s=l.scale;
 const int x=(int)(24*s),w=DX-2*x,h=(int)(164*s);
 // An optional tip must never cover battle-deck cells on a compact viewport.
 if(DY-(int)(112*s)-h<l.board.y+(int)(8*s))return;
 card={x,DY-(int)(112*s),w,h};
 confirm=shown.lesson==CrewStrategyTutorial::CannonLesson?l.cannon:l.attack;
 acknowledgeBox={x+(w-(int)(176*s))/2,card.y-h+(int)(56*s),(int)(176*s),(int)(48*s)};
 // After onboarding this is optional information, never a dimming mask or action hand.
 DrawRenewalPanel(card.x,card.y,card.w,card.h,0x172C37,0xD8BB73);
 const char* title=u8"동료 활용 팁 · 선택 안내";
 const std::string text=CrewStrategyTutorial::description(shown.lesson);
 DrawUiTextBox(title,card.x+(int)(12*s),card.y-(int)(8*s),card.w-(int)(24*s),(int)(34*s),0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Large));
 DrawUiTextBox(text.c_str(),card.x+(int)(12*s),card.y-(int)(42*s),card.w-(int)(24*s),(int)(64*s),0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Small));
 {
  UiAction::Button ok;ok.surface=UiAction::Raised;ok.fill=0x6DBD3C;ok.text=u8"닫기";ok.pressed=acknowledgeFinger>=0;
  DrawUiActionButton(acknowledgeBox.x,acknowledgeBox.y,acknowledgeBox.w,acknowledgeBox.h,ok);
 }
 visible=true;
}
bool touch(int phase,int id,float x,float y){
 if(phase==0||phase==2||phase==3)plannedAt=std::chrono::steady_clock::time_point();
 if(acknowledgeFinger>=0){
  if(id==acknowledgeFinger&&(phase==2||phase==3)){
   if(phase==2&&acknowledgeBox.has(x,y)){acknowledged=true;deferred=true;visible=false;armed=false;PlayMusic(M_BUTTON);}
   acknowledgeFinger=-1;
  }
  return true;
 }
 if(!available()||phase!=0||shown.lesson<0)return false;
 if(!deferred&&visible&&acknowledgeBox.has(x,y)){acknowledgeFinger=id;return true;}
 if(!deferred&&visible&&card.has(x,y))return true;
 const auto fresh=CrewStrategyTutorial::choose(run,stats,gCastleTutorialHints);
 if(shown.ready&&fresh.lesson==shown.lesson&&fresh.ready&&confirm.has(x,y)){
  armed=true; // Observe a freely chosen real action; never require that action.
 }
 return false; // Supplies, cannon, attack, placement and exit all retain normal input.
}
static void freeActionQa(){
 static int phase=0,index=0,frames=0,energy=0,chosenAction=-1;static long long wallet=0;static Run fixture;static Stats fixtureStats;
 static const int lessons[]={CastleTutorial::Spin,CastleTutorial::Merge,CastleTutorial::Attack,CastleTutorial::Cannon};
 if(reviewCapturePending||phase==9)return;
 if(++frames>6000){reviewTrace("FAIL freely chosen tutorial actions timed out");phase=9;return;}
 if(phase==0){
  crewSkillSampleReset(1);run.stage=1;run.campaignStage=1;run.wave=0;
  run.enemyHp=run.enemyMax=1000000;run.setVitals(1000,100);run.lives=1000;run.guard=0;
  const Run original=run;run.stage=0;run.campaignStage=-1;run.wave=1;run.enemyHp=123;run.enemyMax=1000;
  run.board.erase(std::remove_if(run.board.begin(),run.board.end(),[](const Block& b){return b.family<Roles;}),run.board.end());
  CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::Cannon,0);
  const auto paid=run.encode();MergeTutorial::beginBattle();
  reviewTrace(run.encode()==paid?"PASS resumed cannon lesson preserves paid enemy health and journal":"FAIL resume replayed spawn preparation");
  run=original;
  fixture=run;fixtureStats=stats;phase=1;
 }
 if(phase==1){
  if(index>=4){reviewTrace("DONE freely chosen tutorial actions");phase=9;return;}
  run=fixture;stats=fixtureStats;animation=0;pendingPass=false;spinFlightFrame=-1;automaticMerge=AutomaticMerge();
  CastleTutorialLoadSaved(CastleTutorial::Version,lessons[index],0);
  MergeTutorial::explainedStep=-1;MergeTutorial::heldFinger=-1;MergeTutorial::heldSkip=false;
  const auto l=layout();MergeTutorial::lastAllyPlate=l.heart;
  phase=2;return;
 }
 if(phase==2){
  if(!CastleTutorialReadable())return;
  const auto l=layout();const auto saved=run.encode();const int hints=gCastleTutorialHints;
  bool free=true;
  for(const Box& b:{l.attack,l.cannon,l.spin,l.lever}){
   const float x=b.x+b.w*.5f,y=b.y-b.h*.5f;
   free=free&&!MergeTutorial::earlyTouch(0,974,x,y)&&!MergeTutorial::gate(0,x,y);
  }
  char line[120];snprintf(line,sizeof(line),"%s lesson=%d explained guide releases all three actions without changing paid state",free&&run.encode()==saved&&gCastleTutorialHints==hints?"PASS":"FAIL",lessons[index]);reviewTrace(line);
  const int action=lessons[index]==CastleTutorial::Spin?0:lessons[index]==CastleTutorial::Cannon?1:lessons[index]==CastleTutorial::Attack?2:-1;
  if(action<0){++index;phase=1;return;}
  char name[60];snprintf(name,sizeof(name),"tutorial-free-actions-%d",lessons[index]);reviewCapture(name);
  chosenAction=action;phase=4;return;
 }
 if(phase==4){
  const auto l=layout();energy=run.battleEnergy;wallet=robin.heart;
  MergeTutorial::tapBox(chosenAction==0?l.attack:chosenAction==1?l.spin:l.cannon);phase=3;return;
 }
 if(phase==3){
  if(MergeTutorial::animating()||pendingPass)return;
  if(run.battleEnergy==energy)return;
  reviewTrace(run.battleEnergy==energy-1&&robin.heart==wallet&&gCastleTutorialStep==lessons[index]&&!(gCastleTutorialHints&CastleTutorial::HintCrewSkill)?
   "PASS real Core alternate action spends one charge without forcing the suggested action or granting lesson hints":"FAIL alternate tutorial action changed accounting or falsely completed a skill lesson");
  ++index;phase=1;
 }
}
static void qa(){
 static int phase=0,frames=0,rowFrames=0,expectedRow=-1,ackHints=0,freeEnergy=0;static long long freeWallet=0;static std::string inventory,ackRun;static float beforeX=0,beforeY=0;
 if(reviewCapturePending||phase==9)return;
 const std::string mode=getenv("CS_CREW_STRATEGY_REVIEW");
 int lesson=-1;
 for(int i=0;i<CrewStrategyTutorial::Count;++i)if(mode==CrewStrategyTutorial::key(i))lesson=i;
 if(lesson<0){reviewTrace("FAIL unknown crew strategy lesson");phase=9;return;}
 if(phase==0){
  reset();gCastleTutorialStep=CastleTutorial::Done;
  gCastleTutorialHints=(gCastleTutorialHints&255)|(CrewStrategyTutorial::SaveMask&~255&~CrewStrategyTutorial::bit(lesson));
  inventory=QAAccountSnapshot();
  crewSkillSampleReset(1);
  run.setVitals(1000,100);stats.realVitals=true;run.lives=500;run.guard=0;
  run.configureMonster(ENEMY_SNAIL);
  bool found=false;
  if(lesson==CrewStrategyTutorial::EquipmentLesson||lesson==CrewStrategyTutorial::MultiLinkLesson){
   Block source;source.family=lesson==CrewStrategyTutorial::EquipmentLesson?Gloves:MergeTrees::Role(0);source.crew=source.family==Gloves?-1:0;source.x=source.y=0;
   Block target;target.family=Sword;target.x=2;target.y=0;target.visualW=target.visualH=1;target.geometryExplicit=true;
   run.board={source,target};
   if(lesson==CrewStrategyTutorial::MultiLinkLesson){target.y=1;run.board.push_back(target);}
   found=CrewStrategyTutorial::choose(run,stats,gCastleTutorialHints).lesson==lesson;
  }
  for(int c=0;c<64&&!found&&lesson<CrewStrategyTutorial::EquipmentLesson;++c){
   stats.crew[c]=detailCrewStats(c,1,20,ROBIN);
   Block b;b.crew=c;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);b.x=b.y=0;
   Block sword;sword.family=lesson==CrewStrategyTutorial::HealLesson||lesson==CrewStrategyTutorial::ShieldLesson||lesson==CrewStrategyTutorial::CannonLesson?Armor:Sword;sword.level=1;sword.x=2;sword.y=0;
   run.board={b,sword};
   if(!run.boardResolved())continue;
   if(CrewStrategyTutorial::choose(run,stats,gCastleTutorialHints).lesson==lesson){found=true;break;}
  }
  if(!found){reviewTrace("FAIL no authored representative for actual strategic action");phase=9;return;}
  const auto completedRun=run.encode();
  MergeTutorial::beginBattle();
  reviewTrace(gCastleTutorialStep==CastleTutorial::Done&&run.encode()==completedRun?"PASS completed tutorial never re-enters mandatory first-action lessons":"FAIL completed tutorial was rearmed");
  const int oldStory=robin.railStory,oldCampaign=run.campaignStage,oldStage=run.stage,oldWave=run.wave,oldHints=gCastleTutorialHints;
  robin.railStory=RailStoryModel::Complete;run.campaignStage=1;
  gCastleTutorialHints|=CastleTutorial::HintCrewReward|CastleTutorial::HintCrewMenu;
  CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::CrewSkill,gCastleTutorialHints);
  const auto laterRun=run.encode();MergeTutorial::beginBattle();
  reviewTrace(gCastleTutorialStep==CastleTutorial::Done&&run.encode()==laterRun?"PASS legacy later-sortie guide repair preserves full paid run":"FAIL legacy post-tutorial replay remains gated");
  run.campaignStage=0;run.stage=0;run.wave=CastleTutorial::CompletionWave;
  CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::CrewSkill,gCastleTutorialHints);
  const auto firstRun=run.encode();MergeTutorial::beginBattle();
  reviewTrace(gCastleTutorialStep==CastleTutorial::Goal&&run.encode()==firstRun?"PASS unfinished first boss stays resumable without a crew lesson":"FAIL genuine unfinished battle was changed");
  robin.railStory=oldStory;run.campaignStage=oldCampaign;run.stage=oldStage;run.wave=oldWave;
  CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::Done,oldHints);
  char line[160];snprintf(line,sizeof(line),"OBS isolated %s fixture crew=%d; actual action metadata; directly placed cards, no acquisition evidence",mode.c_str(),run.board.front().crew);reviewTrace(line);
  phase=1;return;
 }
 if(++frames>1200){reviewTrace("FAIL optional strategy help timeout");phase=9;return;}
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
 if(!core)return;
 const auto pointer=[&](int event,float x,float y){cocos2d::Touch t;t.setTouchInfo(976,x,DY-y);if(event==0)core->onTouchBegan(&t,nullptr);else if(event==1)core->onTouchMoved(&t,nullptr);else core->onTouchEnded(&t,nullptr);};
 if(phase==1){
  if(!visible||std::chrono::duration<float>(std::chrono::steady_clock::now()-appeared).count()<1.f)return;
  reviewCapture("crew-lesson-first");phase=2;return;
 }
 if(phase==2){
  const auto l=layout();bool free=true;
  for(const Box& action:{l.attack,l.cannon,l.spin}){
   const float x=action.x+action.w*.5f,y=action.y-action.h*.5f;
   free=free&&!touch(0,975,x,y)&&!touch(2,975,x,y);
  }
  const float boardX=l.board.x+l.cell*.5f,boardY=l.board.y-l.cellH*.5f;
  free=free&&!touch(0,975,boardX,boardY);
  reviewTrace(free?"PASS optional help passes attack cannon supplies and placement before dismissal":"FAIL completed tutorial still gates ordinary actions");
  ackHints=gCastleTutorialHints;ackRun=run.encode();inventory=QAAccountSnapshot();
  const float x=acknowledgeBox.x+acknowledgeBox.w*.5f,y=acknowledgeBox.y-acknowledgeBox.h*.5f;
  pointer(0,x,y);pointer(2,x,y);phase=3;return;
 }
 if(phase==3){
  if(!deferred)return;
  reviewTrace(!visible&&gCastleTutorialHints==ackHints&&run.encode()==ackRun&&QAAccountSnapshot()==inventory?
   "PASS Core close dismisses optional help without action cost progress or ownership changes":"FAIL optional help dismissal changed gameplay");
  if(getenv("CS_FORMATION_GROUND_REVIEW")){
   reviewCapture("crew-lesson-ready");
   const auto l=layout();int index=-1;for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family<Roles){index=i;break;}
   if(index<0){reviewTrace("FAIL no companion for grounding regression");phase=9;return;}
   const auto b=run.board[index];
   for(int row=0;row<run.shape.height;++row){if(row==b.y)continue;Run trial=run;trial.board[index].y=row;if(!trial.boardResolved())continue;
    beforeX=deckSeatX[index];beforeY=deckSeatY[index];expectedRow=row;
    const float x=l.board.x+(b.x+.5f)*l.cell,y=l.board.y-(b.y+.5f)*l.cellH,ty=l.board.y-(row+.5f)*l.cellH;
    pointer(0,x,y);pointer(1,x,(y+ty)*.5f);pointer(1,x,ty);pointer(2,x,ty);rowFrames=0;phase=4;return;
   }
   reviewTrace("FAIL no legal row for grounding regression");phase=9;return;
  }
  const auto l=layout();freeEnergy=run.battleEnergy;freeWallet=robin.heart;
  reviewTrace(run.canSpin()?"PASS supplies remain eligible as the first freely chosen action":"FAIL first-turn supplies unexpectedly unavailable");
  const float x=l.spin.x+l.spin.w*.5f,y=l.spin.y-l.spin.h*.5f;
  pointer(0,x,y);pointer(2,x,y);phase=5;return;
 }
 if(phase==5){
  if(animation>0||run.attacking||spinFlying()||deckArriving())return;
  if(run.battleEnergy==freeEnergy)return;
  reviewTrace(run.battleEnergy==freeEnergy-1&&robin.heart==freeWallet&&gCastleTutorialHints==ackHints?
   "PASS real Core first-turn supplies spends one charge without a forced attack":"FAIL optional help interfered with real first-turn supply action");
  reviewCapture("crew-lesson-ready");phase=9;reviewTrace("DONE crew strategy tutorial");return;
 }
 if(phase==4){
  if(++rowFrames<8)return;
  int index=-1;for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family<Roles){index=i;break;}
  reviewTrace(index>=0&&run.board[index].y==expectedRow&&std::abs(deckSeatY[index]-beforeY)<.01f?"PASS Core row drag preserves shared ground baseline":"FAIL optional help blocked ground row drag");
  reviewTrace(index>=0&&std::abs(deckSeatX[index]-beforeX)>1?"PASS Core row drag separates companion within its column":"FAIL optional help blocked world position update");
  reviewCapture("formation-ground-settled");phase=9;reviewTrace("DONE crew strategy tutorial");
 }

}
}
void CrewStrategyTutorialActionResolved(){CrewStrategyGuide::resolved();}
