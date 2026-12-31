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
static Box handTarget={0,0,0,0};
static void qa();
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
 const bool ownPreparation=!siegeActive||(!Siege::swapped&&Siege::phase==0&&Siege::bannerAge>=Siege::BannerEnd);
 return active&&ownPreparation&&!defenseOn()&&!run.field.active&&gCastleTutorialStep>=CastleTutorial::Done&&
  !run.lost&&!run.attacking&&!run.choosing&&!entering()&&!introActive()&&!startEventActive()&&
  !spinFlying()&&!deckArriving()&&!automaticMerge.active()&&!waveTransition.active()&&combatHudEntry<0&&!pendingPass&&animation==0&&
  !quitPromptOpen&&!RewardPopup::open()&&!IsTurnPhaseAnnouncementActive()&&popUpCnt==0&&!isDemo&&
  (!review||getenv("CS_CREW_STRATEGY_REVIEW"));
}
static void rect(int out[4],const Box& b){out[0]=b.x;out[1]=b.y;out[2]=b.w;out[3]=b.h;}
void draw(){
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
 const int x=(int)(24*s),w=DX-2*x,h=(int)(206*s);
 card={x,DY-(int)(112*s),w,h};
 confirm=shown.lesson==CrewStrategyTutorial::CannonLesson?l.cannon:l.attack;
 acknowledgeBox={x+(w-(int)(176*s))/2,card.y-h+(int)(56*s),(int)(176*s),(int)(48*s)};
 int holes[2][4]={},count=1;
 rect(holes[0],blockBox(run.board[shown.source],l));
 if(!shown.ready){
  Block target=run.board[shown.source];target.x=shown.x;target.y=shown.y;
  rect(holes[1],blockBox(target,l));count=2;
 }else if((shown.lesson==CrewStrategyTutorial::InspireLesson||shown.lesson==CrewStrategyTutorial::ExposeLesson)&&shown.recipient>=0){
  rect(holes[1],blockBox(run.board[shown.recipient],l));count=2;
 }
 if(shown.ready){rect(holes[0],confirm);rect(holes[1],blockBox(run.board[shown.source],l));count=2;}
 handTarget=shown.ready?confirm:blockBox(run.board[shown.source],l);
 DrawCrewStrategySpotlight(holes,acknowledged?count:0,age-.65f,!shown.ready);
 if(acknowledged&&shown.ready){
  const auto& source=run.board[shown.source];const int alpha=m_lgrpAlpha;
  SetAlpha(18+(int)(10*(.5f+.5f*std::sin(age*5))));
  footprintOutline(source,blockBox(source,l),0xFFE47A,std::max(1,(int)(2*s)));
  for(const auto& target:run.board)if(run.linkedTo(source,target))footprintOutline(target,blockBox(target,l),0xFFE47A,std::max(1,(int)(2*s)));
  SetAlpha(alpha);
 }
 DrawRenewalPanel(card.x,card.y,card.w,card.h,0x172C37,0xD8BB73);
 const char* title=CrewStrategyTutorial::title(shown.lesson);
 const int npc=shown.actor>=0?crewData[shown.actor*CREWDATASIZE+CREWDATA_TYPE]:-1;
 const std::string actor=npc>=0?textId[TEXT_MONSTERNAME_START+npc]:"";
 std::string text=actor+"\n";
 if(!shown.ready){
  text+=u8"\ube5b\ub098\ub294 \uc790\ub9ac\ub85c \uc62e\uaca8 \ubcf4\uc138\uc694.\n\ub2ff\uc740 \uc8fc \uc7a5\ube44 \uc804\ubd80\uc5d0 \ud6a8\uacfc\uac00 \uc5f0\uacb0\ub429\ub2c8\ub2e4.";
 }else text+=CrewStrategyTutorial::description(shown.lesson);
 DrawUiTextBox(title,card.x+(int)(12*s),card.y-(int)(8*s),card.w-(int)(24*s),(int)(34*s),0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Large));
 DrawUiTextBox(text.c_str(),card.x+(int)(12*s),card.y-(int)(46*s),card.w-(int)(24*s),(int)(98*s),0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Small));
 if(!acknowledged){
  UiAction::Button ok;ok.surface=UiAction::Raised;ok.fill=0x6DBD3C;ok.text=u8"확인";ok.pressed=acknowledgeFinger>=0;
  DrawUiActionButton(acknowledgeBox.x,acknowledgeBox.y,acknowledgeBox.w,acknowledgeBox.h,ok);
 }else{
  const char* instruction=!shown.ready?u8"동료를 안내된 자리로 옮기세요.":shown.lesson==CrewStrategyTutorial::CannonLesson?u8"빛나는 대포 버튼을 누르세요.":u8"빛나는 공격 버튼을 누르세요.";
  DrawUiTextBox(instruction,card.x+(int)(12*s),card.y-(int)(148*s),card.w-(int)(24*s),(int)(46*s),0xF7D47E,UiTextSizeZoom(PixelTextStyle::Small));
 }
 visible=true;
}
bool touch(int phase,int id,float x,float y){
 if(phase==0||phase==2||phase==3)plannedAt=std::chrono::steady_clock::time_point();
 if(acknowledgeFinger>=0){
  if(id==acknowledgeFinger&&(phase==2||phase==3)){
   if(phase==2&&acknowledgeBox.has(x,y)){acknowledged=true;PlayMusic(M_BUTTON);}
   acknowledgeFinger=-1;
  }
  return true;
 }
 if(deferred||!available()||phase!=0||shown.lesson<0)return false;
 if(!visible)return !layout().board.has(x,y)&&!layout().exit.has(x,y);
 if(!acknowledged){if(acknowledgeBox.has(x,y))acknowledgeFinger=id;return true;}
 if(card.has(x,y))return true;
 const auto l=layout();
 if(l.exit.has(x,y))return false;
 if(l.board.has(x,y))return false;
 const auto fresh=CrewStrategyTutorial::choose(run,stats,gCastleTutorialHints);
 if(shown.ready&&fresh.lesson==shown.lesson&&fresh.ready&&confirm.has(x,y)){
  armed=true;return false; // The normal Core release must commit the real action.
 }
 return true;
}
static void qa(){
 static int phase=0,frames=0,rowFrames=0,expectedRow=-1,ackHints=0;static std::string inventory,ackRun;static float beforeX=0,beforeY=0;static bool movedActor=false;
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
  char line[160];snprintf(line,sizeof(line),"OBS isolated %s fixture crew=%d; actual action metadata; directly placed cards, no acquisition evidence",mode.c_str(),run.board.front().crew);reviewTrace(line);
  phase=1;return;
 }
 if(++frames>3600){reviewTrace("FAIL crew strategy tutorial timeout");phase=9;return;}
 if(!visible&&phase!=5)return;
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
 if(!core)return;
 const auto pointer=[&](int event,float x,float y){cocos2d::Touch t;t.setTouchInfo(976,x,DY-y);if(event==0)core->onTouchBegan(&t,nullptr);else if(event==1)core->onTouchMoved(&t,nullptr);else core->onTouchEnded(&t,nullptr);};
 if(phase==1){
  if(std::chrono::duration<float>(std::chrono::steady_clock::now()-appeared).count()<1.f)return;
  reviewCapture("crew-lesson-first");phase=2;return;
 }
 if(phase==2){
  if(shown.lesson!=lesson){reviewTrace("FAIL representative lesson selection");phase=9;return;}
  if(!acknowledged){
   ackHints=gCastleTutorialHints;ackRun=run.encode();
   const float x=acknowledgeBox.x+acknowledgeBox.w*.5f,y=acknowledgeBox.y-acknowledgeBox.h*.5f;
   pointer(0,x,y);pointer(2,x,y);
   phase=22;
   return;
  }
  if(!shown.ready){
   movedActor=run.board[shown.source].family<Roles;beforeX=deckSeatX[0];beforeY=deckSeatY[0];
   const auto l=layout();const auto& b=run.board[shown.source];
   const float x=l.board.x+(b.x+.5f)*l.cell,y=l.board.y-(b.y+.5f)*l.cellH;
   const float tx=l.board.x+(shown.x+.5f)*l.cell,ty=l.board.y-(shown.y+.5f)*l.cellH;
   pointer(0,x,y);pointer(1,(x+tx)*.5f,(y+ty)*.5f);pointer(1,tx,ty);pointer(2,tx,ty);
   phase=3;return;
  }
  phase=3;
 }
 if(phase==22){
  if(!acknowledged)return;
  reviewTrace(gCastleTutorialHints==ackHints&&run.encode()==ackRun?"PASS confirm reads explanation without completing or spending the required action":"FAIL confirm completed the lesson");
  phase=2;return;
 }
 if(phase==3){
  if(!shown.ready)return;
  if(!TutorialPointer::ready(std::chrono::duration<float>(std::chrono::steady_clock::now()-appeared).count()-.65f,!touchDisable&&!IsTurnPhaseAnnouncementActive()))return;
  if(lesson>=CrewStrategyTutorial::EquipmentLesson){reviewTrace("PASS Core drag establishes actual equipment or multiple recipient links");reviewCapture("crew-lesson-ready");phase=4;return;}
  if(lesson==CrewStrategyTutorial::InspireLesson||lesson==CrewStrategyTutorial::ExposeLesson){
   reviewTrace(CrewStrategyTutorial::boostsWeapon(run,stats,shown.actor)?"PASS actual Core drag establishes real next-weapon buff":"FAIL Core drag did not establish buff");
   if(movedActor)reviewTrace(std::abs(deckSeatX[0]-beforeX)+std::abs(deckSeatY[0]-beforeY)>1?"PASS column move changes the actual companion world position":"FAIL companion world position did not follow its grid block");
  }else reviewTrace("PASS representative lesson uses actual combat eligibility");
  const auto l=layout();int actorIndex=-1;
  for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family<Roles&&run.board[i].crew==shown.actor){actorIndex=i;break;}
  if(actorIndex<0){reviewTrace("FAIL representative disappeared after movement");phase=9;return;}
  const Block b=run.board[actorIndex];
  for(int row=0;row<run.shape.height;++row){
   if(row==b.y)continue;Run trial=run;trial.board[actorIndex].y=row;
   if(!trial.boardResolved())continue;
   if(!CrewStrategyTutorial::eligible(lesson,trial,stats,trial.board[actorIndex]))continue;
   if((lesson==CrewStrategyTutorial::InspireLesson||lesson==CrewStrategyTutorial::ExposeLesson)&&!CrewStrategyTutorial::boostsWeapon(trial,stats,shown.actor))continue;
   beforeX=deckSeatX[0];beforeY=deckSeatY[0];
   const float x=l.board.x+(b.x+.5f)*l.cell,y=l.board.y-(b.y+.5f)*l.cellH,ty=l.board.y-(row+.5f)*l.cellH;
   pointer(0,x,y);pointer(1,x,(y+ty)*.5f);pointer(1,x,ty);pointer(2,x,ty);rowFrames=0;expectedRow=row;phase=31;return;
  }
  reviewTrace("PASS linked formation retains its required adjacent position");reviewCapture("crew-lesson-ready");phase=4;return;
 }
 if(phase==31){
  if(++rowFrames<5)return; // Core commits queued pointer releases on the next main-loop update.
  if(!shown.ready)return;
  int actualRow=-1;for(const auto& b:run.board)if(b.family<Roles&&b.crew==shown.actor){actualRow=b.y;break;}
  char rowTrace[160];snprintf(rowTrace,sizeof(rowTrace),"OBS row move expected=%d actual=%d world_before=%.2f world_after=%.2f",expectedRow,actualRow,beforeY,deckSeatY[0]);reviewTrace(rowTrace);
  reviewTrace(actualRow==expectedRow?"PASS Core release commits actual grid row":"FAIL actual grid row did not move");
  reviewTrace(std::abs(deckSeatY[0]-beforeY)<.01f?"PASS Core row drag preserves shared ground baseline":"FAIL row drag lifted companion off ground");
  reviewTrace(std::abs(deckSeatX[0]-beforeX)>1?"PASS Core row drag separates companion within its column":"FAIL same-column companion position collapsed");
  reviewCapture("crew-lesson-ready");phase=4;return;
 }
 if(phase==4){
  reviewTrace(handTarget.x==confirm.x&&handTarget.y==confirm.y&&handTarget.w==confirm.w&&handTarget.h==confirm.h?"PASS ready lesson hand targets the actual action button":"FAIL ready lesson hand targets equipment");
  const int hints=gCastleTutorialHints;const auto before=run.encode();
  pointer(0,card.x+card.w*.8f,card.y-card.h+30);pointer(2,card.x+card.w*.8f,card.y-card.h+30);
  reviewTrace(gCastleTutorialHints==hints&&run.encode()==before?"PASS former later area cannot skip or acknowledge the lesson":"FAIL lesson skipped without action");
  const float x=confirm.x+confirm.w*.5f,y=confirm.y-confirm.h*.5f;
  pointer(0,x,y);pointer(2,x,y);phase=5;return;
 }
 if(phase==5){
  if(run.attacking||armed)return;
  const int hints=gCastleTutorialHints;
  CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::Done,(hints&255)|(((hints>>8)&CrewStrategyTutorial::LessonMask)<<8));
  reviewTrace(gCastleTutorialHints&CrewStrategyTutorial::bit(lesson)?"PASS Core release acknowledges lesson and survives byte reconstruction":"FAIL lesson acknowledgement");
  reset();
  reviewTrace(CrewStrategyTutorial::choose(run,stats,gCastleTutorialHints).lesson<0?"PASS acknowledged lesson does not repeat on restart":"FAIL lesson repeats");
  reviewTrace(QAAccountSnapshot()==inventory&&run.battleEnergy==4?"PASS actual tutorial action spends exactly one energy and preserves ownership":"FAIL guide changed ownership or action cost");
  phase=9;deferred=true;visible=false;
  if(std::getenv("CS_FORMATION_GROUND_REVIEW"))reviewCapture("formation-ground-settled");
  reviewTrace("DONE crew strategy tutorial");
 }
}
}
void CrewStrategyTutorialActionResolved(){CrewStrategyGuide::resolved();}
