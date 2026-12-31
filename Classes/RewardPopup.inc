// Shared full-screen rewards. Chests open automatically and reveal all cards together.
#include <functional>
#include <vector>
#include <string>
#include "RewardRevealLayout.h"
#include "CollectionRewardMotion.h"
namespace RewardPopup {
struct Entry { int type=0,detail=0,grade=0,lv=1; long long count=1; int fragmentHero=-1; UiAction::Resource currency=UiAction::NoResource; bool growthStars=false; int enhancement=0; };
enum { PanelFrames=12, DropFrames=16, BounceFrames=14, ChestReadyFrame=DropFrames+6, OpenFrame=60, CardStart=78, CardStep=20, SlideFrames=12, FlipInterval=3, BackFrames=8, FlipFrames=12 };
enum { AwaitTap=0x10000000 };
static bool opened=false;
static bool chestOpened=false;
static bool collection=false;static int collectionEnd=0;
static int chestDetail=BOX_PAID0;
static int age=0;
static float sourceX=0,sourceY=0;
struct CardCache {cocos2d::RenderTexture* target=nullptr; cocos2d::Sprite* image=nullptr;cocos2d::ClippingRectangleNode* clip=nullptr;};
static std::vector<CardCache> cards;
struct CombatSummary {
 bool enabled=false,started=false;
 std::string heading,finished,current,lootTitle;
 int regionCleared=0,regionTotal=100;
 std::vector<Entry> totals;
 std::vector<CardCache> cards;
};
static CombatSummary combatSummary;
inline void clearCardPool(std::vector<CardCache>& pool){for(auto& c:pool){if(c.clip)c.clip->release();if(c.image)c.image->release();if(c.target)c.target->release();}pool.clear();}
inline void clearCards(){clearCardPool(cards);clearCardPool(combatSummary.cards);}
static std::string title,buttonText,summaryNote;
static std::vector<Entry> entries;
static std::vector<bool> revealed;
static std::vector<bool> landed;
static std::vector<int> starts;
static int released=0;
static std::function<void(int,int,int,int,const char*)> drawButton;
static std::function<void()> onClose;
static int bx=0,by=0,bw=0,bh=0,pointer=-1;
static float scroll=0,downY=0,previousY=0;
static bool manualScroll=false,dragged=false,buttonDown=false;
inline bool open(){return opened;}
inline int ticks(){return age;}
inline float easeOut(float t){t=std::max(0.f,std::min(1.f,t));return 1-(1-t)*(1-t)*(1-t);}
inline int tier(const Entry& e){return e.growthStars?0:e.fragmentHero>=0?6:e.type==ITEM_GOLD||e.type==ITEM_HEART?0:GetItemStar(e.type,e.detail,e.grade);}
inline bool valuable(const Entry& e){
 if(e.fragmentHero>=0||e.growthStars)return true;
 const auto kind=e.type==ITEM_CREW?CollectionRewardMotion::Crew:e.type>=ITEM_SWORD&&e.type<ITEM_NECK?CollectionRewardMotion::Gear:e.type==ITEM_IRON?CollectionRewardMotion::Ore:e.type==ITEM_ESSENCE?CollectionRewardMotion::Essence:CollectionRewardMotion::Other;
 return CollectionRewardMotion::valuable(kind,e.detail,tier(e));
}
inline int cardFlipEnd(int i){return starts[i]+(collection?CollectionRewardMotion::Drop:BackFrames+FlipFrames);}
inline int cardLandFrame(int i){return starts[i]+(collection?CollectionRewardMotion::Drop:SlideFrames);}
inline void landingSound(int card){
#ifdef GAMEDEBUG
 const int before=GameSfxPlayedCount();
#endif
 PlayMusic(M_DOWN);
#ifdef GAMEDEBUG
 if(getenv("CS_REWARD_LANDING_REVIEW"))if(const char* path=getenv("CS_MERGE_REVIEW_PATH")){
  std::ofstream f(std::string(path)+"landing-sounds.tsv",std::ios::app);
  f<<card<<'\t'<<age<<'\t'<<(card>=0?cardLandFrame(card):age)<<'\t'<<(GameSfxPlayedCount()-before)<<'\t'<<(option.se?1:0)<<'\n';
 }
#endif
}
inline int summaryStart(){return collection?0:released<(int)entries.size()?AwaitTap:entries.empty()?CardStart:cardFlipEnd((int)entries.size()-1)+12;}
inline int endFrame(){return collection?collectionEnd+8:summaryStart()+26;}
inline bool ready(){return opened&&(collection||released==(int)entries.size())&&age>=endFrame();}
inline RewardReveal::Layout viewLayout(){const bool result=combatSummary.enabled&&ready();return RewardReveal::Layout(DX,DY,result?(int)combatSummary.totals.size():(int)entries.size(),result?172.f:0.f);}
inline bool waitingForNext(){return opened&&chestOpened&&!collection&&released<(int)entries.size()&&(released==0||age>=cardFlipEnd(released-1)+(valuable(entries[released-1])?16:4));}
inline bool revealNext(){if(!waitingForNext())return false;starts[released++]=std::max(age,(int)CardStart);manualScroll=false;return true;}
inline void show(const char* caption,const std::vector<Entry>& list,const char* button,float originX=-1,float originY=-1,int box=BOX_PAID0){
 collection=false;collectionEnd=0;clearCards();combatSummary=CombatSummary();cards.resize(list.size());opened=true;chestOpened=false;chestDetail=box;age=0;title=u8"보상";buttonText=button?button:u8"확인";summaryNote.clear();
 sourceX=originX>=0?originX:DX*.5f;sourceY=originY>=0?originY:DY*.72f;bx=by=bw=bh=0;
 title=caption&&caption[0]?caption:u8"보상";
 entries.clear();
 for(const auto& e:list){
  const bool gear=!e.growthStars&&e.fragmentHero<0&&e.type>=ITEM_SWORD&&e.type<=ITEM_BOOTS;
  bool merged=false;
  if(!gear)for(auto& previous:entries)if(previous.growthStars==e.growthStars&&previous.type==e.type&&previous.detail==e.detail&&previous.grade==e.grade&&previous.lv==e.lv&&previous.fragmentHero==e.fragmentHero&&previous.currency==e.currency){previous.count+=e.count;merged=true;break;}
  if(!merged)entries.push_back(e);
 }
 cards.resize(entries.size());revealed.assign(entries.size(),false);landed.assign(entries.size(),false);starts.clear();
 released=(int)entries.size();starts.assign(entries.size(),CardStart);
 scroll=0;pointer=-1;manualScroll=dragged=buttonDown=false;
}
inline void showCollection(const char* caption,const std::vector<Entry>& list,const char* button){
 show(caption,list,button);collection=true;chestOpened=true;released=(int)entries.size();title=caption&&caption[0]?caption:u8"\ubcf4\uc0c1";
 int start=8;collectionEnd=start;for(size_t i=0;i<entries.size();++i){const bool rare=valuable(entries[i]);starts[i]=start;collectionEnd=std::max(collectionEnd,start+CollectionRewardMotion::duration(rare));start+=rare?16:5;}
}
inline void closeNow(){if(!opened)return;opened=false;clearCards();entries.clear();starts.clear();pointer=-1;const auto closed=onClose;onClose=nullptr;if(closed)closed();}
inline void finishReveal(){
 const bool arrived=std::find(landed.begin(),landed.end(),false)!=landed.end();
 int next=CardStart;for(size_t i=0;i<starts.size();++i){if(starts[i]==AwaitTap)starts[i]=next;next=starts[i]+CardStep+(valuable(entries[i])?16:0);}released=(int)entries.size();
 chestOpened=true;age=endFrame();for(size_t i=0;i<revealed.size();++i){revealed[i]=true;landed[i]=true;}
 if(arrived)landingSound(-1); // One arrival for an instant skip, never a burst of stale card cues.
}
inline void advance(){if(!opened)return;if(!chestOpened){if(age>=ChestReadyFrame){chestOpened=true;age=OpenFrame;PlayMusic(M_CARDSPLIT);revealNext();}}else if(!ready()){finishReveal();}else closeNow();}
inline bool touch(float x,float y,int phase=0,int id=0){
 if(!opened)return false;
 const auto l=viewLayout();
 const bool onButton=ready()&&bw>0&&bh>0&&x>=bx&&x<bx+bw&&y<=by&&y>by-bh;
 if(phase==0&&pointer<0){pointer=id;downY=previousY=y;dragged=false;buttonDown=onButton;}
 else if(pointer==id&&phase==1){
  if(std::abs(y-downY)>6*l.scale)dragged=true;
  if(!buttonDown&&dragged&&l.maximum>0){manualScroll=true;scroll=std::max(0.f,std::min(l.maximum,scroll+y-previousY));}
  previousY=y;
 }else if(pointer==id&&(phase==2||phase==3)){
  pointer=-1;
  if(phase==2&&!dragged){if(!ready())advance();else if(buttonDown&&onButton){PlayMusic(M_UI_CONFIRM);closeNow();}}
 }
 return true;
}
inline void shine(int x,int y,int w,int h,int star,float intensity){
 if(intensity<=0)return;
 const int color=star>=6?0xFFD279:0xD8A3FF;
 SetAlpha((int)(28*intensity));MemRectFrameThick(x-3,y+3,w+6,h+6,color,2);
 const int radius=std::max(3,(int)(7*DX/640.f));
 for(int k=0;k<4;++k){const int sx=x+(k%2?w:0),sy=y-(k/2?h:0);
  MemRect(sx-radius,sy+1,radius*2,2,color);MemRect(sx-1,sy+radius,2,radius*2,0xFFFFFF);
 }
 SetAlpha(32);
}
inline void rareReveal(int x,int y,int w,int h,int star,int elapsed,float s){
 if(elapsed<0||elapsed>=32)return;
 const float t=elapsed/32.f,fade=(1-t)*(1-t);
 const int color=star>=6?0xFFD279:0xD8A3FF;
 const float cx=x+w*.5f,cy=y-h*.5f;
 const int alpha=m_lgrpAlpha;
 // A brief face-up flash, then expanding rays and moving pixel sparkles.
 if(elapsed<6){SetAlpha((int)(18*(1-elapsed/6.f)));MemRect(x,y,w,h,0xFFFFFF);}
 SetAlpha((int)(30*fade));
 for(int k=0;k<16;++k){
  const float a=k*6.2831853f/16.f;
  const float radius=(22+82*t)*s;
  const int px=(int)(cx+std::cos(a)*radius),py=(int)(cy+std::sin(a)*radius);
  const int r=Max(1,(int)((k%2?3:5)*s));
  MemRect(px-r,py+1,r*2,Max(1,(int)(2*s)),k%2?color:0xFFFFFF);
  MemRect(px-1,py+r,Max(1,(int)(2*s)),r*2,k%2?color:0xFFFFFF);
 }
 SetAlpha(alpha);
}
// Capture each revealed front once. Settled cards are one quad, not repeated
// CMF, outlined text, progress shaders and inventory scans every frame.
inline void frontContents(const Entry& e,int x,int y,const RewardReveal::Layout& l){
 if(e.growthStars){
  DrawRenewalPanel(x,y,l.w,l.h,0x182832,0xD8B75B);
  DrawUiTextBox(u8"성장 별",x+(int)(4*l.scale),y-(int)(4*l.scale),l.w-(int)(8*l.scale),(int)(24*l.scale),0xFFE5A2,.6f*l.scale);
  const int size=(int)(160*l.zoom),left=x+(l.w-size)/2,top=y-(int)(32*l.scale);
  DrawRenewalPanel(left,top,size,size,0x263941,0x746546);
  const float z=size*.82f/ITEMICONSIZE;DrawIcon(ICON_STAR,left+(size-ITEMICONSIZE*z)/2,top-(size-ITEMICONSIZE*z)/2,z,COLOR_WHITE,false,false,true);
  char amount[64];snprintf(amount,sizeof(amount),"+%lld",e.count);
  DrawUiTextBox(amount,x+(int)(4*l.scale),y-l.h+(int)(30*l.scale),l.w-(int)(8*l.scale),(int)(26*l.scale),0xFFE5A2,.6f*l.scale);
 }
 else if(e.fragmentHero>=0)DrawHeroFragmentRewardCard(e.fragmentHero,(int)e.count,x,y,l.w,l.h,true,false);
 else if(e.currency!=UiAction::NoResource||(e.type>=ITEM_GEM&&e.type<ITEM_CREW))DrawRewardIconCard(e.type,e.detail,e.grade,e.count,x,y,l.w,l.h,true,e.currency);
 else DrawItemCard(e.type,e.detail,e.grade,e.lv,(long)e.count,false,x,y,false,l.zoom,false,0,0,0,0,true,e.enhancement);
}
inline void cardFront(CardCache& c,const Entry& e,int x,int y,const RewardReveal::Layout& l,float scale=1,float angle=0,float flipWidth=1,bool backFace=false){
 const int w=(int)std::ceil(l.w+8*l.scale),h=(int)std::ceil(l.h+8*l.scale);
 if(!c.target){
  c.target=cocos2d::RenderTexture::create(w,h);
  if(c.target){
   c.target->retain();const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2,a=m_lgrpAlpha;
   PushRenderTarget(c.target,nullptr,true);SetSectionClip(0,h,w,h,true);SetAlpha(32);
   frontContents(e,(int)(4*l.scale),h-(int)(4*l.scale),l);
   PopRenderTarget();clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;SetAlpha(a);
   c.image=cocos2d::Sprite::createWithTexture(c.target->getSprite()->getTexture());c.image->retain();
   c.image->setFlippedY(true);c.image->setAnchorPoint({0,1});
  }
 }
 if(!c.image){frontContents(e,x,y,l);return;}
 if((scale!=1||angle!=0)||flipWidth!=1||backFace){
  if(!c.clip){c.clip=cocos2d::ClippingRectangleNode::create();c.clip->retain();c.clip->addChild(c.image);}
  c.clip->setClippingRegion(cocos2d::Rect(clipX,clipY2,clipX2-clipX,clipY-clipY2));
  if(backFace){
   if(!sprite[CARDBACK_IMG])LoadImg(CARDBACK_IMG);
   if(!sprite[CARDBACK_IMG])return;
   c.image->setTexture(sprite[CARDBACK_IMG]->getTexture());c.image->setTextureRect(cocos2d::Rect(0,2,239,329));c.image->setFlippedY(false);
   c.image->setScaleX(l.w/239.f*scale*flipWidth);c.image->setScaleY(l.h/329.f*scale);
  }else{
   c.image->setTexture(c.target->getSprite()->getTexture());c.image->setTextureRect(cocos2d::Rect(0,0,w,h));c.image->setFlippedY(true);
   c.image->setScaleX(scale*flipWidth);c.image->setScaleY(scale);
  }
  c.image->setAnchorPoint({.5f,.5f});c.image->setRotation(angle);c.image->setPosition({x+l.w*.5f,y-l.h*.5f});c.image->setOpacity(m_lgrpAlpha*255/32);
  AuditDrawnTexture(c.image->getTexture());AdaptiveUi::visit(c.clip);return;
 }
 c.image->setTexture(c.target->getSprite()->getTexture());c.image->setAnchorPoint({0,1});c.image->setScale(1);c.image->setRotation(0);
 const int px=x-(int)(4*l.scale),py=y+(int)(4*l.scale);
 const int left=std::max(px,clipX),right=std::min(px+w,clipX2);
 const int top=std::min(py,clipY),bottom=std::max(py-h,clipY2);
 if(right<=left||top<=bottom)return;
 c.image->setTextureRect(cocos2d::Rect(left-px,bottom-(py-h),right-left,top-bottom));
 c.image->setFlippedY(true);c.image->setPosition({(float)left,(float)top});c.image->setOpacity(m_lgrpAlpha*255/32);
 AuditDrawnTexture(c.image->getTexture());AdaptiveUi::visit(c.image);
}
inline void front(int i,int x,int y,const RewardReveal::Layout& l,float scale=1,float angle=0,float flipWidth=1,bool backFace=false){cardFront(cards[i],entries[i],x,y,l,scale,angle,flipWidth,backFace);}
inline void confirmButton(const RewardReveal::Layout& l){
 bw=(int)(304*l.scale);bh=(int)(72*l.scale);bx=(DX-bw)/2;by=(int)l.footerTop;
 if(drawButton)drawButton(bx,by,bw,bh,u8"확인");
 else{UiAction::Button b;b.text=u8"확인";b.command=-1;b.selected=true;b.sizeRole=UiAction::BattleActionSize;DrawUiActionButton(bx,by,bw,bh,b);}
}
inline void drawCombatSummary(){
 const auto l=viewLayout();const float s=l.scale;auto& result=combatSummary;
 if(!result.started){result.started=true;scroll=0;manualScroll=false;pointer=-1;buttonDown=false;result.cards.resize(result.totals.size());}
 DrawChestRewardBackdrop(chestDetail);SetAlpha(28);MemRect(0,DY,DX,DY,0x050C19);SetAlpha(32);
 if(!sprite[WIN_IMG])LoadImg(WIN_IMG);
 if(sprite[WIN_IMG])DrawImageScale(510,111,512,0,(int)(DX*.5f-210*s),(int)l.ribbonTop,false,0,0,0,0,420*s/510.f,420*s/510.f,sprite[WIN_IMG],WIN_IMG);
 DrawUiTextBox(result.heading.c_str(),(int)(DX*.5f-180*s),(int)(l.ribbonTop-12*s),(int)(360*s),(int)(42*s),0xFFFFFF,.95f*s);
 DrawUiTextBox(result.finished.c_str(),(int)(DX*.5f-180*s),(int)(l.ribbonTop-94*s),(int)(360*s),(int)(22*s),0xFFFFFF,.65f*s);
 const int x=(int)(28*s),top=(int)(l.ribbonTop-124*s),w=DX-(int)(56*s);
 DrawRenewalPanel(x,top,w,(int)(116*s),0x152B3D,0x677D91);
 DrawUiTextBox(u8"현재 도달",x+(int)(12*s),top-(int)(8*s),w-(int)(24*s),(int)(26*s),0xFFFFFF,.65f*s);
 DrawUiTextBox(result.current.c_str(),x+(int)(12*s),top-(int)(34*s),w-(int)(24*s),(int)(28*s),0xFFFFFF,.85f*s);
 DrawUiTextBox(u8"지역 진행",x+(int)(12*s),top-(int)(80*s),(int)(102*s),(int)(24*s),0xFFFFFF,.6f*s);
 DrawUnitCardProgress(x+(int)(120*s),top-(int)(78*s),w-(int)(140*s),(int)(24*s),result.regionCleared,result.regionTotal);
 DrawChestAtlasFrame(ChestImageId(chestDetail),false,x,(int)(l.ribbonTop-252*s),false,32*s/512.f);
 DrawUiTextBox(result.lootTitle.c_str(),x+(int)(42*s),(int)(l.ribbonTop-252*s),w-(int)(42*s),(int)(30*s),0xFFFFFF,.8f*s);
 scroll=std::max(0.f,std::min(l.maximum,scroll));
 SetSectionClip(0,(int)l.top,DX,(int)l.view,false);
 for(int i=0;i<(int)result.totals.size();++i){const int y=(int)l.rowTop(i,scroll);if(y-l.h>l.top||y<l.bottom)continue;cardFront(result.cards[i],result.totals[i],(int)l.left(i,(int)result.totals.size(),DX),y,l);}
 UnSectionClip(false);
 if(l.maximum>0){const int thumb=std::max(24,(int)(l.view*l.view/l.content));MemRect(DX-(int)(10*s),(int)l.top,3,(int)l.view,0x33465B);MemRect(DX-(int)(10*s),(int)(l.top-scroll/l.maximum*(l.view-thumb)),3,thumb,0xFFE2A1);}
 confirmButton(l);
}
inline void draw(){
 if(!opened)return;
 CombatUiScope fixedUi;
 AdaptiveUi::ControlScope screen;AdaptiveUi::ControlPanScope pinned(0);
 if(age<AwaitTap-1024)++age;
 if(!collection&&!chestOpened&&age>=OpenFrame)chestOpened=true;
 if(combatSummary.enabled&&ready()){drawCombatSummary();return;}
 const RewardReveal::Layout l(DX,DY,(int)entries.size());const float s=l.scale;
 DrawChestRewardBackdrop(chestDetail);
 SetAlpha((int)(26*easeOut(age/12.f)));MemRect(0,DY,DX,DY,0x050C19);SetAlpha(32);
 // The chest is presentation only: rewards were committed by the caller.
 const int summaryAge=age-summaryStart();
 if(!collection&&summaryAge<0){
  const float t=std::min(1.f,age/(float)DropFrames),q=t*t;
  const float cx=sourceX+(DX*.5f-sourceX)*easeOut(t);
  const float restingBase=GachaChestBaseY();
  float base=sourceY+(restingBase-sourceY)*q;
  if(age>=DropFrames&&age<DropFrames+BounceFrames)base+=std::sin((age-DropFrames)/(float)BounceFrames*3.14159265f)*7*s;
  const float size=(60+164*easeOut(t))*s;
  const int img=ChestImageId(chestDetail);if(!sprite[img])LoadImg(img);
  if(age==DropFrames)PlayMusic(M_BUTTON);
  if(age==OpenFrame)PlayMusic(M_CARDSPLIT);
  SetAlpha(32);
  if(sprite[img])DrawChestAtlasFrame(img,age>=OpenFrame,(int)(cx-size*.5f),(int)(base+size),true,size/512.f);
  SetAlpha(32);
 }
 int active=-1;
 for(int i=0;i<(int)entries.size();++i){
  if(!collection&&i>=released)continue;
  if(age>=starts[i])active=i;
  if(age>=cardLandFrame(i)&&!landed[i]){landed[i]=true;landingSound(i);}
  if(age>=cardFlipEnd(i)){if(!revealed[i]){revealed[i]=true;const int star=tier(entries[i]);PlayMusic(valuable(entries[i])?M_POWERUP:entries[i].type==ITEM_GOLD?M_COIN:collection?M_ITEM:star?M_CARDSPLIT:M_ITEM);}}
 }
 if(!manualScroll&&active>=0&&l.maximum>0){
  const float target=age>=(collection?collectionEnd:summaryStart())?0.f:std::min(l.maximum,std::max(0.f,(active/l.columns+1)*(l.h+l.gap)-l.gap-l.view));
  scroll+=(target-scroll)*.22f;
  if(ready())scroll=0;
 }
 scroll=std::max(0.f,std::min(l.maximum,scroll));
 // The shared reward layout remains for expedition and combat drops.
 SetSectionClip(0,(int)l.top,DX,(int)l.view,false);
 for(int i=0;i<(int)entries.size();++i){
  if(!collection&&i>=released)continue;
  const int elapsed=age-starts[i];if(elapsed<0)continue;
  const auto& e=entries[i];const float slide=easeOut(elapsed/(float)SlideFrames);
  const float destX=l.left(i,(int)entries.size(),DX),destY=l.rowTop(i,scroll);
  float x=DX*.5f-l.w*.5f+(destX-(DX*.5f-l.w*.5f))*slide;
  const float launch=GachaChestBaseY()+224*s;
  float y=launch+(destY-launch)*slide+std::sin(slide*3.14159265f)*24*s;
  CollectionRewardMotion::Pose motion;if(collection){motion=CollectionRewardMotion::pose(elapsed,valuable(e));x=destX;y=destY+motion.y*s;}
  if(y<l.bottom||y-l.h>l.top)continue;
  // Both faces use the exact same visible rectangle and center throughout the turn.
  const float flip=std::max(0.f,std::min(1.f,(elapsed-BackFrames)/(float)FlipFrames));
  const bool turning=!collection&&elapsed<BackFrames+FlipFrames;
  const bool backFace=turning&&flip<.5f;
  const float width=turning?std::max(.025f,std::abs(std::cos(flip*3.14159265f))):1.f;
  const float angle=collection?motion.angle:turning?-12.f*(1-slide):0.f;
  const int revealAge=age-cardFlipEnd(i);
  const float revealScale=!collection&&valuable(e)&&revealAge>=0&&revealAge<16?1+.12f*std::sin(revealAge/16.f*3.14159265f):motion.scale;
  front(i,(int)x,(int)y,l,revealScale,angle,width,backFace);
  if(e.fragmentHero>=0&&!turning)DrawHeroFragmentRewardBorder((int)x,(int)y,(int)l.w,(int)l.h,motion.scale,motion.angle);
  if(collection&&motion.impact>0){const int a=m_lgrpAlpha;SetAlpha((int)(24*motion.impact));const int color=valuable(e)?0xFFD279:0xC7E7E5;
   for(int k=0;k<6;++k){const int sign=k%2?1:-1,side=k/2;const float spread=(1-motion.impact)*22*s;MemRect((int)(x+l.w*.5f+sign*(12+side*9)*s+sign*spread),(int)(y-l.h+5*s+(2-side)*spread*.35f),Max(1,(int)(3*s)),Max(1,(int)(2*s)),color);}SetAlpha(a);
  }
  const int highlightStart=collection?starts[i]+CollectionRewardMotion::duration(true):cardFlipEnd(i);
  if(age>=highlightStart&&valuable(e)){
   const int since=age-highlightStart;
   const float pulse=since<24?std::sin(std::max(0,since)/24.f*3.14159265f):.12f;
   shine((int)x,(int)y,(int)l.w,(int)l.h,collection?std::max(5,tier(e)):tier(e),pulse);
   if(!collection)rareReveal((int)x,(int)y,(int)l.w,(int)l.h,std::max(5,tier(e)),since,s);
  }
 }
 UnSectionClip(false);
 // Final summary header: reveal native ribbon art through a centered clip.
 if(summaryAge>=0){
  const float reveal=easeOut(summaryAge/22.f),rw=420*s,rh=91*s;
  const int visibleWidth=(int)(rw*reveal);
  if(visibleWidth>0){
   SetSectionClip((DX-visibleWidth)/2,(int)l.ribbonTop,visibleWidth,(int)rh,false);
   DrawImageScale(510,111,512,0,(int)(DX*.5f-rw*.5f),(int)l.ribbonTop,false,0,0,0,0,rw/510.f,rw/510.f,sprite[WIN_IMG],WIN_IMG);
   UnSectionClip(false);
  }
  SetAlpha((int)(32*easeOut((summaryAge-10)/10.f)));
  DrawUiTextBox(title.c_str(),(int)(DX*.5f-150*s),(int)(l.ribbonTop-16*s),(int)(300*s),(int)(48*s),0xFFFFFF);
  SetAlpha(32);
  if(!summaryNote.empty())DrawUiTextBox(summaryNote.c_str(),(int)(28*s),(int)(l.ribbonTop-96*s),DX-(int)(56*s),(int)(28*s),0xD0E7DE,.65f);
 }
 if(l.maximum>0){const int track=(int)l.view,thumb=std::max(24,(int)(l.view*l.view/l.content));
  SetAlpha(18);MemRect(DX-(int)(10*s),(int)l.top,3,track,0x33465B);
  MemRect(DX-(int)(10*s),(int)(l.top-scroll/l.maximum*(track-thumb)),3,thumb,0xFFE2A1);SetAlpha(32);
 }
 if(!ready()){
  bx=by=bw=bh=0;
  if(!collection&&age>=ChestReadyFrame)DrawUiTextBox(u8"화면을 터치하세요",(int)(40*s),(int)l.footerTop,DX-(int)(80*s),(int)(72*s),0xFFFFFF,.8f*s);
  return;
 }
 bw=(int)(304*s);bh=(int)(72*s);bx=(DX-bw)/2;by=(int)l.footerTop;
 // Reward acknowledgement has one stable label, independent of the next scene.
 const char* label=u8"확인";
 if(drawButton)drawButton(bx,by,bw,bh,label);
 else{UiAction::Button action;action.text=label;action.command=-1;action.selected=true;action.sizeRole=UiAction::BattleActionSize;DrawUiActionButton(bx,by,bw,bh,action);}
}
}
