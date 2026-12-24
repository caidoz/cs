// Stat gains use the existing HUD artwork and small ordinary outlined numbers.
void drawCombatStatAmount(int glyph,long long amount,float center,float top,float scale){
 const std::string text="+"+std::to_string(std::max(0LL,amount));
 const int iconSize=std::max(1,(int)(24*scale)),gap=std::max(1,(int)(5*scale));
 const int height=std::max(1,(int)(26*scale));
 const int width=std::max((int)(32*scale),(int)std::ceil(StringWidth(text.c_str(),UiTextSizeZoom(PixelTextStyle::Small)*scale))+(int)(6*scale));
 const int total=iconSize+gap+width;
 const int left=(int)std::max(8*scale,std::min(DX-total-8*scale,center-total*.5f));
 const int y=(int)top,stroke=std::max(1,(int)(2*scale));
 const Box symbol={left,y-(height-iconSize)/2,iconSize,iconSize};
 if(glyph<0)portraitDemonHeartIcon(symbol);else portraitGlyph(glyph,symbol);
 const int oldFont=fontColor;
 for(int dx=-1;dx<=1;++dx)for(int dy=-1;dy<=1;++dy)if(dx||dy)
  DrawUiOutlinedText(text.c_str(),left+iconSize+gap+dx*stroke,y+dy*stroke,width,height,22,PixelTextStyle::Dark);
 DrawUiOutlinedText(text.c_str(),left+iconSize+gap,y,width,height,22,0xFFFFFF);
 SetFontColor(oldFont);
}
// Delivered combat results become local sprite effects, never a scrolling panel.
void drawCombatLog(const Layout& l){
 if(siegeActive||defenseOn()||RewardPopup::open()||entering())return;
 const float s=l.scale;
 const int keepAlpha=m_lgrpAlpha;
 int lanes[2]={};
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
  const float top=std::min(DY-112*s,cuteCameraY+(bodyY+100*s-cuteCameraY)*cuteCameraZoom());
  const float y=top-lane*29*s+e.age*12*s;
  SetAlpha((int)(32*CombatText::popupAlpha(e.age)));
  drawCombatStatAmount(glyph,e.amount,bodyX,y,s);
 }
 SetAlpha(keepAlpha);
}
