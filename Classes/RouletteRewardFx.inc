struct RewardImpact {Box box;int rank,age;bool merge;};
std::vector<RewardImpact> rewardImpacts;
int reelQualityAge[3]={-1,-1,-1};
void rewardImpact(const Box& box,int rank,bool merge=false){
 if(rewardImpacts.size()>=20)rewardImpacts.erase(rewardImpacts.begin());
 rewardImpacts.push_back({box,RouletteReward::rank(rank),0,merge});
}
void advanceRewardFx(){
 for(int& age:reelQualityAge)if(age>=0&&++age>=40)age=-1;
 for(auto& effect:rewardImpacts)++effect.age;
 rewardImpacts.erase(std::remove_if(rewardImpacts.begin(),rewardImpacts.end(),[](const RewardImpact& e){return e.age>=RouletteReward::duration(e.rank);}),rewardImpacts.end());
}
void rewardTitle(int rank,float x,float top,float scale){
 if(!RouletteReward::premium(rank))return;
 top=std::min(top,layout().board.y-4*scale);
 const char* text=RouletteReward::title(rank);const int w=(int)((rank==5?108:76)*scale),h=(int)(22*scale);
 x=std::max(w*.5f+4,std::min(DX-w*.5f-4,x));
 MemRect((int)x-w/2,(int)top,w,h,0x101923);
 label(text,(int)x,(int)top-(int)(2*scale),.53f*scale,gridRankColor(rank));
}
void drawReelQuality(const Layout& l){
 const int alpha=m_lgrpAlpha;
 for(int i=0;i<3;++i){
  const int age=reelQualityAge[i],rank=gridRarity(reelSymbols[i]);
  if(age<0||!RouletteReward::premium(rank))continue;
  const float t=age/40.f;const Box b=slotWindow(l.slot,i);const int grow=(int)(std::sin(t*3.14159265f)*9*l.scale);
  SetAlpha((int)(alpha*(1-t)));
  MemRectFrameThick(b.x-grow,b.y+grow,b.w+grow*2,b.h+grow*2,gridRankColor(rank),std::max(2,(int)((rank-1)*l.scale)));
  const int size=std::max(2,(int)(4*l.scale)),length=(int)((10+age*.8f)*l.scale);
  for(int corner=0;corner<4;++corner){const int x=corner%2?b.x+b.w:b.x,y=corner/2?b.y-b.h:b.y;
   const int side=corner%2?1:-1,up=corner/2?-1:1;
   mergeRect(x+side*grow-size/2,y+up*grow+size/2,size,size,0xFFF1B9);
   if(age<18)cuteLine(x+side*grow,y+up*grow,x+side*(grow+length),y+up*(grow+length),2*l.scale,gridRankColor(rank));
  }
  SetAlpha(alpha);rewardTitle(rank,b.x+b.w*.5f,b.y+30*l.scale,l.scale);
 }
 SetAlpha(alpha);
}
void drawRewardImpacts(const Layout& l){
 const int alpha=m_lgrpAlpha;const float s=l.scale;
 {SolidRects batch;
 for(const auto& e:rewardImpacts){
  const float t=e.age/(float)RouletteReward::duration(e.rank),travel=1-std::pow(1-t,2.f);
  const int color=gridRankColor(e.rank),count=RouletteReward::particles(e.rank,e.merge);
  const float cx=e.box.x+e.box.w*.5f,cy=e.box.y-e.box.h*.5f;
  SetAlpha((int)(alpha*std::min(1.f,(1-t)*1.8f)));
  const int grow=(int)(travel*(8+e.rank*3)*s);
  MemRectFrameThick(e.box.x-grow,e.box.y+grow,e.box.w+grow*2,e.box.h+grow*2,color,std::max(2,(int)((2+e.rank*.45f)*(1-t*.5f)*s)));
  for(int i=0;i<count;++i){
   const float angle=i*6.2831853f/count+.17f,reach=(10+RouletteReward::reach(e.rank)*travel*(.7f+(i%3)*.18f))*s;
   const float x=cx+std::cos(angle)*reach,y=cy+std::sin(angle)*reach-t*t*22*s;
   const int size=std::max(2,(int)((2+e.rank*.65f)*(1-t*.4f)*s));
   if(e.age<12)cuteLine(x-std::cos(angle)*(5+e.rank)*s,y-std::sin(angle)*(5+e.rank)*s,x,y,(float)size,i%3?color:0xFFF4D1);
   else mergeRect((int)x-size/2,(int)y+size/2,size,size,i%3?color:0xFFF4D1);
  }
  if(e.age<5){cuteLine(cx-14*s,cy,cx+14*s,cy,4*s,0xFFF4D1);cuteLine(cx,cy-14*s,cx,cy+14*s,4*s,0xFFF4D1);}
  SetAlpha(alpha);

 }
 }
 SetAlpha(alpha);
 for(const auto& e:rewardImpacts)if(e.merge&&RouletteReward::premium(e.rank)&&e.age<28)rewardTitle(e.rank,e.box.x+e.box.w*.5f,e.box.y+32*s,s);
}
