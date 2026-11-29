void RetroUiReviewMenuDraw(int);
void MergeRouletteRetroUiReviewDraw(int view);
static int retroReviewView=-1;
static bool RetroUiReview(const char* path){
 if(!getenv("CS_RETRO_UI_REVIEW"))return false;
 static int tick=0,view=0;static bool pending=false,done=false;
 if(pending||done)return true;++tick;
 if(tick==1){
  NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  if(DebugControlsOpen())DebugControlsToggle();robin.gold=100000;robin.coin=100;
  ITEM crew={};crew.type=ITEM_CREW;crew.detail=0;crew.lv=1;crew.count=1;crew.id=710000;robin.inven[100]=crew;
  ITEM gear;MakeItem(&gear,ITEM_SWORD,1,GRADE_NORMAL,1,0);gear.id=880002;gear.count=1;gear.value=100;
  for(int n=0;n<12;++n){gear.option[n][0]=n%2?PREFIX_CRITICAL:SUFFIX_HP;gear.option[n][1]=5;}robin.inven[20]=gear;
  cocos2d::Director::getInstance()->setDisplayStats(false);
 }
 if(tick<30)return true;retroReviewView=view;
 if((tick-30)%8==5){char name[80];snprintf(name,sizeof(name),"retro-%02d.png",view);pending=true;
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS retro UI capture":"FAIL retro UI capture");},std::string(path)+name);
 }
 if((tick-30)%8==7&&++view==14){retroReviewView=-1;done=true;CastleReviewTrace("DONE retro UI review");}
 return true;
}
void RetroUiReviewDraw(){
 if(!getenv("CS_RETRO_UI_REVIEW")||retroReviewView<0)return;
 const int v=retroReviewView;if(v<8){MergeRouletteRetroUiReviewDraw(v);return;}
 ResetRectPoint();SetAlpha(23);MemRect(0,DY,DX,DY,0);SetAlpha(32);
 RetroUiReviewMenuDraw(v);
 static int checked=-1;if(checked!=v){checked=v;int px,pt,pw,ph;UiDialogRect(&px,&pt,&pw,&ph);bool ok=true;
  for(int n=0;n<touchIndex;++n)ok=ok&&touchRect[n][0]>=px&&touchRect[n][0]+touchRect[n][2]<=px+pw&&touchRect[n][1]<=pt&&touchRect[n][1]-touchRect[n][3]>=pt-ph;
  CastleReviewTrace(ok?"PASS popup actions stay inside shared frame":"FAIL popup action outside frame");}
}
