// December 3 section/row order; the current scene remains behind a translucent popup.
namespace SettingsOptionsInput {
static float left=0,right=0,top=0,bottom=0,scale=1;
}
bool SettingsOptionsTouch(int phase,int id,float x,float y){
 using namespace SettingsOptionsInput;
 static int finger=-1,command=0;static float downX=0,downY=0,lastY=0;static bool dragged=false;
 const bool visible=popUpCnt>0&&popUp[popUpCnt-1].type==POPUPTYPE_OPTION&&drawHandle!=MD_ALERT;
 if(!visible){finger=-1;return false;}
 if(phase==0){
  if(scT[MENU_SETTING]<=0||x<left||x>right||y>top||y<bottom)return false;
  if(finger>=0)return true;
  finger=id;downX=x;downY=lastY=y;dragged=false;command=GetTouchFunc(x,y);return true;
 }
 if(id!=finger)return false;
 if(std::abs(x-downX)>8||std::abs(y-downY)>8)dragged=true;
 if(phase==1){
  if(dragged){scY[MENU_SETTING]=std::max(0,std::min(scT[MENU_SETTING],scY[MENU_SETTING]+(int)((y-lastY)/scale)));mustRefresh=true;UiButtonPointer(3,id,x,y);}
  lastY=y;return true;
 }
 finger=-1;
 if(phase==2&&!dragged&&command&&GetTouchFunc(x,y)==command){
  systemKey=0;startTouchCheck=true;ExecTouchFunc(x,y);startTouchCheck=false;
  if(systemKey)PlayKey(PLAYER);systemKey=0;
 }
 is_key_pressed=is_touchkey_pressed=is_key_released=false;is_press_finished=is_release_finished=true;
 return true;
}
static void RenewalOptionsDraw(){
 ResetRectPoint();const float s=DX/640.f;
 const int touch=AdaptiveUi::enabled()?(int)std::ceil(AdaptiveUi::minimumTouch()):(int)(40*s);
 const int header=std::max((int)(72*s),touch+(int)(16*s));
 const int row=std::max((int)(64*s),touch+(int)(16*s)),gap=(int)(12*s);
 const int sectionH=(int)(48*s),footerH=(int)(64*s),footerGap=(int)(16*s);
 bool showNotifications=GameNotifications::supported();
#ifdef GAMEDEBUG
 if(getenv("CS_QA_STORE_REVIEW")){const char* path=getenv("CS_QA_ACCOUNT_PATH");showNotifications|=path&&std::string(path).find("/output/store-review/")!=std::string::npos;}
#endif
 const bool vibration=VibrationSupported(),adPrivacy=DeviceSettings::adPrivacyRequired();
 bool restore=false;
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 restore=drawHandle!=MD_TITLE;
#endif
 const int linkCount=adPrivacy?5:4;
 const int rows=2+(showNotifications?2:0)+(vibration?1:0)+2+(restore?1:0);
 const int sections=2+(showNotifications?1:0);
 const int bodyH=sections*sectionH+rows*(row+gap)+footerGap+linkCount*(footerH+gap)-gap;
 // Nearly fill the baseline 640x850 phone; retain that size on taller phones.
 const int panelH=std::min(DY-(int)(32*s),std::max((int)(800*s),header+(int)(32*s)+bodyH));
 const int panelX=AdaptiveUi::menuLeft()+(int)(12*s),panelW=AdaptiveUi::menuWidth()-(int)(24*s),top=(DY+panelH)/2;
 const int left=panelX+(int)(12*s),width=panelW-(int)(24*s);
 SetAlpha(ALPHA_MAX);SetColor(0);
 DrawUiPanel(panelX,top,panelW,panelH,0,0,TranslucentPopupPanel);
 DrawMenuPlaque("설정",panelX,top,panelW,header,1.15f);
 DrawMenuBackButton(panelX+12*s,top-4*s,TOUCH_FUNC_POPUP_CLOSE);
 if(drawHandle!=MD_TITLE){
  UiAction::Button account;account.text=u8"계정 연결";account.surface=UiAction::Secondary;account.command=1900000900;
  DrawUiActionButton(panelX+panelW-184*s,top-4*s,176*s,48*s,account);
  if(robin.nickname.empty()){
   UiAction::Button profile;profile.content=UiAction::IconText;profile.sizeRole=UiAction::HeaderToolSize;profile.command=TOUCH_FUNC_OPTION_NICKNAME;
   profile.primary.paint=[](int ix,int iy,int n,int){SocialProfilePhotoDraw(SocialAuth::profilePicture,ix,iy,n);};
   DrawUiActionButton(panelX+84*s,top-2*s,56*s,56*s,profile);
  }
 }
 const int contentTop=top-header-(int)(16*s),visibleH=panelH-header-(int)(32*s);
 scT[MENU_SETTING]=std::max(0,bodyH-visibleH);scY[MENU_SETTING]=std::max(0,std::min(scY[MENU_SETTING],scT[MENU_SETTING]));
 {
  SettingsOptionsInput::left=panelX+4;SettingsOptionsInput::right=panelX+panelW-4;
  SettingsOptionsInput::top=contentTop;SettingsOptionsInput::bottom=contentTop-visibleH;
  AdaptiveUi::point(SettingsOptionsInput::left,SettingsOptionsInput::top);
  AdaptiveUi::point(SettingsOptionsInput::right,SettingsOptionsInput::bottom);
  SettingsOptionsInput::scale=std::max(.1f,AdaptiveUi::scale());
  if(AdaptiveUi::enabled()&&!AdaptiveUi::wideLobby()){
   SettingsOptionsInput::left-=AdaptiveUi::controlOrigin();SettingsOptionsInput::right-=AdaptiveUi::controlOrigin();
  }
 }
 SetSectionClip(panelX+4,contentTop,panelW-8,visibleH,false);
 int y=contentTop+scY[MENU_SETTING];
 const auto section=[&](const char* title){
  DrawUiOutlinedText(title,left+12*s,y,width-24*s,32*s,24,0xF3D27B);
  y-=sectionH;
 };
 const auto panel=[&](int iconX,int iconY,const char* label){
  SetAlpha(18);DrawRenewalPanel(left,y,width,row,0x152D37,0x65827F);SetAlpha(ALPHA_MAX);
  DrawOptionRowLabel(iconX,iconY,label,left,y,row);
 };
 const auto toggle=[&](int iconX,int iconY,const char* label,bool on,int command){panel(iconX,iconY,label);DrawOptionToggle(on,left+width-12*s,y-row/2,touch,command);y-=row+gap;};
 section("사운드");
 toggle(OPT_ICONCOL1,OPT_ICONROW0,textId[TEXT_BGM],option.bgm!=0,TOUCH_FUNC_OPTION_BGM);
 toggle(OPT_ICONCOL0,OPT_ICONROW0,textId[TEXT_SE],option.se!=0,TOUCH_FUNC_OPTION_SE);
 if(showNotifications){
  section("알림");
  toggle(OPT_ICONCOL2,OPT_ICONROW0,"푸시 알림",option.pushAlarm!=0,TOUCH_FUNC_OPTION_PUSHALARM_TYPE);
  DrawUiButton(left,y,width,row,"알림 종류 설정",TOUCH_FUNC_OPTION_PUSHALARM);y-=row+gap;
 }
 section("기타");
 if(vibration)toggle(OPT_ICONCOL0,OPT_ICONROW1,textId[TEXT_VIBRATION],option.vibration!=0,TOUCH_FUNC_OPTION_VIBRATION);
 panel(OPT_ICONCOL1,OPT_ICONROW1,textId[TEXT_LANGUAGE]);
 {UiAction::Button language;language.surface=UiAction::Secondary;language.content=UiAction::IconText;
  language.widthRole=UiAction::SmallWidth;language.sizeRole=UiAction::SettingsFlagSize;language.command=TOUCH_FUNC_OPTION_LANGUAGE;language.primary.tag=option.language;
  language.primary.paint=[](int ix,int iy,int n,int value){
   const int lang=std::max(0,std::min(TOTALLANGUAGE-1,value));
   const float fw=n*1.6f,scale=fw/OPT_FLAG_W;const float fh=OPT_FLAG_H*scale;
   DrawOptionPart(optionLangFlagX[lang],lang<6?OPT_FLAGROW0:OPT_FLAGROW1,OPT_FLAG_W,OPT_FLAG_H,ix+(n-fw)/2,iy-(n-fh)/2,scale);
  };
  const int controlW=(int)(UiAction::Sizing::SmallWidthPixels*s);
  DrawUiActionButton(left+width-(int)(12*s)-controlW,y-row/2+(int)(32*s),controlW,64*s,language);
 }y-=row+gap;
 panel(OPT_ICONCOL1,OPT_ICONROW2,"버전 정보");
 SetFontColor(0xF2E7CB);DrawTextStrSystem(textId[TEXT_VERSION],left+width-16*s,y-row/2+10*s,.8f,RIGHT,false);y-=row+gap;
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 if(restore){DrawUiButton(left,y,width,row,IapRestoreRecent()?u8"복원을 요청했습니다":u8"구매 복원",DeviceSettings::RestorePurchasesCommand);y-=row+gap;}
#endif
 const char* links[]={"고객센터","이용약관","개인정보 처리방침","확률정보"};
 const int actions[]={TOUCH_FUNC_OPTION_HELP,TOUCH_FUNC_OPTION_POLICY,TOUCH_FUNC_OPTION_PRIVACY,TOUCH_FUNC_OPTION_RATES};
 y-=footerGap;
 const int footerW=std::min(width,(int)(DX*2.f/3.f)),footerLeft=left+(width-footerW)/2;
 for(int i=0;i<linkCount;++i){
  const char* caption=i==4?u8"광고 선택":links[i];
  UiAction::Button action;action.surface=UiAction::Secondary;action.sizeRole=UiAction::SettingsFooterSize;
  action.text=caption;action.command=i==4?DeviceSettings::AdPrivacyCommand:actions[i];
  DrawUiActionButton(footerLeft,y-i*(footerH+gap),footerW,footerH,action);
 }
 UnSectionClip(false);SetAlpha(ALPHA_MAX);SetFontColor(COLOR_WHITE);
}
