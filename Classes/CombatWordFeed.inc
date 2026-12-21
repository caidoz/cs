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
  std::string text;int color=0;
  const std::string amount=std::to_string(e.amount);
  switch(e.kind){
   case CombatLog::Healing:text="HP +"+amount;color=2;break;
   case CombatLog::ShieldRestored:text="DEF +"+amount;color=1;break;
   case CombatLog::StrengthUp:text="STR +"+amount;break;
   case CombatLog::EnergyUp:text="ENERGY +"+amount;color=3;break;
   // Damage, absorbed hits and ailments already have target-local effects.
   // Arrival/defeat play their native entrance and death sequences.
   default:continue;
  }
  const int lane=lanes[enemy?1:0]++;
  if(lane>=3)continue;
  const float zoom=.78f*s,half=combatTextWidth(text,zoom)*.5f;
  const float body=enemy?(enemyBodyKnown?enemyBodyX:DX*.85f):(allyBodyKnown?allyBodyX:DX*.66f);
  const float bodyX=cuteCameraX+(body-cuteCameraX)*cuteCameraZoom();
  const float x=std::max(half+8*s,std::min(DX-half-8*s,bodyX));
  const float bodyY=enemy?(enemyBodyKnown?enemyBodyY:l.ground+40*s):(allyBodyKnown?allyBodyY:l.ground+40*s);
  const float top=std::min(DY-112*s,cuteCameraY+(bodyY+100*s-cuteCameraY)*cuteCameraZoom());
  const float y=top-lane*29*s+e.age*12*s;
  SetAlpha((int)(32*CombatText::popupAlpha(e.age)));
  drawCombatText(text,x,y,zoom,color);
 }
 if(!siegeActive&&!defenseOn()&&!run.lost&&combatTurnText.visible())drawTurnCallout(l,combatTurnText.side==1,combatTurnText.age);
 SetAlpha(keepAlpha);
}
