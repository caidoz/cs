static void RenewalOptionsDraw(){
 ResetRectPoint();const float s=DX/640.f;const int top=DY-(int)(70*s);
 //상단 자원 띠(아랫변 64) 아래를 먼저 통째로 칠한다. 판의 둥근 가장자리 틈으로 뒤의 화면이 비치지 않게.
 SetAlpha(ALPHA_MAX);MemRect(0,DY-(int)(64*s),DX,DY-(int)(64*s),0x0C1C2C);
 DrawPixelPanel(0,top,DX,top,0x152D37,0x65827F);
 DrawMenuRoomBackdrop(0,top-58,DX,top-58,1,0);
 SetAlpha(18);MemRect(0,top-58,DX,top-58,0x092B30);SetAlpha(32);
 DrawMenuPlaque("설정",0,top,DX,56,1.15f);
 DrawMenuBackButton(12,top-4,TOUCH_FUNC_POPUP_CLOSE);
 UiAction::Button account;account.content=UiAction::Text;account.text=u8"계정 연결";account.surface=UiAction::Secondary;account.command=1900000900;
 if(drawHandle!=MD_TITLE)DrawUiActionButton(DX-184*s,top-8*s,168*s,40*s,account);
 const int left=24*s,width=DX-48*s,row=48*s,gap=8*s;int y=top-76*s;
 const auto section=[&](const char* title){
  SetFontColor(0xF3D27B);DrawTextStrSystem(title,left+12*s,y-16*s,.85f,LEFT,false);y-=30*s;
 };
 const auto panel=[&](int iconX,int iconY,const char* label){
  DrawRenewalPanel(left,y,width,row,0x152D37,0x65827F);
  DrawOptionRowLabel(iconX,iconY,label,left,y,row);
 };
 const auto toggle=[&](int iconX,int iconY,const char* label,bool on,int command){
  panel(iconX,iconY,label);
  DrawOptionToggle(on,left+width-12*s,y-row/2,40*s,command);y-=row+gap;
 };
 //계정 카드: 서버가 알려 준 소셜 표시 이름과 아바타. 게스트이면 Guest.
 if(drawHandle!=MD_TITLE){
  section("계정");
  DrawRenewalPanel(left,y,width,row,0x152D37,0x65827F);
  const int face=row-12*s;SocialProfileImageDraw(profileImg[0],left+8*s,y-6*s,face);
  const std::string accountName=SocialAuth::profileLabel(18);const bool social=!accountName.empty();
  SetFontColor(COLOR_WHITE);DrawTextStrSystem(social?accountName.c_str():"Guest",left+8*s+face+12*s,y-row/2+10*s,.8f,LEFT,false);
  if(robin.nickname.empty()){UiAction::Button name;name.surface=UiAction::Secondary;name.text=u8"이름 설정";name.command=TOUCH_FUNC_OPTION_NICKNAME;DrawUiActionButton(left+width-152*s,y-4*s,144*s,40*s,name);}
  else {GameLocalization::RawScope rawName;SetFontColor(COLOR_WHITE);FittedTextStrSolid(robin.nickname.c_str(),left+width-12*s,y-row/2+10*s,224*s,40*s,.7f*s,RIGHT);}
  y-=row+gap;
 }
 section("사운드");
 toggle(OPT_ICONCOL1,OPT_ICONROW0,textId[TEXT_BGM],option.bgm!=0,TOUCH_FUNC_OPTION_BGM);
 toggle(OPT_ICONCOL0,OPT_ICONROW0,textId[TEXT_SE],option.se!=0,TOUCH_FUNC_OPTION_SE);
 bool showNotifications=GameNotifications::supported();
#ifdef GAMEDEBUG
 if(getenv("CS_QA_STORE_REVIEW")){const char* path=getenv("CS_QA_ACCOUNT_PATH");showNotifications|=path&&std::string(path).find("/output/store-review/")!=std::string::npos;}
#endif
 if(showNotifications){
 section("알림");
 toggle(OPT_ICONCOL2,OPT_ICONROW0,"푸시 알림",option.pushAlarm!=0,TOUCH_FUNC_OPTION_PUSHALARM_TYPE);
 DrawUiButton(left,y,width,row,"알림 종류 설정",TOUCH_FUNC_OPTION_PUSHALARM);y-=row+gap;
 }
 section("기타");
 toggle(OPT_ICONCOL0,OPT_ICONROW1,textId[TEXT_VIBRATION],option.vibration!=0,TOUCH_FUNC_OPTION_VIBRATION);
 panel(OPT_ICONCOL1,OPT_ICONROW1,textId[TEXT_LANGUAGE]);
 {GameLocalization::RawScope nativeLanguageName;DrawUiButton(DX-232*s,y-4*s,192*s,40*s,GameLocalization::name(option.language),TOUCH_FUNC_OPTION_LANGUAGE);}y-=row+gap;
 panel(OPT_ICONCOL1,OPT_ICONROW2,"버전 정보");
 SetFontColor(0xF2E7CB);DrawTextStrSystem(textId[TEXT_VERSION],DX-40*s,y-row/2+10*s,.8f,RIGHT,false);y-=row+gap;
 const char* links[]={"고객센터","이용약관","개인정보 처리방침","확률정보"};
 const int actions[]={TOUCH_FUNC_OPTION_HELP,TOUCH_FUNC_OPTION_POLICY,TOUCH_FUNC_OPTION_PRIVACY,TOUCH_FUNC_OPTION_RATES};
 const bool adPrivacy=DeviceSettings::adPrivacyRequired();const int columns=adPrivacy?3:2;
 for(int i=0;i<(adPrivacy?5:4);++i){
  const int w=(width-gap*(columns-1))/columns;
  const char* caption=i==4?u8"광고 선택":adPrivacy&&i==2?u8"개인정보":links[i];
  DrawUiButton(left+(w+gap)*(i%columns),y-(row+gap)*(i/columns),w,row,caption,i==4?DeviceSettings::AdPrivacyCommand:actions[i]);
 }
 SetFontColor(COLOR_WHITE);
}
