namespace RenewEquipment {
static void Header(const char* title){
 const int top=EquipmentV2::Top();DrawPixelPanel(0,top,DX,top,0x152D37,0x65827F);
 SetFontColor(0xF2E7CB);CenterTextStrSolid(title,DX/2,top-10,.9f);
 DrawMenuBackButton(12,top-4,TOUCH_FUNC_POPUP_CLOSE);
 EquipmentV2::HeroStrip();
}
static void Tabs(int y){
 const int width=(DX-32)/EQUIPTAB_CNT;
 for(int i=0;i<EQUIPTAB_CNT;++i)MenuButton(16+i*width,y,width-4,36,kEquipTabName[i],curEquipTab==i?BUTTON_COLOR_BLUE:BUTTON_COLOR_BROWN,true,curEquipTab==i?0:TOUCH_FUNC_EQUIPTAB+i,.64f);
}
static void CrewPortrait(int detail,int x,int foot,int height){
 if(detail<0||detail>=gTotalCrew)return;
 const int type=crewData[detail*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[type*ENEMYDATASIZE+ENEMYDATA_CMF],motion=crewPos[type*5];
 if(cmf<0||!cmd_m_cnt[cmf]||!cmfMotionImgSize[cmf])return;
 
 const float z=height/NativeArtworkScale::crew().height;
 const int bottom=cmfMotionImgSize[cmf][motion*4+1]+cmfMotionImgSize[cmf][motion*4+3];
 DrawCmfDetailShadow(cmf,motion,x,foot+(int)(bottom*z),RIGHT,z);
}
}
static void RenewalCrewDraw(){
 using namespace RenewEquipment;using namespace EquipmentV2;
 Header("동료");const int top=Top(),preview=PreviewHeight(),listTop=ListTop()-8;   //탭 줄과 첫 카드 줄 사이 틈
 const int body=top-136-(HeroHeaderHeight()-58)-(HeroStripHeight()-76),foot=top-preview+22;
 DrawMenuRoomBackdrop(0,body,DX,preview-120,1,0);
 //발밑은 옅은 그림자. 테두리 있는 판은 빈 게이지 칸처럼 보였다.
 {const int alpha=m_lgrpAlpha;SetAlpha(11);MemRect(50,foot+16,96,8,0x000000);MemRect(62,foot+19,72,14,0x000000);SetAlpha(alpha);}
 DrawPlayer(&ao[PLAYER],std::max(0,GetHeroNeutralMotion(ao[PLAYER].cmf,frame)),98,foot+12,RIGHT,2.0f,false,false,true);
 std::vector<int> items(GetMaxInven());int count=0,ownedKinds=0;bool seen[64]={};
 for(int i=0;i<GetMaxInven();++i){const auto& it=robin.inven[i];
  if(it.type!=ITEM_CREW||it.lv<=0||it.detail<0||it.detail>=64)continue;
  items[count++]=i;if(!seen[it.detail]){seen[it.detail]=true;++ownedKinds;}
 }
 const int pitch=(DX-184)/3,slotH=Max(54,Min(88,(preview-166)/2));
 for(int i=0;i<MAXCREW;++i){
  const int x=168+(i%3)*pitch,y=body-12-(i/3)*(slotH+8);
  DrawPixelPanel(x,y,pitch-8,slotH,menuX==i?0x2F6570:0x152D37,menuX==i?0xC5A269:0x65827F);
  const int inv=robin.slotCrew[i]>=0?GetCrewInventoryIdx(robin.slotCrew[i]):-1;
  if(inv>=0&&inv<GetMaxInven()){
   CrewPortrait(robin.inven[inv].detail,x+(pitch-8)/2,y-slotH+12,50);
  }else{SetFontColor(0xA6BAB1);CenterTextStrSolid("+",x+(pitch-8)/2,y-18,.85f);}
  if(menuDepth==0)SetRectPoint(x,y,pitch-8,slotH,TOUCH_FUNC_MENUX_1+i);
 }
 DrawPixelPanel(32,top-preview+4,DX-64,80,0x123D43,0xF2C17D);
 char text[100];SetFontColor(0xF2E7CB);sprintf(text,u8"보유 동료 %d종",ownedKinds);
 CenterTextStrSolid(text,(DX-170)/2,top-preview-10,.85f);
 sprintf(text,u8"공용 전투 덱 %d칸 · 전투 중 배치",20+4*Max(0,Min(4,ProgressionGridLevel())));
 SetFontColor(0xAEC4B9);FittedTextStrSolid(text,(DX-170)/2,top-preview-44,DX-240,24,.58f,CENTER,false);
 UiAction::Button formation;formation.text=u8"전투 덱 관리";formation.command=TOUCH_FUNC_PROGRESSION+154;formation.surface=UiAction::Secondary;
 DrawUiActionButton(DX-190,top-preview-10,148,48,formation);
 Tabs(top-preview-86);
 const int cols=4,pitchX=(DX-32)/cols,cell=pitchX-28,rowH=128,height=Max(1,listTop-EquipmentV2::Bottom());
 scT[MENU_CREW]=Max(0,((count+cols-1)/cols)*rowH-height);scY[MENU_CREW]=Min(scT[MENU_CREW],Max(0,scY[MENU_CREW]));
 SetSectionClip(16,listTop,DX-32,height,false);
 for(int i=0;i<count;++i){
  const int x=26+(i%cols)*pitchX,y=listTop-(i/cols)*rowH+scY[MENU_CREW];if(y<EquipmentV2::Bottom()||y-rowH>listTop)continue;
  const auto& it=robin.inven[items[i]];
  bool equipped=false;for(int n=0;n<MAXCREW;++n)equipped|=robin.slotCrew[n]>=0&&GetCrewInventoryIdx(robin.slotCrew[n])==items[i];
  DrawQuietCardFrame(x,y,cell,rowH-8,MergeTrees::Star(it.detail),equipped,it.type);
  CrewPortrait(it.detail,x+cell/2,y-70,62);
  sprintf(text,"Lv.%d",it.lv);SetFontColor(0xF2E7CB);DrawTextStrSystem(text,x+cell-8,y-14,.6f,RIGHT,false);
  const int crewType=crewData[it.detail*CREWDATASIZE+CREWDATA_TYPE];
  const char* name=textId[TEXT_MONSTERNAME_START+crewType];
  FittedTextStrSolid(name,x+cell/2,y-72,cell-10,24,1.f,CENTER,false);   //긴 이름은 칸 폭에 맞춰 줄인다
  DrawOwnedCardBar(x+6,y-94,cell-12,20,it.count,GetCrewUpgradeCost(&robin.inven[items[i]],0),MergeTrees::Star(it.detail));
  if(equipped){SetFontColor(0xA7E5AC);DrawTextStrSystem("✓",x+6,y-4,.65f,LEFT,false);}
  if(menuDepth==0)SetRectPoint(x,y,cell,rowH-8,TOUCH_FUNC_ITEMDETAIL+items[i]);
 }
 UnSectionClip(false);DrawScroll(DX-10,listTop,height,MENU_CREW);
 if(count==0){SetFontColor(0xAEC4B9);CenterTextStrSolid("보유한 동료가 없습니다",DX/2,listTop-36,.7f);}
 if(menuDepth==1){ResetRectPoint();ScreenDarken(SCREENDARKEN);CrewDetailDraw(&robin.inven[menuItem],0,top,1.f,top-16);gTouchRectLocked=true;}
}

//도감은 히어로와 무관하므로 히어로 줄 없이 머리줄 · 탭 · 목록만 둔다.
static void RenewalCodexDraw(){
 using namespace RenewEquipment;const int top=CodexLobbyTop();
 DrawPixelPanel(0,top,DX,top,0x152D37,0x65827F);
 SetFontColor(0xF2E7CB);CenterTextStrSolid("도감",DX/2,top-10,.9f);
 DrawMenuBackButton(12,top-4,TOUCH_FUNC_POPUP_CLOSE);
 Tabs(top-58);
 CodexDrawAt(0,top-106,top-144,48,CodexLobbyListTop(),CodexLobbyListBottom());
}

static void RenewalStatsDraw(){
 using namespace RenewEquipment;const int top=EquipmentV2::Top();Header("능력치");
 auto* hero=&ao[PLAYER];const int body=top-130-(EquipmentV2::HeroHeaderHeight()-58)-(EquipmentV2::HeroStripHeight()-76);
 DrawMenuRoomBackdrop(0,body-6,DX,144);DrawPlayer(hero,0,110,body-140,RIGHT,1.6f,false,false,true);   //머리가 히어로 줄에 닿지 않게
 GameDetailEntry(DetailHero,curHero,DX-170,body-4,150,36);
 //배경 그림 위의 글자는 읽히지 않으므로 받침을 깐다.
 DrawPixelPanel(DX/3,body-40,DX*2/3-24,62,0x102638,0xC5A269);
 char line[160];EquipmentV2::StatValue(ICON_EVENT_2SWORD,std::to_string(GetCombatPower(hero)),DX/3+12,body-48,DX*2/3-48,46,0xF2CA64,1.05f);
 Tabs(body-164);
 const int ids[]={PS_DMG,PS_ARMOR,PS_HP,PS_CRITICAL,PS_CRITDMG,PS_STR,PS_VIT,PS_AGI,PS_INT,PS_LUCK,PS_GOLDMOD,PS_EXPMOD};
 const char* names[]={"공격력","방어력","체력","치명타","치명타 피해","힘","체력 능력치","민첩","지능","행운","골드 획득","경험치 획득"};
 const int start=body-214,width=(DX-44)/2,row=Max(60,Min(86,(start-24)/6));
 const int optionRows=(TOTALMENUOPTION+1)/2;
 const int content=6*row+48+3*66+48+optionRows*60;
 const int height=Max(1,start-EquipmentV2::Bottom());
 scT[MENU_COLLECTIONS]=Max(0,content-height);
 scY[MENU_COLLECTIONS]=Min(scT[MENU_COLLECTIONS],Max(0,scY[MENU_COLLECTIONS]));
 SetSectionClip(16,start,DX-32,height,false);
 for(int i=0;i<12;++i){
  const int x=16+(i%2)*(width+12),y=start-(i/2)*row+scY[MENU_COLLECTIONS];
  DrawPixelPanel(x,y,width,row-8,0x152D37,0x65827F);
  if(i<3){const int icons[]={ICON_EVENT_SWORD,ICON_SHIELD,ICON_EVENT_HEART};DrawIcon(icons[i],x+12,y-10,32.f/ITEMICONSIZE,false,false,false,true);}
  else {SetFontColor(0xAEC4B9);DrawTextStrSystem(names[i],x+12,y-12,.62f,LEFT,false);}
  const long long value=ids[i]==PS_ARMOR?MergeRouletteHeroShield(hero):hero->ps[ids[i]]+(ids[i]==PS_CRITICAL?DEFAULTCRITICAL:0);
  //방어력 = 방어막 통(체력과 같은 크기). 뒤의 +n 은 낀 방어구가 턴마다 채우는 양.
  if(ids[i]==PS_ARMOR)sprintf(line,"%lld (+%lld/턴)",value,MergeRouletteHeroShieldRecovery(hero));
  else sprintf(line,"%lld%s",value,i==3||i==4||i>=10?"%":"");
  SetFontColor(0xF2E7CB);DrawTextStrSystem(line,x+width-12,y-12,.78f,RIGHT,false);
 }
 int y=start-6*row-12+scY[MENU_COLLECTIONS];
 SetFontColor(0xC5A269);DrawTextStrSystem("속성 저항",24,y,.72f,LEFT,false);y-=36;
 const char* elements[]={"화염 저항","냉기 저항","번개 저항","신성 저항","암흑 저항"};
 for(int i=0;i<5;++i){
  const int x=16+(i%2)*(width+12),sy=y-(i/2)*66;
  DrawPixelPanel(x,sy,width,58,0x152D37,0x65827F);
  SetFontColor(0xAEC4B9);DrawTextStrSystem(elements[i],x+12,sy-14,.62f,LEFT,false);
  sprintf(line,"%lld",hero->ps[PS_FIRE+i]);SetFontColor(0xF2E7CB);DrawTextStrSystem(line,x+width-12,sy-14,.72f,RIGHT,false);
 }
 y-=3*66+12;
 SetFontColor(0xC5A269);DrawTextStrSystem("추가 능력치",24,y,.72f,LEFT,false);y-=36;
 for(int i=0;i<TOTALMENUOPTION;++i){
  const int x=16+(i%2)*(width+12),sy=y-(i/2)*60;
  DrawPixelPanel(x,sy,width,52,0x152D37,0x65827F);
  snprintf(line,sizeof(line),TEXTPTR(TEXT_PREFIX_DESC+optionInfo[i*2+1]),Abs(hero->ps[optionInfo[i*2]]));
  SetFontColor(0xF2E7CB);FittedTextStrSolid(line,x+10,sy-14,width-20,26,1.f,LEFT,false);
 }
 UnSectionClip(false);DrawScroll(DX-10,start,height,MENU_COLLECTIONS);
}
