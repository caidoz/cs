// Existing painted castle backdrop + bounded pixel-only spatial feedback.
#include "DemonArrivalPresentation.h"
DemonArrival::State demonRealm;
float demonHeartCharge=0,demonHeartKick=0,demonHeartX=0,demonHeartY=0;
bool demonCastleInterior=false;Box demonCastleDrawn={0,0,0,0};
bool demonRealmNpc(int npc){return npc>=TOTALCHAR&&npc<NPC_CAPTAIN&&TOTALCHAR+(npc-TOTALCHAR)%51==ENEMY_CASTLE_BOSS4;}
// Special twentieth castle: the same painted exterior asset is used as the floating fortress.
void raidFloatingDemonCastle(int ground){
 const int img=demonCastleInterior?DEMON_CASTLE_INTERIOR_SPECIAL_IMG:DEMON_CASTLE_SPECIAL_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();
 const float s=DX/640.f,rise=demonRealm.rise();
 const float height=std::min(440*s,std::max(140*s,(float)(DY-ground)-160*s));
 const float z=std::min(260*s/size.width,height/size.height)*.82f;
 const int x=(int)(DX*.67f-size.width*z*.5f+std::sin(demonRealm.age*.019f)*12*s);
 const int bottom=ground+(int)((78+std::sin(demonRealm.age*.018f)*10-(1-rise)*180)*s);
 demonCastleDrawn={x,bottom+(int)(size.height*z),(int)(size.width*z),(int)(size.height*z)};
 const int originalColor=baseColor;const bool originalGray=grayScale;
 // Distant atmospheric perspective: muted blue-grey, soft one-pixel silhouette,
 // and half opacity. All passes stay behind the actors and foreground castle.
 SetDistantCastleHaze(true);grayScale=true;SetColor(0xACB8D0);
 for(int side=-1;side<=1;side+=2){
  SetAlpha((int)(4*rise*demonRealm.opacity()));
  DrawImage((int)size.width,(int)size.height,0,0,x+(int)(side*s),bottom+(int)(size.height*z),false,0,0,0,0,z,sprite[img],img);
 }
 SetAlpha((int)((5+10*rise)*demonRealm.opacity()));
 DrawImage((int)size.width,(int)size.height,0,0,x,bottom+(int)(size.height*z),false,0,0,0,0,z,sprite[img],img);
 // Alpha-masked white lift washes detail into mist without painting a rectangular panel.
 grayScale=false;SetColor(0xFFFFFF);SetAlpha((int)(4*rise*demonRealm.opacity()));
 DrawImage((int)size.width,(int)size.height,0,0,x,bottom+(int)(size.height*z),false,0,0,0,0,z,sprite[img],img);
 grayScale=originalGray;SetColor(0x9DAEC7);SetAlpha((int)((5+10*rise)*demonRealm.opacity()));
 // C122 is the game's named Demon King's Heart, not an anatomical heart design.
 const int heart=CMF_NPC_HEART;if(cmfLoaded[heart]!=heart)CmfRead(heart,heart);
 const auto* bounds=cmfMotionImgSize[heart];
 if(bounds&&bounds[2]>0&&bounds[3]>0){
  const float hz=size.width*z*.42f/bounds[2]*(1+.07f*demonHeartCharge+.10f*demonHeartKick);
  const int center=x+(int)(size.width*z*.29f),base=bottom+(int)(size.height*z*.24f);
  const int hx=center-(int)((bounds[0]+bounds[2]*.5f)*hz);
  const int hy=base+(int)(std::max(0,(int)(bounds[1]+bounds[3]))*hz);
  demonHeartX=(float)center;demonHeartY=base+bounds[3]*hz*.58f;
  DrawCmfDetail(heart,0,hx+(int)(demonHeartKick*5*s),hy,LEFT,hz,false,false);
  SetColor(0xFFFFFF);SetAlpha((int)(4*rise*demonRealm.opacity()));
  DrawCmfDetail(heart,0,hx+(int)(demonHeartKick*5*s),hy,LEFT,hz,false,false);
  SetColor(0x9DAEC7);SetAlpha((int)((5+10*rise)*demonRealm.opacity()));
  SetDistantCastleHaze(false);
  if(demonHeartCharge>.02f){
   const int alpha=m_lgrpAlpha;
   for(int n=0;n<10;++n){const float a=n*6.2831853f/10+demonRealm.age*.045f;
    const float r=(9+(1-demonHeartCharge)*29)*s;
    cuteCube(demonHeartX+std::cos(a)*r,demonHeartY+std::sin(a)*r,2*s,0xC984F3);}
   cuteCube(demonHeartX,demonHeartY,(3+7*demonHeartCharge)*s,0xFFB1D6);SetAlpha(alpha);
  }
 }
 SetDistantCastleHaze(false);SetColor(originalColor);grayScale=originalGray;

}
// Presentation ranks follow raid-region progression; they do not alter combat stats.
namespace RaidAtmosphere {
enum Theme { Dust, Ember, Frost, Storm, Void };
struct Profile {int tier;Theme theme;int tint,pixel;};
static const Profile profiles[15]={
 {1,Dust,0x171D15,0xB2AD7E},{1,Storm,0x101A28,0x92B9D0},{1,Void,0x12172D,0xA799CF},
 {1,Dust,0x171C1C,0x91A7A1},{1,Dust,0x201A13,0xB5A080},{2,Ember,0x2B100E,0xED9D56},
 {2,Frost,0x10232B,0xAAD5DF},{2,Storm,0x10172D,0xAAAEE5},{2,Storm,0x242115,0xD6CA8A},
 {2,Dust,0x211A16,0xB8A28A},{3,Void,0x1C102C,0xB49ACD},{3,Ember,0x2B120F,0xEB9F69},
 {3,Void,0x151B28,0xA2B4C9},{3,Void,0x21112D,0xBA98D0},{3,Void,0x11132D,0xAAA7DA}};
DemonArrival::State state;int region=0;
void clear(){state.clear();}
void step(bool present,int area,int npc){region=std::max(0,std::min(14,area));state.step(present,region*512+npc);}
void draw(bool foreground,int ground){
 if(!state.visible())return;
 const Profile& p=profiles[region];const float s=DX/640.f,fade=state.opacity(),arrival=state.impact();
 const int alpha=m_lgrpAlpha,cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
 UnSectionClip(false);
 if(!foreground){
  SetAlpha((int)((4+p.tier*2+arrival*3)*fade));MemRect(0,DY,DX,DY-ground,p.tint);
  // Low, broken haze behind the actors. No opaque overlay on the battlefield.
  SetAlpha((int)((3+p.tier)*fade));
  for(int n=0;n<5;++n){const int x=(int)((n*163+state.age*.16f*(n%2?1:-1))*s);
   const int y=ground+(int)((18+n*17)*s);MemRect(x,y,(int)(180*s),std::max(1,(int)(2*s)),p.pixel);}
 }else{
  SetAlpha((int)((2+p.tier+arrival*2)*fade));MemRect(0,DY,DX,DY,p.tint);
  const int count=10+p.tier*7;
  for(int n=0;n<count;++n){
   const int period=170+n%7*19,t=(state.age+n*43)%period;const float life=t/(float)period;
   int x=(int)((n*137+29)%640*s+std::sin(life*4+n)*9*s),y=(int)(life*DY);
   SetAlpha((int)((9+p.tier*3+arrival*3)*fade*std::sin(life*3.14159f)));
   if(p.theme==Frost){y=DY-y;x+=(int)(life*22*s);MemRect(x,y,4*s,3*s,p.pixel);}
   if(p.theme==Storm){y=DY-y;MemRect(x,y,2*s,11*s,p.pixel);}
   else if(p.theme==Void){MemRect(x,y,3*s,4*s,p.pixel);if(n%5==0)MemRect(x-2*s,y-s,6*s,s,p.pixel);}
   else if(p.theme==Ember){MemRect(x,y,3*s,(n%3+4)*s,p.pixel);}
   else if(p.theme==Dust){MemRect(x,y,4*s,2*s,p.pixel);}
  }
  // Rank 2/3 arrival adds expanding broken ripples; stronger ranks retain edge fissures.
  if(p.tier>=2&&arrival>.02f){
   const float t=DemonArrival::ease((state.age-24)/150.f);
   SetAlpha((int)((9+p.tier*2)*arrival*fade));
   for(int n=0;n<48;++n){if(n%4==0)continue;const float a=n*6.2831853f/48;
    MemRect((int)(DX*.68f+std::cos(a)*DX*(.1f+.85f*t)),(int)(DY*.65f+std::sin(a)*DY*(.08f+.7f*t)),4*s,2*s,p.pixel);}
  }
  if(p.tier==3||p.theme==Storm){
   SetAlpha((int)((4+arrival*8)*fade));
   for(int edge=0;edge<2;++edge)for(int n=0;n<(p.tier==3?7:3);++n){
    const int y=(n*173+93)%std::max(1,(int)DY),inset=(int)((7+arrival*13)*s);
    for(int k=0;k<4;++k)MemRect(edge?DX-inset+k*2*s:inset-k*2*s,y+k*5*s,2*s,6*s,p.pixel);
   }
  }
 }
 SetAlpha(alpha);clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
}
}
void demonRealmClear(){demonRealm.clear();RaidAtmosphere::clear();demonCastleInterior=false;demonHeartCharge=demonHeartKick=demonHeartX=demonHeartY=0;demonCastleDrawn={0,0,0,0};}
void demonRealmBack(int ground){
 RaidAtmosphere::draw(false,ground);
 if(!demonRealm.visible())return;
 const float s=DX/640.f,alpha=demonRealm.opacity(),rise=demonRealm.rise(),shock=demonRealm.impact();
 const int oldAlpha=m_lgrpAlpha,cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
 SetAlpha((int)(22*DemonArrival::ease(demonRealm.age/44.f)*alpha));MemRect(0,DY,DX,DY-ground,0x190C2E);
 raidFloatingDemonCastle(ground);
 clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
 SetAlpha(oldAlpha);
}
void demonRealmFront(){
 RaidAtmosphere::draw(true,0);
 if(!demonRealm.visible())return;
 const float s=DX/640.f,fade=demonRealm.opacity(),pulse=demonRealm.impact();
 const int oldAlpha=m_lgrpAlpha,cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
 UnSectionClip(false);
 SetAlpha((int)((2+5*pulse)*fade));MemRect(0,DY,DX,DY,0x25113D);
 // Uneven edge cracks read as a spatial rupture, rather than a decorative frame.
 for(int edge=0;edge<2;++edge)for(int n=0;n<12;++n){
  const int y=(int)((n+.35f)*DY/12),reach=(int)((10+14*pulse+7*std::sin(n*2.7f+demonRealm.age*.018f))*s);
  SetAlpha((int)((6+12*pulse)*fade));
  for(int k=0;k<5;++k){const int x=edge?DX-reach+k*3*s:reach-k*3*s;
   MemRect(x,y+k*6*s,std::max(1,(int)(2*s)),(int)(8*s),k%2?0x745094:0xA789CB);
  }
 }
 // Broad, broken elliptical wave expands across the world during the arrival.
 if(pulse>.02f){
  const float t=DemonArrival::ease((demonRealm.age-44)/124.f),rx=(.12f+.72f*t)*DX,ry=(.12f+.62f*t)*DY;
  SetAlpha((int)(13*pulse*(1-t*.7f)));
  for(int n=0;n<56;++n){if(n%5==1)continue;const float a=n*6.2831853f/56;
   const int x=(int)(DX*.66f+std::cos(a)*rx),y=(int)(DY*.63f+std::sin(a)*ry);
   MemRect(x,y,std::max(2,(int)(5*s)),std::max(1,(int)(2*s)),0xC0A7D9);
  }
 }
 for(int n=0;n<28;++n){
  const int period=150+n%7*11,t=(demonRealm.age+n*37)%period;
  const float life=t/(float)period;
  const int x=(n*113+31)%std::max(1,(int)DX)+(int)(std::sin(life*3.14f+n)*10*s),y=(int)(life*DY);
  SetAlpha((int)((3+8*pulse)*fade*std::sin(life*3.14159f)));
  MemRect(x,y,std::max(1,(int)(2*s)),std::max(2,(int)(4*s)),0xBA98D0);
 }
 SetAlpha(oldAlpha);clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
}
