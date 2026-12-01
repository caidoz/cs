// Raid adapter for MoveObj / EnemyMoveTurn's CMF state streams.
// The raid owns targets and damage; native states own poses, strides and jumps.
struct RaidMotionFrame {int motion=0;float x=0,y=0,stride=1;};
struct RaidMotionClip {int status=-1,invalid=0,controls=0,jumps=0;float distance=0;std::vector<RaidMotionFrame> frames;};
struct RaidMotionPattern {MergeCombat::EnemyPattern native;RaidMotionClip approach,attack,back,rest,headAttack,headRest;};
struct RaidMotionProfile {int npc=-1,cmf=-1,idle=0,floorPoses=0;bool segmented=false,cinematic=false;float width=1,height=1,left=0,right=0;std::vector<RaidMotionPattern> patterns;};
std::map<int,RaidMotionProfile> raidMotionProfiles;
RaidMotionClip raidReadClip(int cmf,int status,int idle){
 RaidMotionClip clip;clip.status=status;
 const auto* st=status>=0&&status<MAXSTATUS?cmf_status_data[cmf][status]:nullptr;
 if(!st||st[0]<=0||st[0]>4096)return clip;
 const int count=st[0];float x=0,y=0;int jumpAt=-1,jumpStart=0;
 for(int i=0;i<count;++i){
  RaidMotionFrame f;f.motion=st[2+i];
  if(f.motion<0||f.motion>=cmf_m_cnt[cmf]){f.motion=idle;++clip.invalid;}
  const int dx=st[2+count+i],dy=st[2+2*count+i];
  // >=100 is GotoObj/target control, not a hundred-pixel velocity.
  const float vx=dx>=120?(dx-120)*_2X:dx>=100?(dx-100)*_2X:dx;
  if(dx>=100)++clip.controls;
  f.stride=std::abs(vx);clip.distance+=f.stride;x+=vx;
  if(dy>=100&&jumpAt<0){jumpAt=i;jumpStart=std::max(0,std::min(jump_COUNT-1,dy-100));++clip.jumps;}
  if(jumpAt>=0){
   const int t=i-jumpAt,up=jump_COUNT-jumpStart;
   if(t<up)y+=std::abs((int)jump[jumpStart+t]);
   else if(t<up*2)y-=std::abs((int)jump[jump_COUNT-1-(t-up)]);
   else {jumpAt=-1;y=0;}
  }else if(dy<100)y-=dy;
  f.x=x;f.y=y;clip.frames.push_back(f);
 }
 const float mean=clip.distance/std::max(1,count),endY=y;
 for(int i=0;i<count;++i){auto& f=clip.frames[i];
  f.stride=mean>0?std::min(4.f,f.stride/mean):1.f;
  // Close a loop on its deck anchor; authored jump codes never become literal dy.
  f.y-=endY*(i+1)/(float)count;
 }
 return clip;
}
RaidMotionProfile& raidMotionProfile(int npc){
 auto found=raidMotionProfiles.find(npc);if(found!=raidMotionProfiles.end())return found->second;
 RaidMotionProfile p;p.npc=npc;p.cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 if(p.cmf<0||p.cmf>=MAXCMF)return raidMotionProfiles.emplace(npc,p).first->second;
 if(cmfLoaded[p.cmf]!=p.cmf)CmfRead(p.cmf,p.cmf);
 if(cmf_m_cnt[p.cmf]<=0||!cmfMotionImgSize[p.cmf]){p.cmf=-1;return raidMotionProfiles.emplace(npc,p).first->second;}
 p.idle=std::max(0,std::min(cmf_m_cnt[p.cmf]-1,NativeRig::idle(npc,(int)crewPos[npc*5])));
 p.segmented=TOTALCHAR+(npc-TOTALCHAR)%51==ENEMY_BAHAMUT;
 const int species=TOTALCHAR+(npc-TOTALCHAR)%51;p.cinematic=species==ENEMY_LABETH||species==ENEMY_ELKEIN;
 if(p.segmented){const auto idle=raidReadClip(p.cmf,BAHAMUT_NEUTRAL,p.idle);if(!idle.frames.empty())p.idle=idle.frames.front().motion;}
 const auto* base=cmfMotionImgSize[p.cmf]+p.idle*4;p.width=std::max(1,(int)base[2]);p.height=std::max(1,(int)base[3]);
 const float anchor=base[0]+base[2]*.5f;p.left=-base[2]*.5f;p.right=base[2]*.5f;
 std::set<int> floorPoses;
 for(int turn=0;turn<3;++turn){
  auto native=nativeEnemyPattern(npc,p.cmf,turn);
  // BahamutBodyMove chooses FIRE / BULLET / ATTACK. The generic table only
  // references its entrance EVENT, which otherwise freezes the raid actor.
  if(p.segmented){native.index=turn;native.approach=native.back=native.rest=BAHAMUT_NEUTRAL;native.attack=BAHAMUT_FIRE+turn;native.range=96*_2X;native.hits=1;}
  bool duplicate=false;for(const auto& old:p.patterns)duplicate|=old.native.index==native.index;
  if(duplicate)continue;
  RaidMotionPattern pattern;pattern.native=native;
  pattern.approach=raidReadClip(p.cmf,native.approach,p.idle);pattern.attack=raidReadClip(p.cmf,native.attack,p.idle);
  pattern.back=raidReadClip(p.cmf,native.back,p.idle);pattern.rest=raidReadClip(p.cmf,native.rest,p.idle);
  if(species==ENEMY_MACHINE){
   pattern.approach.frames.clear();pattern.attack.frames.clear();pattern.back.frames.clear();pattern.rest.frames.clear();
   for(int f=0;f<32;++f){pattern.approach.frames.push_back({PO_C25_W0_L,(float)f,0,1});pattern.back.frames.push_back({PO_C25_W0_L,0,0,1});pattern.attack.frames.push_back({PO_C25_A0_L+f/4,0,0,1});pattern.rest.frames.push_back({PO_C25_W0_L,0,0,1});}
   pattern.approach.distance=32;pattern.attack.distance=pattern.back.distance=pattern.rest.distance=0;
  }
  if(p.segmented){pattern.headAttack=raidReadClip(p.cmf,BAHAMUT_HEAD_FIRE+turn,p.idle);pattern.headRest=raidReadClip(p.cmf,BAHAMUT_HEAD_NEUTRAL,p.idle);}
  if(pattern.attack.frames.empty())pattern.attack.frames.push_back({p.idle,0,0,1});
  if(pattern.approach.frames.empty())pattern.approach=pattern.rest;
  if(pattern.back.frames.empty())pattern.back=pattern.rest;
  for(const auto* clip:{&pattern.approach,&pattern.attack,&pattern.back,&pattern.rest})for(const auto& f:clip->frames){
   const auto* b=cmfMotionImgSize[p.cmf]+f.motion*4;
   p.left=std::min(p.left,b[0]-anchor);p.right=std::max(p.right,b[0]+b[2]-anchor);p.width=std::max(p.width,p.right-p.left);
   const float floor=std::max(0,(int)(b[1]+b[3]));
   // Subpixel/sole padding is normal; report only visibly deep penetration.
   if(floor>8*_2X)floorPoses.insert(f.motion);
   p.height=std::max(p.height,-b[1]+floor+std::max(0.f,f.y));
  }
  if(p.segmented)for(const auto* clip:{&pattern.headAttack,&pattern.headRest})for(const auto& f:clip->frames){
   const auto* b=cmfMotionImgSize[p.cmf]+f.motion*4;
   p.left=std::min(p.left,-45*_2X+b[0]-anchor);p.right=std::max(p.right,-45*_2X+b[0]+b[2]-anchor);p.width=std::max(p.width,p.right-p.left);
   p.height=std::max(p.height,(float)(98*_2X-b[1]));
  }
  p.patterns.push_back(pattern);
 }
 p.floorPoses=(int)floorPoses.size();
 if(NativeRig::special(npc)){float left,right,top,bottom;NativeRig::bounds(npc,p.cmf,left,right,top,bottom);
  p.left=std::min(p.left,left-anchor);p.right=std::max(p.right,right-anchor);p.width=std::max(p.width,p.right-p.left);p.height=std::max(p.height,top-bottom);}
 // These two humanoid bosses include old full-screen skill coordinates in
 // their CMF poses. They must not shrink the actual character to a few pixels.
 if(p.cinematic){p.width=std::min(p.width,std::max(1,(int)base[2])*1.75f);p.height=std::min(p.height,std::max(1,(int)base[3])*1.75f);p.left=-p.width*.5f;p.right=p.width*.5f;}
 return raidMotionProfiles.emplace(npc,p).first->second;
}
RaidMotionFrame raidClipFrame(const RaidMotionClip& clip,float phase,int idle,bool loop=false){
 if(clip.frames.empty())return {idle,0,0,1};
 const int count=(int)clip.frames.size();int index=loop?(int)(phase*60)%count:(int)(std::max(0.f,std::min(.9999f,phase))*count);
 return clip.frames[std::max(0,std::min(count-1,index))];
}
struct RaidActorPose {int motion=0,pattern=-1,headMotion=-1;float shift=0,lift=0,stride=1;};
RaidActorPose raidActorPose(const Look& look,const BossRaid::Enemy& enemy,float recovery){
 if(look.bug){RaidActorPose pose;pose.motion=PO_C50_BUG0+((int)(enemy.age*8)%2);return pose;}
 auto& profile=raidMotionProfile(look.npc);RaidActorPose pose;pose.motion=profile.idle;
 if(profile.patterns.empty())return pose;
 const int cycle=std::max(0,enemy.attacks-(recovery>0?1:0));
 const auto& p=profile.patterns[cycle%profile.patterns.size()];pose.pattern=p.native.index;
 RaidMotionFrame f;
 //보스는 앞으로만 간다: 덤벼들었다가 제자리로 물러나지 않고, 선 자리(걷는 중이면 걷는 자리)에서 친다.
 if(enemy.walking&&enemy.windup<=0&&(recovery<=0||enemy.boss)){f=raidClipFrame(p.approach,enemy.age*(enemy.boss?.35f:1.f)+enemy.id*.037f,profile.idle,true);pose.stride=f.stride;}
 else if(enemy.boss&&enemy.windup>0){
  const float phase=std::max(0.f,std::min(1.f,1-enemy.windup/BossRaidRules::BossWindup));
  f=raidClipFrame(p.attack,phase,profile.idle);
 }else if(enemy.boss){f=raidClipFrame(p.rest,enemy.age+enemy.id*.037f,profile.idle,true);}
 else if(enemy.windup>0){
  const float length=enemy.boss?BossRaidRules::BossWindup:BossRaidRules::MinionWindup;
  const float phase=std::max(0.f,std::min(1.f,1-enemy.windup/length));
  const float approach=p.approach.distance>0?.24f:0.f;
  if(phase<approach){f=raidClipFrame(p.approach,phase/approach,profile.idle);}
  else f=raidClipFrame(p.attack,(phase-approach)/(1-approach),profile.idle);
  const float range=p.native.range*look.zoom,gap=std::max(0.f,(float)(enemyCenter(look,enemy.boss,enemy.x)-heroX));
  const float reach=p.approach.distance>0?std::min(56.f*scale(),std::max(0.f,gap-range)):0;
  pose.shift=-reach*std::min(1.f,phase/std::max(.01f,approach));
  // Preserve the authored attack root motion, bounded to the arena lane.
  if(phase>=approach)pose.shift-=std::max(-24.f*scale(),std::min(24.f*scale(),f.x*look.zoom));
 }else if(recovery>0){
  const float phase=1-recovery/.35f;f=raidClipFrame(p.back,phase,profile.idle);
  const float range=p.native.range*look.zoom,gap=std::max(0.f,(float)(enemyCenter(look,enemy.boss,enemy.x)-heroX));
  const float reach=p.approach.distance>0?std::min(56.f*scale(),std::max(0.f,gap-range)):0;
  const float root=p.attack.frames.empty()?0:std::max(-24.f*scale(),std::min(24.f*scale(),p.attack.frames.back().x*look.zoom));
  pose.shift=-(reach+root)*std::max(0.f,1-phase);
 }else f=raidClipFrame(p.rest,enemy.age+enemy.id*.037f,profile.idle,true);
 pose.motion=f.motion;pose.lift=std::max(0.f,std::min(100.f*scale(),f.y*look.zoom));
 if(profile.segmented){
  if(enemy.windup>0){const float phase=1-enemy.windup/(enemy.boss?BossRaidRules::BossWindup:BossRaidRules::MinionWindup);pose.headMotion=raidClipFrame(p.headAttack,phase,profile.idle).motion;}
  else pose.headMotion=raidClipFrame(p.headRest,enemy.age,profile.idle,true).motion;
 }
 return pose;
}
std::pair<float,float> raidHumanoidAnchor(int cmf,int motion,const signed short* idle){
 // Whole-frame bounds can contain a screen-wide spell. Resolve the character
 // cluster from opaque, unscaled body-sized parts instead of centring the spell.
 std::vector<float> centers;float bottom=-100000;
 const int count=cmd_m_cnt[cmf][motion*2+1],start=cmd_m_cnt[cmf][motion*2];
 for(int part=0;part<count;++part){const auto* p=cmd_m_img[cmf]+(start+part)*4;const int image=p[0],type=p[3];
  if(image<0||(type&0x38)||((type>>6)+1)>1)continue;
  int w=cmd_i_offset[cmf][image*4+2],h=cmd_i_offset[cmf][image*4+3];
  if((type&6)==_09||(type&6)==_27)std::swap(w,h);
  if(w<=0||h<=0||w>idle[2]*1.5f||h>idle[3])continue;
  centers.push_back(p[1]+w*.5f);bottom=std::max(bottom,(float)(p[2]+h));
 }
 if(centers.empty())return {idle[0]+idle[2]*.5f,(float)(idle[1]+idle[3])};
 std::sort(centers.begin(),centers.end());return {centers[centers.size()/2],bottom};
}
