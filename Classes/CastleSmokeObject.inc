// Independent world emitters: monotonic clock, no battle speed or reward state.
namespace CastleSmokeObject {
float clock(){static const auto born=std::chrono::steady_clock::now();return std::chrono::duration<float>(std::chrono::steady_clock::now()-born).count();}
void emit(float x,float y,float scale,int seed,bool damage=false,float strength=1.f,bool mirror=false){
 static std::vector<cocos2d::DrawNode*> nodes;static unsigned frame=~0u;static size_t index=0;
 const unsigned now=cocos2d::Director::getInstance()->getTotalFrames();if(now!=frame){frame=now;index=0;}
 if(index==nodes.size()){auto* node=cocos2d::DrawNode::create();node->retain();nodes.push_back(node);}
 auto* node=nodes[index++];node->clear();
 const float time=clock(),direction=mirror?-1.f:1.f,pixel=std::max(1.f,2*scale);
 const auto puff=[&](float cx,float cy,float radius,int rgb,float alpha){
  const float r=std::max(pixel,std::floor(radius/pixel)*pixel);
  cx=std::floor(cx/pixel)*pixel;cy=std::floor(cy/pixel)*pixel;
  cocos2d::Vec2 points[12]={{cx-r,cy-r*.35f},{cx-r*.65f,cy-r*.35f},{cx-r*.65f,cy-r*.65f},{cx+r*.65f,cy-r*.65f},{cx+r*.65f,cy-r*.35f},{cx+r,cy-r*.35f},{cx+r,cy+r*.35f},{cx+r*.65f,cy+r*.35f},{cx+r*.65f,cy+r*.65f},{cx-r*.65f,cy+r*.65f},{cx-r*.65f,cy+r*.35f},{cx-r,cy+r*.35f}};
  node->drawSolidPoly(points,12,{((rgb>>16)&255)/255.f,((rgb>>8)&255)/255.f,(rgb&255)/255.f,alpha});
 };
 for(int i=0;i<10;++i){
  const float t=std::fmod(time*(damage?.20f:.24f)+i/10.f+seed*.137f,1.f);
  const float radius=(5+18*t)*scale,wind=direction*(t*(damage?34:88)+std::sin(t*6+seed)*5*t)*scale;
  const float rise=(damage?92:72)*t*scale,alpha=strength*(damage?.65f:.58f)*std::min(1.f,t*12)*std::pow(1-t,1.1f);
  puff(x+wind,y+rise,radius,damage?0x4F5059:0x9C9095,alpha);
  puff(x+wind-radius*.22f,y+rise+radius*.28f,radius*.70f,damage?0x85828A:0xD0BCC1,alpha*.78f);
 }
 node->visit(cocos2d::Director::getInstance()->getRenderer(),cocos2d::Mat4::IDENTITY,0);
}
}
