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
Box combatProgressHeaderBox(const Layout& l){const float s=l.scale;return {DX/2-(int)(260*s),DY-AdaptiveUi::portraitTopInset(DX,DY)-(AdaptiveUi::enabled()?l.exit.h+(int)(24*s):(int)(8*s)),(int)(520*s),(int)(88*s)};}
float combatAlertCenterY(const Layout& l){
 const auto header=combatProgressHeaderBox(l);const float rail=portraitRailGround>0?portraitRailGround-portraitCameraY:l.ground-portraitCameraY;
 return rail+((header.y-header.h)-rail)*(2.f/3.f);
}
int combatAlertFitHeight(const Layout& l,int height){const auto header=combatProgressHeaderBox(l);return std::min(height,std::max(1,(int)std::floor(2*(header.y-header.h-8*l.scale-combatAlertCenterY(l)))));}
int combatBossBannerWidth(const Layout& l){const float rail=portraitRailGround>0?portraitRailGround-portraitCameraY:l.ground-portraitCameraY;const float height=2*std::max(32*l.scale,combatAlertCenterY(l)-rail-100*l.scale);return (int)std::min(std::min(DX-48*l.scale,464*l.scale),3*height);}
int combatAlertTop(const Layout& l,int height){const auto header=combatProgressHeaderBox(l);return (int)std::round(std::min(combatAlertCenterY(l)+height*.5f,header.y-header.h-8*l.scale));}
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
 const int baseW=(int)std::round(originalW*.70f),baseH=(int)std::round(baseW*sourceH/(float)sourceW);
 const int h=combatAlertFitHeight(l,baseH),w=h==baseH?baseW:(int)std::round(h*sourceW/(float)sourceH);
 const int x=(int)(DX*.5f+(enemy?1:-1)*CombatText::slide(age)*DX-w*.5f);
 const int top=combatAlertTop(l,h);
 SetColor(0);grayScale=0;SetAlpha((int)(32*CombatText::alpha(age)));
 DrawMenuBackdropCrop(atlas,sourceX,sourceY,sourceW,sourceH,x,top,w,h);
 grayScale=oldGray;SetColor(oldColor);SetAlpha(keep);
}
