#include "SkillAudioPresentation.h"
#include "SkillSweepContact.h"
// Keep the paused legacy world intact while running its original object handlers.
void playNativeSkillSound(int cue,const char* phase){
 const int mapped=SkillAudio::launch(cue),before=GameSfxPlayedCount();
 PlayMusic(mapped);
 if(review&&getenv("CS_SKILL_FULL_AUDIT")){
  char trace[220];snprintf(trace,sizeof(trace),"SKILL_AUDIO skill=%d phase=%s frame=%d cue=%d played=%d",action.caster.currentSkill,phase,action.time.elapsed,mapped,GameSfxPlayedCount()-before);reviewTrace(trace);
 }
}
// Movement retains authored pixel units; drawing applies the arena actor scale.
bool nativeRaidSkillRecording=false;
struct NativeSkillPoint {
 int x,y,apx,apy,ax,ay,status,motion;
 explicit NativeSkillPoint(const OBJECT& o):x(o.x),y(o.y),apx(o.apx),apy(o.apy),ax(o.ax),ay(o.ay),status(o.status),motion(o.motion){}
};
struct NativeSkillReplay {
 std::vector<OBJECT> world=std::vector<OBJECT>(TOTALOBJECT);
 std::vector<unsigned char> hit=std::vector<unsigned char>(TOTALOBJECT);
 std::vector<int> lastHit=std::vector<int>(TOTALOBJECT,-10000),contacts;
 std::vector<std::vector<NativeSkillPoint>> paths=std::vector<std::vector<NativeSkillPoint>>(TOTALOBJECT);
 std::vector<unsigned> masks;
 std::vector<int> targetHit=std::vector<int>(TOTALOBJECT*3,0),lastTargetHit=std::vector<int>(TOTALOBJECT*3,-10000);
 int targetHits[3]={},seats[3]={-1,-1,-1};bool physicalTargets=false;
 int cursor=-1,nextScript=0,scriptDoneAt=-1,launchCue=0,spawned=0,collisions=0;bool hasObjects=false,contact=false,ownerInitialized=false;
} nativeSkill;
struct NativeSkillFrame {
 int elapsed=0,collisions=0,spawned=0,cursor=-1,launchCue=0;
 OBJECT owner={},target={};
 std::vector<std::pair<int,OBJECT>> objects,targets;
};
std::vector<NativeSkillFrame> nativeSkillFrames;
bool nativeSkillForecast=false,nativeSkillPlayback=false,nativeSkillBatch=false;
size_t nativeSkillFrame=0;int nativeSkillPlayedFrame=-1;
struct NativeSkillWorldScope {
 bool copyWorld=true;
 bool sparse=false;
 std::vector<int> slots;
 std::vector<OBJECT> saved;
 signed char savedBoomerang[PLAYERALL];
 int sequence=attackSequence,delay=attackDelay,savedTurn=turn;
 bool savedReplay=nativeSkillObjectReplay;
 const decltype(skillMotion) motion=skillMotion;
 const decltype(skillStartFrame) start=skillStartFrame;
 const decltype(skillClosingFrame) end=skillClosingFrame;
 NativeSkillWorldScope(bool world=true,bool drawOnly=false):copyWorld(world),sparse(drawOnly){
  if(copyWorld){
   if(sparse){
    bool needed[TOTALOBJECT]={};
    for(int i=0;i<TOTALOBJECT;++i)if(i<PLAYERALL||i==ENEMY||ao[i].active||nativeSkill.world[i].active){
     needed[i]=true;
     if(nativeSkill.world[i].active)for(int ref:{(int)nativeSkill.world[i].mom,(int)nativeSkill.world[i].target})if(ref>=0&&ref<TOTALOBJECT)needed[ref]=true;
    }
    for(int i=0;i<TOTALOBJECT;++i)if(needed[i])slots.push_back(i);
    saved.reserve(slots.size());for(int i:slots){saved.push_back(ao[i]);ao[i]=nativeSkill.world[i];}
   }else{saved.assign(ao,ao+TOTALOBJECT);std::copy(nativeSkill.world.begin(),nativeSkill.world.end(),ao);}
  }
  std::memcpy(savedBoomerang,boomerangAway,sizeof(savedBoomerang));
  nativeSkillObjectReplay=true;
  turn=PLAYER;
 }
 ~NativeSkillWorldScope(){
  if(copyWorld){
   if(sparse){for(size_t n=0;n<slots.size();++n){const int i=slots[n];nativeSkill.world[i]=ao[i];ao[i]=saved[n];}}
   else{std::copy(ao,ao+TOTALOBJECT,nativeSkill.world.begin());std::copy(saved.begin(),saved.end(),ao);}
  }
  std::memcpy(boomerangAway,savedBoomerang,sizeof(savedBoomerang));
  attackSequence=sequence;attackDelay=delay;skillMotion=motion;skillStartFrame=start;skillClosingFrame=end;
  turn=savedTurn;
  nativeSkillObjectReplay=savedReplay;
 }
};
void resetNativeSkillObjects(){nativeSkill=NativeSkillReplay();nativeSkillFrames.clear();nativeSkillPlayback=false;nativeSkillFrame=0;nativeSkillPlayedFrame=-1;}
bool nativeSkillContactAllowed(){
 const int skill=action.caster.currentSkill,maximum=skill>=0&&skill<gTotalSkill?SkillHitMax(skill):0;
 if(maximum<=0)return true;
 if(nativeSkill.physicalTargets){for(int seat:nativeSkill.seats)if(seat>=0&&seat<3&&nativeSkill.targetHits[seat]<maximum)return true;return false;}
 return nativeSkill.collisions<maximum;
}
int nativeSkillCollision(int index){
 if(!nativeSkillContactAllowed()||index<0||index>=ENEMY||!ao[index].active)return 0;
 const OBJECT moving=ao[index];auto& path=nativeSkill.paths[index];
 const bool repeat=moving.moveHandler==BULLETBOOMERANGMOVE||moving.moveHandler==BULLETLASERMOVE||moving.moveHandler==BULLETBOMBMOVE||moving.moveHandler==BULLETSATELLITEMOVE||index==PLAYER;
 const bool basicSword=index==PLAYER&&moving.type==ROBIN&&moving.attack==ATTACK_NORMAL;
 const int maximum=action.caster.currentSkill>=0?SkillHitMax(action.caster.currentSkill):0;
 unsigned mask=0;int first=0;
 for(int slot=0;slot<(nativeSkill.physicalTargets?3:1);++slot){
  const int object=ENEMY+slot,seat=nativeSkill.physicalTargets?nativeSkill.seats[slot]:0;
  if(seat<0||seat>2||!ao[object].active||ao[object].dead)continue;
  const int key=index*3+seat;
  if((maximum>0&&nativeSkill.targetHits[seat]>=maximum)||(basicSword&&nativeSkill.targetHits[seat]>0)||
     (nativeSkill.targetHit[key]&&(!repeat||action.time.elapsed-nativeSkill.lastTargetHit[key]<MOTIONDIV)))continue;
  bool contact=AttackCrash(&ao[index],&ao[object])!=0;
  if(!contact&&moving.ax>0&&((index==PLAYER||index==CREW)||moving.moveHandler==BULLETBOMBMOVE||moving.moveHandler==BULLETBOOMERANGMOVE)){
   for(size_t p=0;p<path.size()&&!contact;++p){const auto start=path[p];const NativeSkillPoint end=p+1<path.size()?path[p+1]:NativeSkillPoint(moving);float when=0;
    const int left=std::max(start.apx,end.apx),top=std::max(start.apy,end.apy),right=std::min(start.apx+start.ax,end.apx+end.ax),bottom=std::min(start.apy+start.ay,end.apy+end.ay);
    if(start.ax>0&&start.ay>0&&end.ax>0&&end.ay>0&&right>left&&bottom>top&&SkillSweepContact::crossing(start.x,start.y,end.x,end.y,PxlLeft(&ao[object])-right,PxlUp(&ao[object])-bottom,PxlRight(&ao[object])-left,PxlDown(&ao[object])-top,when)){
     OBJECT probe=moving;probe.apx=left;probe.apy=top;probe.ax=right-left;probe.ay=bottom-top;probe.x=start.x+(end.x-start.x)*when;probe.y=start.y+(end.y-start.y)*when;contact=AttackCrash(&probe,&ao[object])!=0;
    }
   }
  }
  if(!contact)continue;
  if(review&&getenv("CS_NATIVE_COLLISION_TRACE")){char row[384];snprintf(row,sizeof(row),"NATIVE_COLLISION frame=%d object=%d handler=%d seat=%d ax=%d ay=%d aw=%d ah=%d tx=%d ty=%d tw=%d th=%d",action.time.elapsed,index,moving.moveHandler,seat,moving.x+moving.apx,moving.y+moving.apy,moving.ax,moving.ay,PxlLeft(&ao[object]),PxlUp(&ao[object]),ao[object].cx,ao[object].cy);reviewTrace(row);}
  if(!first)first=object;mask|=1u<<seat;nativeSkill.targetHit[key]=1;nativeSkill.lastTargetHit[key]=action.time.elapsed;++nativeSkill.targetHits[seat];
  if(moving.moveHandler==FOLLOWMOVE||moving.moveHandler==BULLET3WAYMOVE||moving.moveHandler==BULLETGUIDEDMOVE)break;
 }
 path.clear();path.push_back(NativeSkillPoint(moving));
 if(!mask)return 0;
 nativeSkill.contact=true;nativeSkill.masks.push_back(mask);++nativeSkill.collisions;ao[PLAYER].hitCount=nativeSkill.collisions;
 return first;
}
void nativeSkillTargetBodies(const OBJECT& owner){
 const float unit=nativeSkillObjectScale;
 nativeSkill.physicalTargets=active&&!nativeTitleIsolate&&!nativeRaidSkillRecording&&!siegeActive&&!defenseOn()&&!run.field.active&&!railBossScene()&&!skillEnemyAnchors.empty();
 if(nativeSkill.physicalTargets){
  auto targets=skillEnemyAnchors;
  // The formation front is the selected target, independently of the caster's
  // jump height or authored dash passing through that target. Corpses are absent.
  std::stable_sort(targets.begin(),targets.end(),[](const SkillEnemyAnchor& a,const SkillEnemyAnchor& b){return a.seat>b.seat;});
  for(int slot=0;slot<3;++slot){nativeSkill.seats[slot]=-1;ao[ENEMY+slot]=OBJECT();if(slot>=(int)targets.size())continue;
   const auto& pose=targets[slot];OBJECT& body=ao[ENEMY+slot];body.active=true;body.type=pose.npc;body.cmf=pose.cmf;body.motion=pose.motion;body.dirF=pose.dir;body.hp=body.maxhp=100000000;body.zoom=pose.zoom/unit;
   body.x=pose.originX/unit;body.y=-pose.originY/unit;
   if(NativeRig::special(pose.npc)){float left,right,top,bottom;NativeRig::bounds(pose.npc,pose.cmf,left,right,top,bottom);body.y+=bottom*pose.zoom/unit;}
   const short* box=cmd_m_crash[pose.cmf]+pose.motion*8;
   const auto* visible=cmfMotionImgSize[pose.cmf]+pose.motion*4;
   const float ratio=pose.zoom/unit;
   const int left=box[2]>0?box[0]:visible[0],top=box[3]>0?box[1]:visible[1],width=box[2]>0?box[2]:visible[2],height=box[3]>0?box[3]:visible[3];
   body.cx=std::max(1,(int)(width*ratio));body.cy=std::max(1,(int)(height*ratio));body.cpx=(int)(-DIR(pose.dir)*left*ratio-pose.dir*body.cx);body.cpy=(int)(std::min(0,top)*ratio);
   nativeSkill.seats[slot]=pose.seat;
  }
 }
}
void nativeSkillAnchors(){
 const float s=DX/640.f;
 nativeSkillObjectScale=PortraitGame::battleActorScale(DX,PortraitCastleArt::Sizes[18].w)*1.10f;
 const float unit=nativeSkillObjectScale;
 nativeSkillObjectFloor=-(layout().ground+20*s)/unit;
 nativeSkillObjectCeiling=-std::min(DY-140*s,layout().ground+280*s)/unit;
 if(active&&!siegeActive&&!defenseOn()&&!run.field.active&&!nativeTitleIsolate){
  // Physics cannot gain or lose ricochet hits when only the phone height changes.
  // Retain the canonical 640x850 battle's flight space, translated to this rail.
  const int referenceHeight=(int)(850*s);
  const auto reference=PortraitGame::battle(DX,referenceHeight,run.shape.height,run.shape.width);
  const float headroom=std::max(40*s,std::min(referenceHeight-140*s,reference.ground+280*s)-(reference.ground+20*s));
  nativeSkillObjectCeiling=nativeSkillObjectFloor-(int)(headroom/unit);
 }
 OBJECT& owner=ao[PLAYER];
 //공성전의 상대 턴에는 왼쪽을 보고 쏜다. 방향이 RIGHT 로 고정돼 있으면 총탄과 검기가 반대로 날아간다.
 if(!owner.active){nativeSkill.ownerInitialized=true;owner=action.caster;owner.active=true;owner.dead=false;owner.target=ENEMY;owner.dirF=owner.dirX=siegeActive&&Siege::swapped?LEFT:RIGHT;
  // Preserve the locomotion state that actually reached the casting point.
  owner.mx=action.approachFrames>0;owner.pDx=owner.dx=owner.mx?(int)(action.nativeWalkStep/unit):0;
  owner.moveHandler=PLAYERMOVE;owner.zoom=1.f;owner.status=WALK;owner.inTile=GROUND;owner.onTile=TILE_BLOCK;owner.x=action.castX/unit;owner.y=nativeSkillObjectFloor;owner.hp=owner.maxhp=owner.ps[PS_HP]=10000;
  if(!action.jumpPrelude.empty()){const auto& p=action.jumpPrelude.back();owner.y+=p.y;owner.status=p.status;owner.jumpFrame=p.jumpFrame;owner.dirY=p.dirY;owner.onTile=0;}
 }


 owner.motion=action.heroMotion[std::max(0,std::min(nativeSkill.cursor,(int)action.heroMotion.size()-1))];
 InitMotion(&owner);
 OBJECT& target=ao[ENEMY];target.active=true;target.dead=false;target.type=combatEnemyNpc();if(run.groupCount>1)for(const auto& member:run.monsterObjects)if(member.hp>0){target.type=run.memberNpc(member.steps);break;}target.cmf=enemyData[target.type*ENEMYDATASIZE+ENEMYDATA_CMF];
 target.hp=target.maxhp=100000000;target.x=enemyBodyX/unit;target.y=-enemyBodyY/unit;
 target.cpx=-24*s/unit;target.cpy=-38*s/unit;target.cx=48*s/unit;target.cy=76*s/unit;
 // A castle is a structure, not an invisible standing hero at the impact point.
 // Use its actual mirrored hull for native melee/projectile contacts.
 if(siegeActive&&!Siege::livingMask(Siege::swapped)){
  Box hull=portraitCastleBox(layout());if(Siege::swapped)hull.x=DX-hull.x-hull.w;
  target.x=hull.x/unit;target.y=-hull.y/unit;target.cpx=target.cpy=0;
  target.cx=(short)std::max(1.f,std::min(32767.f,hull.w/unit));
  target.cy=(short)std::max(1.f,std::min(32767.f,hull.h/unit));
 }

 // Rail bosses use their rendered native CMF body, not a 48px torso proxy.
 // On tall views that proxy can sit behind the rear gunner's muzzle even
 // while the visible giant body surrounds the actual projectile path.
 const bool fogra=NativeRig::species(target.type)==ENEMY_FOGRA;
 if((railBossScene()||run.groupCount>1||fogra)&&renderedEnemyMotion>=0&&renderedEnemyMotion<cmf_m_cnt[target.cmf]){
  const short* box=cmd_m_crash[target.cmf]+renderedEnemyMotion*8;
  if(box[2]>0&&box[3]>0){
   const float zoom=monsterZoom(layout(),target.type,target.cmf,target.type==combatEnemyNpc())*NormalEncounterGroups::scale(run.groupCount),ratio=zoom/unit;
   float originY=fogra?(float)renderedEnemyY:run.groupCount>1?layout().ground+20*s:(float)combatRailY();
   if(NativeRig::special(target.type)){float left,right,top,bottom;NativeRig::bounds(target.type,target.cmf,left,right,top,bottom);originY-=bottom*zoom;}
   target.x=renderedEnemyX/unit;target.y=-originY/unit;
   target.cx=(int)(box[2]*ratio);target.cy=(int)(box[3]*ratio);
   target.cpx=(int)(-DIR(renderedEnemyDir)*box[0]*ratio-renderedEnemyDir*target.cx);
   target.cpy=(int)(std::min(0,(int)box[1])*ratio);
  }
 }
 // Large rail bosses have a torso centre far above the hero. Their lower
 // body still reaches the rail; the fixed 76px proxy omitted that hittable body.
 // A defeated siege captain exposes the hull, whose hittable body also reaches
 // the rail. A torso-only proxy above it let level bullets pass underneath.
 if(!fogra&&active&&!nativeTitleIsolate&&!run.field.active&&(!siegeActive||Siege::down(Siege::swapped))){const float feet=!siegeActive&&railBossScene()?combatRailY():layout().ground+20*s;target.cy=(short)std::min(32767.f,std::max((float)target.cy,-feet/unit-(target.y+target.cpy)));}
 nativeSkillTargetBodies(owner);
 // Native homing/boomerang routines also consult the selected hero slot.
 if(owner.type!=PLAYER&&owner.type<TOTALCHAR)ao[owner.type]=owner;
}
void advanceNativeCrewProjectile(){
 nativeSkillObjectScale=PortraitGame::battleActorScale(DX,PortraitCastleArt::Sizes[18].w)*1.10f;
 const float unit=nativeSkillObjectScale;
 nativeSkillObjectFloor=-(layout().ground+20*DX/640.f)/unit;
 const int previous=nativeSkill.collisions;
 nativeSkillObjectHit=nativeSkillCollision;
 {
  NativeSkillWorldScope scope(!nativeSkillBatch);
  if(!nativeSkill.spawned){
   const auto& block=run.shots[action.index].block;
   DeckCrewPose pose;for(size_t i=0;i<run.board.size()&&i<64;++i)if(run.board[i].x==block.x&&run.board[i].y==block.y&&run.board[i].crew==block.crew){pose=deckCrewPose[i];break;}
   OBJECT& source=ao[CREW];source=OBJECT();source.active=true;source.type=crewData[block.crew*CREWDATASIZE+CREWDATA_TYPE];source.cmf=enemyData[source.type*ENEMYDATASIZE+ENEMYDATA_CMF];source.currentSkill=action.skill;source.lv=block.level;
   source.dirX=source.dirF=siegeActive&&Siege::swapped?LEFT:RIGHT;
   source.x=(pose.known?pose.x:shotFromX)/unit;source.y=-(pose.known?pose.y:shotFromY)/unit;source.zoom=pose.zoom/unit;source.target=ENEMY;
   nativeSkillTargetBodies(source);
   AddObject(&ao[BULLET],&source,ADDOBJ_CREWBULLET);ao[BULLET].target=ENEMY;
   nativeSkill.spawned=1;nativeSkill.hasObjects=ao[BULLET].active;nativeSkill.cursor=0;
  }
  if(ao[BULLET].active)FollowMove(&ao[BULLET]);
  if(ao[BULLET].active)action.time.end=std::max(action.time.end,action.time.elapsed+18);
 }
 nativeSkillObjectHit=nullptr;
 for(int n=previous;n<nativeSkill.collisions;++n)nativeSkill.contacts.push_back(action.time.elapsed);
}
void advanceNativeCrewSummon(){
 nativeSkillObjectScale=PortraitGame::battleActorScale(DX,PortraitCastleArt::Sizes[18].w)*1.10f;
 const float unit=nativeSkillObjectScale;nativeSkillObjectFloor=-(layout().ground+20*DX/640.f)/unit;nativeSkillObjectCeiling=nativeSkillObjectFloor-(int)(280*DX/640.f/unit);
 const int before=nativeSkill.collisions;nativeSkillObjectHit=nativeSkillCollision;nativeSkill.launchCue=0;
 {
  NativeSkillWorldScope scope(!nativeSkillBatch);
  if(!nativeSkill.spawned){
   const auto& block=run.shots[action.index].block;DeckCrewPose pose;
   for(size_t i=0;i<run.board.size()&&i<64;++i)if(run.board[i].x==block.x&&run.board[i].y==block.y&&run.board[i].crew==block.crew){pose=deckCrewPose[i];break;}
   auto& actor=ao[CREW];actor=OBJECT();actor.active=true;actor.type=crewData[block.crew*CREWDATASIZE+CREWDATA_TYPE];actor.cmf=enemyData[actor.type*ENEMYDATASIZE+ENEMYDATA_CMF];actor.currentSkill=action.skill;actor.lv=block.level;actor.attack=1;actor.turnPosition=GOING;
   actor.x=actor.crewReturnX=actor.nx=(pose.known?pose.x:shotFromX)/unit;actor.y=actor.crewReturnY=actor.ny=-(pose.known?pose.y:shotFromY)/unit;actor.zoom=actor.defaultZoom=pose.zoom/unit;actor.target=ENEMY;actor.dirX=actor.dirF=RIGHT;
   const int band=block.level<=2?0:block.level<=4?1:2;actor.etc=enemyAttackPattern[actor.type*ATTACKPATTERNTOTALDATASIZE+2+band*ATTACKPATTERNDATASIZE];
   actor.hp=actor.maxhp=actor.ps[PS_HP]=10000;actor.ps[PS_DMG]=actor.str=stats.crew[block.crew].power;
   ao[ROBIN]=hero;ao[ROBIN].active=true;ao[ROBIN].dirX=ao[ROBIN].dirF=RIGHT;ao[ROBIN].x=combatHeroHomeX(layout())/unit;ao[ROBIN].y=nativeSkillObjectFloor;
   nativeSkillTargetBodies(actor);nativeSkill.spawned=1;nativeSkill.ownerInitialized=true;nativeSkill.launchCue=M_WARP;
  }
  const int handle=drawHandle;drawHandle=MD_PLAY;attackSequence=ATTACKSEQUENCE_ACTION;turn=CREW;
  auto& actor=ao[CREW];InitMotion(&actor);nativeSkill.paths[CREW].push_back(NativeSkillPoint(actor));
  if(nativeSkill.scriptDoneAt<0)CrewMove(&actor);drawHandle=handle;
  for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){
   auto& object=ao[i];InitMotion(&object);
   switch(object.moveHandler){case LABETHMAGICMOVE:LabethMagicMove(&object);break;case STRAIGHTMOVE:StraightMove(&object);break;case BULLET3WAYMOVE:Bullet3wayMove(&object);break;case FOLLOWMOVE:FollowMove(&object);break;default:break;}
  }
  bool children=false;for(int i=BULLET;i<ENEMY;++i)children=children||ao[i].active;
  if(actor.turnPosition==HERE&&nativeSkill.scriptDoneAt<0)nativeSkill.scriptDoneAt=action.time.elapsed;
  if(children||actor.turnPosition!=HERE)action.time.end=std::max(action.time.end,action.time.elapsed+18);
 }
 nativeSkillObjectHit=nullptr;
 for(int i=before;i<nativeSkill.collisions;++i)nativeSkill.contacts.push_back(action.time.elapsed);
}
void advanceNativeSkillObjects(){
 if(action.time.elapsed<action.heroStart)return;
 if(nativeSkillPlayback){
  if(nativeSkillFrames.empty())return;
  while(nativeSkillFrame+1<nativeSkillFrames.size()&&nativeSkillFrames[nativeSkillFrame+1].elapsed<=action.time.elapsed)++nativeSkillFrame;
  const auto& f=nativeSkillFrames[nativeSkillFrame];
  for(int i=nativeSkillPlayedFrame+1;i<=(int)nativeSkillFrame;++i)if(nativeSkillFrames[i].launchCue>0)playNativeSkillSound(nativeSkillFrames[i].launchCue,"launch");nativeSkillPlayedFrame=(int)nativeSkillFrame;
  for(int i=BULLET;i<ENEMY;++i)nativeSkill.world[i].active=false;
  if(f.elapsed<=action.time.elapsed)for(const auto& object:f.objects)nativeSkill.world[object.first]=object.second;
  nativeSkill.world[action.nativeCrewSummon?CREW:PLAYER]=f.owner;nativeSkill.world[ENEMY]=f.target;
  for(const auto& target:f.targets)nativeSkill.world[target.first]=target.second;
  nativeSkill.collisions=f.collisions;nativeSkill.spawned=f.spawned;nativeSkill.cursor=f.cursor;
  return;
 }
 if(action.nativeCrewProjectile){advanceNativeCrewProjectile();return;}
 if(action.nativeCrewSummon){advanceNativeCrewSummon();return;}
 const int hf=action.time.elapsed-action.heroStart;if(hf<0)return;
 const int previousContacts=nativeSkill.collisions;
 bool active=false;nativeSkill.contact=false;nativeSkillObjectHit=nativeSkillCollision;
 {
  NativeSkillWorldScope scope(!nativeSkillBatch);nativeSkillAnchors();
  nativeSkill.launchCue=0;
  if(hf%MOTIONDIV==0&&nativeSkill.nextScript<(int)action.heroMotion.size()){
   const int f=nativeSkill.nextScript;nativeSkill.cursor=f;
   ao[PLAYER].motion=action.heroMotion[f];InitMotion(&ao[PLAYER]);
   if(f<(int)action.heroScript.size()&&action.heroScript[f]>0){ao[PLAYER].attackFrame=action.heroScript[f];PlayerMove_SkillMotionDelta(&ao[PLAYER]);}
   const int event=f<(int)action.heroEvents.size()?action.heroEvents[f]:0;
   PlayerMove_SkillMotionEvent(&ao[PLAYER],event);
   if(f<(int)action.heroSounds.size()&&action.heroSounds[f]>0){nativeSkill.launchCue=action.heroSounds[f];if(!nativeSkillForecast)playNativeSkillSound(nativeSkill.launchCue,"launch");}
   if(event==_ADDBULLET||event==_ADDBULLETROBIN||event==_ADDBOOMERANG||event==_ADDHEAL){
    ao[PLAYER].attackFrame=f<(int)action.heroScript.size()&&action.heroScript[f]>0?action.heroScript[f]:action.heroFirst+f+1;
    const int beforeFrame=ao[PLAYER].attackFrame;
    std::vector<unsigned char> was(ENEMY-BULLET);for(int i=BULLET;i<ENEMY;++i)was[i-BULLET]=ao[i].active;
    AddObject(&ao[PLAYER],event);
    for(int i=BULLET;i<ENEMY;++i)if(ao[i].active&&!was[i-BULLET]){
     nativeSkill.hit[i]=0;nativeSkill.lastHit[i]=-10000;++nativeSkill.spawned;nativeSkill.hasObjects=true;
     nativeSkill.paths[i].clear();nativeSkill.paths[i].push_back(NativeSkillPoint(ao[i]));
     if(!ao[i].moveHandler&&!ao[i].motion){ao[i].active=false;nativeSkill.hasObjects=false;}

    }
    // The native guided barrage skips its unused events after missile30.

   }
   if(action.visual.utility()&&(event==_DIRECTHEAL||event==_ADDBUFF))nativeSkill.contact=true;
   nativeSkill.nextScript=(event==_END||event==_ENDTOFALL)?(int)action.heroMotion.size():f+1;
   if(event!=_END&&event!=_ENDTOFALL&&f<(int)action.heroScript.size()&&action.heroScript[f]>0&&ao[PLAYER].attackFrame!=action.heroScript[f]){
    const int next=ao[PLAYER].attackFrame+1;
    for(size_t j=0;j<action.heroScript.size();++j)if(action.heroScript[j]==next){nativeSkill.nextScript=(int)j;break;}
   }
   if(nativeSkill.nextScript>=(int)action.heroMotion.size())nativeSkill.scriptDoneAt=action.time.elapsed+MOTIONDIV;
  }
  const bool casting=nativeSkill.scriptDoneAt<0||action.time.elapsed<nativeSkill.scriptDoneAt;
  if(casting||ao[PLAYER].y<nativeSkillObjectFloor){
   OBJECT& owner=ao[PLAYER];int motion=owner.motion;
   auto& ownerPath=nativeSkill.paths[PLAYER];ownerPath.push_back(NativeSkillPoint(owner));
   PlayerMove_SkillGravity(&owner,motion);
   if(casting)PlayerMove_SkillHorizontal(&owner,true,0,motion);else {owner.dx=0;owner.mx=false;if(motion>=0)owner.motion=motion;}owner.x+=owner.dx;owner.dx=std::abs(owner.dx);owner.y+=owner.dy;
   if(owner.y>=nativeSkillObjectFloor){owner.y=nativeSkillObjectFloor;owner.status=WALK;owner.onTile=TILE_BLOCK;owner.jumpFrame=0;}
   else owner.onTile=0;
   InitMotion(&owner);
   if(review&&getenv("CS_NATIVE_COLLISION_TRACE")){char trace[300];snprintf(trace,sizeof(trace),"NATIVE_MOTION hero=%d skill=%d frame=%d motion=%d script=%d x=%d y=%d dx=%d dy=%d mx=%d dir=%d jump=%d",owner.type,owner.currentSkill,action.time.elapsed,owner.motion,owner.attackFrame,owner.x,owner.y,owner.dx,owner.dy,owner.mx,owner.dirF,owner.jumpFrame);reviewTrace(trace);}
  }
  for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){
   OBJECT* o=&ao[i];
   InitMotion(o);
   auto& path=nativeSkill.paths[i];if(path.empty()||path.back().x!=o->x||path.back().y!=o->y||path.back().ax!=o->ax||path.back().ay!=o->ay||path.back().apx!=o->apx||path.back().apy!=o->apy)path.push_back(NativeSkillPoint(*o));
   switch(o->moveHandler){
    case BULLET3WAYMOVE:Bullet3wayMove(o);break;
    case BULLETLASERMOVE:BulletLaserMove(o);break;
    case BULLETBOMBMOVE:BulletBombMove(o);break;
    case BULLETGUIDEDMOVE:BulletGuidedMove(o);break;
    case BULLETSATELLITEMOVE:BulletSateliteMove(o);break;
    case BULLETHEALMOVE:if(o->frame==1)nativeSkill.contact=true;BulletHealMove(o);break;
    case BULLETBOOMERANGMOVE:BulletBoomerangMove(o);break;
    default:break;
   }
   if(o->active&&(path.empty()||path.back().x!=o->x||path.back().y!=o->y))path.push_back(NativeSkillPoint(*o));
   if(o->active)active=true;

  }
  // Melee uses the attack box authored in the current CMF motion, not a new shot.
  // A normal Robin sword swing lands once; lingering CMF overlap is not a combo.
  if(nativeSkillContactAllowed()&&!nativeSkill.hasObjects&&!action.visual.utility()&&(nativeSkill.scriptDoneAt<0||action.time.elapsed<nativeSkill.scriptDoneAt))nativeSkillCollision(PLAYER);

 }
 nativeSkillObjectHit=nullptr;
 if(nativeSkill.contact){
  const int arrived=action.visual.utility()?(nativeSkill.contacts.empty()?1:0):nativeSkill.collisions-previousContacts;
  for(int n=0;n<arrived;++n){nativeSkill.contacts.push_back(action.time.elapsed);if(nativeSkill.masks.size()<nativeSkill.contacts.size())nativeSkill.masks.push_back(0);}
  for(int n=0;n<arrived&&action.contactIndex+n<(int)action.contacts.size();++n)action.contacts[action.contactIndex+n]=action.time.elapsed;
 }
 if(active)action.time.end=std::max(action.time.end,action.time.elapsed+18);
 // No legacy object/event means no invented missile. Resolve misses without
 // applying delayed invisible damage so the actor queue can still advance.
 if(action.time.elapsed>=action.heroStart+action.heroPlayback+3*FPS){if(nativeSkillBatch)std::fill(ao,ao+TOTALOBJECT,OBJECT());else nativeSkill.world.assign(TOTALOBJECT,OBJECT());action.time.end=action.time.elapsed;}
}
// Record native movement and collisions once, then play those same frames.
// Knowing the complete contact list before the first hit lets integer shares
// add up exactly without an invisible catch-up payment at the end of a skill.
void prepareNativeSkillRange(){
 const float unit=PortraitGame::battleActorScale(DX,PortraitCastleArt::Sizes[18].w)*1.10f,s=DX/640.f;
 int speed=1;
 const OBJECT unstartedOwner=nativeSkill.world[PLAYER];
 {NativeSkillWorldScope scope;ao[PLAYER]=action.caster;ao[PLAYER].zoom=1.f;action.nativeRange=GetAttackRange(PLAYER);speed=std::max(1,GetSpeed(PLAYER));}
 // The range query is read-only. Leaving its active probe in the replay world
 // bypasses nativeSkillAnchors' first-frame placement at the actual cast point.
 nativeSkill.world[PLAYER]=unstartedOwner;
 const int party=action.caster.type!=hero.type&&combatHeroAvailable(action.caster.type)?(siegeActive?Siege::heroSeat(!Siege::swapped,action.caster.type):action.caster.type):0;
 const int direction=siegeActive&&Siege::swapped?-1:1;
 action.homeX=combatHeroHomeX(layout())-direction*MergeCombat::HeroRearSpacing*party*s;
 const float range=action.nativeRange*unit;
 const float distance=std::max(0.f,direction*(enemyBodyX-action.homeX)-range);
 action.castX=action.visual.utility()?action.homeX:action.homeX+direction*distance;action.returnFromX=action.castX;
 action.nativeWalkStep=speed*unit;action.approachFrames=NativeActorTravel::duration(action.homeX,action.castX,action.nativeWalkStep);
 const int oldStart=action.heroStart;action.heroStart=std::max(action.heroStart,action.approachFrames);
 if(action.caster.type==DIANA&&action.caster.attack==ATTACK_DOWN){
  // A down attack is requested from the native airborne state. Enter that
  // state with the original jump[] gravity, before running its down script.
  const OBJECT unstarted=nativeSkill.world[PLAYER];
  {NativeSkillWorldScope scope;
   ao[PLAYER]=action.caster;OBJECT& p=ao[PLAYER];p.status=JUMP;p.jumpFrame=0;p.dirY=UP;p.y=0;p.attack=0;p.onTile=0;p.inTile=GROUND;
   for(int frame=0;frame<JUMPFRAME;++frame){int motion=p.motion;PlayerMove_SkillGravity(&p,motion);p.y+=p.dy;if(motion>=0)p.motion=motion;p.frame=frame;SetPlayerMotion(&p);action.jumpPrelude.push_back(p);}
  }
  nativeSkill.world[PLAYER]=unstarted;
  action.heroStart=std::max(action.heroStart,action.approachFrames+JUMPFRAME);action.jumpStart=action.heroStart-JUMPFRAME;
 }
action.time.release+=action.heroStart-oldStart;action.time.end+=action.heroStart-oldStart;
 action.returnStart=action.heroStart+action.heroPlayback+3*FPS+1;
 if(review){char trace[256];snprintf(trace,sizeof(trace),"NATIVE_RANGE hero=%d skill=%d native=%d home=%.2f cast=%.2f target=%d frames=%d",action.caster.type,action.caster.currentSkill,action.nativeRange,action.homeX,action.castX,enemyBodyX,action.approachFrames);reviewTrace(trace);}
}
void planNativeSkillContacts(){
 if(action.heroVisual)prepareNativeSkillRange();
 const auto forecastStarted=std::chrono::steady_clock::now();
 const auto savedTime=action.time;const auto savedContacts=action.contacts;
 const int savedSound=option.se;option.se=0;nativeSkillForecast=true;
 const int limit=action.heroStart+action.heroPlayback+3*FPS;
 {
 NativeSkillWorldScope forecastWorld;nativeSkillBatch=true;
 nativeSkillFrames.reserve(action.heroPlayback+3*FPS+1);
 for(action.time.elapsed=action.heroStart;action.time.elapsed<=limit;++action.time.elapsed){
  advanceNativeSkillObjects();
  NativeSkillFrame f;f.elapsed=action.time.elapsed;f.collisions=nativeSkill.collisions;f.spawned=nativeSkill.spawned;f.cursor=nativeSkill.cursor;f.launchCue=nativeSkill.launchCue;
  f.owner=ao[action.nativeCrewSummon?CREW:PLAYER];f.target=ao[ENEMY];
  for(int t=ENEMY;t<ENEMY+3;++t)if(ao[t].active)f.targets.push_back({t,ao[t]});
  for(int i=BULLET;i<ENEMY;++i)if(ao[i].active)f.objects.push_back({i,ao[i]});
  const bool empty=f.objects.empty();nativeSkillFrames.push_back(std::move(f));
  if(empty&&(action.nativeCrewProjectile||nativeSkill.scriptDoneAt>=0&&action.time.elapsed>=nativeSkill.scriptDoneAt&&ao[PLAYER].y>=nativeSkillObjectFloor))break;
 }
 nativeSkillBatch=false;
 }
 if(review&&(action.heroVisual||action.nativeCrewSummon)&&!action.visual.utility()){
  int width=-100000,height=-100000,joint=0;
  for(const auto& frame:nativeSkillFrames){const auto& a=frame.owner;for(const auto& entry:frame.targets){const auto& b=entry.second;if(a.ax<=0||a.ay<=0)continue;
   const int w=std::min(a.x+a.apx+a.ax,b.x+b.cpx+b.cx)-std::max(a.x+a.apx,b.x+b.cpx),h=std::min(a.y+a.apy+a.ay,b.y+b.cpy+b.cy)-std::max(a.y+a.apy,b.y+b.cpy);
   width=std::max(width,w);height=std::max(height,h);joint+=w>0&&h>0;
  }}
  char row[260];snprintf(row,sizeof(row),"NATIVE_GEOMETRY hero=%d skill=%d handler=%d weapon=%d/%d max_overlap=%d/%d joint=%d contacts=%d",action.caster.type,action.caster.currentSkill,action.caster.moveHandler,action.caster.equip[EQUIP_WEAPON].type,action.caster.equip[EQUIP_WEAPON].detail,width,height,joint,(int)nativeSkill.contacts.size());reviewTrace(row);
  if(nativeSkill.contacts.empty())if(const char* directory=getenv("CS_MERGE_REVIEW_PATH")){
   const auto name=std::string(directory)+"miss-"+std::to_string(action.caster.currentSkill)+"-"+std::to_string(damageNumberGroup)+".tsv";
   std::ofstream out(name);out<<"frame\tmotion\tx\ty\tapx\tapy\tax\tay\ttx\tty\tcpx\tcpy\tcx\tcy\tcast_x\tunit\tinitialized\n";
   for(const auto& f:nativeSkillFrames){const auto& a=f.owner;const auto& b=f.target;out<<f.elapsed<<'\t'<<a.motion<<'\t'<<a.x<<'\t'<<a.y<<'\t'<<a.apx<<'\t'<<a.apy<<'\t'<<a.ax<<'\t'<<a.ay<<'\t'<<b.x<<'\t'<<b.y<<'\t'<<b.cpx<<'\t'<<b.cpy<<'\t'<<b.cx<<'\t'<<b.cy<<'\t'<<action.castX<<'\t'<<nativeSkillObjectScale<<'\t'<<nativeSkill.ownerInitialized<<'\n';}
  }
 }
 if(action.heroVisual&&nativeSkill.scriptDoneAt>=0)action.heroPlayback=nativeSkill.scriptDoneAt-action.heroStart;
 option.se=savedSound;nativeSkillForecast=false;
 if(getenv("CS_RAIL_STORY_REVIEW")){
  int width=-100000,height=-100000;for(const auto& f:nativeSkillFrames)if(f.owner.ax>0){const auto& a=f.owner;const auto& b=f.target;width=std::max(width,(int)(std::min(a.x+a.apx+a.ax,b.x+b.cpx+b.cx)-std::max(a.x+a.apx,b.x+b.cpx)));height=std::max(height,(int)(std::min(a.y+a.apy+a.ay,b.y+b.cpy+b.cy)-std::max(a.y+a.apy,b.y+b.cpy)));}
  if(const char* dir=getenv("CS_CASTLE_REVIEW_PATH")){FILE* f=fopen((std::string(dir)+"phases.log").c_str(),"a");if(f){fprintf(f,"OBS native contacts wave=%d npc=%d hero=%d skill=%d contacts=%d spawned=%d melee_overlap=%d/%d\n",run.wave,combatEnemyNpc(),action.caster.type,action.caster.currentSkill,(int)nativeSkill.contacts.size(),nativeSkill.spawned,width,height);fclose(f);}}
 }
 // Stretch the recorded poses, projectiles and physical contacts together.
 // The forecast remains native; only playback time is expanded for readability.
 int playbackRelease=savedTime.release;
 if(!nativeSkill.physicalTargets&&action.index>=0&&run.shots[action.index].skillActive&&!nativeSkillFrames.empty()){
  const int begin=action.heroStart;
  const SkillContactPresentation::Timeline timeline(begin,std::max(begin+action.heroPlayback,nativeSkillFrames.back().elapsed),nativeSkill.contacts);
  for(auto& f:nativeSkillFrames)f.elapsed=timeline.frame(f.elapsed);
  for(auto& contact:nativeSkill.contacts)contact=timeline.frame(contact);
  playbackRelease=timeline.frame(savedTime.release);
  action.heroPlayback=timeline.frame(begin+action.heroPlayback)-begin;
 }
 const int end=nativeSkillFrames.empty()?savedTime.end:nativeSkillFrames.back().elapsed+30;
 action.contacts=nativeSkill.contacts;
 action.contactIndex=0;action.time=savedTime;action.time.end=std::max(savedTime.end,end);
 action.time.release=playbackRelease;
 if(action.heroVisual){if(!nativeSkillFrames.empty())action.returnFromX=nativeSkillFrames.back().owner.x*nativeSkillObjectScale;action.returnStart=std::max(action.heroStart+action.heroPlayback,nativeSkillFrames.empty()?0:nativeSkillFrames.back().elapsed);action.returnFrames=NativeActorTravel::duration(action.returnFromX,action.homeX,action.nativeWalkStep);action.time.end=std::max(action.time.end,action.returnStart+action.returnFrames);}
 action.time.impact=action.contacts.empty()?action.time.end:action.contacts.front();
 nativeSkill.world.assign(TOTALOBJECT,OBJECT());nativeSkill.collisions=0;nativeSkill.spawned=0;nativeSkill.cursor=-1;
 nativeSkillPlayback=true;nativeSkillFrame=0;nativeSkillPlayedFrame=-1;
 if(getenv("CS_CONTACT_SHARE_REVIEW")){char trace[240];snprintf(trace,sizeof(trace),"NATIVE_PLAN skill=%d frames=%d contacts=%d spawned=%d ms=%.3f object_bytes=%d world_count=%d",action.caster.currentSkill,(int)nativeSkillFrames.size(),(int)nativeSkill.contacts.size(),nativeSkill.spawned,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-forecastStarted).count(),(int)sizeof(OBJECT),TOTALOBJECT);reviewTrace(trace);}
}
void drawNativeSkillObjects(){
 bool visible=false;for(int i=BULLET;i<ENEMY;++i)visible=visible||nativeSkill.world[i].active;
 const bool boxes=review&&getenv("CS_NATIVE_COLLISION_TRACE");
 if(!visible&&!boxes)return;
 const auto drawStarted=std::chrono::steady_clock::now();
 int copied=0;
 {
 NativeSkillWorldScope scope(true,!(review&&getenv("CS_NATIVE_DRAW_FULL_WORLD")));copied=scope.sparse?(int)scope.slots.size():TOTALOBJECT;
 if(boxes){
  for(int t=ENEMY;t<ENEMY+3;++t)if(ao[t].active)MemRectFrameThick(PxlLeft(&ao[t])*nativeSkillObjectScale,-PxlUp(&ao[t])*nativeSkillObjectScale,ao[t].cx*nativeSkillObjectScale,ao[t].cy*nativeSkillObjectScale,0x65D6FF,2);
  for(int i=0;i<ENEMY;++i)if((i==PLAYER||i>=BULLET)&&ao[i].active&&ao[i].ax>0&&ao[i].ay>0)MemRectFrameThick((ao[i].x+ao[i].apx)*nativeSkillObjectScale,-(ao[i].y+ao[i].apy)*nativeSkillObjectScale,ao[i].ax*nativeSkillObjectScale,ao[i].ay*nativeSkillObjectScale,0xFFB45B,2);
 }
 const int origin=STATUSWIN_Y+(rh-4)*TSIZE+OBJIMGGAP-ry;
 for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){
  const OBJECT original=ao[i];OBJECT& o=ao[i];
  o.x=o.x*nativeSkillObjectScale-xOffset+rx;o.y=origin+o.y*nativeSkillObjectScale;
  if(o.moveHandler==BULLETBOOMERANGMOVE){o.icon=o.icon*nativeSkillObjectScale+rx;o.name=origin+o.name*nativeSkillObjectScale;}
  o.zoom*=nativeSkillObjectScale;
  DrawObj(&o);if(action.nativeCrewProjectile)skillAuditIcon(o.icon,(int)(original.x*nativeSkillObjectScale),(int)(-original.y*nativeSkillObjectScale));ao[i]=original;++skillObjectsDrawn;
 }
 }
 if(review&&getenv("CS_NATIVE_SKILL_PERF_REVIEW")){char trace[200];snprintf(trace,sizeof(trace),"NATIVE_DRAW skill=%d frame=%d copied=%d ms=%.3f",action.caster.currentSkill,action.time.elapsed,copied,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-drawStarted).count());reviewTrace(trace);}
}

#include "NativeMotionAudit.inc"
