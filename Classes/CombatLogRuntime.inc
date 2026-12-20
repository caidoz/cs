// Plain scrolling combat text: no background panel, frame or input region.
void drawCombatLog(const Layout& l){
 if(siegeActive||defenseOn()||RewardPopup::open()||entering()||combatLog.entries.empty())return;
 const float s=l.scale,line=26*s;
 const float top=std::min(DY-128*s,l.ground+230*s);
 const int keepAlpha=m_lgrpAlpha;
 for(const auto& e:combatLog.entries){
  if(e.slot>=CombatLog::Feed::VisibleRows||e.slot<=-.8f)continue;
  const bool enemy=e.target==1||e.target>=100;
  std::string text;int color=0xE6EDF5;
  const std::string amount=UiAction::Sizing::amount(e.amount);
  switch(e.kind){
   case CombatLog::Damage:text=(enemy?u8"적에게 ":u8"아군에게 ")+amount+u8" 피해";color=enemy?0xFFE29B:0xFFABA1;break;
   case CombatLog::Absorbed:text=u8"아군 방어막이 "+amount+u8" 흡수";color=0xA5D9FF;break;
   case CombatLog::Healing:text=(enemy?u8"적 체력 ":u8"아군 체력 ")+amount+u8" 회복";color=0x9DF1BC;break;
   case CombatLog::ShieldRestored:text=u8"아군 방어막 "+amount+u8" 회복";color=0xA5D9FF;break;
   case CombatLog::Status:{
    static const char* names[]={u8"둔화",u8"실명",u8"중독",u8"기절",u8"저주",u8"관통",u8"정화"};
    if(e.detail<0||e.detail>6)continue;
    text=(enemy?u8"적: ":u8"아군: ")+std::string(names[e.detail]);color=e.detail==6?0x9DF1BC:0xD9B9FF;break;
   }
   case CombatLog::Defeated:text=u8"적을 처치했습니다";color=0xFFE29B;break;
   case CombatLog::Arrived:text=e.detail?u8"보스가 나타났습니다":u8"새로운 적이 나타났습니다";break;
  }
  if(CombatLog::Feed::numeric(e.kind)&&e.hits>1)text+=u8" ("+std::to_string(e.hits)+u8"회)";
  SetAlpha((int)(32*CombatLog::Feed::opacity(e)));
  const int y=(int)(top-(CombatLog::Feed::VisibleRows-1)*line+e.slot*line);
  mergeRect((int)(24*s),y-(int)(9*s),std::max(2,(int)(4*s)),std::max(2,(int)(4*s)),color);
  const int previousFont=fontColor;SetFontColor(color);
  FittedTextStrSolid(text.c_str(),(int)(34*s),y,(int)(420*s),(int)line,UiTextSizeZoom(PixelTextStyle::Small),LEFT,false);
  SetFontColor(previousFont);
 }
 SetAlpha(keepAlpha);
}
