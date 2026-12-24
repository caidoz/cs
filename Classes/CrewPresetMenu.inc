namespace CrewPresetMenu {
static int selected=-1;
static char notice[256]={};
static int noticeUntil=0;
static int collected(){return Max((int)CrewRoomResidents::owned().size(),robin.progression[Progression::Collection]);}
static bool owned(int crew){for(int n=0;n<GetMaxInven();++n){const auto& it=robin.inven[n];if(it.type==ITEM_CREW&&it.detail==crew&&it.lv>0&&it.count>0)return true;}return false;}
static void lockedNotice(int slot){
 snprintf(notice,sizeof(notice),u8"동료 %d종 수집 시 개방됩니다.",slot==0?1:slot==1?10:30);
 noticeUntil=frame+FPS*3;
}
}
const char* CrewPresetLockNotice(){return frame<CrewPresetMenu::noticeUntil?CrewPresetMenu::notice:"";}
int CrewPresetCollectedCount(){return CrewPresetMenu::collected();}
int CrewPresetSelectedSlot(){return CrewPresetMenu::selected;}
bool CrewPresetCommand(int func){
 if(curMenu!=MENU_CREW||menuDepth!=0)return false;
 if(!CrewFeatureUnlocked()){
  const bool preset=func>=TOUCH_FUNC_CREW_PRESET&&func<TOUCH_FUNC_CREW_PRESET_END;
  const bool card=func>=TOUCH_FUNC_ITEMDETAIL&&func<TOUCH_FUNC_ITEMDETAIL+GetMaxInven();
  if(preset||card){MergeRouletteFeatureNotice(CrewFeatureRequirement());return true;}
  return false; // Back/navigation remain usable for a legacy already-open menu.
 }
 const int open=CrewPreset::slots(CrewPresetMenu::collected());
 if(func>=TOUCH_FUNC_CREW_PRESET&&func<TOUCH_FUNC_CREW_PRESET_END){
  const int slot=func-TOUCH_FUNC_CREW_PRESET;
  if(slot<open){
   if(CrewPresetMenu::selected==slot){robin.progression[CrewPreset::StateIndex]=CrewPreset::set(robin.progression[CrewPreset::StateIndex],slot,-1);CrewPresetMenu::selected=-1;SaveGame();NetCheckpoint();}
   else CrewPresetMenu::selected=slot;
  }else CrewPresetMenu::lockedNotice(slot);
  return true;
 }
 if(CrewPresetMenu::selected<0||CrewPresetMenu::selected>=open||func<TOUCH_FUNC_ITEMDETAIL||func>=TOUCH_FUNC_ITEMDETAIL+GetMaxInven())return false;
 const auto& it=robin.inven[func-TOUCH_FUNC_ITEMDETAIL];
 if(it.type!=ITEM_CREW||it.detail<0||it.detail>=64||it.lv<=0||it.count<=0||!IsGetHero(MergeTrees::OwnerHero(it.detail)))return true;
 int& packed=robin.progression[CrewPreset::StateIndex];
 for(int n=0;n<3;++n)if(CrewPreset::get(packed,n)==it.detail)packed=CrewPreset::set(packed,n,-1);
 packed=CrewPreset::set(packed,CrewPresetMenu::selected,it.detail);
 CrewPresetMenu::selected=-1;SaveGame();NetCheckpoint();return true;
}
static void DrawCrewPresetPlatforms(int x,int top,int w,int h,float zoom){
 const int count=CrewPresetMenu::collected(),open=CrewPreset::slots(count);
 DrawRenewalPanel(x,top,w,(int)(36*zoom),0x14212B,0x536571);
 char summary[160];snprintf(summary,sizeof(summary),u8"출전 동료 · 수집 %d종 · %d/3칸",count,open);
 SetFontColor(COLOR_WHITE);FittedTextStrSolid(summary,x+w/2,top-(int)(8*zoom),w,(int)(28*zoom),UiTextSizeZoom(PixelTextStyle::Small)*zoom,CENTER,false);
 for(int n=0;n<3;++n){
  const int center=x+w*(2*n+1)/6,foot=top-(int)(155*zoom),pw=(int)(112*zoom);
  const bool unlocked=n<open,selected=n==CrewPresetMenu::selected;
  MemRect(center-pw/2,foot,pw,(int)(12*zoom),selected?0xC3A55F:0x526572);
  MemRectFrame(center-pw/2,foot,pw,(int)(12*zoom),0xA9B7BA);
  int crew=CrewPreset::get(robin.progression[CrewPreset::StateIndex],n);
  if(unlocked&&crew>=0&&crew<gTotalCrew&&CrewPresetMenu::owned(crew)){
   const int npc=crewData[crew*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
   if(cmf>=0&&cmf<MAXCMF){if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);const int pose=CrewRoomResidents::pose(cmf,npc,false,frame);
    DrawCmfDetailShadow(cmf,pose,center,foot+2,RIGHT,NativeArtworkScale::crewBox(82.f,88.f)*zoom);
   }
  }
  const char* label=unlocked?(selected?u8"해제 / 아래서 선택":crew>=0?u8"교체":u8"동료 선택"):"";
  UiAction::Button button;button.text=label;button.enabled=true;button.fill=unlocked?(selected?RaisedButton::Yellow:RaisedButton::Blue):0x53616B;
  if(!unlocked){button.content=UiAction::IconText;button.primary.paint=[](int x,int top,int n,int){DrawIcon(ICON_EVENT_LOCK,x-n/4,top+n/4,1.5f*n/ITEMICONSIZE,0,false,false,true);};}
  button.command=menuDepth==0?TOUCH_FUNC_CREW_PRESET+n:0;
  DrawUiActionButton(center-(int)(84*zoom),top-(int)(168*zoom),(int)(168*zoom),(int)(32*zoom),button);
 }
 if(CrewPresetLockNotice()[0]){
  const int width=Min(w-(int)(24*zoom),(int)(560*zoom)),left=x+(w-width)/2,upper=top-(int)(60*zoom),height=(int)(52*zoom),alpha=m_lgrpAlpha;
  SetAlpha(alpha*28/32);MemRect(left,upper,width,height,0x0D1820);SetAlpha(alpha);
  DrawUiTextBox(CrewPresetLockNotice(),left+(int)(8*zoom),upper,width-(int)(16*zoom),height,0xFFFFFF,.72f*zoom);
 }
}
