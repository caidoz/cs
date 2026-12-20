static void RenewalOptionsDraw(){
 ResetRectPoint();const float s=DX/640.f;const int top=DY-(int)(70*s);
 const int touch=AdaptiveUi::enabled()?(int)std::ceil(AdaptiveUi::minimumTouch()):40*s;
 const bool centered=AdaptiveUi::centeredMenu();
 const int header=AdaptiveUi::enabled()?std::max(56,(int)(touch+(centered?12:16)*s)):56;
 //상단 자원 띠(아랫변 64) 아래를 먼저 통째로 칠한다. 판의 둥근 가장자리 틈으로 뒤의 화면이 비치지 않게.
 SetAlpha(ALPHA_MAX);MemRect(0,DY-(int)(64*s),DX,DY-(int)(64*s),0x0C1C2C);
 DrawPixelPanel(0,top,DX,top,0x152D37,0x65827F);
 DrawMenuRoomBackdrop(AdaptiveUi::menuLeft(),top-58,AdaptiveUi::menuWidth(),top-58,1,0);
 SetAlpha(18);MemRect(0,top-58,DX,top-58,0x092B30);SetAlpha(32);
 DrawMenuPlaque("설정",0,top,DX,header,1.15f);
 if(AdaptiveUi::enabled())DrawUiButton(AdaptiveUi::menuLeft()+12,top-4,std::max(84,touch),touch,u8"\u2039",TOUCH_FUNC_POPUP_CLOSE);
 else DrawMenuBackButton(12,top-4,TOUCH_FUNC_POPUP_CLOSE);
 UiAction::Button account;account.content=UiAction::Text;account.text=u8"계정 연결";account.surface=UiAction::Secondary;account.command=1900000900;
 if(drawHandle!=MD_TITLE)DrawUiActionButton(AdaptiveUi::menuRight()-184*s,top-8*s,168*s,touch,account);
 const int left=AdaptiveUi::menuLeft()+24*s,width=AdaptiveUi::menuWidth()-48*s,row=AdaptiveUi::enabled()?std::max(48,(int)(touch+(centered?8:16)*s)):(int)(48*s),gap=AdaptiveUi::enabled()&&!centered?12:(int)(8*s);
 const int contentTop=top-header-20*s;
 if(centered){scY[MENU_SETTING]=std::max(0,std::min(scY[MENU_SETTING],scT[MENU_SETTING]));SetSectionClip(left,contentTop,width,contentTop-16,false);}
 const int offset=centered?scY[MENU_SETTING]:0;int y=contentTop+offset;
 const auto section=[&](const char* title){
  SetFontColor(0xF3D27B);DrawTextStrSystem(title,left+12*s,y-16*s,.85f,LEFT,false);y-=(AdaptiveUi::enabled()&&!centered?40:30)*s;
 };
 const auto panel=[&](int iconX,int iconY,const char* label){
  DrawRenewalPanel(left,y,width,row,0x152D37,0x65827F);
  DrawOptionRowLabel(iconX,iconY,label,left,y,row);
 };
 const auto toggle=[&](int iconX,int iconY,const char* label,bool on,int command){
  panel(iconX,iconY,label);
  DrawOptionToggle(on,left+width-12*s,y-row/2,touch,command);y-=row+gap;
 };
 //계정 카드: 서버가 알려 준 소셜 표시 이름과 아바타. 게스트이면 Guest.
 if(drawHandle!=MD_TITLE){
  section("계정");
  DrawRenewalPanel(left,y,width,row,0x152D37,0x65827F);
  const int face=row-12*s;
  DrawUserProfile(SocialAuth::profilePicture,robin.nickname,left+8*s,y-6*s,face,
      left+8*s+face+12*s,y,width-face-184*s,row,UiTextSizeZoom(PixelTextStyle::Small));
  if(robin.nickname.empty()){UiAction::Button name;name.surface=UiAction::Secondary;name.text=u8"\uc774\ub984 \uc124\uc815";name.command=TOUCH_FUNC_OPTION_NICKNAME;DrawUiActionButton(left+width-152*s,y-4*s,144*s,touch,name);}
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
 {GameLocalization::RawScope nativeLanguageName;DrawUiButton(AdaptiveUi::menuRight()-232*s,y-4*s,192*s,touch,GameLocalization::name(option.language),TOUCH_FUNC_OPTION_LANGUAGE);}y-=row+gap;
 panel(OPT_ICONCOL1,OPT_ICONROW2,"버전 정보");
 SetFontColor(0xF2E7CB);DrawTextStrSystem(textId[TEXT_VERSION],AdaptiveUi::menuRight()-40*s,y-row/2+10*s,.8f,RIGHT,false);y-=row+gap;
 //구매 복원: App Store 는 비소모품(초심자·성장 패키지·진형 확장)이 있으면 사용자가 누를 수 있는 복원 수단을 요구한다.
 //복원된 거래는 일반 결제와 같은 길로 서버에 가고, 서버가 계정당 1회 규칙으로 중복 지급을 막는다.
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
 if(drawHandle!=MD_TITLE){
  DrawUiButton(left,y,width,row,IapRestoreRecent()?u8"복원을 요청했습니다":u8"구매 복원",DeviceSettings::RestorePurchasesCommand);y-=row+gap;
 }
#endif
 const char* links[]={"고객센터","이용약관","개인정보 처리방침","확률정보"};
 const int actions[]={TOUCH_FUNC_OPTION_HELP,TOUCH_FUNC_OPTION_POLICY,TOUCH_FUNC_OPTION_PRIVACY,TOUCH_FUNC_OPTION_RATES};
 const bool adPrivacy=DeviceSettings::adPrivacyRequired();const int columns=adPrivacy?3:2;
 for(int i=0;i<(adPrivacy?5:4);++i){
  const int w=(width-gap*(columns-1))/columns;
  const char* caption=i==4?u8"광고 선택":adPrivacy&&i==2?u8"개인정보":links[i];
  DrawUiButton(left+(w+gap)*(i%columns),y-(row+gap)*(i/columns),w,row,caption,i==4?DeviceSettings::AdPrivacyCommand:actions[i]);
 }
 if(centered){const int groups=((adPrivacy?5:4)+columns-1)/columns;scT[MENU_SETTING]=std::max(0,contentTop+offset-y+groups*(row+gap)-(contentTop-16));UnSectionClip(false);}
 SetFontColor(COLOR_WHITE);
}
