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
 if((tick-30)%8==7&&++view==(getenv("CS_EQUIPMENT_DETAIL_ICON_REVIEW")?5:getenv("CS_DECK_LINK_DETAILS")?6:getenv("CS_DETAIL_SHEET_REVIEW")?24:getenv("CS_RAISED_BUTTON_GALLERY")?15:14)){retroReviewView=-1;done=true;CastleReviewTrace("DONE retro UI review");}
 return true;
}
void RetroUiReviewDraw(){
 if(!getenv("CS_RETRO_UI_REVIEW")||retroReviewView<0)return;
 const int v=retroReviewView;
 if(getenv("CS_EQUIPMENT_DETAIL_ICON_REVIEW")){RetroUiReviewMenuDraw(100+v);return;}
 if(getenv("CS_DETAIL_SHEET_REVIEW")){GameDetailReviewDraw(v);return;}
 if(getenv("CS_RAISED_BUTTON_GALLERY")&&v==0){
  ResetRectPoint();SetAlpha(32);MemRect(0,DY,DX,DY,0x101821);
  SetFontColor(0xFFF0CD);CenterTextStrSolid("ACTION BUTTONS / 4 COLORS",DX/2,DY-24,.8f);
  const int colors[4]={0xD94C4C,0x62AA32,0x277CD9,0xE8B82F};
  const char* names[4]={"RED","GREEN","BLUE","YELLOW"};
  for(int col=0;col<3;++col)CenterTextStrSolid(col==0?"NORMAL":col==1?"PRESSED":"DISABLED",132+col*188,DY-78,.55f);
  for(int row=0;row<4;++row){const int top=DY-114-row*110;
   UiButtonStyle style;style.fill=colors[row];
   DrawUiButton(44,top,176,70,names[row],0,false,true,style);
   UiButtonPointer(0,710,320,top-35);
   DrawUiButton(232,top,176,70,names[row],0,false,true,style);
   UiButtonPointer(2,710,320,top-35);
   DrawUiButton(420,top,176,70,names[row],0,false,false,style);
  }
  DrawUiRetroSurface(44,DY-580,552,64,false,true);
  DrawUiTextBox("INFORMATION / FLAT PANEL",56,DY-580,528,64,0xC8D0D8,.65f);
  return;
 }
 if(v==14){MergeRouletteRetroUiReviewDraw(0);return;}
 if(v<8){MergeRouletteRetroUiReviewDraw(v);return;}
 ResetRectPoint();SetAlpha(23);MemRect(0,DY,DX,DY,0);SetAlpha(32);
 RetroUiReviewMenuDraw(v);
 // Companion and castle comparison are dedicated views, not decision dialogs.
 if(v==8||v==11)return;
 static int checked=-1;if(checked!=v){checked=v;int px,pt,pw,ph;UiDialogRect(&px,&pt,&pw,&ph);bool ok=true;
  for(int n=0;n<touchIndex;++n)ok=ok&&touchRect[n][0]>=px&&touchRect[n][0]+touchRect[n][2]<=px+pw&&touchRect[n][1]<=pt&&touchRect[n][1]-touchRect[n][3]>=pt-ph;
  CastleReviewTrace(ok?"PASS popup actions stay inside shared frame":"FAIL popup action outside frame");}
}
