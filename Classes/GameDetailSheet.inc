#include "Data/AllyBalanceData.h"
#include "Data/BossRaidRules.h"
#include "Data/FieldRules.h"
#include "Data/CastleTurretProgression.h"
#include "Data/CrewHeroCallTiers.h"
#include "BattleStrategy.h"
#include "DeckLinkBalance.h"
#include "BossRaidShop.h"
#include <sstream>
namespace DetailSheet {
enum { Command=1900000100, Close=Command, Mode=Command+1, Page=Command+4, Open=Command+6 };
struct Row {std::string label,value;int color=0xE6E1D2;};
static int mode=0,page=0,kind=-1,subject=-1,overlay=-1,overlaySubject=-1,parentCount=0;
static long long identity=-1;
static float scroll=0,limit=0,lastY=0;
static int finger=-1,left=0,top=0,width=0,height=0;
static bool visible=false;
template<class T> std::string number(T n){std::ostringstream s;s<<+n;return s.str();}
static std::string pct(int n){return "+"+number(n)+"%";}
static void add(std::vector<Row>& out,const char* label,const std::string& value,int color=0xE6E1D2){out.push_back({label,value,color});}
static long long crewHit(int c,int level,int selectedMode){
 const int star=MergeTrees::Star(c);
 if(selectedMode==2){
  ITEM weapon=curHero==ROBIN&&ao[PLAYER].type==ROBIN?ao[PLAYER].equip[EQUIP_WEAPON]:robin.charData[ROBIN].equip[EQUIP_WEAPON];
  const long long power=Max(20LL,Min(GetEquipPower(&weapon,weapon.lv),100000000LL));
  BossShop::Shop quote;quote.baseDamage=Max(1LL,power*BossRaidRules::HeroDamagePct/100);
  BossShop::Item item;item.kind=BossShop::Ally;item.id=c;item.star=star;item.level=Max(1,level);
  if(const auto* p=AllyBalance::Get(c)){item.percent=p->attackPercent;item.intervalMs=p->attackMs;}
  const auto fighter=quote.fighter(item);
  const bool utility=BattleStrategy::healer(c)||BattleStrategy::shielder(c)||BattleStrategy::engineer(c);
  return fighter.damage*(utility?STRAT_UTILITY_HIT_PCT:100)/100;
 }
 return MergeRouletteDetailCrewDamage(c,level,selectedMode==0);
}
static const char* traitName(int c){
 const int trait=MergeTrees::Trait(c);const auto* p=AllyBalance::Get(c);
 if(trait==4)return u8"반격 약화";
 if(trait==5)return p&&p->action==AllyBalance::Action::Poison?u8"독":p&&p->action==AllyBalance::Action::Bleed?u8"출혈":u8"화상";
 static const char* n[]={u8"표식",u8"고무",u8"강타",u8"연타"};return trait>=0&&trait<4?n[trait]:u8"지원";
}
static std::string traitText(int c){
 const int star=MergeTrees::Star(c);
 switch(MergeTrees::Trait(c)){
 case 0:return u8"인접 무기 피해 "+pct(DeckLinkBalance::exposePct(star));
 case 1:return u8"인접 무기 공격 "+pct(DeckLinkBalance::inspirePct(star));
 case 2:return CrewHeroCallTiers::contains(c)?u8"호출 기술의 1회 총 직접 피해":u8"자기 피해 "+pct(MergeBoard::StrikePct(star))+u8" · 표시 피해에 포함";
 case 3:return u8"여러 타격의 합산 피해 · 표시 피해에 포함";
 case 4:return u8"반격 피해 −"+number(DeckLinkBalance::controlPct(star))+u8"% · 턴 봉쇄 없음";
 default:return u8"공격 피해의 "+number(MergeBoard::BurnPct(star))+u8"% · "+number(MergeBoard::BurnTurns(star))+u8"턴 지속";
 }
}
static std::string raidEffect(int c){
 const int star=MergeTrees::Star(c);const auto* p=AllyBalance::Get(c);
 if(BattleStrategy::healer(c))return u8"공격 시 성·영웅 회복";
 if(BattleStrategy::shielder(c))return u8"보스 피해 -"+number(2+star)+u8"% · 합산 상한";
 if(BattleStrategy::engineer(c))return u8"대포 +"+number(BattleStrategy::engineeringPct(star))+u8"% · 최고 효과 하나";
 if(BattleStrategy::dotCrew(c))return std::string(traitName(c))+u8" · 직격 70% + 지속 3회";
 if(p&&p->action==AllyBalance::Action::Chill)return u8"보스 공격 -"+number(1+star)+u8"% · 합산 상한";
 if(BattleStrategy::areaCrew(c))return u8"화면 내 적 전체 "+number(STRAT_RAID_AREA_PCT)+u8"% 피해";
 if(p&&p->action==AllyBalance::Action::Expose)return u8"후속 동료 공격의 보스 장갑 완화";
 return u8"현재 대상에게 기본 공격";
}
static std::vector<Row> rows(int k,ITEM* it,int who){
 std::vector<Row> out;OBJECT* hero=&ao[PLAYER];
 if(k==DetailGear){
  if(page){
   for(const auto& row:EquipDetailStats::rows(it))add(out,row.text.c_str(),row.value.empty()?u8"아이템 옵션":row.value);
   int same=0;for(int n=0;n<GetMaxInven();++n){const ITEM& other=robin.inven[n];if(other.type==it->type&&other.detail==it->detail&&other.grade==it->grade&&ItemMergeUsable(const_cast<ITEM*>(&other)))++same;}
   add(out,u8"합성 가능한 동일 장비",number(same)+" / "+number(EquipmentMergeRequired(it)));
   add(out,u8"합성 조건",u8"골드·승급 재료 필요 · 잠금 장비 제외");
   add(out,u8"잠금 상태",it->locked?u8"잠금 · 일괄 판매 방지":u8"해제");return out;
  }
  const int slot=itemEquipSlot[it->type],star=GetItemStar(it->type,it->detail,it->grade);
  int w=1,h=1;MergeBoardGearShape(it,&w,&h);
  const auto intrinsic=EquipDetailStats::rows(it);
  if(!intrinsic.empty())add(out,intrinsic[0].text.c_str(),intrinsic[0].value);
  if(mode!=2){
   add(out,u8"전투 블록 크기",number(w)+" × "+number(h)+u8"칸 · 회전 가능");
   if(slot==EQUIP_WEAPON){add(out,u8"주 장비 · 무기",u8"기본 공격 + 닿은 동료의 스킬");add(out,u8"장갑 지원",u8"인접 장갑의 피해 강화 · 합계 최대 +60%");}
   else if(slot==EQUIP_ARMOR){add(out,u8"주 장비 · 갑옷",u8"기본 방어막 + 닿은 회복·보호·공병 동료");add(out,u8"보조 장비",u8"투구: 방어막 / 바지: 경감 / 신발: 회복");}
   else if(slot==EQUIP_GLOVE){add(out,u8"단독 효과",u8"장갑 교체로 늘어난 공격력의 20% 적용");add(out,u8"인접 무기 전부",u8"공격 피해 +"+number(DeckLinkBalance::glovePct(star))+u8"% · 합계 최대 +60%");}
   else if(slot==EQUIP_HELM){add(out,u8"단독 효과",u8"장비 방어값의 20%만 방어막에 기여");add(out,u8"인접 갑옷 전부",u8"방어막 보충량 +"+number(DeckLinkBalance::helmPct(star))+u8"% · 합계 최대 +60%");}
   else if(slot==EQUIP_PANTS){add(out,u8"단독 효과",u8"방어값 20% · 최대 체력 +"+number(DeckLinkBalance::minorBasePct(star))+u8"% (합계 10%)");add(out,u8"인접 갑옷",u8"받는 피해 −"+number(DeckLinkBalance::pantsPct(star))+u8"% · 가장 강한 갑옷 기준, 최대 20%");}
   else if(slot==EQUIP_BOOTS){add(out,u8"단독 효과",u8"신발 교체로 늘어난 최대 체력의 20% 적용");add(out,u8"인접 갑옷 전부",u8"동료의 체력 회복량 +"+number(DeckLinkBalance::bootsPct(star))+u8"% · 합계 최대 +50%");}
   add(out,u8"연결 방법",u8"실제 칸의 상하좌우 · 대각선 제외 · 연쇄 전달 없음");
   add(out,u8"전투 단계",number(star)+u8"성 장비 · 영구 강화와 별도");
   add(out,u8"히어로 쓰러짐",u8"장비 블록 효과 중단 · 동료·포는 계속 전투");
  }else{
   add(out,u8"레이드 적용",u8"착용 장비가 히어로 최종 능력에 기여");
   add(out,u8"블록 배치",u8"사용하지 않음 · 칸 크기·합성 공격 제외");
   add(out,u8"주의",u8"장비 자체가 독립적으로 공격하지 않음");
  }
  const bool worn=EquipDetailStats::equipped(it);add(out,u8"현재 상태",worn?u8"현재 히어로 착용 중":u8"미착용 · 장착하면 능력에 반영");
  return out;
 }
 if(k==DetailCrew){
  const int c=it->detail,star=MergeTrees::Star(c);const auto* p=AllyBalance::Get(c);
  if(mode!=2){const auto bps=MergeRouletteDetailCrewPercentBps(c,it->lv);if(bps>=0){char coefficient[80];snprintf(coefficient,sizeof(coefficient),"%.2f%%",bps/100.);add(out,u8"\uc5f0\uacb0 \ubb34\uae30 \uacf5\uaca9\ub825",coefficient,0xF1CE75);if(page&&it->lv<GetCrewMaxLevelFor(it)){snprintf(coefficient,sizeof(coefficient),"%.2f%% > %.2f%%",bps/100.,MergeRouletteDetailCrewPercentBps(c,it->lv+1)/100.);add(out,u8"\ub2e4\uc74c \ub808\ubca8 \ubc30\uc728",coefficient,0x82D6B4);}}}
  if(page){
   add(out,u8"고유 등급 / 영구 강화",number(star)+u8"성 / Lv."+number(it->lv));
   if(it->lv<GetCrewMaxLevelFor(it)){
    add(out,u8"다음 강화 기본 피해",number(crewHit(c,it->lv,mode))+" > "+number(crewHit(c,it->lv+1,mode)),0x82D6B4);
    add(out,u8"필요 카드 / 보유",number(GetCrewUpgradeCost(it,0))+" / "+number(it->count));
    add(out,u8"필요 골드 / 보유",number(GetCrewUpgradeCost(it,1))+" / "+number(robin.gold));
   }else add(out,u8"강화",u8"최고 레벨 달성");
   add(out,u8"성장 구분",u8"영구 강화는 유지 · 전투 중 합성은 해당 전투만 적용");return out;
  }
  add(out,mode==2?u8"1회 기본 공격 피해":u8"턴 기본 공격 피해",number(crewHit(c,it->lv,mode)),0xF1CE75);
  add(out,u8"피해 기준",u8"대장 무기·동료 강화 · 표식·고무·적 방어 제외");
  if(mode==2){
   const int ms=p?p->attackMs:3500;char time[48];snprintf(time,sizeof(time),u8"%.1f초",ms/1000.f);
   add(out,u8"공격 주기",time);add(out,u8"기본 DPS",number(crewHit(c,it->lv,mode)*1000/Max(100,ms)));
   add(out,u8"공격 대상",u8"성 근처 졸병 우선 · 없으면 보스");
   add(out,u8"턴 특성",u8"현재 레이드에는 별도 적용되지 않음",0xA3ADB6);
  }else{
   add(out,traitName(c),traitText(c));
   add(out,u8"공격 순서",u8"오른쪽 열부터 · 같은 열은 위에서 아래");
   add(out,u8"합성",u8"같은 역할·단계 2개 → 다음 단계 동료");
   add(out,u8"공격 범위",mode==0?(BattleStrategy::areaCrew(c)?u8"주 대상 + 다른 적 55% 피해":u8"맨 앞의 적 한 마리"):u8"상대 진영 대상 · 공성전 생존 규칙 적용");
  }
  return out;
 }
 if(k==DetailHero){
  if(page){
   add(out,u8"성 시설 · 공격",pct(CastleTeamBonus(0)));add(out,u8"성 시설 · 체력",pct(CastleTeamBonus(1)));add(out,u8"성 시설 · 방어",pct(CastleTeamBonus(2)));
   add(out,u8"능력 출처",u8"착용 장비와 성 효과가 최종 능력에 반영");
   add(out,u8"성장 방법",u8"장비 교체·합성 / 성 시설 강화");return out;
  }
  add(out,u8"최종 공격력",number(hero->ps[PS_DMG]),0xF1CE75);
  add(out,u8"일반 최대 체력",number(hero->ps[PS_HP]));
  if(mode==2){
   ITEM weapon=hero->equip[EQUIP_WEAPON];
   const long long raidWeapon=Max(20LL,Min(GetEquipPower(&weapon,weapon.lv),100000000LL));
   add(out,u8"1회 기본 공격 피해",number(raidWeapon*BossRaidRules::HeroDamagePct/100));
   add(out,u8"레이드 공격 기준",u8"착용 무기 능력 × 300% · 기본 DPS "+number((long long)(raidWeapon*BossRaidRules::HeroDamagePct/100/BossRaidRules::HeroEvery)));
   add(out,u8"공격 주기",u8"1.2초 · 근처 졸병 우선 / 없으면 보스");
   add(out,u8"쓰러짐",u8"전투 계속 · 졸병이 성으로 이동");
  }else if(mode==1){
   add(out,u8"PVP 체력·기본 방어",u8"양측 시작 화력으로 입장 시 산정",0xF1CE75);
   add(out,u8"피해 순서",u8"히어로 체력 → 성 체력 · 성 파괴 시 패배");
   add(out,u8"쓰러짐",u8"장비 블록 중단 · 동료·포는 계속 공격");
   add(out,u8"대전 구분",u8"실제 유저 공성전과 AI 연습 별도",0xA3ADB6);
  }else{
   add(out,u8"방어막 최대치",number(MergeRouletteHeroShield(hero)));
   add(out,u8"착용 장비 방어막 회복",number(MergeRouletteHeroShieldRecovery(hero))+u8" / 턴");
   add(out,u8"공격 블록",u8"공격력 × 100% × 단계 배율");
   add(out,u8"일반 전투 패배",u8"전투 체력이 0이 되면 패배");
  }
  return out;
 }
 const int c=Max(0,Min(18,who)),lv=CastleMenuModel::TurretLevel(robin.castleProgress,c);const auto& cannon=CastleTurrets::Of(c);
 if(page){
  add(out,u8"포탑 강화",u8"Lv."+number(lv)+" / 5");
  if(lv<5){add(out,u8"다음 포탑 배율",number(CastleTurrets::Percent(c,lv))+"% > "+number(CastleTurrets::Percent(c,lv+1))+"%",0x82D6B4);add(out,u8"포탑 강화 비용",number(CastleMenuModel::UpgradeCost(c,lv,false))+u8" 골드");}
  if(c+1<CastleMenuModel::VisualCount){
   add(out,u8"다음 성 해금",u8"현재 시설·포탑 Lv.5 · 파손 수리 완료");
   const int seconds=CastleMenuModel::ExpansionSeconds(c+1);
   add(out,u8"증축 시간",seconds>=3600?number(seconds/3600)+u8"시간 "+number(seconds/60%60)+u8"분":number(seconds/60)+u8"분");
   add(out,u8"다음 성 비용",number(CastleMenuModel::GoldPrice(c+1))+u8" 골드");
  }
  add(out,u8"시설 계승",u8"완료한 성의 방 효과를 누적 계승");
  add(out,u8"골드 생산",number(CastleIncomePerHour())+u8" / 시간 · 현재 사용 성 기준");
  add(out,u8"수령 가능 골드",number(CastleIncomeNow()));return out;
 }
 const int cells=20+4*Max(0,Min(4,ProgressionGridLevel())),cols=cells/4;
 if(mode==2){
  add(out,u8"레이드 성 체력",u8"대장 체력·성 방어로 입장 시 산정",0xF1CE75);
  add(out,u8"체력 계산",u8"대장 체력 × 10 × 성 방어 보너스");
  add(out,u8"포탑",u8"자동 포격 · 재장전 후 다시 발사",0xA3ADB6);
  add(out,u8"패배 조건",u8"성 체력 0 · 히어로가 쓰러져도 계속 전투");
  add(out,u8"보스 공격",u8"성을 직접 공격 · 졸병은 히어로 우선");
 }else{
  add(out,u8"보유 공용 전투 덱",number(cols)+u8"열 × 4행 · "+number(cells)+u8"칸");
  add(out,cannon.name,u8"포탑 기본 배율 "+number(CastleTurrets::Percent(c,lv))+"%",0xF1CE75);
  add(out,u8"포격 계산",u8"성 공격 보너스 전 화력 × 배율 × 포탑 방 효과");
  add(out,u8"포격 타격 수",number(cannon.shots)+u8"회 · 배율은 합산 피해 기준");
  if(mode==0){add(out,u8"일반 전투",u8"적 최대 3마리 · 전원 처치 후 진행");add(out,u8"전투 덱 확장",u8"상점에서 별도 확장 · 성 단계와 무관");}
  else {add(out,u8"PVP 성 체력",u8"시작 화력과 성 방어 보너스로 산정");add(out,u8"배치판 기준",u8"상대 성에 진입해도 내 성의 판 사용");}
 }
 add(out,u8"현재 사용 성 시설 합계",u8"공격 "+pct(CastleTeamBonus(0))+u8" / 체력 "+pct(CastleTeamBonus(1))+u8" / 방어 "+pct(CastleTeamBonus(2)));
 return out;
}
static void text(const std::string& str,int x,int y,int w,int h,int color=0xE6E1D2,float zoom=.72f){SetFontColor(color);FittedTextStrSolid(str.c_str(),x,y,w,h,zoom,LEFT,false);}
}

#include "UnitUpgradeView.inc"
#include "CompanionDetailStage.inc"
void GameDetailDraw(int k,ITEM* it,int who){
 using namespace DetailSheet;
 if((k==DetailCrew||k==DetailGear)&&!it)return;
 const long long key=it?(it->id?it->id:((long long)it->type*100000+it->detail)):who;
 if(kind!=k||identity!=key){kind=k;identity=key;page=mode=0;scroll=0;finger=-1;CompanionDetail::upgradeOpen=false;UnitUpgrade::reset();}
 subject=who;
 if(k==DetailCrew){CompanionDetail::draw(it);return;}
 const auto r=RetroUi::Dialog(DX,DY);const float s=DX/640.f;
 const auto px=[&](float v){return (int)(v*s);};
 const int x=r.x+px(20),w=r.w-px(40),y=r.top;
 DrawUiPopupFrame(r.x,r.top,r.w,r.h);
 static const char* titles[]={u8"성 상세",u8"히어로 상세",u8"동료 상세",u8"장비 상세"};
 text(titles[k],x+px(60),y-px(14),w-px(120),px(26),0xF2CE79,.95f*s);
 const auto close=RetroUi::Close(r,DX);DrawUiPopupClose(close.x,close.top,close.w);SetRectPoint(close.x,close.top,close.w,close.h,overlay>=0?Close:TOUCH_FUNC_CLOSEALERT);
 const int banner=y-px(68);
 DrawMenuRoomBackdrop(x,banner,w,px(102),robin.castle,k==DetailCrew?1:k==DetailGear?0:2);
 SetAlpha(23);MemRect(x+px(148),banner,w-px(148),px(102),0x121C27);SetAlpha(32);
 std::string name,meta,sub;
 if(k==DetailCrew||k==DetailGear){
  DrawItemCard(it->type,it->detail,it->grade,it->lv,it->count,false,x+px(12),banner-px(4),false,.28f*s,false,0,0,0,0,true,k==DetailGear?it->cooldown:-1);
  if(k==DetailCrew){name=TEXTPTR(TEXT_MONSTERNAME_START+crewData[it->detail*CREWDATASIZE+CREWDATA_TYPE]);meta=std::string(MergeTrees::RoleName[MergeTrees::Role(it->detail)])+u8" · "+traitName(it->detail);}
  else {name=TEXTPTR(TEXT_ITEMNAME_START+GetItemName(it->type,it->detail,it->grade));meta=EquipDetailStats::equipped(it)?u8"현재 히어로 착용 중":u8"보유 장비 · 미착용";}
  sub=number(GetItemStar(it->type,it->detail,it->grade))+u8"성 · 강화 +"+number(it->cooldown);
 }else if(k==DetailHero){
  DrawPlayer(&ao[PLAYER],0,x+px(62),banner-px(94),RIGHT,1.1f*s,false,false,true);
  name=HeroDisplayName(curHero);meta=u8"장비 확인 · 전투 대장은 검사";sub=u8"전투력 "+number(GetCombatPower(&ao[PLAYER]));
 }else{
  MergeRouletteOriginalPreview(who,x+px(4),banner-px(4),px(136),px(94));
  name=PortraitCastleArt::Names[Max(0,Min(18,who))];meta=u8"성 성장 "+number(who+1)+" / 19";sub=who==robin.castle?u8"현재 사용 성":u8"성장 단계 미리보기";
 }
 text(name,x+px(160),banner-px(12),w-px(172),px(30),0xFFF0CA,.85f*s);
 text(meta,x+px(160),banner-px(49),w-px(172),px(22),0x91B5B8,.65f*s);
 text(sub,x+px(160),banner-px(75),w-px(172),px(20),0xF2CE79,.65f*s);
 const int tabTop=y-px(160),tw=(w-px(8))/2;
 for(int n=0;n<2;++n){const int tx=x+n*(tw+px(8));DrawUiTabButton(tx,tabTop,tw,px(32),n?u8"성장 · 옵션":u8"전투 정보",Page+n,page==n);}
 const int modesTop=tabTop-px(40),mw=(w-px(16))/3;static const char* modes[]={u8"일반",u8"PVP",u8"보스레이드"};
 for(int n=0;n<3;++n){const int tx=x+n*(mw+px(8));DrawUiTabButton(tx,modesTop,mw,px(34),modes[n],Mode+n,mode==n);}
 left=x;top=modesTop-px(44);width=w;height=top-(r.top-r.h+px(78));visible=true;
 const auto list=rows(k,it,who);const int rowH=px(52);limit=Max(0.f,(float)list.size()*rowH-height);scroll=Max(0.f,Min(limit,scroll));
 DrawUiRetroSurface(left,top,width,height,false,true);SetSectionClip(left+px(2),top-px(2),width-px(4),height-px(4),false);
 for(int n=0;n<(int)list.size();++n){const int ry=top-n*rowH+(int)scroll;if(ry>top+rowH||ry-rowH<top-height)continue;
  if(ry>top||ry-rowH<top-height)continue;
  text(list[n].label,left+px(12),ry-px(6),width-px(30),px(17),0x91A8B5,.58f*s);
  text(list[n].value,left+px(12),ry-px(25),width-px(30),px(23),list[n].color,.70f*s);
  MemRect(left+px(12),ry-rowH+px(2),width-px(30),px(1),0x293947);
 }
 UnSectionClip(false);
 if(limit>0){const int thumb=Max(px(20),(int)(height*(float)height/(list.size()*rowH)));MemRect(left+width-px(5),top-(int)(scroll/limit*(height-thumb)),px(2),thumb,0xD6B66D);}
 const int footer=r.top-r.h+px(62),buttonH=px(48);
 if(k==DetailCrew){
  const bool maximum=it->lv>=GetCrewMaxLevelFor(it);sCrewEquipBtnW=sCrewEquipBtnH=0;
  DrawUiButton(x,footer,w,buttonH,maximum?u8"최고 레벨":u8"동료 강화",TOUCH_FUNC_CREW_LEVELUP,false,!maximum&&CanCrewLevelUp(it));
 }else if(k==DetailGear){
  const int idx=EquipDetailStats::index(it),bw=(w-px(12))/2;const bool worn=EquipDetailStats::equipped(it);
  sEquipBtnX=x;sEquipBtnY=footer;sEquipBtnW=bw;sEquipBtnH=buttonH;
  DrawUiButton(x,footer,bw,buttonH,worn?u8"장착 중":u8"장착하기",TOUCH_FUNC_EQUIP_INVENTORY+Max(0,idx),true,!worn&&idx>=0);
  DrawUiButton(x+bw+px(12),footer,bw,buttonH,it->locked?u8"잠금 해제":u8"잠금",TOUCH_FUNC_ITEM_LOCK,it->locked);
 }else DrawUiButton(x,footer,w,buttonH,u8"확인",Close,true,true);
}
void GameDetailEntry(int k,int who,int x,int top,int w,int h){
 using namespace DetailSheet;
 // The entry command carries the castle stage; hero always means selected hero.
 const int cmd=Open+(k==DetailHero?32:Max(0,Min(18,who)));
 UiAction::Button button;button.surface=UiAction::Secondary;button.text=u8"상세 정보";button.command=cmd;
 DrawUiActionButton(x,top,w,h,button);
}
void GameDetailOverlayDraw(){
 using namespace DetailSheet;if(overlay<0)return;
 if(popUpCnt!=parentCount){overlay=-1;visible=false;return;}
 const bool locked=gTouchRectLocked;gTouchRectLocked=false;UnSectionClip(false);ResetRectPoint();ScreenDarken(SCREENDARKEN);
 GameDetailDraw(overlay,nullptr,overlaySubject);gTouchRectLocked=locked;
}
void GameDetailBeginFrame(){DetailSheet::visible=false;}
bool GameDetailOverlayOpen(){return DetailSheet::overlay>=0;}
bool GameDetailCommand(int cmd){
 using namespace DetailSheet;
 if(kind==DetailCrew&&curMenu==MENU_CREW&&menuDepth==1&&menuItem>=0&&menuItem<GetMaxInven()&&robin.inven[menuItem].type==ITEM_CREW){
  auto* item=&robin.inven[menuItem];
  if(cmd==CompanionDetail::UpgradeOpen){CompanionDetail::upgradeOpen=true;UnitUpgrade::reset();return true;}
  if(CompanionDetail::upgradeOpen&&cmd==CompanionDetail::UpgradeBack){CompanionDetail::upgradeOpen=false;UnitUpgrade::reset();return true;}
  if(CompanionDetail::upgradeOpen&&cmd==TOUCH_FUNC_CREW_LEVELUP){
   const auto before=CompanionDetail::upgradeView(item);systemKey=AVK_CREW_LEVELUP;PlayKey(PLAYER);systemKey=0;
   if(item->lv==before.level+1)UnitUpgrade::finish(before,CompanionDetail::upgradeView(item));return true;
  }
 }
 if(cmd>=Open&&cmd<=Open+32){overlay=cmd==Open+32?DetailHero:DetailCastle;overlaySubject=cmd==Open+32?curHero:cmd-Open;parentCount=popUpCnt;identity=-1;return true;}
 if(cmd>=Mode&&cmd<Mode+3){mode=cmd-Mode;scroll=0;finger=-1;return true;}
 if(cmd>=Page&&cmd<Page+2){page=cmd-Page;scroll=0;finger=-1;return true;}
 if(cmd==Close){overlay=-1;visible=false;finger=-1;PlayMusic(M_CLOSEWINDOW);return true;}
 if(overlay>=0){if(cmd==TOUCH_FUNC_POPUP_CLOSE||cmd==TOUCH_FUNC_CLOSEALERT){overlay=-1;visible=false;PlayMusic(M_CLOSEWINDOW);}return true;}
 return false;
}
bool GameDetailTouch(int phase,int id,float x,float y){
 using namespace DetailSheet;
 const bool primary=menuDepth==1&&(curMenu==MENU_CREW||curMenu==MENU_COLLECTIONS);
 if(!visible||IsTutorialPlaying()||(overlay<0&&!primary)){finger=-1;return false;}
 if(phase==0){if(x<left||x>left+width||y>top||y<top-height)return false;if(finger<0){finger=id;lastY=y;}return true;}
 if(id!=finger)return false;
 if(phase==1){scroll=Max(0.f,Min(limit,scroll+y-lastY));lastY=y;}
 if(phase==2||phase==3)finger=-1;
 return true;
}
static void DetailReviewTrace(const char* text){const char* path=getenv("CS_CASTLE_REVIEW_PATH");if(!path)return;FILE* file=fopen((std::string(path)+"phases.log").c_str(),"a");if(file){fprintf(file,"%s\n",text);fclose(file);}}
void GameDetailReviewDraw(int view){
 using namespace DetailSheet;
 if(getenv("CS_DECK_LINK_DETAILS")){
  static int prepared=-1;static ITEM fixture;
  const int types[]={ITEM_SWORD,ITEM_ARMOR,ITEM_GREAVES,ITEM_HELM,ITEM_GUNTLET,ITEM_KILT};
  if(prepared!=view){MakeItem(&fixture,types[view%6],1,GRADE_NORMAL,0,0);fixture.id=919000+view;fixture.count=1;fixture.cooldown=0;kind=-1;prepared=view;}
  const bool locked=gTouchRectLocked;gTouchRectLocked=false;ResetRectPoint();UnSectionClip(false);ScreenDarken(SCREENDARKEN);menuDepth=1;curMenu=MENU_COLLECTIONS;
  GameDetailDraw(DetailGear,&fixture);gTouchRectLocked=locked;return;
 }
 static int last=-1;const int k=view/6,m=(view%6)/2,p=view%2;
 ITEM* item=k==DetailCrew?&robin.inven[100]:k==DetailGear?&robin.inven[20]:nullptr;
 const bool locked=gTouchRectLocked;gTouchRectLocked=false;ResetRectPoint();UnSectionClip(false);
 if(last!=view&&(view==0||view==6)){
  GameDetailEntry(k,k==DetailCastle?robin.castle:curHero,20,DY-20,140,40);
  ExecTouchFunc(90,DY-40);
  const bool opened=overlay==k;GameDetailOverlayDraw();GameDetailCommand(Close);
  DetailReviewTrace(opened&&overlay<0?"PASS detail entry opens and closes native overlay":"FAIL detail entry");
  ResetRectPoint();
 }
 ScreenDarken(SCREENDARKEN);menuDepth=1;curMenu=k==DetailCrew?MENU_CREW:MENU_COLLECTIONS;
 if(k==DetailCrew&&last!=view){
  static const int samples[3][2]={{15,3},{25,4},{54,63}};
  menuItem=100;item->detail=samples[m][p];item->lv=1;
  if(m==2)item->lv=GetCrewMaxLevel();
  item->count=m==1?GetCrewUpgradeCost(item,0):0;robin.gold=100000000;
 }
 ITEM renderedBefore={};if(item)renderedBefore=*item;
 const auto* motionBefore=skillMotion;const auto* startBefore=skillStartFrame;const auto* endBefore=skillClosingFrame;
 GameDetailDraw(k,item,k==DetailCastle?robin.castle:curHero);
 if(last!=view){
  if(k==DetailCrew){
   last=view;bool tabs=false;for(int n=0;n<touchIndex;++n)tabs=tabs||(touchRect[n][4]>=Mode&&touchRect[n][4]<Page+2);
   DetailReviewTrace(!tabs&&!visible?"PASS companion single screen has no tab or scroll interception":"FAIL companion tabs");
   DetailReviewTrace(!memcmp(&renderedBefore,item,sizeof(ITEM))&&motionBefore==skillMotion&&startBefore==skillStartFrame&&endBefore==skillClosingFrame?"PASS companion animation preserves inventory and combat scripts":"FAIL companion preview mutation");
   const int star=MergeTrees::Star(item->detail),skill=crewData[item->detail*CREWDATASIZE+CREWDATA_SKILL1+(star<=2?0:star<=4?1:2)];
   if(SkillKind(skill)==HEROSKILL||SkillKind(skill)==SUMMONHERO)DetailReviewTrace(CompanionDetail::previewActor==SkillSummonHeroType(skill)?"PASS menu preview uses the real called hero":"FAIL wrong menu called hero");
   const int oldLevel=item->lv,need=GetCrewUpgradeCost(item,0),gold=GetCrewUpgradeCost(item,1);const auto oldGold=robin.gold;const int oldCount=item->count;
   const bool can=CanCrewLevelUp(item);systemKey=AVK_CREW_LEVELUP;PlayKey(PLAYER);systemKey=0;
   DetailReviewTrace(can?(item->lv==oldLevel+1&&item->count==oldCount-need&&robin.gold==oldGold-gold?"PASS companion upgrade consumes exact cards and gold":"FAIL companion upgrade cost"):(item->lv==oldLevel&&item->count==oldCount&&robin.gold==oldGold?"PASS companion insufficient or maximum upgrade is blocked":"FAIL companion upgrade guard"));
   gTouchRectLocked=locked;return;
  }
  last=view;ITEM before={};if(item)before=*item;
  const auto tap=[&](int command){for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==command){ExecTouchFunc(touchRect[n][0]+touchRect[n][2]/2,touchRect[n][1]-touchRect[n][3]/2);return true;}return false;};
  const bool switched=tap(Mode+m)&&tap(Page+p)&&mode==m&&page==p;
  DetailReviewTrace(switched?"PASS detail mode and page use native touch commands":"FAIL detail mode/page input");
  const auto r=RetroUi::Dialog(DX,DY);bool inside=true;
  for(int n=0;n<touchIndex;++n)inside=inside&&touchRect[n][0]>=r.x&&touchRect[n][0]+touchRect[n][2]<=r.x+r.w&&touchRect[n][1]<=r.top&&touchRect[n][1]-touchRect[n][3]>=r.top-r.h;
  DetailReviewTrace(inside?"PASS detail actions stay inside shared dialog":"FAIL detail bounds");
  DetailReviewTrace(!item||!memcmp(&before,item,sizeof(ITEM))?"PASS detail mode selection preserves inventory":"FAIL detail changed inventory");
 }
 gTouchRectLocked=locked;
}
bool GameDetailEquipmentScrollReview(){
 using namespace DetailSheet;
 GameDetailCommand(Page+1);GameDetailDraw(DetailGear,&robin.inven[menuItem]);
 if(limit<=0)return false;
 const float before=scroll;
 GameDetailTouch(0,997,left+width/2,top-height/2);
 GameDetailTouch(1,997,left+width/2,top-height/2+80);
 GameDetailTouch(2,997,left+width/2,top-height/2+80);
 return scroll>before&&scroll<=limit;
}
