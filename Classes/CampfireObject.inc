// One campfire owns its time, flame, fuel bed, embers and local light.
// No scene name, battle clock or login state controls its behaviour.
#include "Data/CampfireFlameFrames.h"
class CampfireObject {
public:
 struct Ember {float birth,life,offset,speed,drift;int size;};
 std::vector<Ember> embers;
 int emitted=0;
 bool atlasReady=false;
 float last=-1,next=.24f;
 unsigned seed=0x72a41u;
 float seconds()const{return std::chrono::duration<float>(std::chrono::steady_clock::now()-born).count();}
 void draw(float x,float y,float scale){
  const int img=PORTRAIT_CAMPFIRE_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
  MarkCampfireAudio();
  const float time=seconds(),z=63*scale/64.f;
  campFireDrawX=x;campFireDrawY=y;campFireDrawScale=scale;campFireFrame=(int)(time*12.f)%16;
  const int alpha=m_lgrpAlpha;
  // Quiet warm light on the ground, underneath the unchanged fuel bed.
  for(int row=0;row<5;++row){const int half=(int)((50-row*7)*scale);SetAlpha(alpha*(5-row)/24);MemRect((int)x-half,(int)(y-row*scale),half*2,Max(1,(int)scale),0xEFA04A);}
  SetAlpha(alpha);
  DrawImage(64,23,0,41,x-32*z,y+23*z,false,false,false,false,false,z,sprite[img],img);
  static cocos2d::Texture2D* flames=nullptr;
  if(!flames){const auto path=cocos2d::FileUtils::getInstance()->fullPathForFilename("res/campfire-flame-loop-16.png");if(!path.empty())flames=cocos2d::Director::getInstance()->getTextureCache()->addImage(path);if(flames){flames->retain();flames->setAliasTexParameters();}}
  atlasReady=flames!=nullptr;
  if(flames){const auto& f=CampfireFlames::Frames[campFireFrame];const float az=70*scale/CampfireFlames::SourceCell;
   DrawMenuBackdropCrop(flames,f.x,f.y,f.w,f.h,(int)(x-f.anchorX*az),(int)(y+18*z+f.h*az),(int)(f.w*az),(int)(f.h*az));
  }else DrawImage(64,41,((int)(time*7.f)%4)*64,0,x-32*z,y+64*z,false,false,false,false,false,z,sprite[img],img);
  if(last<0||time-last>2){embers.clear();next=time+.24f;}last=time;
  if(time>=next){
   const int count=random()%10==0?2:1;
   for(int n=0;n<count;++n){embers.push_back({time,1.1f+unit()*.7f,(unit()-.5f)*12,15+unit()*12,(unit()-.5f)*9,1+(int)(random()%2)});++emitted;}
   next=time+.65f+unit()*.55f;
  }
  embers.erase(std::remove_if(embers.begin(),embers.end(),[&](const Ember& e){return time-e.birth>=e.life;}),embers.end());
  {SolidRects batch;for(const auto& e:embers){const float age=time-e.birth,t=age/e.life;const int size=Max(1,(int)(e.size*scale));SetAlpha((int)(alpha*(1-t*t)));
   MemRect((int)(x+(e.offset+e.drift*age+std::sin(age*2.3f+e.offset)*1.5f)*scale),(int)(y+(46+e.speed*age)*scale),size,size,t<.3f?0xFFD36B:0xE78036);}}
  SetAlpha(alpha);
  // Register light for subsequent world residents. The scene scope keeps it
  // away from HUD/modal sprites and clears it even on an early return.
  SetLobbyCampLight(true,x,y+27*scale,165*scale,time);
 }
private:
 std::chrono::steady_clock::time_point born=std::chrono::steady_clock::now();
 unsigned random(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
 float unit(){return (random()&65535)/65535.f;}
};
class CampfireWorldScope {
public:
 CampfireWorldScope(){SetLobbyCampLight(false,0,0,0,0);}
 ~CampfireWorldScope(){SetLobbyCampLight(false,0,0,0,0);}
};
static CampfireObject campfire;
