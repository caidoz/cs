// Stat gains and ailments share one readable native icon size.
void drawCombatStatAmount(int glyph,long long amount,float center,float top,float scale){
 const std::string text="+"+std::to_string(std::max(0LL,amount));
 const int iconSize=std::max(1,(int)(CombatFeedbackSizing::Icon*scale)),gap=std::max(1,(int)(CombatFeedbackSizing::Gap*scale));
 const int height=std::max(1,(int)(CombatFeedbackSizing::Row*scale));
 const int width=std::max((int)(32*scale),(int)std::ceil(StringWidth(text.c_str(),UiTextSizeZoom(PixelTextStyle::Large)*scale))+(int)(6*scale));
 const int total=iconSize+gap+width;
 const int left=(int)std::max(8*scale,std::min(DX-total-8*scale,center-total*.5f));
 const int y=(int)top;
 const Box symbol={left,y-(height-iconSize)/2,iconSize,iconSize};
 if(glyph<0)portraitDemonHeartIcon(symbol);else portraitGlyph(glyph,symbol);
 const int oldFont=fontColor;
 DrawUiOutlinedText(text.c_str(),left+iconSize+gap,y,width,height,CombatFeedbackSizing::Amount,0xFFFFFF);
 SetFontColor(oldFont);
}
// Delivered combat results become local sprite effects, never a scrolling panel.
void drawCombatLog(const Layout& l){
 if(siegeActive||defenseOn()||RewardPopup::open()||entering())return;
 const float s=l.scale;
 const int keepAlpha=m_lgrpAlpha;
 int lanes[2]={},counts[2]={};
 for(const auto& e:combatLog.entries)if(e.age<CombatText::PopupLife&&(e.kind==CombatLog::Healing||e.kind==CombatLog::ShieldRestored||e.kind==CombatLog::StrengthUp||e.kind==CombatLog::EnergyUp))++counts[e.target==1||e.target>=100?1:0];
 for(auto it=combatLog.entries.rbegin();it!=combatLog.entries.rend();++it){
  const auto& e=*it;
  if(e.age>=CombatText::PopupLife)continue;
  const bool enemy=e.target==1||e.target>=100;
  int glyph=1;
  switch(e.kind){
   case CombatLog::Healing:glyph=e.target==3?9:5;break;
   case CombatLog::ShieldRestored:glyph=4;break;
   case CombatLog::StrengthUp:glyph=1;break;
   case CombatLog::EnergyUp:glyph=3;break;
   // Damage, absorbed hits and ailments already have target-local effects.
   // Arrival/defeat play their native entrance and death sequences.
   default:continue;
  }
  const int lane=lanes[enemy?1:0]++;
  if(lane>=3)continue;
  const float body=enemy?(enemyBodyKnown?enemyBodyX:DX*.85f):(allyBodyKnown?allyBodyX:DX*.66f);
  const float bodyX=cuteCameraX+(body-cuteCameraX)*cuteCameraZoom();
  const float bodyY=enemy?(enemyBodyKnown?enemyBodyY:l.ground+40*s):(allyBodyKnown?allyBodyY:l.ground+40*s);
  const auto header=combatProgressHeaderBox(l);
  const float ceiling=header.y-header.h-8*s;
  // Start just above the native hero head; additional gains stack upward.
  const float top=std::min(ceiling,cuteCameraY+(bodyY+(enemy?220:110)*s-cuteCameraY)*cuteCameraZoom());
  const bool compact=DY<1000*s;
  const int columns=std::min(3,counts[enemy?1:0]);
  const float halfSpan=(columns-1)*88*s;
  const float groupX=std::max(halfSpan+90*s,std::min(DX-halfSpan-90*s,bodyX));
  const float x=compact?groupX+(lane-(columns-1)*.5f)*176*s:bodyX;
  const float y=std::min(ceiling,top+(compact?0:(enemy?-1:1)*lane*CombatFeedbackSizing::Pitch*s)+e.age*12*s);
  SetAlpha((int)(32*CombatText::popupAlpha(e.age)));
  drawCombatStatAmount(glyph,e.amount,x,y,s);
 }
 SetAlpha(keepAlpha);
}
