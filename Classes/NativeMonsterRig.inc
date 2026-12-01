// Arena-local counterparts of MobiusMove, Bahamut*Move, Debrion*Move and
// MachineBossMove. Never run their room/tile/global ao[] controllers in an arena.
namespace NativeRig {
struct Part {int motion=0,mirror=0;float x=0,y=0;};
int species(int npc){return npc>=TOTALCHAR&&npc<NPC_CAPTAIN?TOTALCHAR+(npc-TOTALCHAR)%51:npc;}
bool special(int npc){const int n=species(npc);return n==ENEMY_DARKDRAGON||n==ENEMY_BAHAMUT||n==ENEMY_CASTLE_BOSS1||n==ENEMY_MACHINE||n==ENEMY_CASTLE_BOSS3;}
float vertical(int cmf,int status,float phase){
 if(status<0||status>=MAXSTATUS)return 0;const auto* st=cmf_status_data[cmf][status];if(!st||st[0]<=0||st[0]>4096)return 0;
 static std::map<int,std::vector<float>> clips;const int key=cmf*MAXSTATUS+status;auto found=clips.find(key);
 if(found==clips.end()){
  std::vector<float> heights;float y=0;int jumpAt=-1,start=0;const int count=st[0];
  for(int i=0;i<count;++i){const int dy=st[2+2*count+i];
   if(dy>=100&&jumpAt<0){jumpAt=i;start=std::max(0,std::min(jump_COUNT-1,dy-100));}
   if(jumpAt>=0){const int t=i-jumpAt,up=jump_COUNT-start;if(t<up)y+=std::abs((int)jump[start+t]);else if(t<up*2)y-=std::abs((int)jump[jump_COUNT-1-(t-up)]);else {jumpAt=-1;y=0;}}
   else if(dy<100)y-=dy;
   heights.push_back(y);
  }
  for(int i=0;i<count;++i)heights[i]-=y*(i+1)/(float)count;
  found=clips.emplace(key,heights).first;
 }
 const auto& frames=found->second;const int at=std::max(0,std::min((int)frames.size()-1,(int)(phase*frames.size())));
 return std::max(0.f,frames[at]);
}
int idle(int npc,int fallback){switch(species(npc)){
 case ENEMY_DARKDRAGON:return PO_C38_NHEAD0;
 case ENEMY_MACHINE:return PO_C25_W0_L;
 case ENEMY_BAHAMUT:return PO_C43_N0;
 case ENEMY_CASTLE_BOSS1:return PO_C48_BODY_EYE0;
 default:return fallback;}}
int pose(int cmf,int status,int frame,int fallback){
 if(status<0||status>=MAXSTATUS)return fallback;
 const auto* st=cmf_status_data[cmf][status];if(!st||st[0]<=0||st[0]>4096)return fallback;
 const int m=st[2+std::max(0,frame)%st[0]];return m>=0&&m<cmf_m_cnt[cmf]?m:fallback;
}
std::vector<Part> parts(int npc,int cmf,int motion,float seconds,float phase,int pattern,float health=1.f){
 const int n=species(npc),tick=(int)(std::max(0.f,seconds)*30),f=(int)(std::max(0.f,phase)*30);
 std::vector<Part> out;const bool attack=phase>=0;
 if(n==ENEMY_DARKDRAGON){
  // Four followers sample the head's path with successive delays (MobiusMove).
  const int count=1+std::max(1,std::min(4,(int)std::ceil(health*4)));
  for(int i=count-1;i>=0;--i){const float t=seconds-i*.13f;
   const float sway=std::sin(t*2.4f)*7*_2X;
   const int m=i==0?PO_C38_NHEAD0:i==count-1?PO_C38_NTAIL0:PO_C38_NBODY0;
   out.push_back({m+(tick/4+i)%4,0,i*19.f*_2X,sway+(i==0?10:8)*_2X});}
 }else if(n==ENEMY_BAHAMUT){
  out.push_back({motion,0,0,0});
  float hx=-45*_2X,hy=98*_2X;
  if(!attack){hx+=std::sin(seconds*1.4f)*8*_2X;hy+=std::sin(seconds*1.9f)*6*_2X;}
  else { // Integrate the authored head controller, then return to its attachment.
   const int headFrame=(int)(phase*(pattern%3==2?56:30));
   for(int j=0;j<=headFrame;++j){
    if(j<3){hx+=2*_2X;hy-=2*_2X;}
    else if(pattern%3==2&&j>=20&&j<26){hx-=32*_2X;hy-=20*_2X;}
    else if(pattern%3==2&&j>=26){hx+=6*_2X;hy+=3*_2X;}
    else if(pattern%3!=2&&j>=14&&j<20){hx-=8*_2X;hy-=2*_2X;}
    else if(pattern%3!=2&&j>=20&&j<26){hx+=7*_2X;hy+=3*_2X;}
   }
   hx=std::max(-155.f*_2X,std::min(-20.f*_2X,hx));hy=std::max(48.f*_2X,std::min(125.f*_2X,hy));
   const float recover=std::max(0.f,std::min(1.f,(phase-.84f)/.16f));hx+=(-45*_2X-hx)*recover;hy+=(98*_2X-hy)*recover;
  }
  for(int k=1;k<=3;++k){const float t=k/4.f;
   out.push_back({pose(cmf,BAHAMUT_NECK,tick,PO_C43_NECK_N0),0,
    -27*_2X+(hx+10*_2X+27*_2X)*t+(k==2?20:k==3?30:0)*_2X,
    33*_2X+(hy-33*_2X)*t+(k==2?3:k==3?10:0)*_2X});}
  int head=pose(cmf,attack?BAHAMUT_HEAD_FIRE+pattern%3:BAHAMUT_HEAD_NEUTRAL,attack?f:tick,PO_C43_HEAD_N0);
  if(attack&&f<14)head=PO_C43_HEAD_N0;
  // The original three joints are preserved. Fill stretched gaps with the same
  // neck material so a long bite cannot visually detach the head.
  const int neckMotion=pose(cmf,BAHAMUT_NECK,tick,PO_C43_NECK_N0);
  const auto* neckBounds=cmfMotionImgSize[cmf]+neckMotion*4;
  std::vector<Part> chain(out.begin()+1,out.end());chain.push_back({head,0,hx,hy});
  for(int i=1;i<(int)chain.size();++i){const auto& a=chain[i-1];const auto& b=chain[i];
   const auto* ab=cmfMotionImgSize[cmf]+a.motion*4;const auto* bb=cmfMotionImgSize[cmf]+b.motion*4;
   const float ax=a.x+ab[0]+ab[2]*.5f,ay=a.y-ab[1]-ab[3]*.5f,bx=b.x+bb[0]+bb[2]*.5f,by=b.y-bb[1]-bb[3]*.5f;
   const float distance=std::sqrt((bx-ax)*(bx-ax)+(by-ay)*(by-ay));
   const int links=std::min(8,std::max(1,(int)std::ceil(distance/std::max(8.f,std::min((float)neckBounds[2],(float)neckBounds[3])*.45f))));
   for(int k=1;k<links;++k){const float t=k/(float)links;out.push_back({neckMotion,0,ax+(bx-ax)*t-neckBounds[0]-neckBounds[2]*.5f,ay+(by-ay)*t+neckBounds[1]+neckBounds[3]*.5f});}
  }
  out.push_back({head,0,hx,hy});
 }else if(n==ENEMY_CASTLE_BOSS1){
  // Each of four arms has its own origin/side and action; no room collision loop.
  for(int i=0;i<4;++i){const bool lower=i>=2,acting=attack&&i==pattern%4;
   const int status=(lower?CASTLEBOSS1_DARM_NEUTRAL:CASTLEBOSS1_UARM_NEUTRAL)+(acting?1:0);
   const float reach=acting?std::sin(std::min(1.f,phase)*3.14159265f)*26*_2X:0;
   out.push_back({pose(cmf,status,acting?f:tick,lower?PO_C48_ARM1_EYE0:PO_C48_ARM0_EYE0),i%2, i%2?reach:-reach,lower?-reach*.35f:reach*.35f});}
  out.push_back({motion,0,0,0});
 }else if(n==ENEMY_MACHINE){
  // Only the travelling spirit is an arena actor. Room corners and laser walls stay out.
  const int m=attack?PO_C25_A0_L+std::min(7,(int)(phase*8)):PO_C25_W0_L;
  out.push_back({m,0,attack?-std::sin(phase*3.14159265f)*16*_2X:0,8*_2X+std::sin(seconds*2)*3*_2X});
 }else{
  out.push_back({motion,0,0,0});
  if(n==ENEMY_CASTLE_BOSS3){if(health>1.f/3)out.push_back({PO_C50_DOWNSKIN,0,0,0});if(health>2.f/3)out.push_back({PO_C50_UPSKIN,0,0,0});}
 }
 return out;
}
void bounds(int npc,int cmf,float& left,float& right,float& top,float& bottom){
 static std::map<int,std::vector<float>> cache;const auto old=cache.find(npc);
 if(old!=cache.end()){left=old->second[0];right=old->second[1];top=old->second[2];bottom=old->second[3];return;}
 const int root=idle(npc,crewPos[npc*5]);const auto* b=cmfMotionImgSize[cmf]+root*4;
 left=b[0];right=b[0]+b[2];top=-b[1];bottom=-b[1]-b[3];
 if(!special(npc))return;
 for(int pattern=0;pattern<4;++pattern)for(int sample=0;sample<12;++sample){
  const float phase=sample==0?-1:(sample-1)/10.f;
  for(const auto& p:parts(npc,cmf,root,1.3f,phase,pattern)){
   if(p.motion<0||p.motion>=cmf_m_cnt[cmf])continue;const auto* q=cmfMotionImgSize[cmf]+p.motion*4;
   const float lo=p.mirror?-q[0]-q[2]:q[0],hi=p.mirror?-q[0]:q[0]+q[2];
   left=std::min(left,p.x+lo);right=std::max(right,p.x+hi);top=std::max(top,p.y-q[1]);bottom=std::min(bottom,p.y-q[1]-q[3]);
  }
 }
 cache[npc]={left,right,top,bottom};
}
void draw(int npc,int cmf,int motion,int x,int y,int dir,float zoom,float seconds,float phase=-1,int pattern=0,float health=1.f){
 for(const auto& p:parts(npc,cmf,motion,seconds,phase,pattern,health)){
  const int m=p.motion>=0&&p.motion<cmf_m_cnt[cmf]?p.motion:idle(npc,crewPos[npc*5]);
  DrawCmfDetail(cmf,m,x+(int)(p.x*zoom*(dir==LEFT?1:-1)),y+(int)(p.y*zoom),p.mirror?1-dir:dir,zoom,false,false);
 }
}
}
