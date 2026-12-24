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
 int cursor=-1,spawned=0,collisions=0;bool hasObjects=false,contact=false;
} nativeSkill;
struct NativeSkillFrame {
 int elapsed=0,collisions=0,spawned=0,cursor=-1;
 OBJECT owner={},target={};
 std::vector<std::pair<int,OBJECT>> objects;
};
std::vector<NativeSkillFrame> nativeSkillFrames;
bool nativeSkillForecast=false,nativeSkillPlayback=false,nativeSkillBatch=false;
size_t nativeSkillFrame=0;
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
void resetNativeSkillObjects(){nativeSkill=NativeSkillReplay();nativeSkillFrames.clear();nativeSkillPlayback=false;nativeSkillFrame=0;}
bool nativeFlameObject(const OBJECT& o){return o.type==DIANA&&o.attack==DIANA_SKILL_FLAMER&&o.etc==-170;}
void spawnNativeFlame(){
 const int i=GetEmptyObject(BULLET);if(i<BULLET||i>=ENEMY)return;
 OBJECT& o=ao[i];o=OBJECT();o.active=true;o.type=DIANA;o.cmf=DIANA;o.attack=DIANA_SKILL_FLAMER;o.etc=-170;o.mom=PLAYER;o.target=ENEMY;o.dirF=ao[PLAYER].dirF;o.zoom=1;
 o.x=ao[PLAYER].x+DIR(o.dirF)*42*_2X;o.y=ao[PLAYER].y-40*_2X;
 const float dx=ao[ENEMY].x+ao[ENEMY].cpx+ao[ENEMY].cx*.5f-o.x,dy=ao[ENEMY].y+ao[ENEMY].cpy+ao[ENEMY].cy*.5f-o.y;
 const float length=std::max(1.f,std::sqrt(dx*dx+dy*dy)),speed=12*_2X;
 o.dx=dx/length*speed;o.dy=dy/length*speed;
 o.apx=-24;o.apy=-20;o.ax=48;o.ay=40;
}
bool nativeSkillContactAllowed(){
 const int skill=action.caster.currentSkill;
 if(skill<0||skill>=gTotalSkill)return true;
 const int maximum=SkillHitMax(skill);
 return maximum<=0||nativeSkill.collisions<maximum;
}
int nativeSkillCollision(int index){
 if(!nativeSkillContactAllowed())return 0;
 if(index<BULLET||index>=ENEMY||!ao[index].active)return 0;
 bool contact=AttackCrash(&ao[index],&ao[ENEMY])!=0;
 auto& path=nativeSkill.paths[index];const OBJECT& moving=ao[index];
 if(!contact&&active&&!nativeTitleIsolate&&!nativeRaidSkillRecording&&run.groupCount>1&&!siegeActive&&!run.field.active&&action.caster.currentSkill>=0&&moving.ax>0&&
    (moving.moveHandler==BULLETBOMBMOVE||moving.moveHandler==BULLETBOOMERANGMOVE)){
  // Native fast shots can cross a small formation body's entire width between
  // its two-frame collision checks. Test the actual recorded movement segments
  // with the unchanged authored attack box and the real target body.
  for(size_t p=0;p<path.size()&&!contact;++p){
   const auto start=path[p];const NativeSkillPoint end=p+1<path.size()?path[p+1]:NativeSkillPoint(moving);float when=0;
   // Sweep only the common, already-active authored box. An explosion's new
   // larger box must never be projected backwards along its earlier flight.
   const int left=std::max(start.apx,end.apx),top=std::max(start.apy,end.apy),right=std::min(start.apx+start.ax,end.apx+end.ax),bottom=std::min(start.apy+start.ay,end.apy+end.ay);
   if(start.ax>0&&start.ay>0&&end.ax>0&&end.ay>0&&right>left&&bottom>top&&SkillSweepContact::crossing(start.x,start.y,end.x,end.y,PxlLeft(&ao[ENEMY])-right,PxlUp(&ao[ENEMY])-bottom,PxlRight(&ao[ENEMY])-left,PxlDown(&ao[ENEMY])-top,when)){
    OBJECT probe=moving;probe.apx=left;probe.apy=top;probe.ax=right-left;probe.ay=bottom-top;probe.x=start.x+(end.x-start.x)*when;probe.y=start.y+(end.y-start.y)*when;
    contact=AttackCrash(&probe,&ao[ENEMY])!=0;
    if(contact&&moving.moveHandler==BULLETBOMBMOVE&&start.status==0){
     ao[index].x=probe.x;ao[index].y=probe.y;ao[index].status=0;ao[index].motion=start.motion;
    }
   }
  }
 }
 path.clear();path.push_back(NativeSkillPoint(moving));
 if(!contact)return 0;
 const bool repeating=ao[index].moveHandler==BULLETBOOMERANGMOVE||ao[index].moveHandler==BULLETLASERMOVE||ao[index].moveHandler==BULLETBOMBMOVE||ao[index].moveHandler==BULLETSATELLITEMOVE;
 if(nativeSkill.hit[index]&&(!repeating||action.time.elapsed-nativeSkill.lastHit[index]<MOTIONDIV))return 0;
 nativeSkill.hit[index]=1;nativeSkill.lastHit[index]=action.time.elapsed;
 nativeSkill.contact=true;++nativeSkill.collisions;ao[PLAYER].hitCount=nativeSkill.collisions;
 return ENEMY;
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
 if(!owner.active){owner=action.caster;owner.active=true;owner.dead=false;owner.target=ENEMY;owner.dirF=owner.dirX=siegeActive&&Siege::swapped?LEFT:RIGHT;
  owner.zoom=1.f;owner.hp=owner.maxhp=owner.ps[PS_HP]=10000;
 }
 // Forecast the same approach that is drawn. Using the last rendered idle
 // position made narrow targets miss forever despite the visible sword swing.
 const bool normalMelee=active&&!nativeTitleIsolate&&!run.field.active&&action.caster.type==ROBIN&&!action.visual.utility();
 const int partyHero=action.caster.type!=hero.type&&action.caster.type>=DIANA&&action.caster.type<=MAXX&&combatHeroAvailable(action.caster.type)?action.caster.type:-1;
 const int direction=siegeActive&&Siege::swapped?-1:1;
 const int partySeat=siegeActive&&partyHero>=1?Siege::heroSeat(!Siege::swapped,partyHero):partyHero;
 const int home=combatHeroHomeX(layout());
 const bool partySkill=partyHero>=1&&action.caster.attack>=ATTACK_SKILL&&!action.visual.utility();
 const int attackX=normalMelee?MergeCombat::meleeAttackX(home,enemyBodyX,action.time.elapsed-action.heroStart,action.heroPlayback,direction,s):partySkill?MergeCombat::partySkillX(home,enemyBodyX,partySeat,action.time.elapsed,action.heroStart,action.heroPlayback,direction,s):partyHero>=1?home-direction*(int)(MergeCombat::HeroRearSpacing*partySeat*s):allyBodyX;
 const bool starter=MergeCombat::starterAttack(action.caster.attack);
 const int starterHome=partyHero>=1?home-direction*(int)(MergeCombat::HeroRearSpacing*partySeat*s):home;
 const int elapsed=action.time.elapsed-action.heroStart;
 owner.x=(starter?MergeCombat::starterAttackX(starterHome,enemyBodyX,elapsed,action.heroPlayback,direction,s,action.caster.attack):attackX)/unit;
 owner.y=nativeSkillObjectFloor-(starter?MergeCombat::starterAttackLift(action.caster.attack,elapsed,action.heroPlayback,s)/unit:0);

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
 // Native homing/boomerang routines also consult the selected hero slot.
 if(owner.type!=PLAYER&&owner.type<TOTALCHAR)ao[owner.type]=owner;
}
void advanceNativeSkillObjects(){
 if(action.time.elapsed<action.heroStart)return;
 if(nativeSkillPlayback){
  if(nativeSkillFrames.empty())return;
  while(nativeSkillFrame+1<nativeSkillFrames.size()&&nativeSkillFrames[nativeSkillFrame+1].elapsed<=action.time.elapsed)++nativeSkillFrame;
  const auto& f=nativeSkillFrames[nativeSkillFrame];
  for(int i=nativeSkill.cursor+1;i<=f.cursor&&i<(int)action.heroSounds.size();++i)if(i>=0&&action.heroSounds[i]>0)playNativeSkillSound(action.heroSounds[i],"launch");
  for(int i=BULLET;i<ENEMY;++i)nativeSkill.world[i].active=false;
  if(f.elapsed<=action.time.elapsed)for(const auto& object:f.objects)nativeSkill.world[object.first]=object.second;
  nativeSkill.world[PLAYER]=f.owner;nativeSkill.world[ENEMY]=f.target;
  nativeSkill.collisions=f.collisions;nativeSkill.spawned=f.spawned;nativeSkill.cursor=f.cursor;
  return;
 }
 const int hf=action.time.elapsed-action.heroStart;if(hf<0)return;
 const int previousContacts=nativeSkill.collisions;
 bool active=false;nativeSkill.contact=false;nativeSkillObjectHit=nativeSkillCollision;
 {
  NativeSkillWorldScope scope(!nativeSkillBatch);nativeSkillAnchors();
  const int frame=std::min((int)action.heroMotion.size()-1,hf/MOTIONDIV);
  for(int f=nativeSkill.cursor+1;f<=frame;++f){
   const int event=f<(int)action.heroEvents.size()?action.heroEvents[f]:0;
   if(!nativeSkillForecast&&f<(int)action.heroSounds.size()&&action.heroSounds[f]>0)playNativeSkillSound(action.heroSounds[f],"launch");
   if(event==_ADDBULLET||event==_ADDBULLETROBIN||event==_ADDBOOMERANG||event==_ADDHEAL){
    ao[PLAYER].attackFrame=action.heroFirst+f+1;
    const int beforeFrame=ao[PLAYER].attackFrame;
    std::vector<unsigned char> was(ENEMY-BULLET);for(int i=BULLET;i<ENEMY;++i)was[i-BULLET]=ao[i].active;
    if(ao[PLAYER].type==DIANA&&ao[PLAYER].attack==DIANA_SKILL_FLAMER&&event==_ADDBULLET)spawnNativeFlame();
    else AddObject(&ao[PLAYER],event);
    for(int i=BULLET;i<ENEMY;++i)if(ao[i].active&&!was[i-BULLET]){
     nativeSkill.hit[i]=0;nativeSkill.lastHit[i]=-10000;++nativeSkill.spawned;nativeSkill.hasObjects=true;
     nativeSkill.paths[i].clear();nativeSkill.paths[i].push_back(NativeSkillPoint(ao[i]));
     // Satellite targets the enemy's current lane; the native object owns its beam.
     if(ao[i].moveHandler==BULLETSATELLITEMOVE)ao[i].y=ao[ENEMY].y;
     // Air Hunt's authored diagonal points above ground-level targets. Rotate
     // its real outbound/return trajectory toward the visible current body;
     // retain the native deceleration ratio and require actual box contact.
     if(ao[i].moveHandler==BULLETBOOMERANGMOVE&&ao[i].attack==MAXX_SKILL_AIR){
      auto& shot=ao[i];const float dx=ao[ENEMY].x+ao[ENEMY].cpx+ao[ENEMY].cx*.5f-shot.x,dy=ao[ENEMY].y+ao[ENEMY].cpy+ao[ENEMY].cy*.5f-shot.y;
      const float distance=std::max(1.f,std::sqrt(dx*dx+dy*dy)),speed=std::sqrt(shot.dx*shot.dx+shot.dy*shot.dy),deceleration=std::sqrt(shot.hp*shot.hp+shot.maxhp*shot.maxhp);
      float reach=0;for(float v=speed;v>0;v-=std::max(1.f,deceleration))reach+=v;
      const float gain=std::max(1.f,(distance+32)/std::max(1.f,reach));
      shot.dx=dx/distance*speed*gain;shot.dy=dy/distance*speed*gain;shot.hp=-dx/distance*deceleration*gain;shot.maxhp=-dy/distance*deceleration*gain;shot.etc=0;
     }
     // The rear hunter stands behind the captain. In siege the
     // exposed hull can be farther away than the authored short basic throw.
     // Aim that throw's outbound arc at the actual target, retaining its
     // acceleration ratio, vertical arc, native collisions and return owner.
     if((siegeActive||nativeRaidSkillRecording||(action.caster.type==MAXX&&combatHeroAvailable(MAXX)))&&ao[i].moveHandler==BULLETBOOMERANGMOVE&&ao[i].attack==ATTACK_NORMAL&&ao[i].etc==0){
      auto& shot=ao[i];const float sign=shot.dx<0?-1.f:1.f;
      float reach=0,velocity=shot.dx;
      for(int n=0;n<120&&velocity*sign>0;++n){reach+=velocity*sign;velocity+=shot.hp;}
      const float distance=(ao[ENEMY].x-shot.x)*sign;
      if(reach>0&&distance>reach){const float gain=std::min(4.f,(distance+24.f)/reach);shot.dx*=gain;shot.hp*=gain;}
     }
    }
    // The native guided barrage skips its unused events after missile30.
    if(ao[PLAYER].attackFrame>beforeFrame){f=std::min((int)action.heroMotion.size()-1,ao[PLAYER].attackFrame-action.heroFirst-1);action.time.elapsed=action.heroStart+(f+1)*MOTIONDIV;}
   }
   if(action.visual.utility()&&(event==_DIRECTHEAL||event==_ADDBUFF))nativeSkill.contact=true;
   nativeSkill.cursor=f;
  }
  for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){
   OBJECT* o=&ao[i];
   if(nativeFlameObject(*o)){
    o->x+=o->dx;o->y+=o->dy;++o->frame;nativeSkillCollision(i);
    if(o->frame>48)o->active=false;
    if(o->active)active=true;continue;
   }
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
  const bool basicSword=action.caster.type==ROBIN&&action.caster.attack==ATTACK_NORMAL;
  if(nativeSkillContactAllowed()&&(!basicSword||nativeSkill.collisions==0)&&!nativeSkill.hasObjects&&!action.visual.utility()&&hf<action.heroPlayback&&AttackCrash(&ao[PLAYER],&ao[ENEMY])&&action.time.elapsed-nativeSkill.lastHit[PLAYER]>=MOTIONDIV){
   nativeSkill.lastHit[PLAYER]=action.time.elapsed;nativeSkill.contact=true;++nativeSkill.collisions;ao[PLAYER].hitCount=nativeSkill.collisions;
  }
 }
 nativeSkillObjectHit=nullptr;
 if(nativeSkill.contact){
  const int arrived=action.visual.utility()?(nativeSkill.contacts.empty()?1:0):nativeSkill.collisions-previousContacts;
  for(int n=0;n<arrived;++n)nativeSkill.contacts.push_back(action.time.elapsed);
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
void planNativeSkillContacts(){
 const auto forecastStarted=std::chrono::steady_clock::now();
 const auto savedTime=action.time;const auto savedContacts=action.contacts;
 const int savedSound=option.se;option.se=0;nativeSkillForecast=true;
 const int limit=action.heroStart+action.heroPlayback+3*FPS;
 {
 NativeSkillWorldScope forecastWorld;nativeSkillBatch=true;
 nativeSkillFrames.reserve(action.heroPlayback+3*FPS+1);
 for(action.time.elapsed=action.heroStart;action.time.elapsed<=limit;++action.time.elapsed){
  advanceNativeSkillObjects();
  NativeSkillFrame f;f.elapsed=action.time.elapsed;f.collisions=nativeSkill.collisions;f.spawned=nativeSkill.spawned;f.cursor=nativeSkill.cursor;
  f.owner=ao[PLAYER];f.target=ao[ENEMY];
  for(int i=BULLET;i<ENEMY;++i)if(ao[i].active)f.objects.push_back({i,ao[i]});
  const bool empty=f.objects.empty();nativeSkillFrames.push_back(std::move(f));
  if(empty&&action.time.elapsed>=action.heroStart+action.heroPlayback)break;
 }
 nativeSkillBatch=false;
 }
 option.se=savedSound;nativeSkillForecast=false;
 if(getenv("CS_RAIL_STORY_REVIEW")){
  int width=-100000,height=-100000;for(const auto& f:nativeSkillFrames)if(f.owner.ax>0){const auto& a=f.owner;const auto& b=f.target;width=std::max(width,(int)(std::min(a.x+a.apx+a.ax,b.x+b.cpx+b.cx)-std::max(a.x+a.apx,b.x+b.cpx)));height=std::max(height,(int)(std::min(a.y+a.apy+a.ay,b.y+b.cpy+b.cy)-std::max(a.y+a.apy,b.y+b.cpy)));}
  if(const char* dir=getenv("CS_CASTLE_REVIEW_PATH")){FILE* f=fopen((std::string(dir)+"phases.log").c_str(),"a");if(f){fprintf(f,"OBS native contacts wave=%d npc=%d hero=%d skill=%d contacts=%d spawned=%d melee_overlap=%d/%d\n",run.wave,combatEnemyNpc(),action.caster.type,action.caster.currentSkill,(int)nativeSkill.contacts.size(),nativeSkill.spawned,width,height);fclose(f);}}
 }
 // Stretch the recorded poses, projectiles and physical contacts together.
 // The forecast remains native; only playback time is expanded for readability.
 int playbackRelease=savedTime.release;
 if(action.index>=0&&run.shots[action.index].skillActive&&!nativeSkillFrames.empty()){
  const int begin=action.heroStart;
  const SkillContactPresentation::Timeline timeline(begin,std::max(begin+action.heroPlayback,nativeSkillFrames.back().elapsed),nativeSkill.contacts);
  for(auto& f:nativeSkillFrames)f.elapsed=timeline.frame(f.elapsed);
  for(auto& contact:nativeSkill.contacts)contact=timeline.frame(contact);
  playbackRelease=timeline.frame(savedTime.release);
  action.heroPlayback=timeline.frame(begin+action.heroPlayback)-begin;
 }
 const int end=nativeSkillFrames.empty()?savedTime.end:nativeSkillFrames.back().elapsed+30;
 action.contacts=nativeSkill.contacts.empty()?savedContacts:nativeSkill.contacts;
 action.contactIndex=0;action.time=savedTime;action.time.end=std::max(savedTime.end,end);
 action.time.release=playbackRelease;
 action.time.impact=action.contacts.front();
 nativeSkill.world.assign(TOTALOBJECT,OBJECT());nativeSkill.collisions=0;nativeSkill.spawned=0;nativeSkill.cursor=-1;
 nativeSkillPlayback=true;nativeSkillFrame=0;
 if(getenv("CS_CONTACT_SHARE_REVIEW")){char trace[240];snprintf(trace,sizeof(trace),"NATIVE_PLAN skill=%d frames=%d contacts=%d spawned=%d ms=%.3f object_bytes=%d world_count=%d",action.caster.currentSkill,(int)nativeSkillFrames.size(),(int)nativeSkill.contacts.size(),nativeSkill.spawned,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-forecastStarted).count(),(int)sizeof(OBJECT),TOTALOBJECT);reviewTrace(trace);}
}
void drawNativeSkillObjects(){
 bool visible=false;for(int i=BULLET;i<ENEMY;++i)visible=visible||nativeSkill.world[i].active;
 if(!visible)return;
 const auto drawStarted=std::chrono::steady_clock::now();
 int copied=0;
 {
 NativeSkillWorldScope scope(true,!(review&&getenv("CS_NATIVE_DRAW_FULL_WORLD")));copied=scope.sparse?(int)scope.slots.size():TOTALOBJECT;
 const int origin=STATUSWIN_Y+(rh-4)*TSIZE+OBJIMGGAP-ry;
 for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){
  const OBJECT original=ao[i];OBJECT& o=ao[i];
  if(nativeFlameObject(o)){DrawEffect(EFFECT_FIRE0+(o.frame/2)%8,(int)(o.x*nativeSkillObjectScale),(int)(-o.y*nativeSkillObjectScale),o.dirF,o.dirF==RIGHT?-90:90,nativeSkillObjectScale);++skillObjectsDrawn;continue;}
  o.x=o.x*nativeSkillObjectScale-xOffset+rx;o.y=origin+o.y*nativeSkillObjectScale;
  o.icon=o.icon*nativeSkillObjectScale+rx;o.name=origin+o.name*nativeSkillObjectScale;
  o.zoom*=nativeSkillObjectScale;
  DrawObj(&o);ao[i]=original;++skillObjectsDrawn;
 }
 }
 if(review&&getenv("CS_NATIVE_SKILL_PERF_REVIEW")){char trace[200];snprintf(trace,sizeof(trace),"NATIVE_DRAW skill=%d frame=%d copied=%d ms=%.3f",action.caster.currentSkill,action.time.elapsed,copied,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-drawStarted).count());reviewTrace(trace);}
}
