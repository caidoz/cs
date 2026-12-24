// Focus the real world instance, not a replacement illustration or reward card.
bool facilityReady=false;
float facilityInterior=0,facilityZoom=1,facilityDx=0,facilityDy=0;
Box facilityAnchor={0,0,0,0};
void restoreFacility(){
 if(facilityReady)starterInteriorReveal=facilityInterior;
 facilityReady=false;facilityZoom=1;facilityDx=facilityDy=0;
 SetConversationSceneTransform(1,0,0);
}
void drawFacility(){
 auto job=robin.castleConstruction;const bool repair=repairPart>=0;const float s=DX/640.f;
 if(repair){job.castle=robin.castle;job.part=repairPart;job.kind=repairPart==CastleRepair::Turret?CastleConstruction::Turret:CastleConstruction::Room;job.level=LobbyCastleDamage::level(repairPart);}
 const Layout l=layout();
 if(!facilityReady){
  facilityInterior=starterInteriorReveal;
  facilityAnchor=LobbyCastleDamage::partBox(job.castle,job.part,portraitCastleBox(l));
  facilityReady=true;
 }
 const float focus=ease(age/.95f)*(1-ease((age-3.8f)/1.4f));
 const float closeZoom=std::max(1.35f,std::min(4.f,std::min((DX-104*s)/std::max(1,facilityAnchor.w),300*s/std::max(1,facilityAnchor.h))));
 const float sceneBottom=(DY-std::min((float)DY,850*s))*.5f;
 const float cx=facilityAnchor.x+facilityAnchor.w*.5f,cy=facilityAnchor.y-facilityAnchor.h*.5f;
 facilityZoom=1+(closeZoom-1)*focus;
 facilityDx=(DX*.5f-cx)*focus+cx*(1-facilityZoom);
 facilityDy=(sceneBottom+480*s-cy)*focus+cy*(1-facilityZoom);
 if(job.kind==CastleConstruction::Room){
  const float reveal=ease(age/.65f)*(1-ease((age-4.4f)/.8f));
  starterInteriorReveal=facilityInterior+(1-facilityInterior)*reveal;
 }
 SetConversationSceneTransform(facilityZoom,facilityDx,facilityDy);
 SetConversationSceneViewportClip(AdaptiveUi::sceneLeft(),AdaptiveUi::sceneTop(DY),AdaptiveUi::sceneWidth(),AdaptiveUi::sceneTop(DY)-AdaptiveUi::sceneBottom(0));
 drawWorld(l,false);
 SetConversationSceneTransform(1,0,0);
 UnSectionClip(false);
 // Camera never applies to the resource HUD or completion captions.
 drawPortraitTopbar();ResetRectPoint();
 const float show=ease((age-.55f)/.4f)*(1-ease((age-3.8f)/.6f));
 if(show>0){
  const Box b={(int)(facilityAnchor.x*facilityZoom+facilityDx),(int)(facilityAnchor.y*facilityZoom+facilityDy),
   (int)(facilityAnchor.w*facilityZoom),(int)(facilityAnchor.h*facilityZoom)};
  const int pad=(int)(8*s),len=(int)(16*s),line=std::max(1,(int)(2*s));
  const int left=b.x-pad,right=b.x+b.w+pad,top=b.y+pad,bottom=b.y-b.h-pad;
  const int old=m_lgrpAlpha;SetAlpha((int)(old*show));
  for(int side=0;side<2;++side)for(int edge=0;edge<2;++edge){
   const int x=side?right-len:left,y=edge?bottom+line:top;
   const int color=repair?0x89CBA0:0xD9BD72;MemRect(x,y,len,line,color);MemRect(side?right-line:left,edge?bottom+len:top,line,len,color);
  }
  // A few moving pixels remain outside the facility artwork.
  const float pulse=std::fmod(std::max(0.f,age-1.f),1.f);
  for(int i=0;i<10;++i){const float a=i*6.2831853f/10,r=(16+32*pulse)*s;
   SetAlpha((int)(old*show*(1-pulse)));MemRect((i%2?right:left)+std::cos(a)*r,(i%2?top:bottom)+std::sin(a)*r,3*s,3*s,0xF3D889);
  }
  SetAlpha((int)(old*show));
  DrawRenewalPanel((int)(24*s),(int)(sceneBottom+300*s),(int)(DX-48*s),(int)(148*s),0x101820,0x414B52);
  DrawRenewalPanel((int)(48*s),(int)(sceneBottom+730*s),(int)(DX-96*s),(int)(42*s),0x101820,0x414B52);
  char title[180],levels[80],effect[180];
  const bool turret=job.kind==CastleConstruction::Turret;
  const char* name=turret?CastleFacilities::TurretName(job.castle):CastleRoomGrowth::Room(job.castle,job.part).name;
  std::snprintf(title,sizeof(title),repair?u8"%s · 수리 완료":u8"%s · 업그레이드 완료",name);
  if(repair)std::snprintf(levels,sizeof(levels),u8"Lv.%d · 수리 완료",CastleRoomGrowth::DisplayLevel(job.level));
  else std::snprintf(levels,sizeof(levels),"Lv.%d  →  Lv.%d",CastleRoomGrowth::DisplayLevel(job.level),CastleRoomGrowth::DisplayLevel(job.level+1));
  if(repair)std::snprintf(effect,sizeof(effect),u8"시설 성능 %d%%",CastleRepair::effect(robin.castleRepair,job.part,100));
  else if(turret)std::snprintf(effect,sizeof(effect),u8"포격 위력 %d%% → %d%%",CastleMenuModel::CannonTurnPercent(job.castle,job.level),CastleMenuModel::CannonTurnPercent(job.castle,job.level+1));
  else std::snprintf(effect,sizeof(effect),u8"%s +%d%s → +%d%s",CastleRoomGrowth::Names[CastleRoomGrowth::Room(job.castle,job.part).effect],CastleRoomGrowth::Value(job.castle,job.part,job.level),CastleRoomGrowth::Unit(CastleRoomGrowth::Room(job.castle,job.part).effect),CastleRoomGrowth::Value(job.castle,job.part,job.level+1),CastleRoomGrowth::Unit(CastleRoomGrowth::Room(job.castle,job.part).effect));
  const auto caption=[&](const char* text,float logicalY,float zoom){SetFontColor(COLOR_WHITE);FittedTextStrSolid(text,DX/2,sceneBottom+logicalY*s,DX-48*s,32*s,zoom*s,CENTER);};
  caption(title,714,.95f);caption(levels,267,.9f);caption(effect,224,.76f);
  caption(repair?(CastleRepair::damaged(robin.castleRepair,job.part)?u8"수리 이후 추가 손상이 있습니다.":u8"손상 복구 · 시설 효과 회복"):u8"외형 유지 · 시설 효과 강화",184,.57f);
  SetAlpha(old);
 }
 // Confetti celebrates the completed facility while the camera shows its real effect.
 if(age>=.9f&&age<3.6f){
  const float t=age-.9f;const int old=m_lgrpAlpha;SetAlpha((int)(old*std::min(1.f,(3.6f-age)/.6f)));
  const int colors[]={0xFFE297,0x8FDCB5,0xA9D7EF,0xEEA1A1};
  for(int i=0;i<36;++i){const float vx=(i%12-5.5f)*33*s,vy=(110+(i*37)%150)*s;
   MemRect(DX*.5f+vx*t,sceneBottom+510*s+vy*t-100*s*t*t,(i%2?3:6)*s,(i%2?6:3)*s,colors[i%4]);}
  SetAlpha(old);
 }
 if(age>=.9f&&!sound){celebrationSounds=0;PlayMusic(M_LEVELUP);sound=true;}
 if(age>=1.f)PlayCelebrationAudio(age-1.f,celebrationSounds,false);
 if(age>=5.2f){restoreFacility();if(repair){CastleRepairAcknowledgeCompletion(repairPart,repairReceipt);repairPart=-1;repairReceipt=0;}else CastleConstructionAcknowledge();age=-1;}
 mustRefresh=true;++frame;
}
