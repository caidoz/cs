#include "SkillAudioPresentation.h"
#include "SkillSweepContact.h"
#include "SkillBodyBarrier.h"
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
 std::vector<int> targetHit=std::vector<int>(TOTALOBJECT*5,0),lastTargetHit=std::vector<int>(TOTALOBJECT*5,-10000);
 int targetHits[5]={},seats[5]={-1,-1,-1,-1,-1};bool physicalTargets=false;
 signed char boomerang[PLAYERALL]={};
 int cursor=-1,nextScript=0,scriptDoneAt=-1,launchCue=0,spawned=0,collisions=0,bodyStops=0;bool hasObjects=false,hasContinuousBeam=false,contact=false,ownerInitialized=false,downBounce=false;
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
  if(copyWorld)std::memcpy(boomerangAway,nativeSkill.boomerang,sizeof(savedBoomerang));
  nativeSkillObjectReplay=true;
  turn=PLAYER;
 }
 ~NativeSkillWorldScope(){
  if(copyWorld){
   if(sparse){for(size_t n=0;n<slots.size();++n){const int i=slots[n];nativeSkill.world[i]=ao[i];ao[i]=saved[n];}}
   else{std::copy(ao,ao+TOTALOBJECT,nativeSkill.world.begin());std::copy(saved.begin(),saved.end(),ao);}
  }
  if(copyWorld){std::memcpy(nativeSkill.boomerang,boomerangAway,sizeof(savedBoomerang));std::memcpy(boomerangAway,savedBoomerang,sizeof(savedBoomerang));}
  attackSequence=sequence;attackDelay=delay;skillMotion=motion;skillStartFrame=start;skillClosingFrame=end;
  turn=savedTurn;
  nativeSkillObjectReplay=savedReplay;
 }
};
void resetNativeSkillObjects(){nativeSkill=NativeSkillReplay();nativeSkillFrames.clear();nativeSkillPlayback=false;nativeSkillFrame=0;nativeSkillPlayedFrame=-1;}
bool nativeSkillBodyPassage(){
 return action.index>=0&&action.index<(int)run.shots.size()&&
     (run.shots[action.index].area||run.areaShot(run.shots[action.index]));
}
void stopSingleTargetHeroAtBody(){
 if(!action.heroVisual||action.visual.utility()||nativeSkillBodyPassage())return;
 auto& owner=ao[PLAYER];if(!owner.active)return;
 const int direction=siegeActive&&Siege::swapped?-1:1;
 bool found=false;int boundary=0;
 for(int slot=0;slot<(nativeSkill.physicalTargets?5:1);++slot){
  auto& enemy=ao[ENEMY+slot];if(!enemy.active||enemy.dead||enemy.hp<=0||enemy.cx<=0)continue;
  const int edge=direction>0?PxlLeft(&enemy):PxlRight(&enemy);
  if(!found||direction*edge<direction*boundary){boundary=edge;found=true;}
 }
 if(!found)return;
 const int offset=(direction>0?PxlRight(&owner):PxlLeft(&owner))-owner.x;
 const int stopped=SkillBodyBarrier::position(owner.x,offset,boundary,direction,false);
 if(stopped!=owner.x){owner.x=stopped;++nativeSkill.bodyStops;}
}
bool nativeSkillContactAllowed(){
 if(nativeSkill.hasContinuousBeam)return true;
 const int skill=action.caster.currentSkill,maximum=skill>=0&&skill<gTotalSkill?SkillHitMax(skill):0;
 if(maximum<=0)return true;
 if(nativeSkill.physicalTargets){for(int seat:nativeSkill.seats)if(seat>=0&&seat<5&&nativeSkill.targetHits[seat]<maximum)return true;return false;}
 return nativeSkill.collisions<maximum;
}
int nativeSkillCollision(int index){
 if(!nativeSkillContactAllowed()||index<0||index>=ENEMY||!ao[index].active)return 0;
 const OBJECT moving=ao[index];auto& path=nativeSkill.paths[index];
 const bool repeat=moving.moveHandler==BULLETBOOMERANGMOVE||moving.moveHandler==BULLETLASERMOVE||moving.moveHandler==BULLETBOMBMOVE||moving.moveHandler==BULLETSATELLITEMOVE||index==PLAYER;
 const bool basicSword=index==PLAYER&&moving.type==ROBIN&&moving.attack==ATTACK_NORMAL;
 const int maximum=!nativeSkill.hasContinuousBeam&&action.caster.currentSkill>=0?SkillHitMax(action.caster.currentSkill):0;
 unsigned mask=0;int first=0;
 const bool area=action.index>=0&&action.index<(int)run.shots.size()&&run.areaShot(run.shots[action.index]);
 for(int slot=0;slot<(nativeSkill.physicalTargets?5:1);++slot){
  const int object=ENEMY+slot,seat=nativeSkill.physicalTargets?nativeSkill.seats[slot]:0;
  if(seat<0||seat>4||!ao[object].active||ao[object].dead)continue;
  if(!area&&nativeSkill.physicalTargets&&seat!=nativeSkill.seats[0])continue;
  const int key=index*5+seat;
  if((maximum>0&&nativeSkill.targetHits[seat]>=maximum)||(basicSword&&nativeSkill.targetHits[seat]>0)||
     (nativeSkill.targetHit[key]&&(!repeat||action.time.elapsed-nativeSkill.lastTargetHit[key]<MOTIONDIV)))continue;
  bool contact=AttackCrash(&ao[index],&ao[object])!=0;
  if(!contact&&moving.ax>0&&(index==PLAYER||index==CREW||(index>=BULLET&&index<ENEMY))){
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
bool nativeSkillImpactPoint(int seat,float& x,float& y){
 if(!nativeSkillPlayback||nativeSkillFrame>=nativeSkillFrames.size())return false;
 const auto& frame=nativeSkillFrames[nativeSkillFrame];
 for(const auto& entry:frame.targets){const int slot=entry.first-ENEMY;if(slot<0||slot>=5||nativeSkill.seats[slot]!=seat)continue;const auto& body=entry.second;
  const auto point=[&](const OBJECT& hit){if(hit.ax<=0||hit.ay<=0)return false;const int left=std::max(hit.x+hit.apx,body.x+body.cpx),right=std::min(hit.x+hit.apx+hit.ax,body.x+body.cpx+body.cx),top=std::max(hit.y+hit.apy,body.y+body.cpy),bottom=std::min(hit.y+hit.apy+hit.ay,body.y+body.cpy+body.cy);if(right<=left||bottom<=top)return false;x=(left+right)*.5f*nativeSkillObjectScale;y=-(top+bottom)*.5f*nativeSkillObjectScale;return true;};
  if(point(frame.owner))return true;for(const auto& hit:frame.objects)if(point(hit.second))return true;
 }return false;
}
void nativeSkillTargetBodies(const OBJECT& owner){
 const float unit=nativeSkillObjectScale;
 nativeSkill.physicalTargets=active&&!nativeTitleIsolate&&!nativeRaidSkillRecording&&!siegeActive&&!defenseOn()&&!run.field.active&&!skillEnemyAnchors.empty();
 if(nativeSkill.physicalTargets){
  auto targets=skillEnemyAnchors;
  // The formation front is the selected target, independently of the caster's
  // jump height or authored dash passing through that target. Corpses are absent.
  for(int slot=0;slot<5;++slot){nativeSkill.seats[slot]=-1;ao[ENEMY+slot]=OBJECT();if(slot>=(int)targets.size())continue;
   const auto& pose=targets[slot];OBJECT& body=ao[ENEMY+slot];body.active=true;body.mom=ENEMY+slot;body.type=pose.npc;body.cmf=pose.cmf;body.motion=pose.motion;body.dirF=pose.dir;body.hp=body.maxhp=100000000;body.zoom=pose.zoom/unit;
   body.x=pose.originX/unit;body.y=-pose.originY/unit;
   if(NativeRig::special(pose.npc)&&!pose.nativeRoot){float left,right,top,bottom;NativeRig::bounds(pose.npc,pose.cmf,left,right,top,bottom);bottom=NativeRig::groundBottom(pose.npc,pose.cmf);body.y+=bottom*pose.zoom/unit;}
   InitMotion(&body);
   // The turn game exposes every visible body/part, including legacy empty or
   // invulnerable CMF phases. These are separate rectangles, never a head-to-foot union.
   {const auto* visible=cmfMotionImgSize[pose.cmf]+pose.motion*4;const float ratio=pose.zoom/unit;
    body.cx=std::max(1,(int)(visible[2]*ratio));body.cy=std::max(1,(int)(visible[3]*ratio));body.cpx=(int)(-DIR(pose.dir)*visible[0]*ratio-pose.dir*body.cx);body.cpy=(int)(std::min(0,(int)visible[1])*ratio);
    if(NativeRig::species(pose.npc)==ENEMY_MACHINE){const float top=enemyDrawnTop(pose.npc,pose.cmf,pose.motion,0,1),bottom=NativeRig::groundBottom(pose.npc,pose.cmf,pose.motion);body.cpy=(int)(-top*ratio);body.cy=std::max(1,(int)((top-bottom)*ratio));}
   }
   nativeSkill.seats[slot]=pose.seat;
  }
  std::vector<std::pair<int,OBJECT>> ordered;
  for(int slot=0;slot<5;++slot)if(ao[ENEMY+slot].active)ordered.push_back({nativeSkill.seats[slot],ao[ENEMY+slot]});
  const int foot=nativeSkillObjectFloor;
  std::stable_sort(ordered.begin(),ordered.end(),[&](const std::pair<int,OBJECT>& a,const std::pair<int,OBJECT>& b){
   const auto grounded=[&](const OBJECT& o){return o.y+o.cpy<foot&&o.y+o.cpy+o.cy>foot-76*DX/640.f/unit;};
   if(grounded(a.second)!=grounded(b.second))return grounded(a.second);
   return a.second.x+a.second.cpx<b.second.x+b.second.cpx;
  });
  for(int slot=0;slot<5;++slot){ao[ENEMY+slot]=OBJECT();nativeSkill.seats[slot]=-1;if(slot<(int)ordered.size()){ao[ENEMY+slot]=ordered[slot].second;ao[ENEMY+slot].mom=ENEMY+slot;nativeSkill.seats[slot]=ordered[slot].first;}}
 }
}
void nativeSkillAnchors(){
 const float s=DX/640.f;
 nativeSkillObjectScale=combatActorZoom();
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
  if(!action.jumpPrelude.empty()){const auto& p=action.jumpPrelude.back();owner.y+=p.y;owner.status=p.status;owner.jumpFrame=p.jumpFrame;owner.dirY=p.dirY;owner.onTile=p.onTile;owner.mx=p.mx;owner.dx=p.dx;owner.pDx=p.pDx;}
 }


 if(nativeSkill.cursor<0)owner.motion=action.heroMotion.front();
 InitMotion(&owner);
 OBJECT& target=ao[ENEMY];target.active=true;target.dead=false;target.mom=ENEMY;target.type=combatEnemyNpc();if(run.groupCount>1)for(const auto& member:run.monsterObjects)if(member.hp>0){target.type=run.memberNpc(member.steps);break;}target.cmf=enemyData[target.type*ENEMYDATASIZE+ENEMYDATA_CMF];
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
   if(NativeRig::special(target.type)){float left,right,top,bottom;NativeRig::bounds(target.type,target.cmf,left,right,top,bottom);bottom=NativeRig::groundBottom(target.type,target.cmf);originY-=bottom*zoom;}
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
 nativeSkillObjectScale=combatActorZoom();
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
  if(ao[BULLET].active){nativeSkill.paths[BULLET].push_back(NativeSkillPoint(ao[BULLET]));FollowMove(&ao[BULLET]);}
  if(ao[BULLET].active)action.time.end=std::max(action.time.end,action.time.elapsed+18);
 }
 nativeSkillObjectHit=nullptr;
 for(int n=previous;n<nativeSkill.collisions;++n)nativeSkill.contacts.push_back(action.time.elapsed);
}
void advanceNativeCrewSummon(){
 nativeSkillObjectScale=combatActorZoom();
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
   nativeSkill.paths[i].push_back(NativeSkillPoint(object));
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
  NativeSkillWorldScope scope(!nativeSkillBatch);nativeSkillAnchors();stopSingleTargetHeroAtBody();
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
    std::vector<unsigned char> was(ENEMY-BULLET);for(int i=BULLET;i<ENEMY;++i)was[i-BULLET]=ao[i].active;
    AddObject(&ao[PLAYER],event);
    for(int i=BULLET;i<ENEMY;++i)if(ao[i].active&&!was[i-BULLET]){
     if(ao[i].moveHandler==BULLETLASERMOVE||ao[i].moveHandler==BULLETSATELLITEMOVE)nativeSkill.hasContinuousBeam=true;
     if(ao[PLAYER].type==DIANA&&ao[PLAYER].attack==ATTACK_NORMAL&&ao[i].moveHandler==BULLET3WAYMOVE&&ao[ENEMY].active){ao[i].target=ENEMY;GotoObj(&ao[ENEMY],&ao[i],4*_2X);ao[i].dirF=ao[i].dirX;}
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
  stopSingleTargetHeroAtBody();
  const bool down=action.caster.attack==ATTACK_DOWN;
  if(down&&!nativeSkill.downBounce&&ao[PLAYER].y<nativeSkillObjectFloor)nativeSkill.scriptDoneAt=-1;
  const bool casting=nativeSkill.scriptDoneAt<0||action.time.elapsed<nativeSkill.scriptDoneAt;
  if(down&&!casting&&!nativeSkill.downBounce){auto& owner=ao[PLAYER];owner.attack=0;owner.status=JUMP;owner.jumpFrame=(_JUMP2>>6)-1;owner.dirY=UP;owner.onTile=0;nativeSkill.downBounce=true;}
  if(casting||ao[PLAYER].y<nativeSkillObjectFloor||(down&&nativeSkill.downBounce&&ao[PLAYER].status==JUMP)){
   OBJECT& owner=ao[PLAYER];int motion=owner.motion;
   auto& ownerPath=nativeSkill.paths[PLAYER];ownerPath.push_back(NativeSkillPoint(owner));
   if(down&&casting&&owner.type==ROBIN)owner.attackFrame=action.time.elapsed-action.heroStart+1;
   if((owner.status==JUMP||owner.status==JUMP2||owner.status==JUMP3)&&owner.jumpFrame>=JUMPFRAME){owner.status=owner.status==JUMP2?THROUGH:owner.status==JUMP3?THROUGH2:FALL;owner.jumpFrame=0;owner.dirY=DOWN;}
   PlayerMove_SkillGravity(&owner,motion);
   if(casting)PlayerMove_SkillHorizontal(&owner,true,0,motion);else {owner.dx=0;owner.mx=false;if(motion>=0)owner.motion=motion;}owner.x+=owner.dx;owner.dx=std::abs(owner.dx);owner.y+=owner.dy;
   if(owner.y>=nativeSkillObjectFloor){owner.y=nativeSkillObjectFloor;owner.status=WALK;owner.onTile=TILE_BLOCK;owner.jumpFrame=0;if(down&&nativeSkill.scriptDoneAt<0){nativeSkill.scriptDoneAt=action.time.elapsed+1;nativeSkill.launchCue=M_KUNG;}}
   else owner.onTile=0;
   if(down&&casting&&owner.type==ROBIN){if(owner.y<nativeSkillObjectFloor)SetPlayerMotion(&owner);else owner.motion=action.heroMotion.front();}
   if(down&&nativeSkill.downBounce)owner.motion=owner.y>=nativeSkillObjectFloor?GetHeroLoopMotion(owner.cmf,HEROLOOP_NEUTRAL,0):owner.status==JUMP?(owner.type==ROBIN?PO_C0_JU0:owner.type==DIANA?PO_C1_JU0:PO_C2_JU0):(owner.type==ROBIN?PO_C0_JD0:owner.type==DIANA?PO_C1_JD0:PO_C2_JD0);
   InitMotion(&owner);
   stopSingleTargetHeroAtBody();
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
    case BULLETBOOMERANGMOVE:{
     const int owner=o->target,phase=o->etc;
     BulletBoomerangMove(o);
     if(!o->active&&phase==6&&owner==PLAYER&&action.caster.type==MAXX&&action.caster.attack==ATTACK_NORMAL){
      // The native catcher restores STOP0 and the held weapon. Its completion
      // must not restart the already-finished throw script.
      if(review){char row[240];snprintf(row,sizeof(row),"NATIVE_BOOMERANG_CATCH frame=%d owner=%d away=%d motion=%d recovery=%d",action.time.elapsed,owner,boomerangAway[owner],ao[owner].motion,nativeSkill.nextScript);reviewTrace(row);}
     }
     break;
    }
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
 if(!(action.caster.type==MAXX&&action.caster.attack==ATTACK_NORMAL)&&action.time.elapsed>=action.heroStart+action.heroPlayback+3*FPS){if(nativeSkillBatch)std::fill(ao,ao+TOTALOBJECT,OBJECT());else nativeSkill.world.assign(TOTALOBJECT,OBJECT());action.time.end=action.time.elapsed;}
}
// Record native movement and collisions once, then play those same frames.
// Knowing the complete contact list before the first hit lets integer shares
// add up exactly without an invisible catch-up payment at the end of a skill.
void prepareNativeSkillRange(float approachDistance=-1.f){
 const float unit=combatActorZoom(),s=DX/640.f;
 const int direction=siegeActive&&Siege::swapped?-1:1;
 int speed=1;float targetFront=enemyBodyX,ownerFront=0,castReach=0;
 const OBJECT unstartedOwner=nativeSkill.world[PLAYER];
 {NativeSkillWorldScope scope;auto& owner=ao[PLAYER];owner=action.caster;owner.moveHandler=PLAYERMOVE;owner.zoom=1.f;owner.dirF=owner.dirX=direction>0?RIGHT:LEFT;
  if(!action.heroMotion.empty())owner.motion=action.heroMotion.front();InitMotion(&owner);
  action.nativeRange=GetAttackRange(PLAYER);castReach=action.nativeRange;speed=std::max(1,GetSpeed(PLAYER));
  if(owner.type==ROBIN&&owner.attack==ATTACK_NORMAL){const OBJECT original=owner;int forward=0;
   // The request follows native WAIT/END branches, excluding skipped combo
   // poses from the first slash's reach. Match playback's
   // PLAYERMOVE weapon extension with the shared deeper contact inset.
   for(size_t f=0;f<action.heroMotion.size();++f){owner.motion=action.heroMotion[f];InitMotion(&owner);
    if(owner.ax>0&&owner.ay>0)forward=std::max(forward,direction>0?owner.apx+owner.ax:-owner.apx);
    if(f<action.heroEvents.size()&&(action.heroEvents[f]==_END||action.heroEvents[f]==_ENDTOFALL))break;
   }
   if(forward>0)castReach=forward-1-SkillBodyBarrier::ContactInset;
   owner=original;
  }
  nativeSkillObjectScale=unit;nativeSkillTargetBodies(owner);
  if(nativeSkill.physicalTargets&&ao[ENEMY].active){
   targetFront=(direction>0?PxlLeft(&ao[ENEMY]):PxlRight(&ao[ENEMY]))*unit;
   ownerFront=std::max(0,direction>0?PxlRight(&owner)-owner.x:owner.x-PxlLeft(&owner))*unit;
  }
 }
 // The range query is read-only. Leaving its active probe in the replay world
 // bypasses nativeSkillAnchors' first-frame placement at the actual cast point.
 nativeSkill.world[PLAYER]=unstartedOwner;
 const int party=action.caster.type!=hero.type&&combatHeroAvailable(action.caster.type)?(siegeActive?Siege::heroSeat(!Siege::swapped,action.caster.type):action.caster.type):0;
 action.homeX=combatHeroHomeX(layout())-direction*MergeCombat::HeroRearSpacing*party*s;
 // GetAttackRange is measured from the actor origin. Convert it to the gap
 // beyond that actor's CMF body edge; do not add the body extent a second time.
 const float range=action.caster.attack==ATTACK_DOWN?0.f:std::max(0.f,castReach*unit-ownerFront);
 const float distance=approachDistance>=0?approachDistance:std::max(0.f,direction*(targetFront-action.homeX)-ownerFront-range);
 action.castX=action.visual.utility()?action.homeX:action.homeX+direction*distance;action.returnFromX=action.castX;
 action.nativeWalkStep=speed*unit;action.approachFrames=NativeActorTravel::duration(action.homeX,action.castX,action.nativeWalkStep);
 const int oldStart=action.heroStart;action.heroStart=std::max(action.heroStart,action.approachFrames);
 if(action.caster.attack==ATTACK_DOWN){
  // All three heroes run to the target before rising, descend from the apex,
  // land their native impact pose, then use the original short jump rebound.
  const OBJECT unstarted=nativeSkill.world[PLAYER];
  const int priorFloor=nativeSkillObjectFloor;nativeSkillObjectFloor=0;
  {NativeSkillWorldScope scope;
   ao[PLAYER]=action.caster;OBJECT& p=ao[PLAYER];p.status=JUMP;p.jumpFrame=0;p.dirY=UP;p.y=0;p.attack=0;p.onTile=0;p.inTile=GROUND;p.dx=p.pDx=0;p.mx=false;
   for(int frame=0;frame<JUMPFRAME;++frame){int motion=p.motion;PlayerMove_SkillGravity(&p,motion);p.y+=p.dy;p.motion=p.type==ROBIN?PO_C0_JU0:p.type==DIANA?PO_C1_JU0:PO_C2_JU0;p.frame=frame;action.jumpPrelude.push_back(p);}
   auto& apex=action.jumpPrelude.back();apex.status=FALL;apex.jumpFrame=0;apex.dirY=DOWN;apex.attack=ATTACK_DOWN;apex.dy=0;
  }
  nativeSkill.world[PLAYER]=unstarted;nativeSkillObjectFloor=priorFloor;
  action.heroStart=std::max(action.heroStart,action.approachFrames+(int)action.jumpPrelude.size());action.jumpStart=action.heroStart-(int)action.jumpPrelude.size();
 }
action.time.release+=action.heroStart-oldStart;action.time.end+=action.heroStart-oldStart;
 action.returnStart=action.heroStart+action.heroPlayback+3*FPS+1;
 if(review){char trace[384];snprintf(trace,sizeof(trace),"NATIVE_RANGE hero=%d skill=%d native=%d home=%.2f cast=%.2f target=%d frames=%d target_front=%.2f owner_front=%.2f world_scale=%.4f body_gap=%.2f cast_reach=%.2f",action.caster.type,action.caster.currentSkill,action.nativeRange,action.homeX,action.castX,enemyBodyX,action.approachFrames,targetFront,ownerFront,unit,direction*(targetFront-action.castX)-ownerFront,castReach);reviewTrace(trace);}
}
void planNativeSkillContacts(){
 const auto forecastStarted=std::chrono::steady_clock::now();
 const auto request=action;auto savedTime=action.time;const auto savedContacts=action.contacts;
 const int savedSound=option.se;option.se=0;nativeSkillForecast=true;
 const bool checkReach=action.heroVisual&&!action.visual.utility()&&action.caster.attack!=ATTACK_DOWN;int rangePasses=0;float approachDistance=0;
 for(int attempt=0;attempt<(checkReach?3:1);++attempt){
 if(attempt){action=request;resetNativeSkillObjects();}
 if(action.heroVisual)prepareNativeSkillRange(checkReach?approachDistance:-1.f);
 savedTime=action.time;++rangePasses;
 const int limit=action.heroStart+action.heroPlayback+3*FPS;
 {
 NativeSkillWorldScope forecastWorld;nativeSkillBatch=true;
 nativeSkillFrames.reserve(action.heroPlayback+3*FPS+1);
 for(action.time.elapsed=action.heroStart;action.time.elapsed<=limit||(action.caster.type==MAXX&&action.caster.attack==ATTACK_NORMAL&&boomerangAway[PLAYER]);++action.time.elapsed){
  advanceNativeSkillObjects();
  NativeSkillFrame f;f.elapsed=action.time.elapsed;f.collisions=nativeSkill.collisions;f.spawned=nativeSkill.spawned;f.cursor=nativeSkill.cursor;f.launchCue=nativeSkill.launchCue;
  f.owner=ao[action.nativeCrewSummon?CREW:PLAYER];f.target=ao[ENEMY];
  for(int t=ENEMY;t<ENEMY+5;++t)if(ao[t].active)f.targets.push_back({t,ao[t]});
  for(int i=BULLET;i<ENEMY;++i)if(ao[i].active)f.objects.push_back({i,ao[i]});
  const bool empty=f.objects.empty();nativeSkillFrames.push_back(std::move(f));
  if(empty&&(action.nativeCrewProjectile||nativeSkill.scriptDoneAt>=0&&action.time.elapsed>=nativeSkill.scriptDoneAt&&ao[PLAYER].y>=nativeSkillObjectFloor&&(action.caster.attack!=ATTACK_DOWN||nativeSkill.downBounce)))break;
 }
 nativeSkillBatch=false;
 }
 // This is the same native motion/projectile forecast used for playback, not
 // a second movement model. Stay home only when its actual contacts reach the
 // front target (and every living recipient for an authored area attack).
 if(!checkReach||approachDistance<0)break;
 unsigned required=1,arrived=0;
 if(nativeSkill.physicalTargets){
  required=0;const bool area=action.index>=0&&action.index<(int)run.shots.size()&&run.shots[action.index].area;
  for(int slot=0;slot<5;++slot)if(nativeSkill.seats[slot]>=0&&(area||slot==0))required|=1u<<nativeSkill.seats[slot];
 }
 for(unsigned mask:nativeSkill.masks)arrived|=mask;
 if(!nativeSkill.contacts.empty()&&required&&(arrived&required)==required)break;
 approachDistance=-1;
 if(attempt==0){
  // Measure the smallest forward translation of the recorded native attack
  // paths that intersects each required body at the same height. Validate it
  // by replaying those same handlers; target-seeking paths are not translated
  // as a substitute for actually running their movement again.
  float shifts[5]={1e9f,1e9f,1e9f,1e9f,1e9f};const int direction=siegeActive&&Siege::swapped?-1:1;
  for(int seat=0;seat<5;++seat)if(arrived&(1u<<seat))shifts[seat]=0;
  for(auto& frame:nativeSkillFrames)for(auto& target:frame.targets){
   const int slot=target.first-ENEMY,seat=nativeSkill.physicalTargets?nativeSkill.seats[slot]:0;
   if(seat<0||!(required&(1u<<seat)))continue;auto& body=target.second;
   for(int object=-1;object<(int)frame.objects.size();++object){
    if(object<0&&(!frame.objects.empty()||(nativeSkill.scriptDoneAt>=0&&frame.elapsed>=nativeSkill.scriptDoneAt)))continue;
    const auto& hit=object<0?frame.owner:frame.objects[object].second;
    if(hit.ax<=0||hit.ay<=0||std::min(hit.y+hit.apy+hit.ay,PxlDown(&body))<=std::max(hit.y+hit.apy,PxlUp(&body)))continue;
    const int gap=direction>0?PxlLeft(&body)-(hit.x+hit.apx+hit.ax):(hit.x+hit.apx)-PxlRight(&body);
    if(gap>=0)shifts[seat]=std::min(shifts[seat],(float)(gap+1+SkillBodyBarrier::ContactInset));
   }
  }
  float shift=0;for(int seat=0;seat<5;++seat)if(required&(1u<<seat))shift=std::max(shift,shifts[seat]);
  if(shift>0&&shift<1e9f&&!nativeSkillFrames.empty()){
   auto& first=nativeSkillFrames.front();auto& body=first.target;auto& owner=first.owner;
   const float front=direction>0?PxlLeft(&body):PxlRight(&body),extent=direction>0?PxlRight(&owner)-owner.x:owner.x-PxlLeft(&owner);
   const float clearance=std::max(0.f,direction*(front-action.homeX/nativeSkillObjectScale)-extent+SkillBodyBarrier::ContactInset-1);
   approachDistance=std::min(shift,clearance)*nativeSkillObjectScale;
  }
 }
 }
 const int rawContacts=(int)nativeSkill.contacts.size(),authoredHits=action.heroVisual?HeroSkillStrength::hitCount(action.caster.currentSkill):0;
#ifdef GAMEDEBUG
 if(review&&getenv("CS_SINGLE_TARGET_BODY_REVIEW")&&action.heroVisual&&!action.visual.utility()){
  const bool area=nativeSkillBodyPassage();const int direction=siegeActive&&Siege::swapped?-1:1;int minimum=1000000;
  for(auto& f:nativeSkillFrames)for(auto& target:f.targets){auto& body=target.second;if(!body.active||body.dead||body.cx<=0)continue;
   const int boundary=direction>0?PxlLeft(&body):PxlRight(&body),front=direction>0?PxlRight(&f.owner):PxlLeft(&f.owner);
   minimum=std::min(minimum,direction*(boundary-front));
  }
  char row[240];snprintf(row,sizeof(row),"%s body barrier hero=%d skill=%d area=%d minimum_gap=%d stops=%d contacts=%d",area||minimum>=1-SkillBodyBarrier::ContactInset?"PASS":"FAIL",action.caster.type,action.caster.currentSkill,area?1:0,minimum,nativeSkill.bodyStops,(int)nativeSkill.contacts.size());reviewTrace(row);
 }
#endif
 if(action.heroVisual&&action.caster.attack==ATTACK_DOWN&&nativeSkill.physicalTargets&&nativeSkill.seats[0]>=0)for(auto& mask:nativeSkill.masks)mask&=1u<<nativeSkill.seats[0];
 SkillContactPresentation::limitContacts(nativeSkill.contacts,nativeSkill.masks,authoredHits);
 if(review){char row[300];snprintf(row,sizeof(row),"NATIVE_REACH hero=%d skill=%d passes=%d home=%.2f cast=%.2f declared=%d contacts=%d raw_contacts=%d authored_hits=%d total_pct=%d",action.caster.type,action.caster.currentSkill,rangePasses,action.homeX,action.castX,action.nativeRange,(int)nativeSkill.contacts.size(),rawContacts,authoredHits,HeroSkillStrength::totalPct(action.caster.currentSkill));reviewTrace(row);}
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
  if(const char* dir=getenv("CS_CASTLE_REVIEW_PATH")){FILE* f=fopen((std::string(dir)+"phases.log").c_str(),"a");if(f){fprintf(f,"OBS native contacts wave=%d npc=%d hero=%d skill=%d contacts=%d spawned=%d melee_overlap=%d/%d home=%.2f cast=%.2f range_passes=%d\n",run.wave,combatEnemyNpc(),action.caster.type,action.caster.currentSkill,(int)nativeSkill.contacts.size(),nativeSkill.spawned,width,height,action.homeX,action.castX,rangePasses);fclose(f);}}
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
 if(review&&action.caster.attack==ATTACK_DOWN){
  int apex=0,bounce=0,landing=-1;for(const auto& p:action.jumpPrelude)apex=std::min(apex,p.y);for(const auto& f:nativeSkillFrames){if(landing<0&&f.owner.y>=nativeSkillObjectFloor)landing=f.elapsed;if(landing>=0)bounce=std::min(bounce,f.owner.y-nativeSkillObjectFloor);}
  char line[300];snprintf(line,sizeof(line),"NATIVE_DOWN hero=%d approach=%d rise=%d descent=%d apex=%d landing=%d impact=%d bounce=%d return=%d",action.caster.type,action.approachFrames,JUMPFRAME,landing-action.heroStart,apex,landing>=0?0:1,action.contacts.empty()?-1:action.contacts.front(),bounce,action.returnFrames);reviewTrace(line);
  if(const char* folder=getenv("CS_MERGE_REVIEW_PATH")){
   std::ofstream out(std::string(folder)+"down-"+std::to_string(action.caster.type)+"-"+std::to_string(damageNumberGroup)+".tsv");out<<"frame\tphase\tx\ty\tmotion\n";
   for(size_t i=0;i<action.jumpPrelude.size();++i){const auto& p=action.jumpPrelude[i];out<<action.jumpStart+i<<'\t'<<(i<JUMPFRAME?"rise":"descent")<<'\t'<<action.castX/nativeSkillObjectScale<<'\t'<<p.y<<'\t'<<p.motion<<'\n';}
   for(const auto& f:nativeSkillFrames)out<<f.elapsed<<'\t'<<"impact-bounce"<<'\t'<<f.owner.x<<'\t'<<f.owner.y-nativeSkillObjectFloor<<'\t'<<f.owner.motion<<'\n';
  }
 }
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
  if(ao[PLAYER].active){const auto& p=ao[PLAYER];const auto* b=cmfMotionImgSize[p.cmf]+p.motion*4;const float w=b[2]*p.zoom,x=p.x-DIR(p.dirF)*b[0]*p.zoom-p.dirF*w;MemRectFrameThick(x*nativeSkillObjectScale,-(p.y+b[1]*p.zoom)*nativeSkillObjectScale,w*nativeSkillObjectScale,b[3]*p.zoom*nativeSkillObjectScale,0x74E59A,1);}
  for(int t=ENEMY;t<ENEMY+5;++t)if(ao[t].active)MemRectFrameThick(PxlLeft(&ao[t])*nativeSkillObjectScale,-PxlUp(&ao[t])*nativeSkillObjectScale,ao[t].cx*nativeSkillObjectScale,ao[t].cy*nativeSkillObjectScale,0x65D6FF,2);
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
