// Windows Debug only. Never run this fixture against a normal/user account.
static bool marathonFreeRewards(){
 static int phase=0,hold=0,pass=0,scrolls=0,attendanceWait=0,monthlyWait=0;static long long gems=0;
 if(CastleConstructionPresentationActive()){if(CastleCompletionScene::age>=19)tap(1900000300);return false;}
 if(HeroUnlockPresentation::open()){tap(HeroUnlockPresentation::Confirm);return false;}
 if(stepVisibleDrag())return false;
 if(hold>0){--hold;return false;}hold=8;
 if(RewardPopup::open()){
  if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::DropFrames+14)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});
  else if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});return false;
 }
 if(phase==0){gems=robin.coin;pass=scrolls=attendanceWait=0;if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}if(ProgressionHasClaimable(7)){
   if(tap(TOUCH_FUNC_PROGRESSION+17)){phase=1;return false;}
   // Lobby shortcuts own their pointer targets; their command is not in touchRect.
   if(LiveOpsUi::Visible()){
    if(LiveOpsUi::first[0]>0){queueVisibleDrag(LiveOpsUi::Tile(0,0),{LiveOpsUi::Tile(0,0).x,LiveOpsUi::Tile(0,0).y-160,32,32});return false;}
    tapBox(LiveOpsUi::Tile(0,0));phase=1;return false;
   }
   trace("FAIL claimable attendance shortcut inaccessible");return true;
  }phase=2;return false;}
 if(phase==1){for(int n=160;n<=190;++n)if(tap(TOUCH_FUNC_PROGRESSION+n)){trace("PASS marathon actual attendance claim release");capture("qa-actual-attendance-claimed");return false;}if(ProgressionHasClaimable(7)){if(++attendanceWait<24)return false;char state[200];snprintf(state,sizeof(state),"OBS missing attendance target menu=%d popups=%d title=%.2f departure=%.2f selected=%d targets=%d",curMenu,popUpCnt,titleLobbyClock,lobbyDepartureAge,LiveOpsUi::selected,touchIndex);trace(state);trace("FAIL today's attendance cell is not reachable");return true;}if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}phase=2;return false;}
 if(phase==2){if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}if(tap(TOUCH_FUNC_SHOP)){phase=10;return false;}trace("FAIL marathon free shop entry");return true;}
 if(phase==10){if(!tap(TOUCH_FUNC_SHOP_MAIN_TAB)){trace("FAIL marathon treasure tab");return true;}phase=3;return false;}
 if(phase==3){if(tap(TOUCH_FUNC_PROGRESSION+120)){trace("PASS marathon actual daily free chest claim");return false;}if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}phase=4;return false;}
 if(phase==4){if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}
  if(ShopHasClaimableSupply()){
   if(!LiveOpsUi::Visible())return false;const int slot=3-LiveOpsUi::first[1];
   if(slot<0||slot>=LiveOpsUi::Slots()){const Box tile=LiveOpsUi::Tile(1,0);queueVisibleDrag(tile,{tile.x,tile.y+(slot<0?-108:108),tile.w,tile.h});return false;}
   tapBox(LiveOpsUi::Tile(1,slot));monthlyWait=0;phase=42;return false;
  }
  if(pass>=3){phase=7;return false;}if(!ProgressionHasClaimable(pass)){++pass;return false;}
  if(tap(TOUCH_FUNC_PROGRESSION+10+pass)){phase=5;scrolls=0;return false;}
  // The other passes may be reached through the actual package catalogue.
  if(tap(TOUCH_FUNC_SHOP)){phase=6;scrolls=0;return false;}trace("FAIL marathon pass navigation");return true;
 }
 if(phase==6){if(scrolls==0){if(!tap(TOUCH_FUNC_SHOP_MAIN_TAB+1)){trace("FAIL marathon package tab");return true;}++scrolls;return false;}if(tap(TOUCH_FUNC_PROGRESSION+10+pass)){phase=5;scrolls=0;return false;}
  if(++scrolls>24){trace("OBS claimable secondary pass not reachable in this catalogue viewport");++pass;phase=4;return false;}
  queueVisibleDrag({DX/2,DY/2,24,24},{DX/2,DY/2+160,24,24},[](){});return false;
 }
 if(phase==5){
  for(int n=40;n<60;++n)if(tap(TOUCH_FUNC_PROGRESSION+n)){char out[100];snprintf(out,sizeof(out),"PASS actual free pass reward pass=%d tier=%d",pass,n-40);trace(out);scrolls=0;return false;}
  if(!ProgressionHasClaimable(pass)||++scrolls>24){++pass;phase=4;return false;}
  queueVisibleDrag({DX/2,DY/2,24,24},{DX/2,DY/2+160,24,24},[](){});return false;
 }
 if(phase==42){if(!ShopHasClaimableSupply()){phase=43;return false;}if(tap(TOUCH_FUNC_SHOP_MONTHLY_CLAIM)&&!ShopHasClaimableSupply()){trace("PASS actual daily free supply claim through Core without purchasing subscription");capture("qa-actual-free-supply");phase=43;return false;}if(++monthlyWait<24)return false;trace("FAIL free daily supply claim not reachable");return true;}
 if(phase==43){if(LiveOpsUi::selected>=0){tapBox(LiveOpsUi::Close());return false;}phase=4;return false;}
 if(phase==7){if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}
  const int level=ProgressionGridLevel();if(level<3&&robin.coin>=Progression::gridCost(level)){
   if(tap(TOUCH_FUNC_SHOP)){phase=80;scrolls=0;return false;}
  }
  char out[180];snprintf(out,sizeof(out),"OBS real free diamond collection delta=%lld balance=%lld grid_cells=%d; no premium currency or cash entitlement injected",robin.coin-gems,robin.coin,16+4*level);trace(out);phase=0;return true;
 }
 if(phase==80){tap(TOUCH_FUNC_SHOP_MAIN_TAB);phase=8;return false;}
 if(phase==8){const int level=ProgressionGridLevel();if(tap(TOUCH_FUNC_PROGRESSION+150+level)){phase=9;return false;}if(++scrolls>24){trace("FAIL affordable grid preview not reachable");return true;}queueVisibleDrag({DX/2,DY/2,24,24},{DX/2,DY/2+160,24,24},[](){});return false;}
 if(phase==9){const int level=ProgressionGridLevel();const auto before=robin.coin;if(!tap(TOUCH_FUNC_PROGRESSION+100+level)){trace("FAIL affordable grid purchase input");return true;}char out[150];snprintf(out,sizeof(out),"OBS actual diamond grid purchase before=%d after=%d debit=%lld",level,ProgressionGridLevel(),before-robin.coin);trace(out);phase=7;return false;}
 return false;
}
static bool freeClaimsTour(){
 if(!marathonFreeRewards())return false;
 bool ready=ShopHasClaimableSupply()||ProgressionHasClaimable(7)||ProgressionHasClaimable(8);for(int p=0;p<3;++p)ready=ready||ProgressionHasClaimable(p);
 trace(ready?"FAIL free collection leaves a claimable daily or pass reward":"PASS actual free reward collection through Core leaves no claimable daily or pass reward");capture("qa-free-claims-finished");return true;
}
static bool marathonTour(){
#if defined(_WIN32) && defined(_DEBUG)
 static int phase=0;static bool funded=false,replayed=false;
 if(!funded){
  const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("/output/rail-story/")==std::string::npos||std::string(path).find("debug-account-marathon-")==std::string::npos){trace("FAIL marathon requires an isolated named debug fork");return true;}
  bool resumeFixture=true;for(int h=0;h<3;++h){const auto& w=robin.charData[h].equip[EQUIP_WEAPON];const int type=ITEM_SWORD+h;resumeFixture=resumeFixture&&w.type==type&&w.detail==itemStartCnt[type+1]-itemStartCnt[type]-1&&w.lv==ITEMMAXLEVEL&&w.cooldown==6;}
  if(resumeFixture){funded=true;if(resumePromptOpen){phase=1;trace("PASS marathon preserves the copied unfinished battle and its committed reward journal for actual resume");}trace("FIXTURE resumed already prepared endpoint gear and resources without another grant");}
  else{
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));trace("FIXTURE declined copied unfinished sortie through Core before endpoint setup");return false;}
  GetItem(ITEM_GOLD,0,0,0,70000000-robin.gold,false);
  for(int type:{ITEM_IRON,ITEM_WOOD,ITEM_CLOTH,ITEM_LEATHER})GetItem(type,1,0,0,100000,false);
  // Endpoint fixture only: use actual authored top gear; do not alter enemy HP or damage.
  const int slots[]={EQUIP_WEAPON,EQUIP_ARMOR,EQUIP_BOOTS,EQUIP_HELM,EQUIP_GLOVE,EQUIP_PANTS};
  const int types[]={ITEM_SWORD,ITEM_ARMOR,ITEM_GREAVES,ITEM_HELM,ITEM_GUNTLET,ITEM_KILT};
  for(int h=0;h<3;++h)for(int n=0;n<6;++n){const int type=types[n]+h,detail=itemStartCnt[type+1]-itemStartCnt[type]-1;
   if(!GetItem(type,ITEMMAXLEVEL,detail,GRADE_NORMAL,1,false)){trace("FAIL marathon endpoint gear fixture grant");return true;}
   robin.inven[itemObj].cooldown=6;robin.charData[h].equip[slots[n]]=robin.inven[itemObj];
   LoadHeroObjAt(h,h); // GetItem saves immediately; keep the live owner in sync before the next grant.
  }
  // Crossing 100 still occurs through a real 15-wave reward and its journal.
  for(int h=1;h<3;++h)if(!IsGetHero(h))GrantHeroFragments(h,std::max(0,97-HeroFragmentCount(h)),false);
  SetPlayerHero(ROBIN);SaveGame();funded=true;
  trace("FIXTURE initial gold=70000000 basic materials+=100000; top authored gear equipped; locked fragments approach 97; no diamonds, paid entitlements, castle levels or enemy stats injected");
  }
 }
 if(phase==0){
  if(CastleConstructionBusy()&&!robin.castleConstruction.committed){const long long remaining=robin.castleConstruction.until-MC_knlCurrentTimeStamp();if(remaining>2){robin.castleConstruction.started-=remaining-2;robin.castleConstruction.until-=remaining-2;trace("FIXTURE resumed paid construction receipt with two seconds remaining");}return false;}
  if(CastleConstructionPresentationActive()){tap(1900000300);return false;}
  if(marathonFreeRewards()){phase=(robin.mergeStageCleared>robin.castle||(robin.castle==18&&!CastleMenuModel::ActualRoomsReady(robin.castleProgress,18)))?2:1;if(getenv("CS_QA_REPLAY_CURRENT")&&!replayed){replayed=true;phase=1;}}return false;
 }
 if(phase==1){if(normalEncounter()){
   if(run.lost){trace("FAIL endpoint fixture cannot defeat current region; preserve actual combat for diagnosis");return true;}
   char out[150];snprintf(out,sizeof(out),"PASS marathon actual fifteen-wave region cleared castle=%d stage_clear=%d",robin.castle,robin.mergeStageCleared);trace(out);
   if(robin.castle==18&&CastleMenuModel::ActualRoomsReady(robin.castleProgress,18)){capture("qa-max-castle-cleared");phase=3;return false;}
   phase=2;
  }return false;}
 if(phase==2){if(castleGrowthTour()){if(robin.castle==18&&CastleMenuModel::ActualRoomsReady(robin.castleProgress,18))phase=0;else phase=0;}return false;}
 if(phase==3){if(marathonFreeRewards()){capture("qa-max-castle-cleared");phase=4;}return false;}
 if(phase==4){if(!tap(TOUCH_FUNC_POPUP_CASTLEMENU)){trace("FAIL maximum castle final menu inaccessible");return true;}phase=5;return false;}
 if(phase==5){
  bool all=true;int rooms=0;for(int c=0;c<19;++c){all=all&&CastleMenuModel::Owned(robin.castleProgress,c)&&CastleMenuModel::ActualRoomsReady(robin.castleProgress,c);rooms+=CastleMenuModel::ActualRoomCount(c);}
  char out[160];snprintf(out,sizeof(out),"OBS final maximum ownership castles=19 rooms=%d turrets=19 all_level_five=%d diamonds=%lld grid_cells=%d",rooms,all,robin.coin,16+4*ProgressionGridLevel());trace(out);
  capture("qa-max-castle-facilities");trace(all?"PASS maximum castle and current final boss verified through actual Core attacks and rewards":"FAIL maximum castle contains unfinished levels");return true;
 }
 return false;
#else
 trace("FAIL marathon fixture unavailable outside Windows Debug");return true;
#endif
}
