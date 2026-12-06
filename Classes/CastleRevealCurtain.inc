// A single transient mesh: broad cloth pleats, seven articulated sail folds,
// stitched hems and a heavy bottom edge. No runtime bitmap or UI frame.
void drawCurtain(float time,float left,float right,float top,float bottom,float scale){
 const float height=(top-bottom)/scale;
 const auto cloth=CastleRevealCurtain::sample(time,height);
 if(cloth.alpha<=0)return;
 static cocos2d::DrawNode* mesh=nullptr;
 if(!mesh){mesh=cocos2d::DrawNode::create();mesh->retain();}
 mesh->clear();
 const float pixel=std::max(1.f,2.f*scale);
 const auto snap=[&](float x){return std::floor(x/pixel+.5f)*pixel;};
 const auto color=[&](int rgb,float alpha=1.f){return cocos2d::Color4F(((rgb>>16)&255)/255.f,((rgb>>8)&255)/255.f,(rgb&255)/255.f,alpha*cloth.alpha);};
 const auto quad=[&](float x0,float y0,float x1,float y1,float x2,float y2,float x3,float y3,int rgb,float alpha=1.f){
  const cocos2d::Vec2 points[]={{snap(x0),snap(y0)},{snap(x1),snap(y1)},{snap(x2),snap(y2)},{snap(x3),snap(y3)}};
  mesh->drawSolidPoly(points,4,color(rgb,alpha));
 };
 const float released=std::max(0.f,time-CastleRevealCurtain::Release);
 const float spread=CastleRevealCurtain::smooth(released/.98f)*12*scale;
 left-=spread;right+=spread;
 const float width=right-left;
 const float bunched=CastleRevealCurtain::smooth((released-.48f)/.50f);
 const auto edgeX=[&](int seam,float u){
  const float depth=cloth.seam[seam]/height;
  const float hanging=left+width*u+(2*u-1)*std::sin(depth*3.14159265f)*7*scale;
  const float pileWidth=width*(.80f+.25f*seam/CastleRevealCurtain::Panels);
  const float piled=(left+right)*.5f+std::cos(seam*1.3f)*8*scale+(u-.5f)*pileWidth;
  return hanging*(1-bunched)+piled*bunched;
 };
 const auto edge=[&](int seam,float u){
  float room=height;
  if(seam>0)room=std::min(room,cloth.seam[seam]-cloth.seam[seam-1]);
  if(seam<CastleRevealCurtain::Panels)room=std::min(room,cloth.seam[seam+1]-cloth.seam[seam]);
  const float wave=std::sin(u*3.14159265f)*std::sin(u*12.5663706f+seam*.8f+time*1.3f);
  const float amplitude=std::min(4.f,room*.16f)*(seam==0||seam==CastleRevealCurtain::Panels?0.f:1.f);
  const float mound=std::sin(u*3.14159265f)*(1-seam/(float)CastleRevealCurtain::Panels)*9*bunched;
  return top-(cloth.seam[seam]+wave*amplitude-mound)*scale+cloth.impact*3*scale;
 };
 // The pile casts a small contact shadow, rather than dissolving in mid-air.
 if(released>0){
  const float y=bottom-4*scale;
  quad(left+20*scale,y+4*scale,right-20*scale,y+4*scale,right+8*scale,y-4*scale,left-8*scale,y-4*scale,0x080A12,.40f);
 }
 // Heavy wood batten and suspension loops stay above the folded fabric until
 // release. Their alpha falls separately, so no empty frame remains afterward.
 const float rig=1-CastleRevealCurtain::smooth(released/.25f);
 if(rig>0){
  quad(left-8*scale,top+14*scale,right+8*scale,top+14*scale,right+8*scale,top+5*scale,left-8*scale,top+5*scale,0x483632,rig);
  quad(left-8*scale,top+14*scale,right+8*scale,top+14*scale,right+8*scale,top+11*scale,left-8*scale,top+11*scale,0x9A7550,rig);
  for(int i=0;i<7;++i){const float x=left+(i+.5f)*width/7;
   quad(x-3*scale,top+19*scale,x+3*scale,top+19*scale,x+3*scale,top-5*scale,x-3*scale,top-5*scale,0xB39462,rig);
  }
 }
 static const int tones[]={0x522535,0x713044,0x913D50,0xA14B59,0x8A394D,0x6A2C40,0x492331,0x60293B};
 const int strips=48;
 for(int row=CastleRevealCurtain::Panels-1;row>=0;--row){
  const float rowHeight=(cloth.seam[row+1]-cloth.seam[row])*scale;
  const bool folded=rowHeight<height*scale/CastleRevealCurtain::Panels*.6f;
  for(int col=0;col<strips;++col){
   const float u=col/(float)strips,v=(col+1)/(float)strips;
   const float x0=edgeX(row,u),x1=edgeX(row,v),x2=edgeX(row+1,v),x3=edgeX(row+1,u);
   const float y0=edge(row,u),y1=edge(row,v),y2=edge(row+1,v),y3=edge(row+1,u);
   quad(x0,y0,x1,y1,x2,y2,x3,y3,tones[col%8]);
   // Accordion ridges become deep doubled hems as the cloth lands in a heap.
   const float lip=std::min(rowHeight*.28f,(folded?4.f:2.f)*scale);
   quad(x0,y0,x1,y1,x1,y1-lip,x0,y0-lip,folded?0xBC6570:0xA24D5D);
   quad(x3,y3+lip,x2,y2+lip,x2,y2,x3,y3,0x3D2030);
   if(col==0||col==strips-1)
    quad(x0,y0,x1,y1,x2,y2,x3,y3,0x482431,.45f);
   // Sparse horizontal stitching and the reinforced canvas bottom edge.
   if(row==CastleRevealCurtain::Panels-1){
    const float hem=std::min(6*scale,rowHeight*.45f);
    quad(x3,y3+hem,x2,y2+hem,x2,y2,x3,y3,0xA68058);
   }else if(col%2==0&&!folded){
    const float stitch=std::min(2*scale,rowHeight*.1f);
    quad(x3,y3+5*scale,x3+4*scale,y3+5*scale,x3+4*scale,y3+5*scale-stitch,x3,y3+5*scale-stitch,0xAE666C);
   }
  }
 }
 mesh->visit(cocos2d::Director::getInstance()->getRenderer(),cocos2d::Mat4::IDENTITY,0);
}
