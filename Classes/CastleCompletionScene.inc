#include "CastleRevealCurtain.h"
#include "RailStoryModel.h"
#include "CelebrationAudio.h"
// Native scene art, doors and actors are reused; curtain/fireworks are transient
// pixel effects. No gameplay clock, combat run or reward is advanced here.
namespace CastleCompletionScene {
float age=-1;bool sound=false;int finger=-1;
float summaryPressX=0,summaryPressY=0;
unsigned celebrationSounds=0;
int repairPart=-1;long long repairReceipt=0;
float ease(float t){t=std::max(0.f,std::min(1.f,t));return t*t*(3-2*t);}
bool open(){return age>=0;}
// The paid construction receipt survives reload, so the reveal never grants
// inventory and cannot replay once that receipt has been acknowledged.
void drawCrewUnlocks(int castle,float top,float s){
 CrewChestUnlock::migrate(robin.crewChestUnlock);
 if(robin.crewChestUnlock.legacyCatalog)return;
 std::vector<int> ids;for(int c=0;c<64;++c)if(CrewChestUnlock::RequiredCastle[c]==castle)ids.push_back(c);
 if(ids.empty())return;
 const int width=(int)(Min(592.f,32.f+ids.size()*128.f)*s),left=(DX-width)/2;
 MemRect(left,top,width,248*s,0x10222D);MemRectFrame(left,top,width,248*s,0x627884);
 SetFontColor(0xFFE074);char title[96];snprintf(title,sizeof(title),u8"새 동료 %d종 해금",(int)ids.size());
 FittedTextStrSolid(title,DX/2,top-10*s,width-24*s,32*s,UiTextSizeZoom(PixelTextStyle::Medium)*s,CENTER);
 for(int n=0;n<(int)ids.size();++n){
  const int crew=ids[n],cx=left+width*(2*n+1)/(2*ids.size());
  MemRectFrame(cx-52*s,top-44*s,104*s,112*s,0x627884);
  const int star=GetItemStar(ITEM_CREW,crew,0),npc=crewData[crew*CREWDATASIZE+CREWDATA_TYPE];
  DrawStar(ICON_STAR,cx,top-54*s,star,star,star,CENTER,false,.55f*s);
  campCrewSprite(crew,crewIdleMotion(crew,ticks),cx,top-150*s,74*s,RIGHT);
  SetFontColor(COLOR_WHITE);FittedTextStrSolid(textId[TEXT_MONSTERNAME_START+npc],cx,top-160*s,116*s,28*s,UiTextSizeZoom(PixelTextStyle::Small)*s,CENTER);
  SetFontColor(CrewChestAvailable(crew)?0xB0E787:0xE4B16B);
  FittedTextStrSolid(CrewChestAvailable(crew)?u8"등장 가능":u8"히어로 필요",cx,top-192*s,116*s,28*s,UiTextSizeZoom(PixelTextStyle::Small)*s,CENTER);
 }
 SetFontColor(COLOR_WHITE);FittedTextStrSolid(u8"동료는 상자를 열어 획득할 수 있습니다",DX/2,top-224*s,width-16*s,24*s,UiTextSizeZoom(PixelTextStyle::Small)*s,CENTER);
}
#include "CastleRevealCurtain.inc"
#include "CastleFacilityCompletion.inc"
bool safe(bool menuSurface=false){const auto& job=robin.castleConstruction;const bool tutorialFacility=robin.railStory==RailStoryModel::CastleConfirm&&job.version&&job.kind==CastleConstruction::Room&&job.part==0&&job.committed;return !active&&drawHandle==MD_LOBBY&&!titleCampOnly&&titleLobbyClock<0&&lobbyDepartureAge<0&&
 !BossRaidScene::open&&(!RailStoryActive()||tutorialFacility)&&(!RailStoryConversationReturning()||tutorialFacility)&&!CastleTutorialLive()&&!RewardPopup::open()&&!entryChoiceOpen&&!resumePromptOpen&&(popUpCnt==0||(menuSurface&&CastleMenuCompletionSurface()))&&!LoadoutOpen()&&!DebugControlsOpen()&&!LobbyCastleDamage::popupOpen()&&LiveOpsUi::selected<0&&starterInteriorFinger<0&&portraitCameraFinger<0;}
bool draw(bool menuSurface=false){
 // The full-screen castle page owns this presentation pass. Never advance it
 // invisibly behind that page or draw the same completion twice per frame.
 if(!menuSurface&&popUpCnt>0&&curMenu==MENU_CASTLE)return false;
 auto& job=robin.castleConstruction;
 if(age<0){
  if(!safe(menuSurface))return false;
  CastleRepairUpdate();CastleConstructionUpdate();
  const long long now=MC_knlCurrentTimeStamp();
  const bool ready=CastleConstructionBusy()&&(job.committed||CastleConstruction::remaining(job,now)<=(job.kind==CastleConstruction::Expansion?10:0));
  long long earliest=ready?job.until:std::numeric_limits<long long>::max();repairPart=-1;repairReceipt=0;
  for(int part=0;part<CastleRepair::Parts;++part){
   if(part!=CastleRepair::Turret&&part>=CastleMenuModel::ActualRoomCount(robin.castle))continue;
   if(CastleRepair::completed(robin.castleRepair,part)&&-robin.castleRepair.until[part]<earliest){
    earliest=-robin.castleRepair.until[part];repairPart=part;repairReceipt=robin.castleRepair.until[part];
   }
  }
  if(!ready&&repairPart<0)return false;
  // Turret upgrades are presented on the actual lobby instance, even when
  // their deadline arrives on the castle page. Other facilities retain that page.
  if(menuSurface&&repairPart<0&&job.kind==CastleConstruction::Turret){
   while(popUpCnt>0)ClosePopUp();curMenu=MENU_PLAY;menuSurface=false;
  }
  const bool whole=repairPart<0&&job.kind==CastleConstruction::Expansion;
  if(repairPart>=0){age=0;sound=false;finger=-1;configure();run.stage=robin.castle;}
  else{
  if(!whole&&!job.committed&&!CastleConstructionCommit())return false;
  age=job.committed&&whole?12.f:0.f;sound=false;finger=-1;
  configure();run.stage=robin.castle;
  }
 }
 if((repairPart>=0&&robin.castleRepair.until[repairPart]!=repairReceipt)||(repairPart<0&&!CastleConstructionBusy())){restoreFacility();age=-1;repairPart=-1;repairReceipt=0;return false;}
 const bool whole=repairPart<0&&job.kind==CastleConstruction::Expansion;
 cocos2d::Director::getInstance()->setDisplayStats(false);
 age+=std::min(.05f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime()));
 ++ticks;
 ResetRectPoint();SetAlpha(32);SetColor(0);grayScale=0;const float s=DX/640.f;
 if(!whole){drawFacility();return true;}
 const bool revealed=job.committed!=0;
 const int castle=revealed?job.castle+1:job.castle;
 // Author the reveal once at 640x850. Taller phones add world above/below
 // this centered composition; they must not enlarge the castle or its actors.
 const float sceneHeight=std::min((float)DY,850.f*s),sceneBottom=(DY-sceneHeight)*.5f;
 const auto sceneY=[&](float fraction){return sceneBottom+sceneHeight*fraction;};
 const float floor=sceneY(.27f);
 Layout l=layout();run.stage=castle;portraitNight((int)floor);
 SetAlpha(16);MemRect(0,DY,DX,DY,0x070E1B);SetAlpha(32);
 const float zoom=ease(age/2.f),width=DX*(.70f+.23f*zoom);
 const Box area={(int)((DX-width)/2),(int)sceneY(.76f),(int)width,(int)(sceneHeight*.49f)};
 drawPortraitCastlePreview(castle,area);
 // Match the exact scale and coordinates of the preview, including its wheels.
 const auto& dim=PortraitCastleArt::Sizes[castle];const float wheel=PortraitCastleArt::WheelSize(castle);
 const float z=std::min(area.w/(dim.w+80.f),area.h/(dim.h+wheel));
 const int hx=area.x+(area.w-(int)(dim.w*z))/2,hy=area.y-area.h+(int)(wheel*.58f*z)+(int)(dim.h*z);
 const auto& door=CastleEntrance::Doors[castle];
 const Box gate={hx+(int)(door.x*dim.w*z/door.sourceW),hy-(int)(door.y*dim.h*z/door.sourceH),
  (int)(door.w*dim.w*z/door.sourceW),(int)(door.h*dim.h*z/door.sourceH)};
 drawCampGateBack(gate,1);drawCampGateDoors(gate,1,1-ease((age-1.6f)/.8f));
 // Every owned companion identity joins, rather than the usual three residents.
 std::vector<LobbyCamp::Owned> crew;bool seen[64]={};for(const auto& member:portraitCampOwned())if(member.id>=0&&member.id<64&&!seen[member.id]){seen[member.id]=true;crew.push_back(member);}
 const int count=(int)crew.size()+1,columns=std::min(12,count);
 // Seven bundled sail folds unfurl from the batten. At completion the top
 // releases, lower folds pile onto the ground, settle, then fade in place.
 drawCurtain(age,44*s,DX-44*s,sceneY(.82f),floor-4*s,s);
 for(int i=0;i<count;++i){
  const int row=i/columns,col=i%columns,n=std::min(columns,count-row*columns);
  const float targetX=DX/2+(col-(n-1)*.5f)*45*s,targetY=floor+14*s+row*(count>24?16:20)*s;
  const float t=ease((age-.012f*i)/1.2f),x=gate.x+gate.w/2+(targetX-gate.x-gate.w/2)*t,y=gate.y-gate.h+(targetY-gate.y+gate.h)*t;
  if(t<=0)continue;
  const int direction=x<gate.x?LEFT:RIGHT;
  if(i==0)campHeroSprite(x,y,76*s,false,direction,true,t<1);
  else {const int id=crew[i-1].id;campCrewSprite(id,t<1?crewWalkMotion(id,ticks/4):crewIdleMotion(id,ticks),x,y,(count>24?34:52)*s,direction);}
 }
 if(age>=2&&age<12){char countText[8];snprintf(countText,sizeof(countText),"%d",std::max(1,10-(int)(age-2)));
  SetFontColor(0xFFE074);FittedTextStrSolid(countText,DX/2,sceneY(.57f),180*s,100*s,3.4f*s,CENTER);}
 if(age>=12&&!job.committed){
  // If the wall-clock deadline has not yet elapsed, hold the last count.
  if(!CastleConstructionCommit()){age=11.95f;mustRefresh=true;++frame;return true;}
 }
 if(age>=12){
  if(!sound){celebrationSounds=0;PlayMusic(M_CHEER);sound=true;}
  PlayCelebrationAudio(age-12,celebrationSounds,true);
  static const int colors[]={0xFFD65A,0xF6887B,0x81DCEB,0xB0E787,0xDBAEF3};
  for(int burst=0;burst<20;++burst){
   const float local=age-12-burst*.33f;if(local<0||local>2.3f)continue;
   const float bx=DX*(.12f+.76f*((burst*7%13)/12.f)),by=sceneY(.59f+.28f*((burst*5%11)/10.f));
   for(int ray=0;ray<40;++ray){const float a=ray*6.2831853f/40+burst*.4f,r=local*(60+ray%4*18)*s;
    SetAlpha((int)(32*std::min(1.f,(2.3f-local)/.9f)));for(int trail=0;trail<5;++trail){const float k=1-trail*.065f;
     MemRect(bx+std::cos(a)*r*k,by+std::sin(a)*r*k-local*local*22*s,(trail?3:5)*s,(trail?3:5)*s,trail?colors[burst%5]:0xFFF6D1);}}
  }SetAlpha(32);
 }
 char text[128];
 if(age<2)snprintf(text,sizeof(text),u8"모두 모이세요! 요새가 새로워집니다");
 else if(age<12)snprintf(text,sizeof(text),u8"새 요새 공개까지  %d",std::max(1,10-(int)(age-2)));
 else snprintf(text,sizeof(text),u8"증축 완공 · %s",PortraitCastleArt::Names[job.castle+1]);
 SetFontColor(age<12?0xFFF1CF:0xFFE074);FittedTextStrSolid(text,DX/2,sceneY(.89f),DX-40*s,42*s,.95f*s,CENTER);
 if(age>=15&&job.committed)drawCrewUnlocks(job.castle+1,sceneY(.53f),s);
 if(age>=19){DrawUiButton(DX/2-110*s,80*s,220*s,48*s,u8"요새로",1900000300,false,true);}
 mustRefresh=true;++frame;return true;
}
bool touch(int phase,int id,float x,float y){
 if(!open())return false;
 if(turretSummaryReady()){
  if(phase==0){finger=id;summaryPressX=x;summaryPressY=y;}
  if(phase==1&&finger==id&&(std::abs(x-summaryPressX)>12*DX/640.f||std::abs(y-summaryPressY)>12*DX/640.f))finger=-1;
  if(phase==2||phase==3){
   if(phase==2&&finger==id&&age>=5.9f){restoreFacility();CastleConstructionAcknowledge();age=-1;PlayMusic(M_UI_CONFIRM);}
   finger=-1;
  }
  return true;
 }
 bool hit=false;for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==1900000300)
  hit=age>=19&&x>=touchRect[i][0]&&x<=touchRect[i][0]+touchRect[i][2]&&y<=touchRect[i][1]&&y>=touchRect[i][1]-touchRect[i][3];
 if(phase==0)finger=hit?id:-1;
 if(phase==2||phase==3){if(phase==2&&finger==id&&hit){CastleConstructionAcknowledge();age=-1;MergeRouletteCampArrive();PlayMusic(M_UI_CONFIRM);}finger=-1;}
 return true;
}
}
