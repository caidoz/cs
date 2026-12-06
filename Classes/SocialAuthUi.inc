namespace SocialAuth {
static const int Account=1900000900,Google=1900000901,Apple=1900000902,Cancel=1900000903,Close=1900000904;
static int finger=-1,pressed=-1;static float startX=0,startY=0;static bool moved=false;
void draw(){
 if(!modal())return;gTutorialTouchFunc=TUTORIAL_TOUCH_FREE;ResetRectPoint();const float s=DX/640.f;MemRect(0,DY,DX,DY,0x101820);
 const auto r=RetroUi::Dialog(DX,DY);DrawUiPopupFrame(r.x,r.top,r.w,r.h);const int bottom=r.top-r.h;
 const auto label=[&](const char* text,int top,float zoom=.66f){SetFontColor(COLOR_WHITE);FittedTextStrSolid(text,DX/2,top,r.w-48*s,40*s,zoom*s,CENTER);};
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
}
bool touch(int phase,int id,float x,float y){
 if(Mailbox::maintenance())return false;
 const bool own=modal()||(drawHandle==MD_TITLE&&busy());int hit=-1;for(int i=0;i<touchIndex;++i){const int command=touchRect[i][4];if(command<Account||command>Close)continue;if(x>=touchRect[i][0]&&x<=touchRect[i][0]+touchRect[i][2]&&y<=touchRect[i][1]&&y>=touchRect[i][1]-touchRect[i][3])hit=command;}
 if(phase==0){if(finger>=0)return own;if(hit<0)return own;finger=id;pressed=hit;startX=x;startY=y;moved=false;return true;}
 if(finger!=id)return own;if(phase==1){moved|=std::abs(x-startX)>10*DX/640.f||std::abs(y-startY)>10*DX/640.f;return true;}
 if(phase==2||phase==3){const int action=pressed;const bool invoke=phase==2&&!moved&&hit==action;finger=pressed=-1;if(!invoke)return true;
  if(action==Account){linkView=true;message.clear();NetFlush();refreshProviders();}
  else if(action==Cancel)cancel();
  else if(action==Close&&!busy()&&!needsReauth())linkView=false;
  else if(action==Google||action==Apple)start(action==Google?LOGIN_GOOGLE:LOGIN_APPLE,!needsReauth());
  return true;
 }
 return own;
}
}
