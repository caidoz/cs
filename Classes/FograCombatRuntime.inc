// Arena-local Fogra choreography using the authored CMF poses, attack boxes and
// satellite projectile directions. No room objects, inventory or visual-only damage.
namespace FograCombat {
struct Sprite {float x=0,y=0;int motion=0;};
struct Shot {Sprite sprite;float dx=0,dy=0;int life=0,weapon=1;bool active=true;};
struct Target {float x,y,w,h;};
#include "FograLaserNative.inc"
struct Frame {Sprite body,satellite[2];std::vector<Sprite> shots;Beam beam;unsigned targets=0;bool satelliteAttacking=false;};
std::vector<Frame> frames;
Frame lastIdle;int idleNpc=-1,idleStage=-1,idleWave=-1;bool idleKnown=false;
unsigned hitMask=0,targetMask=0;int impact=0,approach=0,laserFrames=0,fireStart=0;bool enabled=false;
int pattern=0,powerPct=100;
std::vector<int> physicalContacts;
bool fogra(int npc){return NativeRig::species(npc)==ENEMY_FOGRA;}
float hoverOrigin(int cmf,float floor,float z){const auto* body=cmfMotionImgSize[cmf]+PO_C40_OPENEYE2*4;return floor+80*DX/640.f+(body[1]+body[3])*z;}
float bodyCenter(int cmf,float origin,float z){const auto* body=cmfMotionImgSize[cmf]+PO_C40_OPENEYE2*4;return origin-(body[1]+body[3]*.5f)*z;}
bool overlap(const Sprite& sprite,int cmf,float z,const Target& target){
 if(sprite.motion<0||sprite.motion>=cmf_m_cnt[cmf])return false;
 const short* box=cmd_m_crash[cmf]+sprite.motion*8;
 if(box[6]<=0||box[7]<=0)return false;
 const float x=sprite.x+box[4]*z,y=sprite.y-box[5]*z;
 return x<target.x+target.w&&x+box[6]*z>target.x&&y>target.y-target.h&&y-box[7]*z<target.y;
}
Frame idle(int npc,int cmf,float x,float floor,float z,int tick){
 Frame frame;
 const float a=tick*5.f*3.14159265f/180.f;
 frame.body={x+std::sin(a)*35*_2X*z,hoverOrigin(cmf,floor,z)+std::cos(a)*35*_2X*z,NativeRig::pose(cmf,FOGRA_NEUTRAL,tick,PO_C40_OPENEYE2)};
 for(int i=0;i<2;++i){const float angle=tick*(i?8.f:5.f)*3.14159265f/180.f;
  frame.satellite[i]={frame.body.x+std::sin(angle)*95*_2X*z,bodyCenter(cmf,frame.body.y,z)+std::cos(angle)*95*_2X*z,NativeRig::pose(cmf,FOGRA_SUBFOGRA,tick,PO_C40_CIRCLE0)};
 }
 return frame;
}
Frame displayIdle(int npc,int cmf,float x,float floor,float z,int tick,bool hold){
 if(idleNpc!=npc||idleStage!=run.stage||idleWave!=run.wave){idleKnown=false;idleNpc=npc;idleStage=run.stage;idleWave=run.wave;}
 if(hold&&idleKnown)return lastIdle;
 lastIdle=idle(npc,cmf,x,floor,z,tick);idleKnown=true;return lastIdle;
}
void begin(int npc,int cmf,const Layout& l){
 enabled=true;frames.clear();physicalContacts.clear();hitMask=targetMask=0;impact=0;
 const int clock=enemyTurn.visualClock;
 pattern=std::max(0,run.monsterActionTurn)%3;
 // The shared model already applies the selected native pattern multiplier.
 powerPct=100;run.nativeBossSlot=pattern;
 const float z=monsterZoom(l,npc,cmf),floor=l.ground+20*l.scale,home=monsterHomeX(l,npc,cmf);
 float aim=combatHeroHomeX(l);
 std::vector<Target> targets;
 const float heroZ=PortraitGame::battleActorScale(DX,PortraitCastleArt::Sizes[18].w)*1.10f;
 if(run.counterContacts.active()?run.counterContacts.castleTarget:run.heroDown()){const Box hull=portraitCastleBox(l);aim=hull.x+hull.w-24*l.scale;targets.push_back({(float)hull.x,(float)hull.y,(float)hull.w,(float)hull.h});}
 else for(int h=0;h<3;++h)if(h==0||combatHeroAvailable(h)){
  const int motion=std::max(0,GetHeroLoopMotion(h,HEROLOOP_NEUTRAL,0));const short* box=cmd_m_crash[h]+motion*8;
  const float x=aim-h*MergeCombat::HeroRearSpacing*l.scale;
  targets.push_back({x-box[0]*heroZ-box[2]*heroZ,floor-std::min(0,(int)box[1])*heroZ,box[2]*heroZ,box[3]*heroZ});
 }
 std::vector<int> laser,fire,burst;statusFrames(cmf,FOGRA_LASER,laser,nullptr);statusFrames(cmf,FOGRA_SUBFOGRA_ATTACK,fire,nullptr);statusFrames(cmf,FOGRA_BULLET,burst,nullptr);
 if(laser.empty())laser.push_back(PO_C40_OPENEYE2);if(fire.empty())fire.push_back(PO_C40_CIRCLE0);
 if(pattern!=1)burst.clear();if(pattern!=0)laser.clear();
 const float speed=8*_2X*z,startX=run.counterContacts.active()?run.counterContacts.originX*l.scale:idleKnown&&idleNpc==npc&&idleStage==run.stage&&idleWave==run.wave?lastIdle.body.x:home;
 const float startY=run.counterContacts.active()?floor+run.counterContacts.originY*l.scale:idleKnown&&idleNpc==npc&&idleStage==run.stage&&idleWave==run.wave?lastIdle.body.y:hoverOrigin(cmf,floor,z);
 enemyTurn.contactOriginX=startX/l.scale;enemyTurn.contactOriginY=(startY-floor)/l.scale;
 if(pattern!=0)aim=home;
 approach=std::max(1,(int)std::ceil(std::abs(startX-aim)/std::max(.01f,speed)));
 laserFrames=(int)laser.size();fireStart=approach+laserFrames;
 const int firing=pattern==2?(int)fire.size()*FOGRA_SATELLITE_VOLLEYS:0;
 const int returnAt=fireStart+std::max(firing,(int)burst.size())+(pattern==0?12:100),end=returnAt+approach+12;
 std::vector<Shot> shots;int firedRound[2]={-1,-1};int bodyShots=0,laserContacts=0;
 for(int t=0;t<end;++t){
  Frame frame=idle(npc,cmf,home,floor,z,clock+t);
  float travel=t<approach?std::min(1.f,t/(float)approach):t<returnAt?1.f:std::max(0.f,1.f-(t-returnAt)/(float)approach);
  frame.body.x=t<returnAt?startX+(aim-startX)*travel:home+(aim-home)*travel;
  const float hover=hoverOrigin(cmf,floor,z);
  frame.body.y=t<approach?startY+(hover-startY)*t/approach:t<returnAt?hover:hover+(frame.body.y-hover)*(1-travel);
  frame.body.motion=t>=approach&&t<fireStart?laser[t-approach]:NativeRig::pose(cmf,FOGRA_NEUTRAL,clock+t,PO_C40_OPENEYE2);
  if(t>=fireStart&&t<fireStart+(int)burst.size()){
   frame.body.motion=burst[t-fireStart];
   if(frame.body.motion%3==1&&bodyShots<12){const int d=bodyShots++;
    const float dx=d<7?d-3:9-d,dy=(3-std::abs(dx))*(d<6?-1:1);
    Shot shot;shot.weapon=0;shot.sprite=frame.body;shot.sprite.motion=PO_C40_SHOT0+d;shot.dx=dx*4*_2X*z;shot.dy=dy*4*_2X*z;shots.push_back(shot);
   }
  }
  for(int i=0;i<2;++i){const float a=(clock+t)*(i?8.f:5.f)*3.14159265f/180.f;
   frame.satellite[i].x=frame.body.x+std::sin(a)*95*_2X*z;frame.satellite[i].y=bodyCenter(cmf,frame.body.y,z)+std::cos(a)*95*_2X*z;
   const bool firingNow=pattern==2&&t>=fireStart&&t<fireStart+firing;
   const int round=firingNow?(t-fireStart)/(int)fire.size():-1;
   if(firingNow){frame.satellite[i].motion=fire[(t-fireStart)%fire.size()];frame.satelliteAttacking=true;}
   if(firingNow&&firedRound[i]!=round&&frame.satellite[i].motion==PO_C40_CIRCLE_A2){
    firedRound[i]=round;const auto& target=targets[(round+i)%targets.size()];
    const float tx=target.x+target.w*.5f-frame.satellite[i].x,ty=target.y-target.h*.5f-frame.satellite[i].y;
    int direction=0;float best=-1e30f;
    for(int d=0;d<12;++d){const float dx=d<7?d-3:9-d,dy=(3-std::abs(dx))*(d<6?-1:1),length=std::sqrt(dx*dx+dy*dy);const float score=(tx*dx+ty*dy)/length;if(score>best){best=score;direction=d;}}
    for(int spread=-1;spread<=1;++spread){const int d=(direction+spread+12)%12;const float dx=d<7?d-3:9-d,dy=(3-std::abs(dx))*(d<6?-1:1);
     Shot shot;shot.sprite=frame.satellite[i];shot.sprite.motion=PO_C40_SHOT0_SMALL+d;shot.dx=dx*6*_2X*z;shot.dy=dy*6*_2X*z;shots.push_back(shot);}
   }
  }
  if(pattern==0&&t>=approach&&t<fireStart){
   frame.beam=laserStrip(frame.body,cmf,z);
   for(int h=0;h<(int)targets.size();++h)if(beamContact(frame.beam,targets[h])){
    if(!(hitMask&1))impact=t;hitMask|=1;targetMask|=1u<<h;frame.targets|=1u<<h;++laserContacts;
   }
  }
  if(pattern==0&&frame.targets)physicalContacts.push_back(t);
  for(auto& shot:shots)if(shot.active){
   if(shot.life){shot.sprite.x+=shot.dx;shot.sprite.y+=shot.dy;}
   frame.shots.push_back(shot.sprite);
   for(int h=0;h<(int)targets.size();++h)if(overlap(shot.sprite,cmf,z,targets[h])){
    const unsigned bit=1u<<shot.weapon;if(!(hitMask&bit))impact=std::max(impact,t);hitMask|=bit;targetMask|=1u<<h;frame.targets|=1u<<h;physicalContacts.push_back(t);shot.active=false;break;
   }
   if(++shot.life>100)shot.active=false;
  }
  frames.push_back(frame);
 }
 if(!hitMask)impact=end-13;
 enemyTurn.homeX=home;enemyTurn.attackX=aim;enemyTurn.pattern.index=pattern;enemyTurn.pattern.approach=enemyTurn.pattern.back=FOGRA_MOVE;const int states[]={FOGRA_LASER,FOGRA_BULLET,FOGRA_SUBFOGRA_ATTACK};enemyTurn.pattern.attack=states[pattern];enemyTurn.pattern.rest=FOGRA_NEUTRAL;
 static const MonsterParts::ActionDef actions[]={{u8"상공 레이저",MonsterParts::Strike,0,FOGRA_LASER_DAMAGE_PCT,1},{u8"본체 방사탄",MonsterParts::Strike,1,FOGRA_FAN_DAMAGE_PCT,1},{u8"위성 난사",MonsterParts::Strike,2,FOGRA_SATELLITE_DAMAGE_PCT,1}};
 enemyTurn.definition=&actions[pattern];enemyTurn.weaponActions.push_back(enemyTurn.definition);
 for(const auto& frame:frames)enemyTurn.motion.push_back(frame.body.motion);
 enemyTurn.hits=1;enemyTurn.rawDamage=hitMask?run.counterHit()*powerPct/100:0;enemyTurn.damage=run.counterDamage(hitMask?~0u:0,powerPct);enemyTurn.rawShares={enemyTurn.rawDamage};
 enemyTurn.phases.begin(0,end,0,0);enemyTurn.impacts={impact};enemyTurn.time.begin(end,impact,0,1);
 scheduleEnemyContacts(physicalContacts);
 if(review){char line[360];snprintf(line,sizeof(line),"FOGRA native frames=%d approach=%d laser=%d fire_start=%d emitted=%d mask=%u targets=%u impact=%d zoom=%.4f pattern=%d power_pct=%d laser_contacts=%d idle_satellite_body_damage=0",end,approach,laserFrames,fireStart,(int)shots.size(),hitMask,targetMask,impact,z,pattern,powerPct,laserContacts);reviewTrace(line);}
 if(review){char line[200];snprintf(line,sizeof(line),"MONSTER_PATTERN npc=%d turn=%d boss=%d pattern=%d status=%d clips=1",npc,run.monsterActionTurn,RegionalEncounter::boss(run.wave),pattern,enemyTurn.pattern.attack);reviewTrace(line);}
}
const Frame& at(int frame){return frames[std::max(0,std::min((int)frames.size()-1,frame))];}
void draw(const Frame& frame,int cmf,float z,float dx=0,float dy=0,float relativeScale=1){
 drawBeam(frame.beam);
 const auto sprite=[&](const Sprite& p){DrawCmfDetail(cmf,p.motion,(int)(frame.body.x+dx+(p.x-frame.body.x)*relativeScale),(int)(frame.body.y+dy+(p.y-frame.body.y)*relativeScale),LEFT,z,false,false);};
 for(int i=0;i<2;++i)sprite(frame.satellite[i]);sprite(frame.body);for(const auto& p:frame.shots)sprite(p);
}
}
