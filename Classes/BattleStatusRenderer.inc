float BattleStatusHeadOffset(const OBJECT& object,int motion,float zoom){
 const int cmf=object.cmf;
 if(cmf<0||cmf>=MAXCMF||motion<0||motion>=cmf_m_cnt[cmf])return 42*zoom;
 if(cmf>=ROBIN&&cmf<=MAXX&&cmd_m_cnt[cmf]){
  // Bare heads are resident parts; an empty helmet slot has a blank placeholder.
  const int first=cmf==ROBIN?IMG_C0_67:cmf==DIANA?IMG_C1_50:IMG_C2_49;
  const int begin=cmd_m_cnt[cmf][motion*2],count=cmd_m_cnt[cmf][motion*2+1];
  for(int i=0;i<count;++i){const auto* part=cmd_m_img[cmf]+(begin+i)*4;
   if(part[0]>=first&&part[0]<first+5)return std::max(0,-part[2])*zoom;
  }
 }
 return std::max(0,-cmfMotionImgSize[cmf][motion*4+1])*zoom;
}
BattleStatusView::List ObjectBattleStatuses(const OBJECT& object){
 BattleStatusView::List list;if(object.dead)return list;
 for(int i=0;i<5;++i)if(object.debuf[i]>0){
  int turns=object.debufRemainTurn[i];if(turns>1)--turns;
  BattleStatusView::add(list,BattleStatusView::legacyKind(i),turns>0?turns:std::max(1,(object.debuf[i]+FPS-1)/FPS),turns>0?BattleStatusView::Turns:BattleStatusView::Seconds);
 }
 return list;
}
void DrawBattleStatusHud(const BattleStatusView::List& statuses,float x,float head,float scale,int clock,int maxColumns){
 using namespace BattleStatusView;
 if(statuses.empty()||x<-32*scale||x>DX+32*scale||scale<=0)return;
 const int oldColor=baseColor,oldAlpha=m_lgrpAlpha,oldGray=grayScale,oldFont=fontColor;
 SetColor(0);grayScale=0;SetAlpha(32);
 int control=-1;
 for(const auto& entry:statuses)if(entry.kind==Stunned)control=STUN;
 if(control<0)for(const auto& entry:statuses)if(entry.kind==Petrified)control=SLOW;
 if(control>=0){
  const int motion=debufEffect[control*12+(std::max(0,clock)/MOTIONDIV)%12];
  if(motion>0)DrawEffect(motion,(int)x,(int)(head+6*scale),RIGHT,false,.65f*scale);
 }
 // Icons have their own stable head anchor; an effect never pushes them away.
 const auto tiles=layout((int)statuses.size(),x,head,DX,DY-92*scale,scale,maxColumns);
 for(size_t i=0;i<tiles.size();++i){
  const auto& e=statuses[i];const auto& t=tiles[i];
  if(e.kind<=Cursed||e.kind==Delayed){
   const int native=e.kind==Delayed?STUN:e.kind;
   if(!sprite[STATUSICON_IMG])LoadImg(STATUSICON_IMG);
   MemRect(t.x-t.size/2-1,t.y+t.size/2+1,t.size+2,t.size+2,0x29333B);
   RotateImage(64,64,(native%3)*64,(native/3)*64,(int)t.x,(int)t.y,false,0,false,false,t.size/64.f,Vec2(.5f,.5f),sprite[STATUSICON_IMG],STATUSICON_IMG);
  }
  else{
   int icon=SKILLICON_QUEST_FIRE;
   switch(e.kind){
    case Bleeding:case OngoingDamage:icon=SKILLICON_BLOOD;break;
    case Chilled:icon=SKILLICON_QUEST_FROST;break;
    case Shocked:icon=SKILLICON_QUEST_THUNDER;break;
    case Exposed:icon=SKILLICON_DEBUF_DEFENSEDOWN;break;
    case Delayed:icon=SKILLICON_QUEST_STUN;break;
    case Empowered:icon=SKILLICON_QUEST_EXTRA;break;
    case Guarded:icon=SKILLICON_QUEST_DEFENSE;break;
   }
   MemRect(t.x-t.size/2-1,t.y+t.size/2+1,t.size+2,t.size+2,0x29333B);
   UiAction::Icon art;art.image=icon;
   // These old i7 cells were retired. Reuse the original skill atlas instead.
   if(e.kind==Bleeding||e.kind==OngoingDamage||e.kind==Empowered||e.kind==Guarded){
    if(!sprite[SICON_IMG])LoadImg(SICON_IMG);
    art.tag=e.kind==Bleeding?23:e.kind==Empowered?10:e.kind==Guarded?7:0;
    art.paint=[](int px,int py,int size,int tag){DrawSkillIcon(tag,px,py,size/(float)SKILLICONSIZE);};
   }
   DrawUiOutlinedIcon(art,(int)(t.x-t.size/2),(int)(t.y+t.size/2),(int)t.size);
  }
  if(e.unit==Turns){
   const int right=(int)(t.x+t.size/2+scale),top=(int)(t.y-t.size/2+CombatFeedbackSizing::Counter*scale);
   const float zoom=CombatFeedbackSizing::Counter*scale/80.f;
   const int width=(int)(GetNumDx2(e.value,0,0,false,zoom,false)+2*scale);
   MemRect(right-width,top,width,(int)(CombatFeedbackSizing::Counter*scale),0x14212B);
   if(!sprite[NUM2_IMG])LoadImg(NUM2_IMG);
   DrawNum2(e.value,right,top,RIGHT,0,0,false,zoom,false);
  }
 }
 grayScale=oldGray;SetColor(oldColor);SetAlpha(oldAlpha);SetFontColor(oldFont);
}
bool StageAllyStatusOverlayOwns(int object);
static void DrawCombatStateIcons(OBJECT* object){
 if(drawHandle==MD_LOBBY||object->dead)return;
 const int obj=GetObjFromPtr(object);
 if(obj<PLAYER||obj>=NEUTRAL)return;
 // Preserve the existing positive-skill buff rail; afflictions live on their target.
 if(obj<CREW){int slot=0;for(int i=0;i<TOTALPLAYERBUFF;++i)if(object->buff[i]>0){
  const int skill=GetBuffSourceSkill(i);if(skill<0)continue;
  const int x=xOffset+8*_2X+(slot%4)*28*_2X,y=STATUSWIN_Y+(rh-4)*TSIZE-8*_2X-(obj-PLAYER)*22*_2X-(slot/4)*30*_2X;
  DrawSkillCard(skill,0,x,y,.5f,-1);++slot;
 }}
 if(StageAllyStatusOverlayOwns(obj))return;
 const float x=xOffset+object->x-rx;
 const float height=BattleStatusHeadOffset(*object,object->motion,object->zoom);
 const float head=STATUSWIN_Y+(rh-4)*TSIZE-(object->y-OBJIMGGAP)-ry+height;
 DrawBattleStatusHud(ObjectBattleStatuses(*object),x,head,DX/640.f,(int)robin.playtime);
}
