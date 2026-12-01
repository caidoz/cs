// The atlas supplies painted beam material; geometry only places/animates it.
void energyAtlas(int tile,float x,float y,float w,float h,float rotation=0){
 const int img=TURRET_ENERGY_ATLAS_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 sprite[img]->getTexture()->setAliasTexParameters();const int q=(int)sprite[img]->getTexture()->getContentSizeInPixels().width/2;
 const int sy=tile==0?(int)(q*.35f):(tile/2)*q,sh=tile==0?(int)(q*.35f):q;
 turretPart(img,(tile%2)*q,sy,q,sh,{(int)(x-w/2),(int)(y+h/2),(int)w,(int)h},rotation,.5f,.5f,false,0xFFFFFF,true);
}
void drawTurretEnergyCharge(const Layout& l,TurretAttack::Point port,int castle,int age,int release,int channel){
 SolidRects batch;const int alpha=m_lgrpAlpha;const float s=l.scale;
 const auto look=TurretEnergy::look(castle);const float t=std::max(0.f,std::min(1.f,age/(float)std::max(1,release)));
 const int motes=t<.30f?6:t<.76f?12:18;
 for(int i=0;i<motes;++i){
  const float progress=std::fmod(age*(.025f+.002f*(i%3))+i*.173f+channel*.19f,1.f);
  const float angle=i*2.399963f+channel*.7f+age*.012f;
  const float distance=(14+(1-progress)*(38+25*t))*s;
  const float x=port.x+std::cos(angle)*distance,y=port.y+std::sin(angle)*distance;
  const float length=(3+9*t)*s;
  const int size=std::max(2,(int)((2+3*progress+2*t)*s));
  SetAlpha((int)(alpha*(.40f+.60f*progress)));
  cuteLine(x+std::cos(angle)*length,y+std::sin(angle)*length,x,y,(float)size,i%3?look.color:look.core);
 }
 SetAlpha(alpha);
 if(turretFire.type==TurretAttack::Laser){
  for(int ring=0;ring<2;++ring){const float d=(48+ring*34+38*t)*s;
   SetAlpha((int)(alpha*(.25f+.65f*t)));energyAtlas(1,port.x,port.y,d*(.44f+.08f*ring),d,age*(ring?-1.7f:2.1f));
  }
  for(int i=0;i<6;++i){const float a=i*1.0472f+age*.035f,r=(82-60*t)*s;
   energyAtlas(3,port.x+std::cos(a)*r,port.y+std::sin(a)*r,16*s,16*s,-age*2.f+i*30);
  }
 }
 SetAlpha(alpha);
 // Three distinct stages: gather, compress, then a bright ready core.
 const float radius=(4+(10+look.width*.14f)*t*t)*s;
 const int n=std::max(2,(int)radius);
 for(int row=-n;row<=n;row+=std::max(1,(int)(2*s))){
  const int half=std::max(1,n-std::abs(row));
  mergeRect((int)port.x-half,(int)port.y+row,2*half,std::max(1,(int)(2*s)),look.color);
 }
 const int core=std::max(2,(int)((2+9*t*t)*s));
 mergeRect((int)port.x-core/2,(int)port.y+core/2,core,core,look.core);
 if(t>.35f){
  const float r=(43-10*t)*s;
  for(int k=0;k<4;++k){const float a=k*1.5707963f+age*.025f;
   cuteLine(port.x+std::cos(a)*r,port.y+std::sin(a)*r,port.x+std::cos(a+.25f)*r,port.y+std::sin(a+.25f)*r,3*s,look.core);
  }
 }
 if(t>.76f){
  const float span=(18+8*std::sin(age*.6f))*s;
  cuteLine(port.x-span,port.y,port.x+span,port.y,3*s,look.core);
  cuteLine(port.x,port.y-span,port.x,port.y+span,3*s,look.core);
 }
 SetAlpha(alpha);
}
void drawTurretMuzzleFeedback(const Layout& l,TurretAttack::Point port,TurretAttack::Kind kind,int elapsed,int shot){
 if(elapsed<0||elapsed>=14||kind==TurretAttack::Laser||kind==TurretAttack::Magnetic)return;
 SolidRects batch;const float s=l.scale;const int alpha=m_lgrpAlpha;
 const bool rapid=kind==TurretAttack::Rapid,missile=kind==TurretAttack::Missiles;
 const float scale=rapid?.42f:missile?.68f:kind==TurretAttack::Mortar?1.25f:1.f;
 const float dir=siegeActive&&Siege::swapped?-1.f:1.f,t=elapsed/14.f;
 if(elapsed<5){
  SetAlpha(alpha*(5-elapsed)/5);
  const float reach=(11+elapsed*4)*scale*s;
  cuteLine(port.x,port.y,port.x+dir*reach,port.y,7*scale*s,0xFFF1C1);
  cuteLine(port.x+dir*reach*.5f,port.y-7*scale*s,port.x+dir*reach*.5f,port.y+7*scale*s,3*scale*s,0xFFBE69);
 }
 if(!rapid){
  SetAlpha((int)(alpha*(1-t)*.60f));
  for(int k=0;k<3;++k){const int size=std::max(2,(int)((4+7*t)*scale*s));
   const float x=port.x+dir*(7+k*8+t*12)*scale*s,y=port.y+(t*(16+k*6)+(k-1)*5)*scale*s;
   mergeRect((int)x-size/2,(int)y+size/2,size,size,k%2?0xA79F92:0x666979);
  }
 }
 SetAlpha(alpha);(void)shot;
}

// Tapered strips keep large beams directional instead of square-ended slabs.
void turretEnergyStrip(float x1,float y1,float x2,float y2,float width,int color,bool touching){
 const float dx=x2-x1,dy=y2-y1,len=std::sqrt(dx*dx+dy*dy);if(len<.5f)return;
 const float nx=-dy/len,ny=dx/len;
 const float stops[4]={0,.12f,.87f,1},weights[4]={.55f,1.f,1.f,touching?1.12f:.10f};
 for(int i=0;i<3;++i){
  const float a=stops[i],b=stops[i+1],wa=width*weights[i]*.5f,wb=width*weights[i+1]*.5f;
  const cocos2d::Vec2 points[4]={{x1+dx*a+nx*wa,y1+dy*a+ny*wa},{x1+dx*b+nx*wb,y1+dy*b+ny*wb},
   {x1+dx*b-nx*wb,y1+dy*b-ny*wb},{x1+dx*a-nx*wa,y1+dy*a-ny*wa}};
  cuteFace(points,color);
 }
}
