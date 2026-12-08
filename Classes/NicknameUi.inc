// Included by Core.cpp. A native edit box keeps platform IME composition intact.
#include "NicknamePolicy.h"
#include "Nickname.h"
#include "RailStoryModel.h"
#include "RetroUiLayout.h"
namespace NicknameUi {
static cocos2d::ui::EditBox* editor=nullptr;
static int finger=-1,pressed=-1;static int buttons[4][4]={};static bool deferred=false;
static std::string checked;static bool recovering=false;
static bool expectingSuggestion=false;
static bool qaDone=false;
static std::string error;
static bool qaFlow(){
#ifdef GAMEDEBUG
 const char* path=getenv("CS_QA_ACCOUNT_PATH");return getenv("CS_QA_NICKNAME_FLOW")&&path&&std::string(path).find("/output/rail-story/nickname-")!=std::string::npos;
#else
 return false;
#endif
}
static bool reviewing(){
#ifdef GAMEDEBUG
 const char* path=getenv("CS_CASTLE_REVIEW_PATH");return getenv("CS_NICKNAME_REVIEW")&&path&&std::string(path).find("/output/nickname/")!=std::string::npos;
#else
 return false;
#endif
}
static bool needed(){
 if(reviewing())return !deferred&&drawHandle!=MD_LOGO;
 bool siegeReview=false;
#ifdef GAMEDEBUG
 if(const char* mode=getenv("CS_ASYNC_SIEGE_REVIEW")){const char* account=getenv("CS_QA_ACCOUNT_PATH");siegeReview=std::string(mode)=="nickname"&&account&&std::string(account).find("/output/async-siege/")!=std::string::npos;}
#endif
 return drawHandle==MD_LOBBY&&robin.nickname.empty()&&
  (editor||Nickname::openRequested||(!deferred&&popUpCnt==0&&!SharedRewardOpen()&&(robin.railStory==RailStoryModel::Warning||robin.railStory==RailStoryModel::Complete)))&&
  (qaFlow()||siegeReview||(!getenv("CS_RAIL_STORY_REVIEW")&&!getenv("CS_MERGE_REVIEW")&&!getenv("CS_CASTLE_REVIEW_PATH")));
}
static void dispose(){if(editor){editor->removeFromParent();editor=nullptr;checked.clear();error.clear();recovering=false;}finger=-1;}
static bool active(){if(!needed()){dispose();return false;}return true;}
static int hit(float x,float y){for(int i=0;i<4;++i){const int* r=buttons[i];if(x>=r[0]&&x<=r[0]+r[2]&&y<=r[1]&&y>=r[1]-r[3])return i;}return -1;}
static void submit(){
 if(!editor)return;
 const std::string value=editor->getText();
 const auto result=NicknamePolicy::validate(value);
 if(result!=NicknamePolicy::Valid){PlayMusic(M_ERROR);error=result==NicknamePolicy::Length?u8"닉네임은 2~12자로 입력해 주세요.":u8"지원하는 문자와 숫자, 밑줄만 사용할 수 있습니다.";return;}
 if(checked!=value){PlayMusic(M_ERROR);error=u8"중복 확인을 먼저 눌러 주세요.";return;}
 Nickname::request("claim",value);
}
static void draw(){
 if(Nickname::result){const int result=Nickname::result;Nickname::result=0;
  if(result==3){PlayMusic(M_UI_CONFIRM);robin.nickname=Nickname::name;SaveGame();NetCheckpoint();dispose();recovering=false;Nickname::openRequested=false;mustRefresh=true;return;}
  if(result==1){
   PlayMusic(M_SELECT);
   if(editor&&expectingSuggestion)editor->setText(Nickname::name.c_str());
   if(editor&&Nickname::name==editor->getText()){checked=Nickname::name;error=u8"사용할 수 있는 이름입니다.";}
   else {checked.clear();error.clear();}
  }
  else if(result!=4){PlayMusic(M_ERROR);checked.clear();error=result==2?u8"이미 사용 중인 이름입니다. 다른 이름을 골라 주세요.":result==-2?u8"사용할 수 없는 이름입니다.":u8"서버에 연결하지 못했습니다. 다시 시도해 주세요.";}
 }
 gTutorialTouchFunc=TUTORIAL_TOUCH_FREE;ResetRectPoint();
 const float s=DX/640.f;const auto r=RetroUi::Dialog(DX,DY);
 MemRect(0,DY,DX,DY,0x101820);DrawUiPopupFrame(r.x,r.top,r.w,r.h);
 const auto label=[&](const char* value,int y,int height,PixelTextStyle::Size size){DrawUiTextBox(value,r.x+12*s,y,r.w-24*s,height*s,COLOR_WHITE,UiTextSizeZoom(size));};
 label(u8"성주님의 이름",r.top-28*s,48,PixelTextStyle::Large);
 label(u8"세바스찬: 어떻게 불러 드리면 되겠습니까?",r.top-100*s,64,PixelTextStyle::Medium);
 label(u8"한글·영문·일본어·한자 등을 섞어 쓸 수 있습니다.",r.top-176*s,64,PixelTextStyle::Small);
 label(u8"2~12자 · 숫자/밑줄(_) 가능 · 공백 불가",r.top-244*s,48,PixelTextStyle::Small);
 const int inputTop=r.top-308*s;
 DrawUiPopupFrame(r.x+32*s,inputTop,r.w-64*s,80*s);
 if(!editor){
  editor=cocos2d::ui::EditBox::create(cocos2d::Size(r.w-88*s,64*s),cocos2d::ui::Scale9Sprite::create());
  if(editor){
   editor->setInputMode(cocos2d::ui::EditBox::InputMode::SINGLE_LINE);
   editor->setInputFlag(cocos2d::ui::EditBox::InputFlag::SENSITIVE);
   editor->setReturnType(cocos2d::ui::EditBox::KeyboardReturnType::DONE);
   editor->setMaxLength(24);editor->setFont("fonts/unifont-16.0.01.otf",PixelTextStyle::Input*s);
   editor->setFontColor(cocos2d::Color3B::WHITE);
   cocos2d::Director::getInstance()->getRunningScene()->addChild(editor,10000);
   if(!reviewing()&&!recovering){recovering=true;Nickname::request("status","");}
  }
 }
 if(editor)editor->setPosition(cocos2d::Vec2(DX/2,inputTop-40*s));
 if(editor){editor->setEnabled(!Nickname::busy);if(!checked.empty()&&checked!=editor->getText()){checked.clear();error.clear();}}
 if(!error.empty())label(error.c_str(),inputTop-164*s,72,PixelTextStyle::Small);
 for(int i=0;i<4;++i){int* b=buttons[i];b[0]=r.x+32*s+(i==1?(r.w-72*s)/2+8*s:0);b[1]=i>=2?r.top-r.h+(i==2?116:60)*s:inputTop-96*s;b[2]=i>=2?r.w-64*s:(r.w-72*s)/2;b[3]=i<2?52*s:44*s;
  UiAction::Button ui;ui.text=i==0?u8"중복 확인":i==1?u8"이름 추천":i==3?u8"나중에":Nickname::busy?u8"확인 중…":u8"이 이름으로 시작";ui.command=1900001000+i;
  ui.surface=i==2?UiAction::Raised:UiAction::Secondary;ui.fill=0x4BA76C;ui.enabled=editor&&!Nickname::busy&&(i!=2||!checked.empty());
  DrawUiActionButton(b[0],b[1],b[2],b[3],ui);
 }
#ifdef GAMEDEBUG
 if(reviewing()){static int frames=0;++frames;
  // Set fixture text after native layout, as a real suggestion response does.
  if(frames==20&&editor){const std::string mode=getenv("CS_NICKNAME_REVIEW");editor->setText(mode=="max"?u8"가나다라마바사아자차카타":mode=="thai"?u8"ผู้กล้า7":mode=="latin"?u8"NguyễnÉtoile":u8"달빛ねこKnight");} // QA_LITERAL: input data, never translated
  if(frames==45)cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"nickname.png");
  if(frames==60&&editor&&getenv("CS_NICKNAME_REVIEW_EDITING"))editor->openKeyboard();
 }
#endif
}
static bool touch(int phase,int id,float x,float y){
 if(!active())return false;
 if(phase==0){if(finger<0){finger=id;pressed=hit(x,y);}return true;}
 if(finger!=id)return true;
 if(phase==1){if(hit(x,y)!=pressed)pressed=-1;return true;}
 if(phase==2||phase==3){const int action=phase==2&&hit(x,y)==pressed?pressed:-1;finger=-1;
  if(!Nickname::busy&&editor){if(action==3){PlayMusic(M_CLOSEWINDOW);deferred=true;Nickname::openRequested=false;dispose();mustRefresh=true;}else if(action==2)submit();else if(action==1){PlayMusic(M_BUTTON);checked.clear();expectingSuggestion=true;Nickname::request("suggest","");}else if(action==0){const std::string value=editor->getText();expectingSuggestion=false;if(NicknamePolicy::validate(value)==NicknamePolicy::Valid)Nickname::request("check",value);else {PlayMusic(M_ERROR);error=u8"지원하는 문자로 2~12자를 입력해 주세요.";}}}
 }
 return true;
}
static void qaStep(Core* core){
#ifdef GAMEDEBUG
 if(!qaFlow())return;
 static int stage=0,delay=0,ticks=0,entry=0,settingsPopups=0;static long long gold=0,coin=0;static int count=0;static bool laterUsed=false;
 const auto trace=[](const char* line){const char* path=getenv("CS_CASTLE_REVIEW_PATH");if(!path)return;FILE* f=fopen((std::string(path)+"nickname-flow.log").c_str(),"a");if(f){fprintf(f,"%s\n",line);fclose(f);}};
 const auto check=[&](bool ok,const char* label){trace((std::string(ok?"PASS ":"FAIL ")+label).c_str());};
 const std::string mixed=u8"달빛ねこ"+std::to_string(gNetUserId%1000000); // QA_LITERAL: input data, never translated
 if(stage==0&&!robin.nickname.empty()){
  check(robin.nickname==mixed,"cold restart restores the exact mixed nickname");check(!needed(),"named account is not prompted again");stage=99;qaDone=true;return;
 }
 if(stage>=99)return;
 if(robin.railStory!=RailStoryModel::Warning&&stage<15&&!(laterUsed&&robin.railStory==RailStoryModel::Complete))return;
 if(++ticks>18000){check(false,"nickname flow timed out");stage=99;qaDone=true;return;}
 if(delay-->0)return;
 const auto tap=[&](int index,bool drag=false){
  const int* b=buttons[index];const float x=b[0]+b[2]*.5f,y=b[1]-b[3]*.5f;
  cocos2d::Touch t;t.setTouchInfo(987,x,DY-y);core->onTouchBegan(&t,nullptr);
  if(drag){t.setTouchInfo(987,2,DY-2);core->onTouchMoved(&t,nullptr);}
  core->onTouchEnded(&t,nullptr);delay=8;
 };
 const auto tapCommand=[&](int command){for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==command){const auto& b=touchRect[i];cocos2d::Touch t;t.setTouchInfo(987,b[0]+b[2]*.5f,DY-b[1]+b[3]*.5f);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);delay=15;return true;}return false;};
 if(stage==10){if(!popUpCnt||tapCommand(TOUCH_FUNC_POPUP_CLOSE))stage=11;return;}
 if(stage==11){if(popUpCnt)return;check(!needed(),"closing Settings after naming returns to the normal lobby");NetSuspend();trace("DONE nickname flow");stage=99;qaDone=true;return;}
 if(stage==20){if(robin.railStory!=RailStoryModel::Complete||popUpCnt||SharedRewardOpen())return;if(tapCommand(TOUCH_FUNC_SETTING)){check(deferred&&!needed(),"Later allows the real tutorial to finish without repeated naming prompts");stage=21;}return;}
 if(stage==21){settingsPopups=popUpCnt;if(tapCommand(TOUCH_FUNC_OPTION_NICKNAME))stage=22;return;}
 if(stage==22){if(!editor||Nickname::busy)return;check(Nickname::openRequested&&needed(),"Settings reopens naming through actual Core input after Later");check(popUpCnt==settingsPopups,"opening naming does not replay Settings or duplicate the popup stack");stage=0;return;}
 if(stage==0){if(!editor||Nickname::busy)return;if(getenv("CS_QA_NICKNAME_LATER")&&!laterUsed){check(robin.railStory==RailStoryModel::Warning,"Later starts at the actual pre-departure step");tap(3);laterUsed=true;stage=20;return;}gold=robin.gold;coin=robin.coin;count=robin.count;entry=robin.railStory;check(needed(),"nickname opens at the actual tutorial or requested settings entry");editor->setText("a");tap(0);stage=1;return;}
 if(stage==1){check(!error.empty()&&!Nickname::busy&&robin.nickname.empty(),"invalid input cannot submit or advance tutorial");editor->setText("TakenHero");tap(0);stage=2;return;}
 if(stage==2){if(Nickname::busy||Nickname::result)return;check(checked.empty()&&error==u8"이미 사용 중인 이름입니다. 다른 이름을 골라 주세요.","actual server rejects a duplicate through Core pointer release");editor->setText(mixed.c_str());tap(0,true);stage=3;return;}
 if(stage==3){check(!Nickname::busy&&checked.empty(),"dragging away from check does not dispatch a request");tap(0);stage=4;return;}
 if(stage==4){if(Nickname::busy||Nickname::result)return;check(checked==mixed,"mixed nickname availability is checked on the actual server");editor->setText((mixed+"7").c_str());stage=5;delay=8;return;}
 if(stage==5){check(checked.empty(),"editing invalidates a successful duplicate check");tap(1);stage=6;return;}
 if(stage==6){if(Nickname::busy||Nickname::result)return;check(!checked.empty()&&checked==editor->getText()&&NicknamePolicy::validate(checked)==NicknamePolicy::Valid,"recommendation is valid and availability checked");editor->setText(mixed.c_str());stage=7;delay=8;return;}
 if(stage==7){tap(0);stage=8;return;}
 if(stage==8){if(Nickname::busy||Nickname::result)return;check(checked==mixed,"final mixed name is rechecked after recommendation");tap(2);stage=9;return;}
 if(stage==9){if(Nickname::busy||Nickname::result||robin.nickname.empty())return;check(robin.nickname==mixed,"Core confirmation commits the exact mixed nickname");check(robin.gold==gold&&robin.coin==coin&&robin.count==count,"naming preserves wallet and inventory ownership");check(robin.railStory==entry,"naming does not skip or grant tutorial progression");if(laterUsed){stage=10;delay=8;return;}NetSuspend();trace("DONE nickname flow");stage=99;qaDone=true;return;}
#endif
}
}
namespace Nickname {bool qaPending(){return NicknameUi::qaFlow()&&!NicknameUi::qaDone&&((robin.railStory==RailStoryModel::Warning&&!NicknameUi::deferred)||robin.railStory==RailStoryModel::Complete);}}
