#include "RailStoryModel.h"
namespace RailConversationCamera {
float blend=0,zoom=1,dx=0,dy=0,speakerX=0,speakerFoot=0;
struct Scope {
 Scope(const Layout& l){
  const bool speaking=RailStoryConversationActive()&&popUpCnt==0;
  const float dt=std::min(.05f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime()));
  blend=std::max(0.f,std::min(1.f,blend+(speaking?1.f:-1.f)*dt/.55f));
  const float eased=blend*blend*(3-2*blend);zoom=1+1.15f*eased;
  speakerX=campFirePosition(l)+64*l.scale;speakerFoot=l.ground+20*l.scale;
  const float focusY=speakerFoot+34*l.scale;
  dx=std::max(DX*(1-zoom),std::min(0.f,(1-zoom)*speakerX+eased*(DX*.55f-speakerX)));
  dy=std::max(DY*(1-zoom),std::min(0.f,(1-zoom)*focusY+eased*(DY*.53f-focusY)));
  SetConversationSceneTransform(zoom,dx,dy);
 }
 ~Scope(){SetConversationSceneTransform(1,0,0);}
};
bool visible(){return blend>0.f;}
void focus(int box[4]){
 const float s=DX/640.f;box[0]=(int)(speakerX*zoom+dx-38*s*zoom);box[1]=(int)(speakerFoot*zoom+dy+76*s*zoom);
 box[2]=(int)(76*s*zoom);box[3]=(int)(76*s*zoom);
}
void arrow(){
 if(!RailStoryConversationActive())return;
 const float s=DX/640.f,x=speakerX*zoom+dx,y=speakerFoot*zoom+dy-9*s-3*s*std::sin(ticks*.09f);
 const int old=m_lgrpAlpha;SetAlpha((int)(32*blend));
 // Stepped upward arrow is under the speaker, never a mask over the scene.
 for(int row=0;row<7;++row){const int w=(row+1)*4*s;MemRect(x-w/2,y-row*2*s,w,2*s,0x151821);}
 for(int row=0;row<5;++row){const int w=(row+1)*4*s;MemRect(x-w/2,y-3*s-row*2*s,w,2*s,0xFFE074);}
 SetAlpha(old);
}
}
