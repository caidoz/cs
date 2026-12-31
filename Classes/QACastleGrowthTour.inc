// The persistent QA account supplies every cost; all mutations use Core input.
static bool castleGrowthTour(){
 const bool debugExpansion=getenv("CS_QA_DEBUG_EXPANSION")!=nullptr;
 const bool earnedExpansion=getenv("CS_QA_EARNED_EXPANSION")!=nullptr;
 const bool allAffordable=getenv("CS_QA_GROWTH_ALL_AFFORDABLE")!=nullptr;
 const bool startOnly=getenv("CS_QA_GROWTH_START_ONLY")!=nullptr;
 static int phase=0,hold=0,room=-1,level=0,jobs=0,attempts=0,entryWait=0;static long long gold=0,price=0;static UpgradeMaterial materials[2];static long long owned[2];static bool revealed=false;
 const bool marathon=getenv("CS_QA_MARATHON")!=nullptr;
 if(stepVisibleDrag())return false;
#if defined(_WIN32) && defined(_DEBUG)
 if(marathon&&(phase==10||phase==16)&&CastleConstructionBusy()&&!robin.castleConstruction.committed){
  const long long now=MC_knlCurrentTimeStamp(),remaining=robin.castleConstruction.until-now;
  if(remaining>2){auto& receipt=robin.castleConstruction;receipt.started-=remaining-2;receipt.until-=remaining-2;trace("FIXTURE shifted isolated paid construction receipt to two seconds remaining; production clock unchanged");}
 }
#endif
 if(hold>0){--hold;return false;}hold=marathon?8:24;
 if((phase==0||phase==1)&&resumePromptOpen){tapBox(resumeChoiceBox(0));trace("OBS growth probe declines copied unfinished sortie through Core");return false;}
 if((phase==0||phase==1)&&HeroUnlockPresentation::open()){if(HeroUnlockPresentation::age>=80)tap(HeroUnlockPresentation::Confirm);return false;}
 const auto check=[](bool ok,const char* pass,const char* fail){trace(ok?pass:fail);return ok;};
 if(RewardPopup::open()){
  if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});
  if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});
  else if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});
  return false;
 }
 if((phase==0||phase==1)&&popUpCnt&&curMenu!=MENU_CASTLE){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}
 if(phase==0&&startOnly&&CastleConstructionBusy()&&!robin.castleConstruction.committed){trace("OBS existing paid construction continues on its real deadline; no new job or cost");trace("PASS actual castle growth tour completes");return true;}
 if(phase==0){if((debugExpansion||earnedExpansion)&&CastleConstructionBusy()&&robin.castleConstruction.kind==CastleConstruction::Expansion){level=robin.castleConstruction.castle;phase=16;trace(earnedExpansion?"OBS resumed earned expansion receipt without funding or timer changes":"DEBUG resumed the existing paid expansion receipt without funding or timer changes");return false;}if(CastleConstructionPresentationActive()){if(debugExpansion||earnedExpansion)tap(1900000300);return false;}if((debugExpansion||earnedExpansion)&&CastleConstructionBusy())return false;
  if(debugExpansion){
#if defined(_WIN32) && defined(_DEBUG)
   const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("/output/rail-story/")==std::string::npos||std::string(path).find("debug-account-")==std::string::npos){trace("FAIL debug funding requires isolated debug account");return true;}
   if(!getenv("CS_QA_DEBUG_FUNDED_RESUME")){GetItem(ITEM_GOLD,0,0,0,1000000,false);
    for(int type:{ITEM_IRON,ITEM_WOOD,ITEM_CLOTH,ITEM_LEATHER})GetItem(type,1,0,0,10000,false);
    SaveGame();trace("DEBUG added gold=1000000 iron=10000 wood=10000 cloth=10000 leather=10000; no levels or timers changed");}
   else trace("DEBUG resumed funded fork without adding resources again");
#else
   trace("FAIL debug funding unavailable outside Windows Debug");return true;
#endif
  }
  char out[240];snprintf(out,sizeof(out),"OBS actual growth account gold=%lld hammer=%lld castle=%d clear=%d iron=%lld wood=%lld cloth=%lld leather=%lld",robin.gold,robin.hammer,robin.castle,robin.mergeStageCleared,(long long)GetItemCount(ITEM_IRON,0,0),(long long)GetItemCount(ITEM_WOOD,0,0),(long long)GetItemCount(ITEM_CLOTH,0,0),(long long)GetItemCount(ITEM_LEATHER,0,0));trace(out);
  gold=robin.gold;if(tap(TOUCH_FUNC_CASTLE_INCOME))trace("OBS claimed real elapsed castle production through Core input");phase=1;hold=180;return false;}
 if(phase==1){if(CastleVault::busy())return false;
  if(!tap(TOUCH_FUNC_POPUP_CASTLEMENU)){
   if(++entryWait<180)return false;
   char state[220];snprintf(state,sizeof(state),"OBS growth entry draw=%d menu=%d active=%d popups=%d resume=%d title=%.2f departure=%.2f",drawHandle,curMenu,active,popUpCnt,resumePromptOpen,titleLobbyClock,lobbyDepartureAge);trace(state);capture("qa-growth-entry-blocked");trace("FAIL castle menu input absent after real lobby readiness wait");return true;
  }
  entryWait=0;trace("PASS actual castle menu opens");phase=marathon&&robin.castle==18?5:2;return false;
 }
 if(phase==2){gold=robin.gold;if(!check(tap(TOUCH_FUNC_CASTLE_NEW_SELECT),"PASS expansion preview receives actual release","FAIL expansion preview absent"))return true;phase=3;return false;}
 if(phase==3){bool ready=CastleMenuModel::Unlocked(robin.castleProgress,robin.castle+1)&&robin.gold>=CastleMenuModel::GoldPrice(robin.castle+1)&&CastleRepair::healthy(robin.castleRepair);Box confirm;
  char out[220];snprintf(out,sizeof(out),"OBS expansion preview next=%d gold=%lld price=%lld prerequisites=%d duration=%d ready=%d",robin.castle+1,robin.gold,(long long)CastleMenuModel::GoldPrice(robin.castle+1),CastleMenuModel::Unlocked(robin.castleProgress,robin.castle+1),CastleConstruction::seconds(CastleConstruction::Expansion,robin.castle,0),ready);trace(out);
  check(robin.gold==gold,"PASS expansion inspection never spends","FAIL expansion preview spends");if(!ready)check(!RailStory::find(TOUCH_FUNC_CASTLE_NEW_CONFIRM,&confirm),"PASS unmet expansion prerequisite has no enabled confirmation","FAIL locked expansion accepts confirmation");capture("qa-real-expansion-preview");if(ready&&earnedExpansion){price=CastleMenuModel::GoldPrice(robin.castle+1);level=robin.castle;phase=14;}else phase=4;return false;}
 if(phase==4){tap(TOUCH_FUNC_CASTLE_NEW_CANCEL);phase=5;return false;}
 if(phase==5){room=-2;int best=6;const int c=robin.castle;
  for(int r=-1;r<CastleMenuModel::ActualRoomCount(c);++r){const int lv=r<0?CastleMenuModel::TurretLevel(robin.castleProgress,c):CastleMenuModel::ActualRoomLevel(robin.castleProgress,c,r),part=r<0?CastleRepair::Turret:r;const long long cost=r<0?CastleMenuModel::UpgradeCost(c,lv,false):CastleMenuModel::ActualRoomCost(c,lv);
   if(lv>=5||lv>best||CastleRepair::damaged(robin.castleRepair,part)||robin.gold<cost||!CastleUpgradeMaterialsReady(c,part,lv))continue;room=r;level=lv;price=cost;best=lv;
  }
  if(room==-2||(jobs>=2&&!debugExpansion&&!allAffordable)){if(debugExpansion){if(!check(CastleMenuModel::ActualRoomsReady(robin.castleProgress,c),"PASS all expansion prerequisites reached through actual construction","FAIL debug funded prerequisites not reached"))return true;if(marathon&&c==18){phase=0;jobs=0;trace("PASS maximum castle all rooms and turret reach level five through Core transactions");return true;}phase=12;return false;}if(earnedExpansion&&c+1<CastleMenuModel::VisualCount&&CastleMenuModel::ActualRoomsReady(robin.castleProgress,c)&&CastleMenuModel::Unlocked(robin.castleProgress,c+1)&&robin.gold>=CastleMenuModel::GoldPrice(c+1)&&CastleRepair::healthy(robin.castleRepair)){phase=12;return false;}trace(room==-2?"OBS no further affordable castle upgrade; no resources injected":"PASS two actual castle construction cycles complete");phase=11;return false;}attempts=0;phase=6;return false;}
 if(phase==6){const int command=room<0?TOUCH_FUNC_CASTLE_NEW_UPGRADE:TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE+room;
  Box hit;const bool found=RailStory::find(command,&hit);const int actual=found?GetTouchFunc(hit.x+hit.w/2,hit.y-hit.h/2):0;
  if(found){char line[220];snprintf(line,sizeof(line),"OBS facility pointer room=%d level=%d command=%d actual=%d box=%d,%d,%d,%d modal=%d",room,level,command,actual,hit.x,hit.y,hit.w,hit.h,CastleMenuBlockPending(room));trace(line);}
  if(!found||actual!=command||!tap(command)||!CastleMenuBlockPending(room)){if(++attempts>4+2*CastleMenuModel::ActualRoomCount(robin.castle)){trace("FAIL affordable facility unreachable through actual scrolling");capture("qa-unreachable-facility");return true;}queueVisibleDrag({DX/2,DY/2,32,32},{DX/2,DY/2+140,32,32});return false;}
  gold=robin.gold;for(int m=0;m<2;++m){materials[m]=CastleUpgradeMaterial(robin.castle,room<0?CastleRepair::Turret:room,level,m);owned[m]=GetItemCount(materials[m].type,materials[m].detail,0);}phase=7;return false;}
 if(phase==7){if(!check(robin.gold==gold&&!CastleConstructionBusy(),"PASS actual facility comparison does not spend","FAIL comparison spends early"))return true;capture("qa-real-facility-quote");phase=8;return false;}
 if(phase==8){if(!check(tap(TOUCH_FUNC_CASTLE_NEW_CONFIRM),"PASS actual construction confirmation receives release","FAIL affordable construction confirmation absent"))return true;phase=9;return false;}
 if(phase==9){bool ok=CastleConstructionBusy()&&robin.gold==gold-price;for(int m=0;m<2;++m)ok=ok&&owned[m]-GetItemCount(materials[m].type,materials[m].detail,0)==materials[m].count;
  if(!check(ok,"PASS construction atomically spends exact quoted gold and materials","FAIL construction cost differs from quote"))return true;
  if(startOnly){trace("PASS actual paid facility job starts; continue playing while the real timer runs");trace("PASS actual castle growth tour completes");return true;}
  char out[180];snprintf(out,sizeof(out),"OBS real construction part=%d from=%d paid=%lld seconds=%lld",room,level,price,(long long)(robin.castleConstruction.until-robin.castleConstruction.started));trace(out);capture("qa-real-construction-running");phase=10;return false;}
 if(phase==10){if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}if(CastleConstructionPresentationActive()&&!revealed){revealed=true;capture("qa-real-facility-completion");return false;}if(CastleConstructionBusy()||CastleConstructionPresentationActive())return false;
  const int actual=room<0?CastleMenuModel::TurretLevel(robin.castleProgress,robin.castle):CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,room);
  if(!check(actual==level+1,"PASS real timer completion upgrades once and acknowledges lobby reveal","FAIL completed construction level"))return true;++jobs;revealed=false;phase=1;return false;}
 if(phase==11){bool damaged=false;for(int p=0;p<CastleRepair::Parts;++p)damaged|=CastleRepair::damaged(robin.castleRepair,p);trace(damaged?"OBS actual castle has repairable damage":"OBS actual castle is healthy; repair cannot be granted or injected for play QA");char out[120];snprintf(out,sizeof(out),"OBS enhancement actual hammers=%lld; requires actual acquisition before execution",robin.hammer);trace(out);capture("qa-real-growth-finished");trace("PASS actual castle growth tour completes");return true;}
 if(phase==12){if(!check(tap(TOUCH_FUNC_CASTLE_NEW_SELECT),earnedExpansion?"PASS earned expansion preview opens":"PASS funded expansion preview opens","FAIL expansion preview absent"))return true;phase=13;return false;}
 if(phase==13){gold=robin.gold;price=CastleMenuModel::GoldPrice(robin.castle+1);level=robin.castle;
  if(!check(CastleMenuModel::Unlocked(robin.castleProgress,level+1),"PASS expansion prerequisites satisfied","FAIL expansion still locked"))return true;capture(earnedExpansion?"qa-earned-expansion-quote":"qa-funded-expansion-quote");phase=14;return false;}
 if(phase==14){if(!check(tap(TOUCH_FUNC_CASTLE_NEW_CONFIRM),earnedExpansion?"PASS earned expansion confirms through Core":"PASS funded expansion confirms through Core","FAIL expansion confirmation absent"))return true;phase=15;return false;}
 if(phase==15){if(!check(CastleConstructionBusy()&&robin.castleConstruction.kind==CastleConstruction::Expansion&&robin.gold==gold-price&&robin.castle==level,"PASS expansion spends exact quote and retains old castle during construction","FAIL expansion transaction"))return true;capture(earnedExpansion?"qa-earned-expansion-running":"qa-funded-expansion-running");if(startOnly){trace("PASS actual paid expansion starts; continue playing while the real timer runs");trace("PASS actual castle growth tour completes");return true;}phase=16;revealed=false;return false;}
 if(phase==16){if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}
  if(CastleConstructionPresentationActive()&&!revealed){revealed=true;capture(earnedExpansion?"qa-earned-expansion-reveal":"qa-funded-expansion-reveal");return false;}
  if(CastleConstructionPresentationActive()){
   static int capturedStage=-1;const float age=CastleCompletionScene::age;
   const int stage=age>=19?4:age>=14?3:age>=12?2:age>=4?1:0;
   if(stage>capturedStage){capturedStage=stage;char name[80];snprintf(name,sizeof(name),earnedExpansion?"qa-earned-expansion-motion-%02d":"qa-funded-expansion-motion-%02d",stage);capture(name);return false;}
   tap(1900000300);return false;
  }if(CastleConstructionBusy())return false;
  if(!check(robin.castle==level+1&&CastleMenuModel::Owned(robin.castleProgress,level+1),"PASS real expansion timer commits next castle once","FAIL expansion completed castle"))return true;
  capture(earnedExpansion?"qa-earned-expansion-finished":"qa-funded-expansion-finished");trace(earnedExpansion?"PASS earned expansion completes through real timer and Core input":marathon?"PASS isolated fixture expansion commits through Core; receipt deadline shortened":"PASS debug funded castle expansion completes through real timers and Core input");trace("PASS actual castle growth tour completes");if(marathon){phase=0;jobs=0;}return true;}
 return false;
}

