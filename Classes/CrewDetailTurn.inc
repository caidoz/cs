// Companion detail uses the same star, skill band and damage rules as the board.
static long long CrewDetailDamage(int crew,int level) {
 const int star=MergeTrees::Star(crew),band=star<=2?0:star<=4?1:2;
 const int skill=crewData[crew*CREWDATASIZE+CREWDATA_SKILL1+band];
 long long power=std::max(10LL,std::min(GetCrewPower(crew,std::max(1,level)),100000000LL));
 power=power*std::max(100,SkillDamagePct(skill))/100;
 if(band==2&&SkillKind(skill)==HEROSKILL){
  ITEM* weapon=&ao[PLAYER].equip[EQUIP_WEAPON];
  if(weapon->type==EMPTY)weapon=&robin.charData[std::max(0,std::min(2,curHero))].equip[EQUIP_WEAPON];
  power=std::max(20LL,std::min(GetEquipPower(weapon,weapon->lv),100000000LL))*std::max(400,SkillDamagePct(skill))/100;
 }
 long long value=power*MergeBoard::CrewMul(star);
 if(MergeTrees::Trait(crew)==2)value+=value*MergeBoard::StrikePct(star)/100;
 if(MergeTrees::Trait(crew)==3)value+=value*MergeBoard::VolleyPct(star)/100;
 return value;
}
void CrewDetailDraw(ITEM* it,int x,int y,float zoom,float winH){
 if(drawHandle==MD_LOBBY&&!IsTutorialPlaying()){GameDetailDraw(DetailCrew,it);return;}
 (void)x;(void)y;(void)zoom;(void)winH;
 const int c=it->detail;if(c<0||c>=MergeTrees::CrewCount)return;
 const int star=MergeTrees::Star(c),trait=MergeTrees::Trait(c),role=MergeTrees::Role(c);
 const auto r=RetroUi::Dialog(DX,DY);const float s=DX/640.f;
 const auto yy=[&](int n){return r.top-(int)(n*s);};
 const auto text=[&](const char* value,int n,int color=0xC5CED7){SetFontColor(color);FittedTextStrSolid(value,DX/2,yy(n),r.w-(int)(48*s),(int)(22*s),s,CENTER,true);};
 DrawUiPopupFrame(r.x,r.top,r.w,r.h);
 const auto close=RetroUi::Close(r,DX);DrawUiPopupClose(close.x,close.top,close.w);SetRectPoint(close.x,close.top,close.w,close.h,TOUCH_FUNC_CLOSEALERT);
 const char* name=TEXTPTR(TEXT_MONSTERNAME_START+crewData[c*CREWDATASIZE+CREWDATA_TYPE]);text(name,24);
 DrawItemCard(ITEM_CREW,c,it->grade,it->lv,it->count,false,r.x+(int)(26*s),yy(72),false,.32f*s,true,false,false,false,0);
 char line[192];std::snprintf(line,sizeof(line),u8"%s · %d성 · Lv.%d",MergeTrees::RoleName[role],star,it->lv);
 SetFontColor(0xC5CED7);FittedTextStrSolid(line,r.x+(int)(160*s),yy(90),r.w-(int)(184*s),(int)(24*s),s,LEFT,true);
 std::snprintf(line,sizeof(line),u8"턴 공격 피해 %lld",CrewDetailDamage(c,it->lv));
 FittedTextStrSolid(line,r.x+(int)(160*s),yy(132),r.w-(int)(184*s),(int)(24*s),s,LEFT,true);
 static const char* names[]={u8"표식",u8"고무",u8"강타",u8"연타",u8"빙결",u8"지속 피해"};
 std::snprintf(line,sizeof(line),u8"특성 · %s",names[trait]);text(line,204);
 switch(trait){
 case 0:std::snprintf(line,sizeof(line),u8"이후 공격 피해 +%d%%",MergeBoard::ExposePct(star));break;
 case 1:std::snprintf(line,sizeof(line),u8"다음 공격 피해 ×%d",MergeBoard::InspireMul(star));break;
 case 2:std::snprintf(line,sizeof(line),u8"자기 피해 +%d%% · 턴 수치에 포함",MergeBoard::StrikePct(star));break;
 case 3:std::snprintf(line,sizeof(line),u8"연타 합산 피해 · 턴 수치에 포함");break;
 case 4:if(star<=2)std::snprintf(line,sizeof(line),u8"적의 다음 공격 피해 절반");else std::snprintf(line,sizeof(line),u8"적 공격 %d회 건너뛰기",MergeBoard::ChillSkipTurns(star));break;
 default:std::snprintf(line,sizeof(line),u8"공격 피해의 %d%% · %d턴 지속",MergeBoard::BurnPct(star),MergeBoard::BurnTurns(star));break;
 }
 text(line,238);text(u8"턴에 배치한 동료마다 차례로 공격",274,0x8998A7);
 const bool maximum=it->lv>=GetCrewMaxLevel();
 if(maximum)std::snprintf(line,sizeof(line),u8"Lv.%d · 최고 레벨",it->lv);
 else std::snprintf(line,sizeof(line),u8"Lv.%d > Lv.%d / 피해 %lld > %lld",it->lv,it->lv+1,CrewDetailDamage(c,it->lv),CrewDetailDamage(c,it->lv+1));
 text(line,324);
 if(!maximum){std::snprintf(line,sizeof(line),u8"필요 카드 %lld / 보유 %d · 골드 %lld",(long long)GetCrewUpgradeCost(it,0),(int)it->count,(long long)GetCrewUpgradeCost(it,1));text(line,372);}
 sCrewEquipBtnW=sCrewEquipBtnH=0;
 DrawUiButton(r.x+(int)(24*s),r.top-r.h+(int)(84*s),r.w-(int)(48*s),(int)(52*s),maximum?u8"최고 레벨":u8"강화",TOUCH_FUNC_CREW_LEVELUP,false,!maximum&&CanCrewLevelUp(it));
}
