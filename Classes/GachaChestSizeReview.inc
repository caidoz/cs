// Exercise the production granted-reward opening, independent of shop scrolling.
static bool GachaChestSizeReview(const char* path){
 if(!getenv("CS_GACHA_CHEST_SIZE_REVIEW"))return false;
 static int phase=0,tier=0,ticks=0;static bool pending=false,closed=false,opened=false,summary=false;
 static long long gold=0,gems=0;
 if(pending||phase==3)return true;
 const auto capture=[&](const char* kind){
  char name[64];snprintf(name,sizeof(name),"chest-%d-%s.png",tier,kind);pending=true;
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS chest capture":"FAIL chest capture");},std::string(path)+name);
 };
 if(phase==0){
  NewGame();CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  gold=robin.gold;gems=robin.coin;phase=1;ticks=0;return true;
 }
 if(phase==1){
  if(++ticks<20)return true;
  ITEM reward={};reward.type=ITEM_GOLD;reward.count=100;reward.lv=1;
  if(!GotoGachaGranted(&reward,1,BOX_PAID0+tier)){CastleReviewTrace("FAIL chest opening entry");phase=3;return true;}
  phase=2;ticks=0;closed=opened=summary=false;return true;
 }
 if(SharedRewardOpen()){
  ++ticks;
  if(!closed&&SharedRewardPhase()==0&&ticks>=54){closed=true;capture("closed");return true;}
  if(!opened&&SharedRewardPhase()==1){
   opened=true;CastleReviewTrace(512.f*GachaChestZoom()<=DX*.5f&&GachaChestBaseY()+224.f*DX/640.f<DY*.45f?"PASS opened chest stays below half the viewport width":"FAIL chest size or lower-screen position");capture("open");return true;
  }
  if(!summary&&SharedRewardPhase()==2){summary=true;capture("summary");return true;}
  if(ticks%8==0&&(closed||SharedRewardPhase()!=0))GachaKey();
  return true;
 }
 CastleReviewTrace(opened&&summary&&!gachaGrantedPresentation&&robin.gold==gold&&robin.coin==gems?"PASS chest reveal and close preserve already granted rewards":"FAIL chest reveal or duplicate grant");
 if(++tier==6){phase=3;CastleReviewTrace("DONE gacha chest size review");}
 else{phase=1;ticks=0;}
 return true;
}
