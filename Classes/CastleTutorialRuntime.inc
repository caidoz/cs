#include "CastleTutorialModel.h"
#include "TutorialPointerPresentation.h"
#include <chrono>
void DrawMenuBackdropCrop(cocos2d::Texture2D*,int,int,int,int,int,int,int,int);
namespace DialoguePortrait {
constexpr int Count=12,Minister=6;
// Shared dialogue artwork: native portraits retain a square 96px pixel grid.
void Draw(int face,int x,int top,int size,bool mirror=false){
 if(face<0||face>=Count)return;
 char path[64];snprintf(path,sizeof(path),"res/dialogue-face%d.png",face);
 auto* texture=cocos2d::Director::getInstance()->getTextureCache()->addImage(path);
 if(!texture)return;
 texture->setAliasTexParameters();const auto pixels=texture->getContentSizeInPixels();
 const float scale=std::min(size/pixels.width,size/pixels.height);
 const int w=(int)(pixels.width*scale),h=(int)(pixels.height*scale);
 DrawMenuBackdropCrop(texture,0,0,(int)pixels.width,(int)pixels.height,x+(size-w)/2,top,w,h,mirror);
}
}
void DrawDialoguePortrait(int face,int x,int top,int size){DialoguePortrait::Draw(face,x,top,size);}
int gCastleTutorialStep=-1;
int gCastleTutorialHints=0;   //로비 힌트 비트(CastleTutorial::Hint). 단계와 다른 행에 저장한다
namespace CastleGuide {
// 다른 화면 리뷰(CS_*_REVIEW)가 도는 동안은 안내를 끈다 - 리뷰 캡처에 손가락이 끼면 안 된다.
// CS_TUTORIAL_REVIEW 가 켜져 있으면 리뷰 중에도 안내한다. 보통 플레이에서는 늘 켜져 있다.
static bool DisabledReview(){
 if(getenv("CS_TUTORIAL_REVIEW"))return false;
 static const char* keys[]={"CS_MERGE_REVIEW","CS_CASTLE_REVIEW_PATH","CS_BATTLE_MENU_REVIEW","CS_STAGE_COMBAT_REVIEW","CS_GEAR_ROLE_REVIEW","CS_MAX_WEAPON_REVIEW","CS_ALLY_LINK_REVIEW","CS_ALLIES_BALANCE_REVIEW"};
 for(const char* key:keys)if(getenv(key))return true;
 return false;
}
static void SaveStep(int step){step=CastleTutorial::CompactStep(step);if(gCastleTutorialStep==step)return;gCastleTutorialStep=step;if(step>=CastleTutorial::Done)gCastleTutorialHints&=~CastleTutorial::HintSebastianRecap;MergeTutorialStepChanged();SaveGame();}
static bool Scene(){return drawHandle==MD_LOBBY||drawHandle==MD_PLAY;}
static int sShownStep=-1,sShownScene=-1;
static std::chrono::steady_clock::time_point sAppeared;
static int sSkip[4]={0,0,0,0};   //이번 틀에 그린 「건너뛰기」 네모. 안 그렸으면 폭 0
const float MaskDelay=.9f,MaskFade=.4f;

// One full-screen quad; target rectangles follow the actual control bounds.
// Avoid hundreds of rectangle sprites for the rounded mask on mobile.
//holes 는 {가운데 x, 가운데 y, 반너비, 반높이} - 대상 모양 그대로라 넓은 줄을 밝혀도 둘레가 새지 않는다.
static void Spotlight(const float holes[2][4],int count,float fade,float freeActionTop=0){
 static cocos2d::GLProgram* program=nullptr;
 if(!program){
  const char* fragment=R"(
#ifdef GL_ES
precision mediump float;
#endif
varying vec2 v_texCoord;
uniform vec2 uUvExtent;
uniform vec2 uScreen;
uniform vec4 uHole0;
uniform vec4 uHole1;
uniform float uCount;
uniform float uFade;
uniform float uFreeActionTop;
float hole(vec2 p,vec4 b){
 vec2 q=abs(p-b.xy)-b.zw;
 return length(max(q,vec2(0.0)))+min(max(q.x,q.y),0.0);
}
void main(){
 vec2 uv=v_texCoord/uUvExtent;
 vec2 p=vec2(uv.x,1.0-uv.y)*uScreen;
 float d=hole(p,uHole0);
 if(uCount>1.5)d=min(d,hole(p,uHole1));
 float shade=smoothstep(0.0,1.0,d);
 if(p.y<=uFreeActionTop)shade=0.0;
 gl_FragColor=vec4(0.0,0.0,0.0,shade*.48*uFade);
})";
  program=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,fragment);
  if(!program)return;program->retain();
 }
 LoadSpriteFromTexture(MEMRECT_IMG);
 auto* target=renderSprite[getSpriteIdx];
 target->setPosition(cocos2d::Vec2(0,DY));
 target->setTextureRect(cocos2d::Rect(0,0,DX,DY));
 target->setColor(cocos2d::Color3B::WHITE);target->setOpacity(255);
 auto* state=cocos2d::GLProgramState::getOrCreateWithGLProgram(program);
 const auto* texture=target->getTexture();
 state->setUniformVec2("uUvExtent",cocos2d::Vec2((float)DX/texture->getPixelsWide(),(float)DY/texture->getPixelsHigh()));
 state->setUniformVec2("uScreen",cocos2d::Vec2(DX,DY));
 state->setUniformVec4("uHole0",cocos2d::Vec4(holes[0][0],holes[0][1],holes[0][2],holes[0][3]));
 state->setUniformVec4("uHole1",cocos2d::Vec4(holes[1][0],holes[1][1],holes[1][2],holes[1][3]));
 state->setUniformFloat("uCount",(float)count);state->setUniformFloat("uFade",fade);
 state->setUniformFloat("uFreeActionTop",freeActionTop);
 target->setGLProgramState(state);target->setBlendFunc(cocos2d::BlendFunc::ALPHA_PREMULTIPLIED);
 AfterSpriting(target);
}

// Tutorial-only large outlined copy and a continuously flowing accent frame.
// Other menus retain the ordinary shared text roles without outlines.
static float GuideClock(){static const auto start=std::chrono::steady_clock::now();return std::chrono::duration<float>(std::chrono::steady_clock::now()-start).count();}
static int GuideColor(float at){
 const int colors[]={0x65CFFF,0xB5A7F5,0xF5CD75,0x7DDBC4};
 const float phase=std::fmod(std::max(0.f,at),4.f);const int from=(int)phase,to=(from+1)%4;const float t=phase-from;
 int value=0;for(int shift:{16,8,0})value|=(int)(((colors[from]>>shift)&255)*(1-t)+((colors[to]>>shift)&255)*t)<<shift;
 return value;
}
static void GuideFrame(int x,int top,int w,int h,float clock){
 DrawRenewalPanel(x,top,w,h,0x101820,0x425563);
 const float s=DX/640.f;const int edge=std::max(2,(int)(3*s)),step=std::max(8,(int)(24*s));
 const int perimeter=2*(w+h);
 for(int side=0;side<4;++side){const int length=side%2?h:w;
  const int offset=side==0?0:side==1?w:side==2?w+h:2*w+h;
  for(int d=0;d<length;d+=step){const int n=std::min(step,length-d),color=GuideColor(clock*.45f+4.f*(offset+d)/perimeter);
   if(side==0)MemRect(x+d,top,n,edge,color);
   else if(side==1)MemRect(x+w-edge,top-d,edge,n,color);
   else if(side==2)MemRect(x+w-d-n,top-h+edge,n,edge,color);
   else MemRect(x,top-h+d+n,edge,n,color);
  }
 }
}
static void Speech(const char* text,int x,int top,int w,int h,int color,float size){
 DrawUiTextBox(text,x,top,w,h,color,size);
}
static int HandFrame(float age){return (int)(age*8.f);}
static void Hand(float x,float y,int frame,float zoom){
 TutorialPointer::Scope pointerScope;
 // DrawHand supplies the authored press frames and the legacy bounce.
 DrawHand((int)roundf(x-17*_2X*zoom),(int)roundf(y+3*_2X*zoom),frame,zoom);
}
static void CardBody(const float holes[2][4],int count,const char* title,const char* text,const char* progress,bool observe,int* skipBox,int skipCommand,int freeActionTop=0){
 const float s=DX/640.f;
 const bool skip=skipBox!=nullptr;
 const int x=(int)(32*s),w=DX-2*x;
 const float bodyZoom=UiTextSizeZoom(PixelTextStyle::Large);
 const int head=(int)(42*s),body=UiWrappedTextHeight(text,w,bodyZoom)+(int)(8*s),foot=observe||freeActionTop>0?(int)(42*s):0;
 const int height=head+body+foot;
 const int candidates[]={DY/2+height/2,(int)(DY*.62f)+height/2,(int)(DY*.38f)+height/2,(int)(DY*.72f)+height/2,(int)(DY*.28f)+height/2};
 int top=candidates[0];float best=-1.e9f;
 for(int y:candidates){
  y=Max(height+Max((int)(96*s),freeActionTop+(int)(24*s)),Min(DY-(int)(112*s),y));
  float clearance=1.e9f;
  for(int i=0;i<count;++i){
   clearance=Min(clearance,Max((y-height)-(holes[i][1]+holes[i][3]),(holes[i][1]-holes[i][3])-y));
  }
  if(clearance>best){best=clearance;top=y;}
  if(clearance>32*s)break;
 }
 const int pad=(int)(14*s);GuideFrame(x-pad,top+pad,w+pad*2,height+pad*2,GuideClock());
 Speech(title,x,top,w,head,0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Large));
 Speech(text,x,top-head,w,body,0xFFFFFF,bodyZoom);
 const int footTop=top-head-body;
 if(freeActionTop>0)Speech(u8"대포 · 공격 · 보급은 자유롭게 선택하세요",x,footTop,w,foot,0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Medium));
 else if(observe)Speech(u8"화면을 눌러 확인하세요",x,footTop,w,foot,0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Medium));
 if(skip){
  skipBox[0]=DX-(int)(184*s);skipBox[1]=DY-(int)(24*s);skipBox[2]=(int)(160*s);skipBox[3]=(int)(48*s);
  DrawUiButton(skipBox[0],skipBox[1],skipBox[2],skipBox[3],u8"건너뛰기",skipCommand);
 }
}
static void Card(const float holes[2][4],int count){
 const char* title="";const char* text="";
 if(!MergeTutorialCaption(&title,&text))return;
 const bool battle=drawHandle==MD_PLAY&&!MergeTutorialPreparing();
 const bool observe=battle&&CastleTutorial::Observing(gCastleTutorialStep,(gCastleTutorialHints&CastleTutorial::HintSebastianRecap)!=0)&&!MergeTutorialStuck();
 const bool skip=battle&&CastleTutorial::Skippable(gCastleTutorialStep,(gCastleTutorialHints&CastleTutorial::HintSebastianRecap)!=0);
 const int lesson=CastleTutorial::Lesson(gCastleTutorialStep);
 char progress[16]={},heading[192];
 if(battle&&lesson>0){snprintf(progress,sizeof(progress),"%d / %d",lesson,(int)CastleTutorial::StepCount);snprintf(heading,sizeof(heading),u8"%s · %s",progress,title);}
 else snprintf(heading,sizeof(heading),"%s",title);
 CardBody(holes,count,heading,text,progress,observe,skip?sSkip:nullptr,TOUCH_FUNC_TUTORIAL_SKIP,battle?MergeTutorialFreeActionTop():0);
}
//밝힌 네모(x, 윗변, 너비, 높이)를 마스크가 읽는 {가운데, 반너비} 로.
static void Holes(const int rects[2][4],int count,float lit[2][4]){
 const float margin=4.f*DX/640.f;
 for(int i=0;i<count;++i){
  const int* r=rects[i];lit[i][0]=r[0]+r[2]*.5f;lit[i][1]=r[1]-r[3]*.5f;
  lit[i][2]=r[2]*.5f+margin;lit[i][3]=r[3]*.5f+margin;
 }
}

}
//---- 모드 안내(공성전 · 보스 습격) ----
//
//첫 튜토리얼과 같은 마스크·카드·손가락을 쓴다. 무엇을 언제 보일지는 부르는 쪽(ModeGuide.inc)이 정한다.
void DrawCrewStrategySpotlight(const int rects[2][4],int count,float age,bool drag){
 using namespace CastleGuide;
 const int savedAlpha=m_lgrpAlpha;
 float holes[2][4]={};Holes(rects,count,holes);
 Spotlight(holes,count,Min(1.f,age/.25f));
 SetAlpha(32);
 if(count>0&&TutorialPointer::ready(age,!touchDisable&&!IsTurnPhaseAnnouncementActive())){
  const float phase=std::fmod(age,2.f),t=drag?Max(0.f,Min(1.f,(phase-.25f)/1.1f)):0;
  const float eased=t*t*(3-2*t);
  const float x=holes[0][0]+(drag&&count>1?(holes[1][0]-holes[0][0])*eased:0);
  const float y=holes[0][1]+(drag&&count>1?(holes[1][1]-holes[0][1])*eased:0);
  Hand(x,y,HandFrame(age),DX/640.f);
 }
 SetAlpha(savedAlpha);
}
void DrawTutorialGuideLine(const char* text,int x,int top,int width,int height,int footerHeight){
 const float scale=DX/640.f;
 CastleGuide::GuideFrame(x,top,width,height,CastleGuide::GuideClock());
 CastleGuide::Speech(text,x+(int)(12*scale),top-(int)(5*scale),width-(int)(24*scale),height-(int)(10*scale)-footerHeight,0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Small));
}
bool CastleModeGuideAllowed(){return getenv("CS_MODE_TUTORIAL_REVIEW")!=nullptr;}
//본 것으로 남긴다. 검증 실행은 계정에 저장하지 않는다.
void CastleModeGuideDone(int bit){if(getenv("CS_MODE_TUTORIAL_REVIEW"))gCastleTutorialHints|=bit;else CastleTutorialHintMark(bit);}
void CastleModeGuideForget(int bits){if(getenv("CS_MODE_TUTORIAL_REVIEW"))gCastleTutorialHints&=~bits;}
void CastleModeGuideDraw(const int rects[2][4],int count,const char* title,const char* text,int page,int pages,bool observe,float age,const int* hand,int skip[4]){
 using namespace CastleGuide;
 const float fade=Min(1.f,Max(0.f,age/.35f));
 const int savedAlpha=m_lgrpAlpha;
 float lit[2][4]={};Holes(rects,count,lit);
 Spotlight(lit,count,fade);
 SetAlpha(32);
 char progress[16];snprintf(progress,sizeof(progress),"%d / %d",page+1,pages);
 CardBody(lit,count,title,text,progress,observe,skip,0);
 if(hand&&TutorialPointer::ready(age,!touchDisable&&!IsTurnPhaseAnnouncementActive()))Hand(hand[0],hand[1],HandFrame(age-TutorialPointer::ReadingDelay),1.8f);
 SetAlpha(savedAlpha);
}
void CastleConversationGuideDraw(const int speaker[4],const char* title,const char* text){
 const int rects[2][4]={{speaker[0],speaker[1],speaker[2],speaker[3]},{}};
 float lit[2][4]={};CastleGuide::Holes(rects,1,lit);
 CastleGuide::CardBody(lit,1,title,text,"",false,nullptr,0);
}
//저장 값: 형식 번호 · 단계 · 힌트 비트. 서버의 값 칸은 0..255 라 단계와 힌트를 한 값에 담지 않는다.
void CastleTutorialLoadSaved(int version,int step,int hints){
 if(step<0){gCastleTutorialStep=-1;gCastleTutorialHints=0;return;}
 if(version<2){   //형식 1: 한 값 = 단계 | 힌트<<8
  hints=(step>>8)&0xFF;step=CastleTutorial::FromVersion1(step&0xFF);
  version=2;
 }
 gCastleTutorialHints=CastleTutorial::UpgradeHints(version,step,hints);
 gCastleTutorialStep=CastleTutorial::UpgradeStep(version,step,hints);
 if(version<9&&gCastleTutorialStep>=CastleTutorial::Done&&CrewFeatureUnlocked())gCastleTutorialHints|=CastleTutorial::HintCrewReward|CastleTutorial::HintCrewMenu|CastleTutorial::HintCrewSkill;
}
//새 게임·리뷰 픽스처: 지금 형식의 단계 하나를 넣는다(-1 은 아직 정하지 않음).
void CastleTutorialLoad(int step){CastleTutorialLoadSaved(CastleTutorial::Version,step,0);}
void CastleTutorialNewGame(){robin.railStory=1;robin.railStoryGear=0;robin.railStoryRoomLevel=0;gCastleTutorialStep=CastleTutorial::Welcome;gCastleTutorialHints=0;robin.demoSeen[DEMO_TUTORIAL_END]=true;}
bool CastleTutorialEnabled(){return !CastleGuide::DisabledReview()&&gCastleTutorialStep>=0;}
bool CastleTutorialLive(){return CastleTutorialEnabled()&&gCastleTutorialStep<CastleTutorial::Done;}
bool CastleTutorialHintSeen(int bit){return (gCastleTutorialHints&bit)!=0;}
void CastleTutorialHintMark(int bit){if(gCastleTutorialHints&bit)return;gCastleTutorialHints|=bit;SaveGame();}
void CastleTutorialEvent(int event){
 if(CastleGuide::DisabledReview()||!CastleGuide::Scene())return;
 if(gCastleTutorialStep==CastleTutorial::CrewSkill&&event==CastleTutorial::CrewSkillUsed){
  gCastleTutorialHints|=CastleTutorial::HintCrewSkill;
  if(gCastleTutorialHints&CastleTutorial::HintCrewMenu){CastleGuide::SaveStep(CastleTutorial::Done);return;}
 }
 CastleGuide::SaveStep(CastleTutorial::Advance(gCastleTutorialStep,(CastleTutorial::Event)event,(gCastleTutorialHints&CastleTutorial::HintSebastianRecap)!=0));
}
//안내 카드가 다 나타나 읽을 수 있는가. 뜨기도 전에 누른 손가락이 읽는 단계를 넘기지 않게 한다.
bool CastleTutorialReadable(){
 using namespace CastleGuide;
 return sShownStep==gCastleTutorialStep&&sShownScene==drawHandle&&
  std::chrono::duration<float>(std::chrono::steady_clock::now()-sAppeared).count()>=MaskDelay+TutorialPointer::ReadingDelay;
}
bool CastleTutorialSkipBox(int rect[4]){
 for(int k=0;k<4;++k)rect[k]=CastleGuide::sSkip[k];
 return rect[2]>0;
}
//읽는 단계(반격·번개·목표)는 카드가 5초 보이면 스스로 넘어간다. 단계가 바뀐 시각을 여기서 잰다.
static int sObservedStep=-1;static std::chrono::steady_clock::time_point sObservedAt;
void CastleTutorialUpdate(){
 using namespace CastleTutorial;
 if(CastleGuide::DisabledReview()||!CastleGuide::Scene())return;
 if(gCastleTutorialStep<0){if(robin.stage>0||robin.demoSeen[DEMO_TUTORIAL_END])gCastleTutorialHints|=HintSebastianRecap;CastleGuide::SaveStep(Welcome);}
 if(gCastleTutorialStep==Welcome)CastleGuide::SaveStep(Depart);
 if(gCastleTutorialStep>=Done)return;
 if(CompactStep(gCastleTutorialStep)!=gCastleTutorialStep){CastleGuide::SaveStep(CompactStep(gCastleTutorialStep));return;}
 //이어 할 판이 없는데 로비에서 전투 단계에 있으면 처음으로 돌린다 - 다시 들어가면 새 판이다.
 if(drawHandle==MD_LOBBY&&!MergeRouletteActive()&&gCastleTutorialStep>Depart&&!MergeTutorialResumable()){CastleGuide::SaveStep(Depart);return;}
 // A missing pair is recovered by another spin; never invent a merge event.
 if(drawHandle==MD_PLAY&&Observing(gCastleTutorialStep,(gCastleTutorialHints&HintSebastianRecap)!=0)&&!MergeTutorialStuck()){
  int rects[2][4]={};
  if(MergeTutorialFocus(rects)==0){sObservedStep=-1;return;}   //아직 밝힐 것이 안 보이면 시계도 안 돈다
  const auto now=std::chrono::steady_clock::now();
  if(sObservedStep!=gCastleTutorialStep){sObservedStep=gCastleTutorialStep;sObservedAt=now;return;}
  if(std::chrono::duration<float>(now-sObservedAt).count()>=CastleGuide::MaskDelay+CastleGuide::MaskFade+5.f)CastleTutorialEvent(Observed);
 }else sObservedStep=-1;
}
bool CastleTutorialCommand(int command){
 using namespace CastleTutorial;
 if(command<TOUCH_FUNC_TUTORIAL_NEXT||command>TOUCH_FUNC_TUTORIAL_HELP)return false;
 if(CastleGuide::DisabledReview()||!CastleGuide::Scene())return true;
 if(command==TOUCH_FUNC_TUTORIAL_HELP){CastleGuide::SaveStep(Welcome);return true;}
 if(gCastleTutorialStep<0||gCastleTutorialStep>=Done)return true;
 if(command==TOUCH_FUNC_TUTORIAL_SKIP){Funnel::Mark(Funnel::TutorialSkip);if(CrewFeatureUnlocked()&&(gCastleTutorialHints&CastleTutorial::HintCrewMenu)&&gCastleTutorialStep>=CrewSupply)gCastleTutorialHints|=CastleTutorial::HintCrewSkill;MergeTutorialUnlock();CastleGuide::SaveStep(Done);}
 else if(command==TOUCH_FUNC_TUTORIAL_SKIP_STEP)CastleGuide::SaveStep(gCastleTutorialStep+1);
 else if(command==TOUCH_FUNC_TUTORIAL_NEXT)CastleTutorialEvent(Next);
 return true;
}
void CastleTutorialDraw(){
 using namespace CastleTutorial;
 using namespace CastleGuide;
 sSkip[2]=0;
 if(DisabledReview()||!CastleGuide::Scene()||RailStoryOverlayActive()||gCastleTutorialStep<0||gCastleTutorialStep>=Done||popUpCnt>0||isDemo){sShownStep=sShownScene=-1;return;}
 int holes[2][4]={};const int count=CastleTutorialFocus(holes);
 const char *captionTitle="",*captionText="";
 if(!count||!MergeTutorialCaption(&captionTitle,&captionText)){sShownStep=sShownScene=-1;return;} // Start the reading delay only after the actual target has settled.
 // Give each newly visible screen time to be read before the focus appears.
 const auto now=std::chrono::steady_clock::now();
 if(sShownStep!=gCastleTutorialStep||sShownScene!=drawHandle){sShownStep=gCastleTutorialStep;sShownScene=drawHandle;sAppeared=now;}
 const float seconds=std::chrono::duration<float>(now-sAppeared).count();
 if(seconds<MaskDelay)return;
 const float fade=Min(1.f,(seconds-MaskDelay)/MaskFade);
 const int savedAlpha=m_lgrpAlpha;
 float lit[2][4]={};
 const float margin=4.f*DX/640.f;
 for(int i=0;i<count;++i){
  const int* r=holes[i];lit[i][0]=r[0]+r[2]*.5f;lit[i][1]=r[1]-r[3]*.5f;
  lit[i][2]=r[2]*.5f+margin;lit[i][3]=r[3]*.5f+margin;
 }
 Spotlight(lit,count,fade,MergeTutorialActionsExplained()?MergeTutorialFreeActionTop():0);
 SetAlpha(32); // Keep cached per-glyph labels fully legible throughout the mask fade.
 Card(lit,count);
 //읽기만 하는 단계에는 손가락을 올리지 않는다 - 누를 것이 없다.
 if(TutorialPointer::ready(seconds-MaskDelay,!touchDisable&&!IsTurnPhaseAnnouncementActive())&&!(drawHandle==MD_PLAY&&Observing(gCastleTutorialStep,(gCastleTutorialHints&HintSebastianRecap)!=0)&&!MergeTutorialStuck())){
  const bool drag=count==2&&MergeTutorialDrag();
  const float handAge=Max(0.f,seconds-MaskDelay-TutorialPointer::ReadingDelay);
  const float phase=std::fmod(handAge,2.2f);
  const float t=drag?Min(1.f,Max(0.f,(phase-.3f)/1.2f)):0.f;
  const float eased=t*t*(3-2*t);
  float hx=holes[0][0]+holes[0][2]*.5f,hy=holes[0][1]-holes[0][3]*.5f;
  if(drag){
   const float dx=holes[1][0]+holes[1][2]*.5f-hx,dy=holes[1][1]-holes[1][3]*.5f-hy;
   // Recent positions follow the moving hand; never stamp the full future path.
   for(int i=5;i>=1;--i){
    const float past=(phase-.07f*i-.3f)/1.2f;
    if(past<=0||past>=1||t>=1)continue;
    const float along=past*past*(3-2*past);
    SetAlpha((int)((18-3*i)*fade));
    Hand(hx+dx*along,hy+dy*along,5,1.8f);
   }
   hx+=dx*eased;hy+=dy*eased;
  }
  SetAlpha(32);
  Hand(hx,hy,drag&&t>0&&t<1?5:HandFrame(handAge),1.8f);
 }
 SetAlpha(savedAlpha);
}
