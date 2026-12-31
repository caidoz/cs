// Procedural transient blocks: shared by skills, cannon and roulette. No runtime art.
enum class ImpactKind { Blunt, Slash, Pierce, Fire, Ice, Energy, Blast, Guard, Poison };
struct CuteBurst{float x,y;int age,color,count;float power;bool healing;bool hit=false;ImpactKind kind=ImpactKind::Blunt;bool rapid=false;int actor=-1;};
std::vector<CuteBurst> cuteBursts;
bool hitParticleReviewFrozen=false,hitParticleReviewHidden=false;
bool heroParticleReviewHidden=false;
int cuteRapidAge=100,cuteRapidDir=1;
int cuteHitStop=0,cuteRecoilAge=100,cuteHealAge=100,cuteAllyAge=100,cuteCameraAge=100;
float cuteImpactPower=1.f,cuteCameraGain=0.f,cuteCameraX=0.f,cuteCameraY=0.f;
float combatFocusGain=0.f;
float cuteCameraZoom(){
 if(combatFocusGain>.001f)return 1.f+combatFocusGain;
 if(cuteCameraAge>=40)return 1.f;
 const float attack=std::min(1.f,cuteCameraAge/5.f),release=std::max(0.f,std::min(1.f,1.f-(cuteCameraAge-5)/35.f));
 return 1.f+cuteCameraGain*attack*attack*(3-2*attack)*release*release*(3-2*release);
}
void cuteCamera(float gain,float x,float y){cuteCameraAge=0;cuteCameraGain=std::min(.045f,gain);cuteCameraX=x;cuteCameraY=y;}
// UI is the default drawing space. Only explicit world/effect scopes opt in.
struct CombatUiScope {
 float zoom=battleSceneZoom,hit=hitZoom;bool world=worldDrawing;
 CombatUiScope(){battleSceneZoom=hitZoom=1.f;worldDrawing=false;}
 ~CombatUiScope(){battleSceneZoom=zoom;hitZoom=hit;worldDrawing=world;}
};
struct BattleSceneScope {
 AdaptiveUi::WorldScope adaptiveWorld{AdaptiveUi::state().ground,(float)DY};
 AdaptiveUi::PanScope bossPan{bossCameraPanY()};
 float previous=battleSceneZoom,previousHit=hitZoom,previousX=hitZoomCX,previousY=hitZoomCY;
 bool previousWorld=worldDrawing;
 BattleSceneScope(){
  battleSceneZoom=std::abs(bossCameraPanY())>.001f?1.f:cuteCameraZoom();battleSceneFocusX=cuteCameraX;battleSceneFocusY=cuteCameraY;
  hitZoom=battleSceneZoom;hitZoomCX=cuteCameraX;hitZoomCY=cuteCameraY;worldDrawing=true;
 }
 ~BattleSceneScope(){battleSceneZoom=previous;hitZoom=previousHit;hitZoomCX=previousX;hitZoomCY=previousY;worldDrawing=previousWorld;}
};
// The adaptive route draws directly; the portrait route zooms its completed buffer.
struct CombatDirectZoomScope {
 float zoom=battleSceneZoom,hit=hitZoom,x=hitZoomCX,y=hitZoomCY;
 bool world=worldDrawing;
 explicit CombatDirectZoomScope(bool enabled){
  if(enabled){battleSceneZoom=std::abs(bossCameraPanY())>.001f?1.f:cuteCameraZoom();
   hitZoom=battleSceneZoom;hitZoomCX=cuteCameraX;hitZoomCY=cuteCameraY;worldDrawing=true;}
 }
 ~CombatDirectZoomScope(){battleSceneZoom=zoom;hitZoom=hit;hitZoomCX=x;hitZoomCY=y;worldDrawing=world;}
};
int cuteShade(int rgb,float scale){int out=0;for(int shift:{0,8,16})out|=std::min(255,(int)(((rgb>>shift)&255)*scale))<<shift;return out;}
void cuteFace(const cocos2d::Vec2* p,int color){
 float low=p[0].y,high=p[0].y;for(int i=1;i<4;++i){low=std::min(low,p[i].y);high=std::max(high,p[i].y);}
 for(int y=(int)std::floor(low);y<(int)std::ceil(high);++y){
  float left=1e8f,right=-1e8f,scan=y+.5f;
  for(int i=0;i<4;++i){const auto a=p[i],b=p[(i+1)%4];if((a.y<=scan&&b.y>scan)||(b.y<=scan&&a.y>scan)){float x=a.x+(b.x-a.x)*(scan-a.y)/(b.y-a.y);left=std::min(left,x);right=std::max(right,x);}}
  if(right>left)mergeRect((int)std::floor(left),y+1,std::max(1,(int)std::ceil(right)-(int)std::floor(left)),1,color);
 }
}
void cuteCube(float x,float y,float r,int color,bool wire=false){
 const cocos2d::Vec2 top[4]={{x,y+r},{x+r,y+r*.5f},{x,y},{x-r,y+r*.5f}};
 const cocos2d::Vec2 left[4]={{x-r,y+r*.5f},{x,y},{x,y-r},{x-r,y-r*.5f}};
 const cocos2d::Vec2 right[4]={{x,y},{x+r,y+r*.5f},{x+r,y-r*.5f},{x,y-r}};
 cuteFace(top,cuteShade(color,1.35f));cuteFace(left,color);cuteFace(right,cuteShade(color,.62f));
 if(wire){const int z=std::max(1,(int)(r*.2f));mergeRect((int)x-z/2,(int)(y+r),z,(int)(2*r),0xFFF6FF);}
}
void cuteLine(float x1,float y1,float x2,float y2,float width,int color){
 const float dx=x2-x1,dy=y2-y1;const int n=std::max(1,(int)(std::sqrt(dx*dx+dy*dy)/4.f));
 for(int i=0;i<=n;++i){float t=i/(float)n;mergeRect((int)(x1+dx*t-width*.5f),(int)(y1+dy*t+width*.5f),std::max(1,(int)width),std::max(1,(int)width),color);}
}
void cuteBurst(float x,float y,int color,float power=1.f,bool healing=false){
 if(cuteBursts.size()>=16)cuteBursts.erase(cuteBursts.begin());cuteBursts.push_back({x,y,0,color,healing?12:8,power,healing});
 if(healing)cuteHealAge=0;
}
void cuteHitBurst(float x,float y,int color,float power=1.f,ImpactKind kind=ImpactKind::Blunt,bool rapid=false,int actor=-1){
 const float s=DX/640.f;
 // Large enemies can have their centre beyond the viewport. Keep the contact
 // feedback on the visible part of the struck body, clear of the screen edge.
 x=std::max(48*s,std::min(DX-48*s,x));y=std::max(48*s,std::min(DY-88*s,y));
 for(auto it=cuteBursts.rbegin();it!=cuteBursts.rend();++it){
  if(it->hit&&it->age==0&&std::abs(it->x-x)<2*s&&std::abs(it->y-y)<2*s){
   it->power=std::max(it->power,power);it->color=color;it->kind=kind;it->rapid=rapid;it->actor=actor;return;
  }
 }
 if(cuteBursts.size()>=16)cuteBursts.erase(cuteBursts.begin());
 cuteBursts.push_back({x,y,0,color,rapid?5:12,power,false,true,kind,rapid,actor});
}
void cuteAdvance(bool actors=true){
 if(actors){++cuteRapidAge;++cuteRecoilAge;++cuteHealAge;++cuteAllyAge;++cuteCameraAge;}
 for(auto& b:cuteBursts)++b.age;
 cuteBursts.erase(std::remove_if(cuteBursts.begin(),cuteBursts.end(),[](const CuteBurst& b){return b.age>=(b.hit?(b.rapid?12:28):b.healing?32:20);}),cuteBursts.end());
}
float cuteRecoil(){const float body=cuteRecoilAge>=18?0.f:std::sin(cuteRecoilAge/18.f*3.14159265f)*std::exp(-cuteRecoilAge*.09f)*9.f*cuteImpactPower;return (body+(cuteRapidAge<3?cuteRapidDir*4.f*(1-cuteRapidAge/3.f):0.f))*DX/640.f;}
void drawCuteBursts(){
 SolidRects batch;const float s=DX/640.f;const int alpha=m_lgrpAlpha;
 for(const auto& b:cuteBursts){
  if(hitParticleReviewHidden&&!b.healing)continue;
  if(b.hit){
   const int type=b.actor>=ROBIN&&b.actor<=MAXX?b.actor:4;
   const int count=hitMarkData[type*3+2]-1;
   const int nativeAge=b.age*count/(b.rapid?12:28);
   if(nativeAge<count){SetAlpha(alpha);const int first=hitMarkData[type*3+(b.power>=1.2f?1:0)];DrawEffect(1000+first+nativeAge,(int)b.x,(int)b.y,RIGHT,0,HITMARKZOOM*s);}
   const float t=b.age/(b.rapid?12.f:28.f),travel=1-std::pow(1-t,2.f);
   SetAlpha((int)(alpha*std::min(1.f,(1-t)*2.f)));
   for(int i=0;i<b.count;++i){
    const float angle=i*6.2831853f/b.count+.22f;
    const float radius=(16+(52+(i%3)*14)*travel)*b.power*s;
    float x=b.x+std::cos(angle)*radius,y=b.y+std::sin(angle)*radius-t*t*15*s;
    if(b.kind==ImpactKind::Fire)y+=travel*32*s;
    if(b.kind==ImpactKind::Slash){x=b.x+std::cos(angle)*radius*1.25f;y=b.y+std::cos(angle)*radius*.55f+std::sin(angle)*radius*.32f;}
    if(b.kind==ImpactKind::Pierce)y=b.y+std::sin(angle)*radius*.45f;
    const int size=std::max(2,(int)((i%3==0?9:7)*(1-t*.3f)*s));
    int accent=b.color,light=0xFFF4CF;
    if(b.kind==ImpactKind::Fire){accent=0xFF652E;light=0xFFE578;}
    if(b.kind==ImpactKind::Poison){accent=0x43AD65;light=0xB9F584;}
    if(b.kind==ImpactKind::Ice){accent=0x65CFFF;light=0xE3FCFF;}
    if(b.kind==ImpactKind::Energy){accent=0x9C94FF;light=0xEDFAFF;}
    if(b.kind==ImpactKind::Guard){accent=0x77BFFF;light=0xE0F4FF;}
    if(b.kind==ImpactKind::Blast){accent=0xFF9850;light=0xFFE9A0;}
    const int tone=i%3==0?light:accent;
    if(b.kind==ImpactKind::Ice){cuteLine(x-5*s,y-8*s,x+5*s,y+8*s,3*s,tone);cuteLine(x-5*s,y+8*s,x+5*s,y-8*s,3*s,tone);}
    else if(b.kind==ImpactKind::Energy){cuteLine(x-12*s,y-6*s,x,y+4*s,3*s,tone);cuteLine(x,y+4*s,x+8*s,y-5*s,3*s,tone);}
    else if(b.kind==ImpactKind::Poison)mergeRect((int)x-size/2,(int)y+size/2,size,size,tone);
    else if(b.kind==ImpactKind::Fire)mergeRect((int)x-size/2,(int)y+size,size,size*2,tone);
    else if(b.age<12)cuteLine(x-std::cos(angle)*16*s,y-std::sin(angle)*16*s,x,y,(float)size,tone);
    else mergeRect((int)x-size/2,(int)y+size/2,size,size,tone);
   }
   // Hero contacts throw a second layer of solid pixel fragments around the
   // native hit mark. It shares the real contact emitter and lifetime.
   if(b.actor>=ROBIN&&b.actor<=MAXX&&!heroParticleReviewHidden){
    const int fragments=b.rapid?6:12;
    for(int i=0;i<fragments;++i){
     const float angle=i*2.399963f+b.actor*.71f+.35f;
     const float speed=70+(i%3)*20,spread=14+speed*travel;
     const float x=b.x+std::cos(angle)*spread*s;
     const float y=b.y+(std::sin(angle)*spread*.85f+20*travel-64*t*t)*s;
     const int size=std::max(6,(int)((i%3==0?14:11)*(1-.2f*t)*s));
     int tint=0;for(int shift:{0,8,16}){const int channel=(b.color>>shift)&255;tint|=(channel+(255-channel)*2/5)<<shift;}
     if(i%3==0)tint=0xFFF4CF;
     cuteLine(x-std::cos(angle)*18*s,y-std::sin(angle)*14*s,x,y,std::max(2.f,4*s),tint);
     mergeRect((int)x-size/2,(int)y+size/2,size,size,tint);
     if(i%3==0){const int core=std::max(2,size/3);mergeRect((int)x-core/2,(int)y+core/2,core,core,0xFFFFFF);}
    }
   }
   if(b.age<5){
    const float r=(13-b.age)*s;
    cuteLine(b.x-r,b.y-r,b.x+r,b.y+r,4*s,0xFFF4CF);
    cuteLine(b.x-r,b.y+r,b.x+r,b.y-r,4*s,0xFFF4CF);
   }
   continue;
  }
  if(!b.healing){
   // A quick contact flash followed by eight flat pixel chips. No halo.
   const float t=b.age/20.f,travel=(1-std::pow(1-t,2.f))*b.power;
   SetAlpha((int)(alpha*std::min(1.f,(1-t)*1.8f)));
   for(int i=0;i<b.count;++i){
    const float angle=i*.78539816f+.22f;
    const float radius=(18+(i%3)*9)*travel*s;
    const int size=std::max(1,(int)((i%3==0?4:3)*(1-t*.5f)*s));
    const int x=(int)(b.x+std::cos(angle)*radius),y=(int)(b.y+std::sin(angle)*radius-t*t*14*s);
    const int tone=i%3==0?0xFFF0BF:b.color;
    if(b.age<7)cuteLine(x-std::cos(angle)*5*s,y-std::sin(angle)*5*s,x,y,(float)size,tone);
    else mergeRect(x-size/2,y+size/2,size,size,tone);
   }
   if(b.age<4){
    const int r=std::max(2,(int)((7-b.age)*s)),p=std::max(1,(int)(3*s));
    mergeRect((int)b.x-r,(int)b.y+p/2,2*r,p,0xFFF5D8);
    mergeRect((int)b.x-p/2,(int)b.y+r,p,2*r,0xFFF5D8);
   }
   continue;
  }
  const float t=b.age/32.f,spread=(1-std::pow(1-t,3.f))*b.power;
  SetAlpha((int)(alpha*(1-t)));
  for(int i=0;i<b.count;++i){const float a=i*2.399963f;
   const float x=b.x+std::cos(a)*(12+(i%4)*9)*spread*s;
   const float y=b.y+(b.healing?(t*55+std::sin(a)*16):(std::sin(a)*(12+(i%5)*8)*spread-t*t*22))*s;
   cuteCube(x,y,(2+(i%3)*1.3f)*(1-t*.55f)*s,i%5==0?0xFFF7E6:b.color,i%4==0);
  }
  if(!b.healing&&b.age<9){float r=(10+b.age*2)*s;cuteLine(b.x-r,b.y,b.x+r,b.y,3*s,0xFFF4CF);cuteLine(b.x,b.y-r,b.x,b.y+r,3*s,0xFFF4CF);}
 }
 SetAlpha(alpha);
}
void cuteReelSpark(const Box& b,int age,int index){
 if(age<0||age>20)return;SolidRects batch;const float s=DX/640.f,t=age/20.f;const int alpha=m_lgrpAlpha;
 SetAlpha((int)(alpha*(1-t)));
 for(int k=0;k<6;++k){const float a=k*1.0472f+index*.4f;cuteCube(b.x+b.w*.5f+std::cos(a)*(b.w*.35f+12*t*s),b.y-b.h*.5f+std::sin(a)*(b.h*.3f+12*t*s),(2.5f+1.5f*(1-t))*s,k%2?0xFFD77D:0x90F0CF);}
 SetAlpha(alpha);
}
