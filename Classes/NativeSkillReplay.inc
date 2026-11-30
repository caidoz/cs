// Keep the paused legacy world intact while running its original object handlers.
// Movement retains authored pixel units; drawing applies the arena actor scale.
struct NativeSkillReplay {
 std::vector<OBJECT> world=std::vector<OBJECT>(TOTALOBJECT);
 std::vector<unsigned char> hit=std::vector<unsigned char>(TOTALOBJECT);
 std::vector<int> lastHit=std::vector<int>(TOTALOBJECT,-10000),contacts;
 int cursor=-1,spawned=0,collisions=0;bool hasObjects=false,contact=false;
} nativeSkill;
struct NativeSkillFrame {
 int elapsed=0,collisions=0,spawned=0,cursor=-1;
 OBJECT owner={},target={};
 std::vector<std::pair<int,OBJECT>> objects;
};
std::vector<NativeSkillFrame> nativeSkillFrames;
bool nativeSkillForecast=false,nativeSkillPlayback=false;
size_t nativeSkillFrame=0;
struct NativeSkillWorldScope {
 std::vector<OBJECT> saved;
 signed char savedBoomerang[PLAYERALL];
 int sequence=attackSequence,delay=attackDelay,savedTurn=turn;
 const decltype(skillMotion) motion=skillMotion;
 const decltype(skillStartFrame) start=skillStartFrame;
 const decltype(skillClosingFrame) end=skillClosingFrame;
 NativeSkillWorldScope():saved(ao,ao+TOTALOBJECT){
  std::memcpy(savedBoomerang,boomerangAway,sizeof(savedBoomerang));
  std::copy(nativeSkill.world.begin(),nativeSkill.world.end(),ao);nativeSkillObjectReplay=true;
  turn=PLAYER;
 }
 ~NativeSkillWorldScope(){
  std::copy(ao,ao+TOTALOBJECT,nativeSkill.world.begin());std::copy(saved.begin(),saved.end(),ao);
  std::memcpy(boomerangAway,savedBoomerang,sizeof(savedBoomerang));
  attackSequence=sequence;attackDelay=delay;skillMotion=motion;skillStartFrame=start;skillClosingFrame=end;
  turn=savedTurn;
  nativeSkillObjectReplay=false;
 }
};
void resetNativeSkillObjects(){nativeSkill=NativeSkillReplay();nativeSkillFrames.clear();nativeSkillPlayback=false;nativeSkillFrame=0;}
int nativeSkillCollision(int index){
 if(index<BULLET||index>=ENEMY||!ao[index].active)return 0;
 if(!AttackCrash(&ao[index],&ao[ENEMY]))return 0;
 const bool repeating=ao[index].moveHandler==BULLETBOOMERANGMOVE||ao[index].moveHandler==BULLETLASERMOVE||ao[index].moveHandler==BULLETBOMBMOVE;
 if(nativeSkill.hit[index]&&(!repeating||action.time.elapsed-nativeSkill.lastHit[index]<MOTIONDIV))return 0;
 nativeSkill.hit[index]=1;nativeSkill.lastHit[index]=action.time.elapsed;
 nativeSkill.contact=true;++nativeSkill.collisions;ao[PLAYER].hitCount=nativeSkill.collisions;
 return ENEMY;
}
void nativeSkillAnchors(){
 const float s=DX/640.f;
 nativeSkillObjectScale=PortraitGame::battleActorScale(DX,PortraitCastleArt::Sizes[18].w)*1.10f;
 const float unit=nativeSkillObjectScale;
 nativeSkillObjectFloor=-(layout().ground+4*s)/unit;
 nativeSkillObjectCeiling=-std::min(DY-140*s,layout().ground+280*s)/unit;
 OBJECT& owner=ao[PLAYER];
 //공성전의 상대 턴에는 왼쪽을 보고 쏜다. 방향이 RIGHT 로 고정돼 있으면 총탄과 검기가 반대로 날아간다.
 if(!owner.active){owner=action.caster;owner.active=true;owner.dead=false;owner.target=ENEMY;owner.dirF=owner.dirX=siegeActive&&Siege::swapped?LEFT:RIGHT;
  owner.zoom=1.f;owner.hp=owner.maxhp=owner.ps[PS_HP]=10000;
 }
 owner.x=allyBodyX/unit;owner.y=nativeSkillObjectFloor;
 owner.motion=action.heroMotion[std::max(0,std::min(nativeSkill.cursor,(int)action.heroMotion.size()-1))];
 InitMotion(&owner);
 OBJECT& target=ao[ENEMY];target.active=true;target.dead=false;target.type=combatEnemyNpc();target.cmf=enemyData[target.type*ENEMYDATASIZE+ENEMYDATA_CMF];
 target.hp=target.maxhp=100000000;target.x=enemyBodyX/unit;target.y=-enemyBodyY/unit;
 target.cpx=-24*s/unit;target.cpy=-38*s/unit;target.cx=48*s/unit;target.cy=76*s/unit;
 // Native homing/boomerang routines also consult the selected hero slot.
 if(owner.type!=PLAYER&&owner.type<TOTALCHAR)ao[owner.type]=owner;
}
void advanceNativeSkillObjects(){
 if(action.time.elapsed<action.heroStart)return;
 if(nativeSkillPlayback){
  if(nativeSkillFrames.empty())return;
  while(nativeSkillFrame+1<nativeSkillFrames.size()&&nativeSkillFrames[nativeSkillFrame+1].elapsed<=action.time.elapsed)++nativeSkillFrame;
  const auto& f=nativeSkillFrames[nativeSkillFrame];
  for(int i=nativeSkill.cursor+1;i<=f.cursor&&i<(int)action.heroSounds.size();++i)if(i>=0&&action.heroSounds[i]>0)PlayMusic(action.heroSounds[i]);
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
  NativeSkillWorldScope scope;nativeSkillAnchors();
  const int frame=std::min((int)action.heroMotion.size()-1,hf/MOTIONDIV);
  for(int f=nativeSkill.cursor+1;f<=frame;++f){
   const int event=f<(int)action.heroEvents.size()?action.heroEvents[f]:0;
   if(!nativeSkillForecast&&f<(int)action.heroSounds.size()&&action.heroSounds[f]>0)PlayMusic(action.heroSounds[f]);
   if(event==_ADDBULLET||event==_ADDBULLETROBIN||event==_ADDBOOMERANG||event==_ADDHEAL){
    ao[PLAYER].attackFrame=action.heroFirst+f+1;
    const int beforeFrame=ao[PLAYER].attackFrame;
    std::vector<unsigned char> was(ENEMY-BULLET);for(int i=BULLET;i<ENEMY;++i)was[i-BULLET]=ao[i].active;
    AddObject(&ao[PLAYER],event);
    for(int i=BULLET;i<ENEMY;++i)if(ao[i].active&&!was[i-BULLET]){
     nativeSkill.hit[i]=0;nativeSkill.lastHit[i]=-10000;++nativeSkill.spawned;nativeSkill.hasObjects=true;
     // Satellite targets the enemy's current lane; the native object owns its beam.
     if(ao[i].moveHandler==BULLETSATELLITEMOVE)ao[i].y=ao[ENEMY].y;
    }
    // The native guided barrage skips its unused events after missile30.
    if(ao[PLAYER].attackFrame>beforeFrame){f=std::min((int)action.heroMotion.size()-1,ao[PLAYER].attackFrame-action.heroFirst-1);action.time.elapsed=action.heroStart+(f+1)*MOTIONDIV;}
   }
   if(action.visual.utility()&&(event==_DIRECTHEAL||event==_ADDBUFF))nativeSkill.contact=true;
   nativeSkill.cursor=f;
  }
  for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){
   OBJECT* o=&ao[i];InitMotion(o);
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
   if(o->active)active=true;

  }
  // Melee uses the attack box authored in the current CMF motion, not a new shot.
  if(!nativeSkill.hasObjects&&!action.visual.utility()&&hf<action.heroPlayback&&AttackCrash(&ao[PLAYER],&ao[ENEMY])&&action.time.elapsed-nativeSkill.lastHit[PLAYER]>=MOTIONDIV){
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
 if(action.time.elapsed>=action.heroStart+action.heroPlayback+3*FPS){nativeSkill.world.assign(TOTALOBJECT,OBJECT());action.time.end=action.time.elapsed;}
}
// Record native movement and collisions once, then play those same frames.
// Knowing the complete contact list before the first hit lets integer shares
// add up exactly without an invisible catch-up payment at the end of a skill.
void planNativeSkillContacts(){
 const auto savedTime=action.time;const auto savedContacts=action.contacts;
 const int savedSound=option.se;option.se=0;nativeSkillForecast=true;
 const int limit=action.heroStart+action.heroPlayback+3*FPS;
 for(action.time.elapsed=action.heroStart;action.time.elapsed<=limit;++action.time.elapsed){
  advanceNativeSkillObjects();
  NativeSkillFrame f;f.elapsed=action.time.elapsed;f.collisions=nativeSkill.collisions;f.spawned=nativeSkill.spawned;f.cursor=nativeSkill.cursor;
  f.owner=nativeSkill.world[PLAYER];f.target=nativeSkill.world[ENEMY];
  for(int i=BULLET;i<ENEMY;++i)if(nativeSkill.world[i].active)f.objects.push_back({i,nativeSkill.world[i]});
  const bool empty=f.objects.empty();nativeSkillFrames.push_back(std::move(f));
  if(empty&&action.time.elapsed>=action.heroStart+action.heroPlayback)break;
 }
 option.se=savedSound;nativeSkillForecast=false;
 const int end=nativeSkillFrames.empty()?savedTime.end:nativeSkillFrames.back().elapsed+18;
 action.contacts=nativeSkill.contacts.empty()?savedContacts:nativeSkill.contacts;
 action.contactIndex=0;action.time=savedTime;action.time.end=std::max(savedTime.end,end);
 action.time.impact=action.contacts.front();
 nativeSkill.world.assign(TOTALOBJECT,OBJECT());nativeSkill.collisions=0;nativeSkill.spawned=0;nativeSkill.cursor=-1;
 nativeSkillPlayback=true;nativeSkillFrame=0;
}
void drawNativeSkillObjects(){
 NativeSkillWorldScope scope;
 const int origin=STATUSWIN_Y+(rh-4)*TSIZE+OBJIMGGAP-ry;
 for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){
  const OBJECT original=ao[i];OBJECT& o=ao[i];
  o.x=o.x*nativeSkillObjectScale-xOffset+rx;o.y=origin+o.y*nativeSkillObjectScale;
  o.icon=o.icon*nativeSkillObjectScale+rx;o.name=origin+o.name*nativeSkillObjectScale;
  o.zoom*=nativeSkillObjectScale;
  DrawObj(&o);ao[i]=original;++skillObjectsDrawn;
 }
}
