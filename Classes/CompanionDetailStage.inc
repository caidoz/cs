// Companion presentation reads combat data without dispatching combat actions.
static void DrawOwnedCardBar(int,int,int,int,long long,long long,int);
namespace CompanionDetail {
static int previewActor=-1;
static void caption(const std::string& value,int x,int top,int w,int h,float size=.72f){
 SetFontColor(0xFFFFFF);FittedTextStrSolid(value.c_str(),x+w/2,top,w,h,size,CENTER,false);
}
static void heroMotion(int skill,int x,int feet,float zoom){
 OBJECT actor=ao[PLAYER];int type=SkillSummonHeroType(skill);
 if(type<ROBIN||type>MAXX)type=ROBIN;
 actor.type=actor.cmf=type;
 previewActor=type;
 if(cmfLoaded[type]!=type)CmfRead(type,type);
 if(type!=ao[PLAYER].type)memcpy(actor.equip,robin.charData[type].equip,sizeof(actor.equip));
 const int requested=SkillHeroSkill(skill),attack=requested>=0?SkillAttackType(requested):ATTACK_NORMAL;
 actor.currentSkill=requested;actor.attack=attack;
 const auto* oldMotion=skillMotion;const auto* oldStart=skillStartFrame;const auto* oldEnd=skillClosingFrame;
 GetMotionPtr(&actor);int motion=0;
 const int rows=(type==MAXX?maxxSkillMotion_COUNT:type==DIANA?dianaSkillMotion_COUNT:robinSkillMotion_COUNT)/4;
 if(attack>0&&attack<(type==MAXX?22:23)){
  const int first=skillStartFrame[attack],last=skillClosingFrame[attack];
  if(first>=0&&last>=first&&last<rows)motion=skillMotion[(first+(frame/Max(1,MOTIONDIV))%(last-first+1))*4];
 }
 skillMotion=oldMotion;skillStartFrame=oldStart;skillClosingFrame=oldEnd;
 if(motion<0||motion>=cmf_m_cnt[type])motion=0;
 DrawPlayer(&actor,motion,x,feet,RIGHT,zoom,false,false,true);
}
static void draw(ITEM* it){
 using namespace DetailSheet;
 const int c=it->detail;if(c<0||c>=MergeTrees::CrewCount)return;
 previewActor=-1;
 visible=false;finger=-1;mode=0;sCrewEquipBtnW=sCrewEquipBtnH=0;
 const float s=DX/640.f;const auto px=[&](float n){return (int)(n*s);};
 const int w=px(608),h=Min(DY-px(24),px(800)),x=(DX-w)/2,top=(DY+h)/2;
 const int inner=x+px(18),iw=w-px(36),bottom=top-h;
 DrawUiPopupFrame(x,top,w,h);
 caption(u8"동료 상세",inner,top-px(16),iw,px(28),.9f*s);
 DrawUiPopupClose(x+w-px(48),top-px(12),px(32));
 SetRectPoint(x+w-px(48),top-px(12),px(32),px(32),TOUCH_FUNC_CLOSEALERT);
 const int npc=crewData[c*CREWDATASIZE+CREWDATA_TYPE],star=MergeTrees::Star(c);
 const int skill=crewData[c*CREWDATASIZE+CREWDATA_SKILL1+(star<=2?0:star<=4?1:2)];
 const bool callsHero=SkillKind(skill)==HEROSKILL||SkillKind(skill)==SUMMONHERO;
 const auto* profile=AllyBalance::Get(c);
 caption(TEXTPTR(TEXT_MONSTERNAME_START+npc),inner,top-px(54),iw,px(32),1.f*s);
 const int stage=top-px(96),stageH=px(238),center=DX/2;
 DrawHeroCastleBackdrop(inner,stage,iw,stageH,robin.castle);
 const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 if(cmf>=0&&cmf<MAXCMF){
  if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  const int first=crewPos[npc*5],count=Max(1,crewPos[npc*5+1]);int maxW=1,maxH=1;
  for(int n=first;n<first+count&&n<cmf_m_cnt[cmf];++n){const auto* b=cmfMotionImgSize[cmf]+n*4;maxW=Max(maxW,(int)b[2]);maxH=Max(maxH,(int)b[3]);}
  const int motion=first+(frame/8)%count;
  if(motion>=0&&motion<cmf_m_cnt[cmf])DrawCmfDetailShadow(cmf,motion,center,stage-px(190),RIGHT,Min(px(154)/(float)maxW,px(170)/(float)maxH));
 }
 // Small quiet stat plates flank the stage; these are information, not buttons.
 const int plateW=px(142),plateH=px(126),plateY=stage-px(50);
 for(int side=0;side<2;++side){
  const int at=side?inner+iw-plateW-px(8):inner+px(8);
  DrawRenewalPanel(at,plateY,plateW,plateH,0x14212B,0x536571);
  if(!side){
   SetSectionClip(at+px(4),plateY-px(4),plateW-px(8),px(64),false);
   if(callsHero)heroMotion(skill,at+plateW/2,plateY-px(64),.52f*s);
   else if(SkillKind(skill)==CREWBULLET||SkillKind(skill)==CREWSUMMON)DrawCrewBulletIcon(SkillBulletIcon(skill),at+plateW/2-px(24),plateY-px(8),px(48)/(float)CREWBULLETICONSIZE);
   else DrawSkillIcon(SkillIcon(skill),at+plateW/2-px(24),plateY-px(8),px(48)/(float)SKILLICONSIZE);
   UnSectionClip(false);
   caption(callsHero?u8"호출 영웅":u8"공격 피해",at,plateY-px(72),plateW,px(20),.58f*s);
   int summoned=SkillSummonHeroType(skill);
   if(summoned<ROBIN||summoned>MAXX)summoned=ROBIN;
   caption(callsHero?std::string(HeroDisplayName(summoned)):number(crewHit(c,it->lv,0)),at,plateY-px(95),plateW,px(26),.8f*s);
  }else{
   UiAction::Icon clock;clock.image=ICON_EVENT_CLOCK;DrawUiOutlinedIcon(clock,at+plateW/2-px(22),plateY-px(8),px(44));
   caption(u8"자동 공격 간격",at,plateY-px(72),plateW,px(20),.58f*s);
   char seconds[32];snprintf(seconds,sizeof(seconds),"%.1f s",(profile?profile->attackMs:3500)/1000.f);
   caption(seconds,at,plateY-px(95),plateW,px(26),.9f*s);
  }
 }
 const int starSize=px(18),starLeft=center-star*starSize/2;
 for(int n=0;n<star;++n)DrawIcon(ICON_STAR,starLeft+n*starSize,stage-px(204),starSize/(float)ITEMICONSIZE,false,false,false,true);
 caption("Lv."+number(it->lv),center-px(70),stage-px(226),px(140),px(24),.8f*s);
 const int info=stage-stageH-px(16),col=iw/3;
 static const char* names[]={u8"일반 · 1회 피해",u8"공성전 · 1회 피해",u8"레이드 · 기본 피해"};
 for(int n=0;n<3;++n){
  DrawRenewalPanel(inner+n*col,info,col-px(6),px(64),0x182630,0x536571);
  caption(names[n],inner+n*col,info-px(8),col-px(6),px(20),.60f*s);
  caption(number(crewHit(c,it->lv,n)),inner+n*col,info-px(32),col-px(6),px(26),.92f*s);
 }
 const int traitTop=info-px(76),raidTop=info-px(172),iconSize=px(40);
 DrawRenewalPanel(inner,traitTop,iw,px(86),0x182630,0x536571);
 DrawSkillIcon(SkillIcon(skill),inner+px(12),traitTop-px(20),iconSize/(float)SKILLICONSIZE);
 const int native=callsHero?SkillHeroSkill(skill):-1;
 const std::string technique=callsHero&&native>=0?std::string(TEXTPTR(TEXT_SKILLNAME_COMMON_ROBIN1+native))+u8" · 기술 "+number(CrewHeroCallTiers::Rank[c])+u8"단계":std::string(u8"턴 효과 · ")+traitName(c);
 caption(technique,inner+px(64),traitTop-px(8),iw-px(76),px(24),.65f*s);
 std::string effect=traitText(c);
 if(MergeTrees::Trait(c)==2&&!callsHero)effect=std::string(u8"피해 ")+pct(MergeBoard::StrikePct(star))+u8" 적용됨";
 if(MergeTrees::Trait(c)==3)effect=u8"여러 번 타격 · 위 피해량은 합계";
 caption(effect,inner+px(64),traitTop-px(36),iw-px(76),px(24),.56f*s);
 caption(BattleStrategy::areaCrew(c)?u8"광역 · 다른 적 55% 피해":u8"단일 · 맨 앞 적 1마리",inner+px(64),traitTop-px(61),iw-px(76),px(22),UiTextSizeZoom(PixelTextStyle::Small)*s);
 if(profile){
  DrawRenewalPanel(inner,raidTop,iw,px(86),0x182630,0x536571);
  if(SkillKind(skill)==CREWBULLET||SkillKind(skill)==CREWSUMMON)DrawCrewBulletIcon(SkillBulletIcon(skill),inner+px(12),raidTop-px(22),iconSize/(float)CREWBULLETICONSIZE);
  else DrawSkillIcon(SkillIcon(skill),inner+px(12),raidTop-px(22),iconSize/(float)SKILLICONSIZE);
  caption(u8"레이드 효과",inner+px(64),raidTop-px(10),iw-px(76),px(22),UiTextSizeZoom(PixelTextStyle::Small)*s);
  caption(raidEffect(c),inner+px(64),raidTop-px(40),iw-px(76),px(28),UiTextSizeZoom(PixelTextStyle::Small)*s);
 }
 const bool maximum=it->lv>=GetCrewMaxLevelFor(it);
 DrawRenewalPanel(inner,bottom+px(182),iw,px(96),0x182630,0x536571);
 UiAction::Icon growth;growth.image=ICON_STAR;DrawUiOutlinedIcon(growth,inner+px(12),bottom+px(170),px(28));
 caption(maximum?u8"최고 레벨":u8"피해 성장  "+number(crewHit(c,it->lv,0))+" → "+number(crewHit(c,it->lv+1,0)),inner+px(48),bottom+px(168),iw-px(60),px(28),.72f*s);
 DrawOwnedCardBar(inner+px(12),bottom+px(130),iw-px(24),px(30),it->count,maximum?0:GetCrewUpgradeCost(it,0),star);
 UiAction::Button upgrade;upgrade.content=UiAction::IconText;upgrade.primary.image=ICON_GOLD;
 const std::string price=maximum?u8"최고 레벨":u8"강화 · "+number(GetCrewUpgradeCost(it,1));
 upgrade.text=price.c_str();upgrade.fill=0x76BC2B;upgrade.command=TOUCH_FUNC_CREW_LEVELUP;upgrade.enabled=!maximum&&CanCrewLevelUp(it);
 DrawUiActionButton(inner,bottom+px(80),iw,px(52),upgrade);
}
}
