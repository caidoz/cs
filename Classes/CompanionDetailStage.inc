// Companion presentation reads combat data without dispatching combat actions.
#include "CombatSkillPresentation.h"
#include "BattleStrategy.h"
static void DrawOwnedCardBar(int,int,int,int,long long,long long,int);
namespace CompanionDetail {
static int previewActor=-1;
static bool upgradeOpen=false;
constexpr int UpgradeOpen=1900001130,UpgradeBack=1900001131;
static UnitUpgrade::View upgradeView(ITEM* it){
 UnitUpgrade::View v;v.identity=it->detail;v.level=it->lv;v.maximumLevel=GetCrewMaxLevelFor(it);
 v.name=TEXTPTR(TEXT_MONSTERNAME_START+crewData[it->detail*CREWDATASIZE+CREWDATA_TYPE]);
 v.have=it->count;v.need=GetCrewUpgradeCost(it,0);v.gold=GetCrewUpgradeCost(it,1);v.enabled=CanCrewLevelUp(it);
 v.upgrade=TOUCH_FUNC_CREW_LEVELUP;v.close=UpgradeBack;
 const char* names[]={u8"일반 피해",u8"공성전 피해",u8"레이드 피해"};const int icons[]={ICON_EVENT_SWORD,ICON_SHIELD,ICON_EVENT_AXE};
 for(int mode=0;mode<3;++mode){const auto percent=mode==0?MergeRouletteDetailCrewPercentBps(it->detail,it->lv):-1;
  if(percent>=0)v.stats.push_back({icons[mode],u8"\uc2a4\ud0ac \ubc30\uc728",percent,MergeRouletteDetailCrewPercentBps(it->detail,Min(it->lv+1,v.maximumLevel)),true});
  else v.stats.push_back({icons[mode],names[mode],DetailSheet::crewHit(it->detail,it->lv,mode),DetailSheet::crewHit(it->detail,Min(it->lv+1,v.maximumLevel),mode)});
 }
 return v;
}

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
 if(upgradeOpen){visible=false;finger=-1;UnitUpgrade::draw(upgradeView(it));return;}
 const int c=it->detail;if(c<0||c>=MergeTrees::CrewCount)return;
 previewActor=-1;
 visible=false;finger=-1;mode=0;sCrewEquipBtnW=sCrewEquipBtnH=0;
 const float s=DX/640.f;const auto px=[&](float n){return (int)(n*s);};
 const auto dialog=MenuUi::detailRect();const int w=dialog.w,h=dialog.h,x=dialog.x,top=dialog.top;
 const int inner=x+px(18),iw=w-px(36),bottom=top-h;
 MenuUi::panel(x,top,w,h,MenuUi::Canvas,MenuUi::Edge);
 caption(u8"동료 상세",inner,top-px(16),iw,px(28),.9f*s);
 const auto close=RetroUi::Close({x,top,w,h},DX);DrawUiPopupClose(close.x,close.top,close.w);
 SetRectPoint(close.x,close.top,close.w,close.h,TOUCH_FUNC_CLOSEALERT);
 const int npc=crewData[c*CREWDATASIZE+CREWDATA_TYPE],star=MergeTrees::Star(c);
 const int skill=crewData[c*CREWDATASIZE+CREWDATA_SKILL1+(star<=2?0:star<=4?1:2)];
 const bool callsHero=SkillKind(skill)==HEROSKILL||SkillKind(skill)==SUMMONHERO;
 const auto* profile=AllyBalance::Get(c);
 caption(TEXTPTR(TEXT_MONSTERNAME_START+npc),inner,top-px(56),iw,px(36),1.1f*s);
 const int stage=top-px(108),stageH=Max(px(200),h-px(598)),center=DX/2;
 const int paintingH=stageH-px(48);
 DrawHeroCastleBackdrop(inner,stage,iw,paintingH,robin.castle);
 const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 if(cmf>=0&&cmf<MAXCMF){
  if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  const int motion=GetNpcNeutralMotion(npc,frame);
  // One menu-only source-pixel zoom preserves every companion's size ratio.
  // crewBox intentionally ignores its box arguments; never change its world calibration.
  const float roomScale=Max(iw/2.f,(float)paintingH);
  const int feet=stage-paintingH/2-(int)(roomScale*.26f);
  const float exhibitZoom=Min(2.6f*s,(paintingH/2.f+roomScale*.26f-px(8))/128.f);
  if(motion>=0&&motion<cmf_m_cnt[cmf])DrawCmfDetailShadow(cmf,motion,center,feet,RIGHT,exhibitZoom);
 }
 // Preview belongs to the exhibit; no status plates cover the companion.
 if(callsHero){heroMotion(skill,inner+px(40),stage-px(70),.52f*s);
  MenuUi::label(u8"호출 영웅",inner+px(76),stage-px(16),px(144),px(24),18,MenuUi::Light);}
 const int linked=BattleStrategy::linkedEquipment(c);
 MenuUi::label(linked==0?u8"\ubb34\uae30 \uc778\uc811 \uc2dc \ubc1c\ub3d9":linked==1?u8"\uac11\uc637 \uc778\uc811 \uc2dc \ubc1c\ub3d9":u8"\uc7a5\uac11 \uc778\uc811 \uc2dc \ud3ec\uaca9 \uac15\ud654",inner+iw-px(208),stage-px(16),px(192),px(26),18,MenuUi::Light);
 MenuUi::label(u8"\ucfe8\ud0c0\uc784 \uc5c6\uc74c",inner+iw-px(180),stage-px(46),px(164),px(22),16,0xC7D7E4);
 const int starSize=px(18),starLeft=center-star*starSize/2;
 for(int n=0;n<star;++n)DrawIcon(ICON_STAR,starLeft+n*starSize,stage-stageH+px(48),starSize/(float)ITEMICONSIZE,false,false,false,true);
 caption("Lv."+number(it->lv),center-px(70),stage-stageH+px(26),px(140),px(24),.8f*s);
 const int info=stage-stageH-px(16),col=iw/3;
 static const char* names[]={u8"일반 피해",u8"공성전 피해",u8"레이드 피해"};
 for(int n=0;n<3;++n){
  MenuUi::panel(inner+n*col,info,col-px(6),px(64),MenuUi::Surface,MenuUi::Edge);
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
 MenuUi::panel(inner,traitTop,iw,px(110),MenuUi::Surface,MenuUi::Edge);
 if(callsHero&&native>=0)DrawSkillIcon(GetHeroSkillIcon(native),inner+px(12),traitTop-px(12),iconSize/(float)SKILLICONSIZE);
 else infoIcon(effectImage,inner+px(12),traitTop-px(12),iconSize);
 const std::string technique=callsHero&&native>=0?std::string(TEXTPTR(TEXT_SKILLNAME_COMMON_ROBIN1+native))+u8" · 기술 "+number(CrewHeroCallTiers::Rank[c])+u8"단계":std::string(u8"턴 전투 · ")+traitName(c);
 MenuUi::label(technique,inner+px(64),traitTop-px(10),iw-px(80),px(26),22,MenuUi::Light);
 std::string effect=traitText(c);
 if(trait==2&&!callsHero)effect=std::string(u8"피해 ")+pct(MergeBoard::StrikePct(star))+u8" 적용됨";
 if(trait==3)effect=u8"여러 번 타격 · 위 피해량은 합계";
 if(trait==5)effect=u8"공격 피해의 "+number(MergeBoard::BurnPct(star))+u8"% · 맞힌 대상에 지속 피해";
 if(utility)effect=u8"지원 기술 발동 · 직접 피해와 별도";
 if(mitigation)effect=u8"방어 지원 · 해당 반격에 적용";
 if(shield)effect=u8"방어막 회복 · 최대치를 넘지 않음";
 if(healing)effect=u8"체력 회복 · 최대치를 넘지 않음";
 if(cleanse)effect=u8"둔화 · 실명 · 독 · 기절 · 저주 해제";
 if(healing)effect=u8"갑옷당 최대 체력 "+number(DeckLinkBalance::healBps(star)/100.f)+u8"% 회복 · 턴 상한 8%";
 if(shield)effect=u8"갑옷당 최대 체력 "+number(DeckLinkBalance::shieldBps(star)/100.f)+u8"% 보호막 · 턴 상한 10%";
 if(trait==1&&!healing&&!shield)effect=u8"인접 무기 공격 +"+number(DeckLinkBalance::inspirePct(star))+u8"%";
 if(trait==0&&!healing&&!shield)effect=u8"인접 무기 피해 +"+number(DeckLinkBalance::exposePct(star))+u8"%";
 if(BattleStrategy::engineer(c))effect=u8"갑옷 인접: 대포 +"+number(DeckLinkBalance::cannonPct(star))+u8"% · 최대 25%";
 MenuUi::label(effect,inner+px(64),traitTop-px(40),iw-px(80),px(26),18,MenuUi::Light);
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
 chip(ICON_EVENT_CLOCK,u8"쿨타임 없음",inner+px(16)+chipW,chipY,chipW,s);
 chip(ICON_EVENT_2SWORD,u8"2개 연결: 각 65%",inner+px(24)+chipW*2,chipY,chipW,s);
 if(profile){
  MenuUi::panel(inner,raidTop,iw,px(86),MenuUi::Surface,MenuUi::Edge);
  const int raidIcon=BattleStrategy::healer(c)?ICON_EVENT_HEART:BattleStrategy::shielder(c)?ICON_SHIELD:BattleStrategy::engineer(c)?ICON_HAMMER:ICON_EVENT_AXE;
  infoIcon(raidIcon,inner+px(12),raidTop-px(18),iconSize);
  char timing[80];snprintf(timing,sizeof(timing),u8"레이드 · %.1f초마다",profile->attackMs/1000.f);
  MenuUi::label(timing,inner+px(64),raidTop-px(12),iw-px(80),px(24),20,MenuUi::Muted);
  MenuUi::label(raidEffect(c),inner+px(64),raidTop-px(43),iw-px(80),px(28),20,MenuUi::Light);
 }
 UiAction::Button upgrade;upgrade.text=u8"강화";upgrade.fill=0x229ACF;upgrade.command=UpgradeOpen;
 upgrade.sizeRole=UiAction::PriceSize;upgrade.widthRole=UiAction::MediumWidth;
 DrawUiActionButton(DX/2-px(88),bottom+px(76),px(176),px(48),upgrade);

}
}
