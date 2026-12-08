namespace SocialAuth {
static const int Account=1900000900,Google=1900000901,Apple=1900000902,Cancel=1900000903,Close=1900000904,
 DeleteAccount=1900000905,ConfirmDelete=1900000906,CancelDelete=1900000907,BackAccount=1900000908;
static int finger=-1,pressed=-1;static float startX=0,startY=0;static bool moved=false;
void draw(){
 if(!modal())return;gTutorialTouchFunc=TUTORIAL_TOUCH_FREE;ResetRectPoint();const float s=DX/640.f;MemRect(0,DY,DX,DY,0x101820);
 const auto r=RetroUi::Dialog(DX,DY);DrawUiPopupFrame(r.x,r.top,r.w,r.h);const int bottom=r.top-r.h;
 const auto label=[&](const char* text,int top,float zoom=.66f){SetFontColor(COLOR_WHITE);FittedTextStrSolid(text,DX/2,top,r.w-48*s,40*s,zoom*s,CENTER);};
 if(accountDeleteView){
  label(u8"계정 및 게임 데이터 삭제",r.top-32*s,.7f);
  label(u8"탈퇴하면 7일 뒤 계정과 게임 데이터가 삭제됩니다.",r.top-112*s,.55f);
  label(u8"기간 안에는 여기에서 탈퇴를 취소할 수 있습니다.",r.top-158*s,.55f);
  label(u8"삭제 후에는 진행 정보와 구매한 재화를 복구할 수 없습니다.",r.top-204*s,.55f);
  label(u8"현재 상품은 자동 갱신되지 않습니다.",r.top-250*s,.55f);
  if(accountDeleteKnown&&accountDeleteAt>0){char value[128];const auto left=std::max(0LL,accountDeleteAt-MC_knlCurrentTimeStamp());std::snprintf(value,sizeof(value),u8"삭제 예정: %lld일 %02lld시간 후",left/86400,left/3600%24);label(value,r.top-304*s,.6f);}
  if(!message.empty()){int y=r.top-360*s;for(const auto& line:Mailbox::wrap(message,40)){label(line.c_str(),y,.55f);y-=30*s;}}
  UiAction::Button action;action.text=accountDeleteAt>0?u8"탈퇴 취소":u8"탈퇴 신청";action.command=accountDeleteAt>0?CancelDelete:ConfirmDelete;action.surface=accountDeleteAt>0?UiAction::Secondary:UiAction::Raised;action.fill=accountDeleteAt>0?0x229ACF:0xC44343;action.enabled=accountDeleteKnown&&!busy();
  DrawUiActionButton(r.x+48*s,bottom+146*s,r.w-96*s,48*s,action);
  UiAction::Button back;back.text=u8"돌아가기";back.command=BackAccount;back.surface=UiAction::Secondary;back.enabled=!busy();DrawUiActionButton(r.x+48*s,bottom+82*s,r.w-96*s,48*s,back);
  return;
 }
 const bool expired=needsReauth();
 label(expired?u8"다시 로그인":u8"게임 계정 연결",r.top-28*s,.92f);
 const auto close=RetroUi::Close(r,DX);UiAction::Button x;x.surface=UiAction::PopupClose;x.command=Close;x.enabled=!busy()&&!expired;DrawUiActionButton(close.x,close.top,close.w,close.h,x);
 label(expired?u8"기존 계정에 사용한 소셜 계정으로 인증해 주세요.":u8"현재 모험을 소셜 계정에 연결해 보관합니다.",r.top-112*s,.62f);
 label(u8"다른 게임 계정의 데이터와 합치지 않습니다.",r.top-162*s,.60f);
 if(!profileName.empty()){
  const std::string linkedProfile=GameLocalization::render(u8"연결된 계정: ")+profileLabel(24);
  GameLocalization::RawScope rawProfile;label(linkedProfile.c_str(),r.top-212*s,.62f);
 }
 const auto button=[&](int command,const char* name,int top,bool enabled){UiAction::Button b;b.content=UiAction::Text;b.text=name;b.command=command;b.surface=UiAction::Secondary;b.enabled=enabled;DrawUiActionButton(r.x+48*s,top,r.w-96*s,48*s,b);};
 button(Google,expired?u8"Google로 다시 로그인":linkedGoogle?u8"Google 계정 연결됨":u8"Google 계정 연결",r.top-260*s,available(LOGIN_GOOGLE)&&!busy()&&(expired||!linkedGoogle));
 button(Apple,expired?u8"Apple로 다시 로그인":linkedApple?u8"Apple 계정 연결됨":u8"Apple 계정 연결",r.top-328*s,available(LOGIN_APPLE)&&!busy()&&(expired||!linkedApple));
 if(!NetServerUrl()[0])label(u8"서버 연결 후 계정을 연결할 수 있습니다.",bottom+224*s,.60f);
 else if(!available(LOGIN_GOOGLE)&&!available(LOGIN_APPLE))label(u8"현재 사용 가능한 소셜 인증이 없습니다.",bottom+224*s,.60f);
 if(!message.empty()){const auto lines=Mailbox::wrap(message,42);int top=bottom+170*s;for(const auto& line:lines){if(top<bottom+102*s)break;label(line.c_str(),top,.54f);top-=28*s;}}
 if(busy())button(Cancel,u8"인증 취소",bottom+82*s,true);
 else if(!expired)button(DeleteAccount,u8"계정 탈퇴",bottom+82*s,NetServerUrl()[0]&&gNetUserId>0);
}
bool touch(int phase,int id,float x,float y){
 if(Mailbox::maintenance())return false;
 const bool own=modal()||(drawHandle==MD_TITLE&&busy());int hit=-1;for(int i=0;i<touchIndex;++i){const int command=touchRect[i][4];if(command<Account||command>BackAccount)continue;if(x>=touchRect[i][0]&&x<=touchRect[i][0]+touchRect[i][2]&&y<=touchRect[i][1]&&y>=touchRect[i][1]-touchRect[i][3])hit=command;}
 if(phase==0){if(finger>=0)return own;if(hit<0)return own;finger=id;pressed=hit;startX=x;startY=y;moved=false;return true;}
 if(finger!=id)return own;if(phase==1){moved|=std::abs(x-startX)>10*DX/640.f||std::abs(y-startY)>10*DX/640.f;return true;}
 if(phase==2||phase==3){const int action=pressed;const bool invoke=phase==2&&!moved&&hit==action;finger=pressed=-1;if(!invoke)return true;
  if(action==Account){linkView=true;accountDeleteView=false;message.clear();NetFlush();refreshProviders();}
  else if(action==DeleteAccount&&!busy()){accountDeleteView=true;accountDeleteKnown=false;accountDeleteAt=0;message=u8"삭제 예약을 확인하고 있습니다.";accountRequest(0);}
  else if(action==ConfirmDelete&&accountDeleteView&&accountDeleteKnown&&!busy()&&accountDeleteAt==0)accountRequest(1);
  else if(action==CancelDelete&&accountDeleteView&&accountDeleteKnown&&!busy()&&accountDeleteAt>0)accountRequest(2);
  else if(action==BackAccount&&!busy()){accountDeleteView=false;message.clear();}
  else if(action==Cancel)cancel();
  else if(action==Close&&!busy()&&!needsReauth())linkView=false;
  else if(action==Google||action==Apple)start(action==Google?LOGIN_GOOGLE:LOGIN_APPLE,!needsReauth());
  return true;
 }
 return own;
}
}
