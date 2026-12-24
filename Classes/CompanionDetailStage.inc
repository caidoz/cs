// Companion presentation reads combat data without dispatching combat actions.
#include "CombatSkillPresentation.h"
static void DrawOwnedCardBar(int,int,int,int,long long,long long,int);
namespace CompanionDetail {
static int previewActor=-1;
static void caption(const std::string& value,int x,int top,int w,int h,float size=.72f){
 SetFontColor(0xFFFFFF);FittedTextStrSolid(value.c_str(),x+w/2,top,w,h,size,CENTER,false);
}
static void infoIcon(int image,int x,int top,int size){
 if(image==SKILLICON_QUEST_POISON){
  if(!sprite[STATUSICON_IMG])LoadImg(STATUSICON_IMG);
  RotateImage(64,64,128,0,x+size/2,top-size/2,false,0,false,false,size/64.f,Vec2(.5f,.5f),sprite[STATUSICON_IMG],STATUSICON_IMG);return;
 }
 if(image==SKILLICON_BLOOD){DrawSkillIcon(23,x,top,size/(float)SKILLICONSIZE);return;}
 UiAction::Icon art;art.image=image;DrawUiOutlinedIcon(art,x,top,size);
}
static void chip(int image,const std::string& label,int x,int top,int w,float scale){
 const int icon=(int)(22*scale),pad=(int)(6*scale);
 DrawRenewalPanel(x,top,w,(int)(30*scale),0x10202B,0x344957);
 infoIcon(image,x+pad,top-(int)(4*scale),icon);
 caption(label,x+icon+pad,top-(int)(4*scale),w-icon-pad*2,(int)(22*scale),UiTextSizeZoom(PixelTextStyle::Small)*scale);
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
 const float s=Min(DX/640.f,(DY-84)/800.f);const auto px=[&](float n){return (int)(n*s);};
 const int w=px(608),h=Min(DY-px(24),px(800)),x=(DX-w)/2,top=Min((DY+h)/2,DY-px(80));
 const int inner=x+px(18),iw=w-px(36),bottom=top-h;
 DrawUiPopupFrame(x,top,w,h);
 caption(u8"동료 상세",inner,top-px(16),iw,px(28),.9f*s);
 const auto close=RetroUi::Close({x,top,w,h},DX);DrawUiPopupClose(close.x,close.top,close.w);
 SetRectPoint(close.x,close.top,close.w,close.h,TOUCH_FUNC_CLOSEALERT);
 const int npc=crewData[c*CREWDATASIZE+CREWDATA_TYPE],star=MergeTrees::Star(c);
 const int skill=crewData[c*CREWDATASIZE+CREWDATA_SKILL1+(star<=2?0:star<=4?1:2)];
 const bool callsHero=SkillKind(skill)==HEROSKILL||SkillKind(skill)==SUMMONHERO;
 const auto* profile=AllyBalance::Get(c);
 caption(TEXTPTR(TEXT_MONSTERNAME_START+npc),inner,top-px(54),iw,px(32),1.f*s);
 const int stage=top-px(96),stageH=px(214),center=DX/2;
 DrawHeroCastleBackdrop(inner,stage,iw,stageH,robin.castle);
 const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 if(cmf>=0&&cmf<MAXCMF){
  if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  const int motion=GetNpcNeutralMotion(npc,frame);
  if(motion>=0&&motion<cmf_m_cnt[cmf])DrawCmfDetailShadow(cmf,motion,center,stage-px(166),RIGHT,NativeArtworkScale::crewBox((float)px(134),(float)px(146)));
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
   caption(u8"전투 스킬 주기",at,plateY-px(58),plateW,px(20),.58f*s);
   char turns[48];snprintf(turns,sizeof(turns),u8"%d턴마다 1회",CrewSkillTurns::interval(c));
   caption(turns,at,plateY-px(80),plateW,px(22),.64f*s);
   caption(u8"첫 사용 즉시 가능",at,plateY-px(104),plateW,px(20),.54f*s);
  }
 }
 const int starSize=px(18),starLeft=center-star*starSize/2;
 for(int n=0;n<star;++n)DrawIcon(ICON_STAR,starLeft+n*starSize,stage-px(180),starSize/(float)ITEMICONSIZE,false,false,false,true);
 caption("Lv."+number(it->lv),center-px(70),stage-px(202),px(140),px(24),.8f*s);
 const int info=stage-stageH-px(16),col=iw/3;
 static const char* names[]={u8"일반 피해",u8"공성전 피해",u8"레이드 피해"};
 for(int n=0;n<3;++n){
  DrawRenewalPanel(inner+n*col,info,col-px(6),px(64),0x182630,0x536571);
  infoIcon(n==0?ICON_EVENT_SWORD:n==1?ICON_SHIELD:ICON_EVENT_AXE,inner+n*col+px(10),info-px(6),px(22));
  caption(names[n],inner+n*col+px(34),info-px(8),col-px(42),px(20),.60f*s);
  caption(number(crewHit(c,it->lv,n)),inner+n*col,info-px(32),col-px(6),px(26),.92f*s);
 }
 const int traitTop=info-px(76),raidTop=info-px(196),iconSize=px(40);
 const int trait=MergeTrees::Trait(c),native=callsHero?SkillHeroSkill(skill):-1;
 const auto nativeLook=CombatSkill::profile(SkillSummonHeroType(skill),native>=0?SkillAttackType(native):ATTACK_NORMAL);
 const bool utility=callsHero&&nativeLook.utility();
 const bool cleanse=BattleStrategy::cleanser(c)||(utility&&nativeLook.kind==CombatSkill::Cleanse);
 const bool healing=BattleStrategy::healer(c)||(utility&&nativeLook.kind==CombatSkill::Heal);
 const bool shield=BattleStrategy::shielder(c);
 const bool mitigation=utility&&nativeLook.kind==CombatSkill::Shield;
 const int effectImage=cleanse?SKILLICON_QUEST_HOLY:healing?ICON_EVENT_HEART:shield?ICON_SHIELD:trait==0?SKILLICON_DEBUF_DEFENSEDOWN:trait==1?ICON_EVENT_2SWORD:trait==4?SKILLICON_QUEST_FROST:trait==5&&profile&&profile->action==AllyBalance::Action::Poison?SKILLICON_QUEST_POISON:trait==5&&profile&&profile->action==AllyBalance::Action::Bleed?SKILLICON_BLOOD:trait==5?SKILLICON_QUEST_FIRE:ICON_EVENT_SWORD;
 DrawRenewalPanel(inner,traitTop,iw,px(110),0x182630,0x536571);
 if(callsHero&&native>=0)DrawSkillIcon(GetHeroSkillIcon(native),inner+px(12),traitTop-px(12),iconSize/(float)SKILLICONSIZE);
 else infoIcon(effectImage,inner+px(12),traitTop-px(12),iconSize);
 const std::string technique=callsHero&&native>=0?std::string(TEXTPTR(TEXT_SKILLNAME_COMMON_ROBIN1+native))+u8" · 기술 "+number(CrewHeroCallTiers::Rank[c])+u8"단계":std::string(u8"턴 전투 · ")+traitName(c);
 caption(technique,inner+px(64),traitTop-px(8),iw-px(76),px(24),.65f*s);
 std::string effect=traitText(c);
 if(trait==2&&!callsHero)effect=std::string(u8"피해 ")+pct(MergeBoard::StrikePct(star))+u8" 적용됨";
 if(trait==3)effect=u8"여러 번 타격 · 위 피해량은 합계";
 if(trait==5)effect=u8"공격 피해의 "+number(MergeBoard::BurnPct(star))+u8"% · 맞힌 대상에 지속 피해";
 if(utility)effect=u8"지원 기술 발동 · 직접 피해와 별도";
 if(mitigation)effect=u8"방어 지원 · 해당 반격에 적용";
 if(shield)effect=u8"방어막 회복 · 최대치를 넘지 않음";
 if(healing)effect=u8"체력 회복 · 최대치를 넘지 않음";
 if(cleanse)effect=u8"둔화 · 실명 · 독 · 기절 · 저주 해제";
 caption(effect,inner+px(64),traitTop-px(36),iw-px(76),px(24),.56f*s);
 std::string lifetime=u8"적중 즉시";
 if(trait==0)lifetime=u8"현재 행동까지";
 else if(trait==1)lifetime=u8"현재 행동 · 다음 공격";
 else if(trait==4)lifetime=u8"대상 행동 2회";
 else if(trait==5){const int kind=profile&&profile->action==AllyBalance::Action::Poison?2:profile&&profile->action==AllyBalance::Action::Bleed?3:1;lifetime=u8"지속 피해 "+number(CombatEffectTiming::dotTurns(kind))+u8"회";}
 if(utility||healing||cleanse)lifetime=u8"즉시 적용";
 if(utility&&nativeLook.kind==CombatSkill::Empower)lifetime=u8"행동 내 다음 공격";
 if(mitigation)lifetime=u8"해당 반격까지";
 if(shield)lifetime=u8"소모까지 유지";
 const int chipW=(iw-px(32))/3,chipY=traitTop-px(70);
 chip(utility||healing||shield||cleanse?effectImage:BattleStrategy::areaCrew(c)?ICON_EVENT_AXE:ICON_EVENT_SWORD,utility||healing||shield||cleanse?u8"아군 지원":callsHero?u8"기술별 범위":BattleStrategy::areaCrew(c)?u8"주변 55%":u8"단일 대상",inner+px(8),chipY,chipW,s);
 chip(ICON_EVENT_CLOCK,lifetime,inner+px(16)+chipW,chipY,chipW,s);
 chip(ICON_SHIELD,cleanse?u8"상태 이상 해제":healing||shield?u8"최대치 제한":trait==4?u8"반격 제어 1회":trait==0||trait==1||trait==5?u8"강한 효과 갱신":u8"피해 합계",inner+px(24)+chipW*2,chipY,chipW,s);
 if(profile){
  DrawRenewalPanel(inner,raidTop,iw,px(86),0x182630,0x536571);
  const int raidIcon=BattleStrategy::healer(c)?ICON_EVENT_HEART:BattleStrategy::shielder(c)?ICON_SHIELD:BattleStrategy::engineer(c)?ICON_HAMMER:ICON_EVENT_AXE;
  infoIcon(raidIcon,inner+px(12),raidTop-px(18),iconSize);
  char timing[80];snprintf(timing,sizeof(timing),u8"레이드 · %.1f초마다",profile->attackMs/1000.f);
  caption(timing,inner+px(64),raidTop-px(10),iw-px(76),px(22),UiTextSizeZoom(PixelTextStyle::Small)*s);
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
