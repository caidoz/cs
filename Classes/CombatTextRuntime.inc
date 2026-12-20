// One measured glyph atlas for stat labels, their values and turn callouts.
const CombatTextArt::Glyph* combatTextGlyph(char c){
 for(const auto& g:CombatTextArt::Glyphs)if(g.value==c)return &g;
 return nullptr;
}
float combatTextWidth(const std::string& text,float zoom){
 float width=0;
 for(char c:text){if(c==' ')width+=CombatTextArt::Space;else if(const auto* g=combatTextGlyph(c))width+=g->advance;}
 return (width+6)*zoom;
}
void drawCombatText(const std::string& text,float center,float top,float zoom,int color){
 if(!sprite[COMBAT_TEXT_NATIVE_IMG])LoadImg(COMBAT_TEXT_NATIVE_IMG);
 if(!sprite[COMBAT_TEXT_NATIVE_IMG])return;
 float x=center-combatTextWidth(text,zoom)*.5f;
 for(char c:text){
  if(c==' '){x+=CombatTextArt::Space*zoom;continue;}
  if(const auto* g=combatTextGlyph(c)){
   DrawImage(g->w,CombatTextArt::Height,g->x,color*CombatTextArt::ColorStride,(int)std::round(x),(int)std::round(top),false,0,0,0,m_lgrpAlpha,zoom,sprite[COMBAT_TEXT_NATIVE_IMG],COMBAT_TEXT_NATIVE_IMG);
   x+=g->advance*zoom;
  }
 }
}
void drawTurnCallout(const Layout& l,bool enemy,float age){
 if(age>=CombatText::Duration||age<0)return;
 const int keep=m_lgrpAlpha;
 const float x=DX*.5f+CombatText::slide(age)*DX;
 const float y=std::min(DY-132*l.scale,l.ground+224*l.scale);
 SetAlpha((int)(32*CombatText::alpha(age)));
 drawCombatText(enemy?"ENEMY TURN":"PLAYER TURN",x,y,1.15f*l.scale,enemy?0:1);
 SetAlpha(keep);
}
