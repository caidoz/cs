#include "CelebrationAudio.h"
// An already committed unlock is celebrated here; presentation never grants.
namespace HeroUnlockPresentation {
static unsigned celebrationSounds=0;
static int hero=-1,age=0,owner=-1;static bool pressed=false,moved=false;static float downX=0,downY=0;
constexpr int Confirm=1900000820;
bool open(){
 if(hero>=1&&hero<=2&&(drawHandle!=MD_LOBBY||curMenu!=MENU_PLAY||popUpCnt||RewardPopup::open()||!IsGetHero(hero))){hero=-1;owner=-1;pressed=false;}
 return hero>=1&&hero<=2;
}
static void fireworks(float s){
 const int colors[]={0xFFD35A,0x65E9FF,0xFF839F,0xA8ED75,0xC2A0FF,0xFFFFFF};
 for(int b=0;b<8;++b){
  const int clock=age-12-b*9;if(clock<0)continue;
  const int tick=clock%130;if(tick>100)continue;
  const float t=tick/60.f,angleOffset=b*.63f;
  const float cx=DX*(b%2?.78f:.22f),cy=DY*(.56f+.10f*(b%3));
  for(int ray=0;ray<20;++ray){
   const float a=ray*6.2831853f/20+angleOffset;
   const float speed=(130+(ray%3)*22)*s;
   SetAlpha((int)(32*std::max(0.f,1-t*.42f)));
   for(int trail=0;trail<3;++trail){const float u=std::max(0.f,t-trail*.045f);
    const int size=std::max(2,(int)((trail?3:5)*s));
    MemRect((int)(cx+std::cos(a)*speed*u),(int)(cy+std::sin(a)*speed*u-60*s*u*u),size,size,colors[(b+ray)%6]);
   }
  }
 }
 // Slowly falling square paper, deterministic and independent of loot RNG.
 for(int i=0;i<54;++i){const int start=(i*17)%105;if(age<start)continue;
  const float t=((age-start)%260)/260.f;
  const int x=(int)(DX*((i*73%601)/600.f)+std::sin(t*9+i)*15*s);
  const int y=(int)(DY+16*s-t*(DY+64*s));
  SetAlpha(24);MemRect(x,y,std::max(2,(int)(4*s)),std::max(2,(int)((i%2?7:4)*s)),colors[i%6]);
 }
 SetAlpha(32);
}
void draw(){
 if(!open()){
  if(drawHandle!=MD_LOBBY||curMenu!=MENU_PLAY||popUpCnt||RewardPopup::open()||resumePromptOpen||entryChoiceOpen||RailStoryActive()||CastleConstructionPresentationActive())return;
  for(int h=1;h<3;++h)if(IsGetHero(h)&&!(robin.heroUnlockSeen&(1<<h))){hero=h;age=0;owner=-1;pressed=false;PlayMusic(M_CHEER);break;}
 }
 if(!open())return;
 if(age==0)celebrationSounds=0;
 ++age;PlayCelebrationAudio((age-12)/60.f,celebrationSounds,true);ResetRectPoint();const int alpha=m_lgrpAlpha;const float s=DX/640.f;
 MemRect(0,DY,DX,DY,0x08121E);fireworks(s);
 const auto p=RetroUi::Dialog(DX,DY);
 label("NEW HERO",DX/2,p.top-42*s,1.65f,0xFFD35A);
 label(u8"새로운 히어로 획득!",DX/2,p.top-108*s,.70f,0xFFFFFF);
 OBJECT member=hero==DIANA?ao[DIANA]:ao[MAXX];member.type=member.cmf=hero;
 std::memcpy(member.equip,robin.charData[hero].equip,sizeof(member.equip));
 for(int e=0;e<TOTALEQUIP;++e)member.equipImg[e]=member.equip[e].type==EMPTY?0:member.equip[e].detail+1;
 if(cmfLoaded[hero]!=hero)CmfRead(hero,hero);
 const float t=std::min(1.f,age/75.f),ease=1-std::pow(1-t,3.f);
 const int y=p.top-(int)(p.h*.61f);
 const int motion=(age<75?GetHeroLoopMotion(hero,HEROLOOP_WALK,age/4):GetHeroNeutralMotion(hero,age));
 DrawPlayer(&member,std::max(0,motion),DX/2+(int)((1-ease)*180*s),y,RIGHT,(3.8f+.3f*std::sin(t*3.14159265f))*s,0,false,true);
 label(HeroDisplayName(hero),DX/2,y-42*s,1.1f,0xFFFFFF);
 label(u8"검사와 함께 전투에 자동 참전합니다",DX/2,y-94*s,.55f,0xFFFFFF);
 UiAction::Button button;button.text=u8"히어로 확인";button.command=Confirm;button.fill=0x56AC69;button.enabled=age>=80;
 DrawUiActionButton(p.x+24*s,p.top-p.h+80*s,p.w-48*s,48*s,button);SetAlpha(alpha);
}
bool touch(int phase,int id,float x,float y){
 if(!open())return false;
 if(phase==0&&owner<0){owner=id;pressed=GetTouchFunc(x,y)==Confirm;moved=false;downX=x;downY=y;return true;}
 if(id==owner&&(std::abs(x-downX)>=8||std::abs(y-downY)>=8))moved=true;
 if(id==owner&&(phase==2||phase==3)){
  const bool confirm=phase==2&&pressed&&!moved&&age>=80&&GetTouchFunc(x,y)==Confirm;owner=-1;pressed=false;
  if(confirm){Funnel::Mark(Funnel::HeroAcknowledged);Funnel::Mark(hero==DIANA?Funnel::GunnerAcknowledged:Funnel::HunterAcknowledged);const int acquired=hero;robin.heroUnlockSeen|=1<<acquired;hero=-1;SaveGame();NetCheckpoint();OpenAcquiredHeroMenu(acquired);PlayMusic(M_UI_CONFIRM);}
 }return true;
}
}
