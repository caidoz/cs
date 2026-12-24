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
 // Approved heraldic artwork; presentation only, independent of combat effects.
 auto* atlas=cocos2d::Director::getInstance()->getTextureCache()->addImage("res/turn-heraldic-v1.png");
 if(!atlas)return;
 atlas->setAliasTexParameters();
 const int keep=m_lgrpAlpha,oldColor=baseColor,oldGray=grayScale;
 const float s=l.scale;
 const int sourceX=108,sourceY=enemy?632:128,sourceW=1320,sourceH=340;
 const int originalW=(int)std::min(DX-48*s,568*s);
 const int originalH=(int)std::round(originalW*sourceH/(float)sourceW);
 const int w=(int)std::round(originalW*.70f);
 const int h=(int)std::round(w*sourceH/(float)sourceW);
 const int x=(int)(DX*.5f+(enemy?1:-1)*CombatText::slide(age)*DX-w*.5f);
 // Keep the former lower edge above the actors; leave room below the battle HUD.
 const int formerTop=(int)std::min(DY-AdaptiveUi::portraitTopInset(DX,DY)-112*s,l.ground+242*s);
 const int originalTop=(int)std::min(DY-AdaptiveUi::portraitTopInset(DX,DY)-72*s,formerTop+originalH-104*s);
 const int top=originalTop-(originalH-h)/2;
 SetColor(0);grayScale=0;SetAlpha((int)(32*CombatText::alpha(age)));
 DrawMenuBackdropCrop(atlas,sourceX,sourceY,sourceW,sourceH,x,top,w,h);
 grayScale=oldGray;SetColor(oldColor);SetAlpha(keep);
}
