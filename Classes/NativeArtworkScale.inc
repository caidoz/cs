#include "NativeArtworkScale.h"
#include "Data/NativeArtworkScaleReference.h"
#include "Data/CastleInteriorParts.h"
#include "Data/BodyEquipmentLayout.h"
#include "CompactEquipmentPolicy.h"
namespace NativeArtworkScale {
static void measure(Extent& out,int cmf,int motion,int identity){
 if(motion<0||motion>=cmf_m_cnt[cmf])return;
 const int count=cmd_m_cnt[cmf][motion*2+1];
 const auto* parts=cmd_m_img[cmf]+cmd_m_cnt[cmf][motion*2]*4;
 float left=0,right=0,head=0,bottom=0;
 for(int n=0;n<count;++n){
  const auto* p=parts+n*4;const auto* image=cmd_i_offset[cmf]+p[0]*4;
  // Captain neutral/walk poses include the oversized source sword faces.
  // Measure the actor body for room calibration, not the held weapon reach.
  if(identity==64&&(p[0]==108||p[0]==109))continue;
  if(image[2]<=0||image[3]<=0)continue;
  const float magnify=(float)((p[3]>>6)+1);const bool sideways=(p[3]&6)==2||(p[3]&6)==6;
  const float width=(sideways?image[3]:image[2])*magnify,height=(sideways?image[2]:image[3])*magnify;
  left=std::min(left,(float)p[1]);right=std::max(right,p[1]+width);
  head=std::min(head,(float)p[2]);bottom=std::max(bottom,p[2]+height);
 }
 const float w=2.f*std::max(std::abs(left),std::abs(right));
 const float h=std::max(-head,bottom-head);
 if(w>out.width){out.width=w;out.widest=identity;}
 if(h>out.height){out.height=h;out.tallest=identity;}
}
static Extent catalog(bool walking,bool heroes){
 Extent out;
 for(int c=0;c<64;++c){
  const int npc=crewData[c*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
  if(cmf<0||cmf>=MAXCMF)continue;if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  for(int n=0;n<std::max(1,(int)crewPos[npc*5+1]);++n)measure(out,cmf,crewPos[npc*5]+n,c);
  const int status=enemyAttackPattern[npc*ATTACKPATTERNTOTALDATASIZE];
  if(status>=0&&status<MAXSTATUS){const auto* clip=cmf_status_data[cmf][status];if(clip[0]>0&&clip[0]*3+2<=1024)for(int n=0;n<clip[0];++n)measure(out,cmf,clip[2+n],c);}
  if(walking)for(int state=0;state<MAXSTATUS;++state){
   const auto* clip=cmf_status_data[cmf][state];if(clip[0]<=0||clip[0]*3+2>1024)continue;
   bool walk=false,moves=false;
   for(int n=0;n<clip[0];++n){walk=walk||(clip[2+n]>=4&&clip[2+n]<=6);moves=moves||clip[2+clip[0]+n]!=0;}
   if(walk&&moves){for(int n=0;n<clip[0];++n)measure(out,cmf,clip[2+n],c);break;}
  }
 }
 if(heroes)for(int h=0;h<3;++h){
  if(cmfLoaded[h]!=h)CmfRead(h,h);
  for(int n=0;n<HEROLOOP_FRAME;++n){measure(out,h,GetHeroLoopMotion(h,HEROLOOP_NEUTRAL,n),64+h);measure(out,h,GetHeroLoopMotion(h,HEROLOOP_WALK,n),64+h);}
 }
 return out;
}
const Extent& crew(){static const Extent value={NativeArtworkReference::CrewWidth,NativeArtworkReference::CrewHeight,NativeArtworkReference::CrewReference,NativeArtworkReference::CrewReference};return value;}
const Extent& interior(){static const Extent value={NativeArtworkReference::InteriorWidth,NativeArtworkReference::InteriorHeight,-1,-1};return value;}
bool auditReferences(){
 const auto c=catalog(false,false),r=catalog(true,true);
 printf("NATIVE_REFERENCE crew=%g,%g,%d,%d interior=%g,%g,%d,%d\n",c.width,c.height,c.widest,c.tallest,r.width,r.height,r.widest,r.tallest);
 return c.width==crew().width&&c.height==crew().height&&r.width==interior().width&&r.height==interior().height;
}
float crewBox(float width,float height){return NativeArtworkReference::CrewZoom;}
float crewCard(float s){return NativeArtworkReference::CrewCardZoom*s;}
float room(int castle,float pixelScale,float s){
 const float lowest=(float)NativeArtworkReference::LowestRoomHeight[std::max(0,std::min(18,castle))];
 // Reserve the existing floor offset and rear-row rise once, regardless of population.
 const float clearance=std::max(1.f,lowest*pixelScale*.8f-4*s);
 return clearance/interior().height;
}
float gearFor(int id,float s){const int key=std::max(0,std::min(224,id));const bool compact=key>=105&&BodyEquipmentLayout::compact(3+(key-105)/8,(key-105)%8);return gear(s)*NativeArtworkReference::GearDensity[key]*(key>=105?NativeArtworkReference::NonWeaponZoom:1.f)*(compact?CompactEquipment::CardScale:1.f);}
float gear(float s){return NativeArtworkReference::GearZoom*s;}
}
