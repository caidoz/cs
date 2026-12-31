// Focus the real world instance, not a replacement illustration or reward card.
bool facilityReady=false;
float facilityInterior=0,facilityZoom=1,facilityDx=0,facilityDy=0;
Box facilityAnchor={0,0,0,0};
bool turretSummaryReady(){return age>=5.2f&&repairPart<0&&CastleConstructionBusy()&&robin.castleConstruction.kind==CastleConstruction::Turret;}
void turretSummaryText(char* title,size_t titleSize,char* text,size_t textSize){
 const auto& job=robin.castleConstruction;
 const int before=CastleMenuModel::CannonTurnPercent(job.castle,job.level),after=CastleMenuModel::CannonTurnPercent(job.castle,job.level+1);
 std::snprintf(title,titleSize,u8"%s 업그레이드 완료",CastleFacilities::TurretName(job.castle));
 std::snprintf(text,textSize,u8"Lv.%d → Lv.%d\n포격 위력 %d%% → %d%% (+%d%%p)\n외형은 유지되고 포격 피해가 증가합니다.\n\n화면을 눌러 확인하세요",
  CastleRoomGrowth::DisplayLevel(job.level),CastleRoomGrowth::DisplayLevel(job.level+1),before,after,after-before);
}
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
 // Before / after: the part flips between its old and new look so the change is visible. It settles on the new one.
 const float blinkBegin=1.1f,blinkEnd=3.3f,beat=.32f;
 const bool blinking=!repair&&job.kind!=CastleConstruction::Turret&&age>=blinkBegin&&age<blinkEnd;
 const bool showOld=blinking&&((int)((age-blinkBegin)/beat)%2==0);
 unsigned char* slot=nullptr;unsigned char restoreLevel=0;
 if(showOld){
  auto& p=robin.castleProgress;
  slot=job.kind==CastleConstruction::Turret?(job.castle<CastleMenuModel::Count?&p.parts[job.castle][3]:&p.rooms[job.castle-CastleMenuModel::Count][4]):
   job.part<CastleMenuModel::ActualRoomCount(job.castle)?&CastleMenuModel::ActualRoomSlot(p,job.part):nullptr;
  if(slot){restoreLevel=*slot;*slot=(unsigned char)job.level;}
 }
 drawWorld(l,false);
 if(slot)*slot=restoreLevel;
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
  const auto caption=[&](const char* text,float logicalY,float zoom,int color=COLOR_WHITE){SetFontColor(color);FittedTextStrSolid(text,DX/2,sceneBottom+logicalY*s,DX-48*s,32*s,zoom*s,CENTER);};
  // 바뀌는 순간을 짚어 준다: 지금 보이는 것이 이전인지 이후인지 위쪽 줄에 표시한다.
  if(!repair&&blinking){const char* tag=showOld?u8"이전":u8"이후";caption(tag,672,.9f,showOld?0xBFC7CC:0xFFE08A);}
  caption(title,714,.95f);caption(levels,282,.85f);caption(effect,246,.74f);
  if(!repair){
   // 얼마나 올랐는지 숫자로 따로 크게 알린다.
   char gain[120];int before=0,after=0;const char* unit="%";const char* label=u8"포격 위력";
   if(turret){before=CastleMenuModel::CannonTurnPercent(job.castle,job.level);after=CastleMenuModel::CannonTurnPercent(job.castle,job.level+1);}
   else{const auto& room=CastleRoomGrowth::Room(job.castle,job.part);before=CastleRoomGrowth::Value(job.castle,job.part,job.level);after=CastleRoomGrowth::Value(job.castle,job.part,job.level+1);unit=CastleRoomGrowth::Unit(room.effect);label=CastleRoomGrowth::Names[room.effect];}
   std::snprintf(gain,sizeof(gain),u8"%s +%d%s 증가!",label,after-before,unit);
   const float pop=1+.12f*std::max(0.f,1-std::fabs(age-2.f)*1.5f);
   caption(gain,205,.95f*pop,0xFFE08A);
  }
  caption(repair?(CastleRepair::damaged(robin.castleRepair,job.part)?u8"수리 이후 추가 손상이 있습니다.":u8"손상 복구 · 시설 효과 회복"):turret?u8"외형 유지 · 포격 위력 강화":u8"시설 외형 · 효과 강화",168,.55f);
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
 if(turretSummaryReady()){
  restoreFacility();
  char title[180],text[400];turretSummaryText(title,sizeof(title),text,sizeof(text));
  const int target[4]={facilityAnchor.x,facilityAnchor.y,facilityAnchor.w,facilityAnchor.h};
  CastleConversationGuideDraw(target,title,text);
 }else if(age>=5.2f){restoreFacility();if(repair){CastleRepairAcknowledgeCompletion(repairPart,repairReceipt);repairPart=-1;repairReceipt=0;}else CastleConstructionAcknowledge();age=-1;}
 mustRefresh=true;++frame;
}
