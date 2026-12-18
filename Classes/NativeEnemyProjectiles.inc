// Replay original enemy projectile spawns and movement in one borrowed world.
// Only the turn model spends actions and applies the resulting contact budget.
namespace NativeEnemyProjectiles {
struct Frame {std::vector<std::pair<int,OBJECT>> objects;OBJECT owner={};int spawned=0;};
bool enabled=false;int spawned=0,moved=0,animated=0,unsupported=0,audioFrame=-1;
float scale=1;std::vector<Frame> frames;std::vector<int> contacts;std::vector<bool> landed;
struct Visual {int npc=0;float scale=1;std::vector<Frame> frames;};
std::vector<Visual> visuals;
std::vector<unsigned char> hit;
int currentFrame=0;
int collision(int index){
 if(index<=ENEMY||index>=NEUTRAL||!ao[index].active||hit[index])return 0;
 if(!AttackCrash(&ao[index],&ao[PLAYER])&&!ObjCrash(&ao[index],&ao[PLAYER]))return 0;
 hit[index]=1;contacts.push_back(currentFrame);landed.push_back(true);return PLAYER;
}
struct Scope {
 std::vector<OBJECT> saved=std::vector<OBJECT>(ao,ao+TOTALOBJECT);
 NativeSkillWorldScope auxiliary{false};
 int (*callback)(int)=nativeSkillObjectHit;float oldScale=nativeSkillObjectScale;
 int floor=nativeSkillObjectFloor,ceiling=nativeSkillObjectCeiling,sound=option.se;
 bool randomActive=nativeProjectileRandomActive;unsigned randomState=nativeProjectileRandomState;
 Scope(){std::fill(ao,ao+TOTALOBJECT,OBJECT());nativeSkillObjectHit=collision;option.se=0;}
 ~Scope(){std::copy(saved.begin(),saved.end(),ao);nativeSkillObjectHit=callback;nativeSkillObjectScale=oldScale;nativeSkillObjectFloor=floor;nativeSkillObjectCeiling=ceiling;option.se=sound;nativeProjectileRandomActive=randomActive;nativeProjectileRandomState=randomState;}
};
bool projectile(const OBJECT& o){
 switch(o.moveHandler){
 case STRAIGHTMOVE:case SLINGMOVE:case BULLET3WAYMOVE:case BULLET3WAYDIRMOVE:
 case SKELGUIDEMOVE:case CIRCLEMOVE:case BULLETGUIDEMOVE:case BULLETGUIDEDMOVE:
 case BULLETLASERMOVE:case BULLETBOMBMOVE:return true;
 default:return false;
 }
}
void move(OBJECT& o){
 const float x=o.x,y=o.y;const int motion=o.motion;
 switch(o.moveHandler){
 case STRAIGHTMOVE:
  o.x+=o.dx;o.y+=o.dy;++o.frame;InitMotion(&o);collision(GetObjFromPtr(&o));StraightMove(&o);break;
 case SLINGMOVE:InitMotion(&o);SlingMove(&o);break;
 case BULLET3WAYMOVE:InitMotion(&o);Bullet3wayMove(&o);break;
 case BULLET3WAYDIRMOVE:InitMotion(&o);Bullet3wayDirMove(&o);++o.frame;break;
 case SKELGUIDEMOVE:InitMotion(&o);SkelGuideMove(&o);break;
 case CIRCLEMOVE:InitMotion(&o);CircleMove(&o);break;
 case BULLETGUIDEMOVE:InitMotion(&o);BulletGuideMove(&o);break;
 case BULLETGUIDEDMOVE:InitMotion(&o);BulletGuidedMove(&o);break;
 case BULLETLASERMOVE:InitMotion(&o);BulletLaserMove(&o);break;
 case BULLETBOMBMOVE:InitMotion(&o);BulletBombMove(&o);break;
 default:++unsupported;o.active=false;break;
 }
 if(o.active){if(o.x!=x||o.y!=y)++moved;if(o.motion!=motion)++animated;collision(GetObjFromPtr(&o));}
}
}
void resetNativeEnemyProjectiles(){
 using namespace NativeEnemyProjectiles;
 enabled=false;visuals.clear();spawned=moved=animated=unsupported=0;audioFrame=-1;frames.clear();contacts.clear();landed.clear();hit.assign(TOTALOBJECT,0);
}
bool nativeEnemyProjectileLanded(int index){
 using namespace NativeEnemyProjectiles;
 return !enabled||(index>=0&&index<(int)landed.size()&&landed[index]);
}
static bool planOneNativeEnemyProjectiles(int npc,int cmf,bool lead=true){
 using namespace NativeEnemyProjectiles;
 // Boss-only native rigs already have their own contact playback.
 if(siegeActive||run.field.active||(NativeRig::species(npc)==ENEMY_FOGRA||NativeRig::species(npc)==ENEMY_BAHAMUT||NativeRig::species(npc)==ENEMY_MACHINE||NativeRig::species(npc)==ENEMY_SHIP||NativeRig::species(npc)>=ENEMY_CASTLE_BOSS1)||FograCombat::enabled)return false;
 const Layout l=layout();scale=monsterZoom(l,npc,cmf,lead);
 const float floor=l.ground+20*l.scale;
 const int approach=enemyTurn.phases.approach,attackEnd=approach+(int)enemyTurn.motion.size();
 const bool targetCastle=run.heroDown();
 {
 Scope scope;nativeProjectileRandomActive=true;nativeProjectileRandomState=(0x9e3779b9u^(unsigned)(npc*2654435761u)^(unsigned)(run.stage*1009+run.wave*131+run.monsterActionTurn*7919))|1u;nativeSkillObjectScale=scale;nativeSkillObjectFloor=(int)(-floor/scale);nativeSkillObjectCeiling=(int)(-DY*2/scale);
 OBJECT& target=ao[PLAYER];target=hero;target.active=true;target.dead=false;target.hp=target.maxhp=100000000;
 target.x=combatHeroHomeX(l)/scale;target.y=-floor/scale;target.cpx=-24*l.scale/scale;target.cpy=-76*l.scale/scale;target.cx=48*l.scale/scale;target.cy=76*l.scale/scale;
 if(targetCastle){const Box hull=portraitCastleBox(l);target.x=hull.x/scale;target.y=-hull.y/scale;target.cpx=target.cpy=0;target.cx=hull.w/scale;target.cy=hull.h/scale;}
 OBJECT& owner=ao[ENEMY];owner.active=true;owner.type=npc;owner.cmf=cmf;owner.zoom=1;owner.dirF=owner.dirX=LEFT;owner.target=PLAYER;owner.hp=owner.maxhp=100000000;owner.etc=enemyTurn.pattern.attack;
 owner.equip[EQUIP_WEAPON].type=EMPTY;
 const int limit=attackEnd+3*FPS;
 int previousMotion=-1,lastSpawn=-1;
 for(currentFrame=0;currentFrame<=limit;++currentFrame){
  const int local=currentFrame-approach;
  owner.x=enemyTurn.attackX/scale;owner.y=-floor/scale;
  if(local>=0&&local<(int)enemyTurn.motion.size()){
   owner.motion=enemyTurn.motion[local];owner.frame=local;InitMotion(&owner);
   if(owner.motion!=previousMotion){
    std::vector<unsigned char> active(NEUTRAL-ENEMY);for(int i=ENEMY;i<NEUTRAL;++i)active[i-ENEMY]=ao[i].active;
    EnemyMove_AddObj2(&owner);EnemyMove_AddObj(&owner);
    for(int i=ENEMY+1;i<NEUTRAL;++i)if(ao[i].active&&!active[i-ENEMY]){if(!projectile(ao[i])){ao[i].active=false;continue;}hit[i]=0;++spawned;lastSpawn=currentFrame;}
    previousMotion=owner.motion;
   }
  }
  Frame sample;sample.spawned=spawned;sample.owner=owner;bool active=false;
  for(int i=ENEMY+1;i<NEUTRAL;++i)if(ao[i].active){
   active=true;move(ao[i]);
   if(!ao[i].active&&!hit[i]){hit[i]=1;contacts.push_back(currentFrame);landed.push_back(false);}
   if(ao[i].active)sample.objects.push_back({i,ao[i]});
  }
  frames.push_back(std::move(sample));
  if(currentFrame>=attackEnd&&(!active||currentFrame>lastSpawn+2*FPS))break;
 }
 for(int i=ENEMY+1;i<NEUTRAL;++i)if(ao[i].active&&!hit[i]){hit[i]=1;contacts.push_back((int)frames.size()-1);landed.push_back(false);}
 }
 if(!spawned){frames.clear();return false;}
 enabled=true;
 std::vector<std::pair<int,bool>> sorted;for(size_t n=0;n<contacts.size();++n)sorted.push_back({contacts[n],landed[n]});
 std::stable_sort(sorted.begin(),sorted.end(),[](const std::pair<int,bool>& a,const std::pair<int,bool>& b){return a.first<b.first;});
 for(size_t n=0;n<sorted.size();++n){contacts[n]=sorted[n].first;landed[n]=sorted[n].second;}
 // Native misses spend their action but never receive an invisible HP payment.
 if(contacts.empty()){contacts.push_back((int)frames.size()-1);landed.push_back(false);}
 for(size_t n=1;n<contacts.size();++n)contacts[n]=std::max(contacts[n],contacts[n-1]+1);
 enemyTurn.contactDriven=true;enemyTurn.impacts=run.counterContacts.active()?run.counterContacts.frames:contacts;
 enemyTurn.hits=(int)enemyTurn.impacts.size();enemyTurn.time.impact=enemyTurn.impacts.front();
 enemyTurn.time.end=std::max(enemyTurn.time.end,std::max((int)frames.size(),enemyTurn.impacts.back()+12));
 enemyTurn.contactOriginX=enemyTurn.attackX/l.scale;enemyTurn.contactOriginY=0;
 if(run.counterContacts.active()){enemyTurn.hitsShown=run.counterContacts.delivered;enemyTurn.time.elapsed=enemyTurn.hitsShown?enemyTurn.impacts[enemyTurn.hitsShown-1]:0;enemyTurn.time.applied=enemyTurn.hitsShown>0;}
 if(review||getenv("CS_QA_ENEMY_PROJECTILES")){char out[240];snprintf(out,sizeof(out),"ENEMY_PROJECTILES npc=%d pattern=%d spawned=%d moved=%d contacts=%d unsupported=%d frames=%d",npc,enemyTurn.pattern.index,spawned,moved,(int)contacts.size(),unsupported,(int)frames.size());reviewTrace(out);}
 return true;
}
void nativeEnemyProjectileAudio(){
 using namespace NativeEnemyProjectiles;
 if(!enabled||frames.empty())return;
 const int end=std::min(enemyTurn.time.elapsed,(int)frames.size()-1);
 for(int f=audioFrame+1;f<=end;++f)if(frames[f].spawned>(f?frames[f-1].spawned:0)&&NativeRig::species(combatEnemyNpc())==ENEMY_SPACE2)PlayMusic(M_MACHINE);
 audioFrame=end;
}
static void drawNativeEnemyProjectileStream(const NativeEnemyProjectiles::Visual& visual){
 using namespace NativeEnemyProjectiles;
 const auto& frames=visual.frames;const float scale=visual.scale;
 if(frames.empty()||enemyTurn.time.elapsed>=(int)frames.size())return;
 const int frame=std::min(enemyTurn.time.elapsed,(int)frames.size()-1);
 const int origin=STATUSWIN_Y+(rh-4)*TSIZE+OBJIMGGAP-ry;
 // Drawing borrows only the objects that the native frame actually contains.
 std::vector<std::pair<int,OBJECT>> saved;
 saved.push_back({ENEMY,ao[ENEMY]});ao[ENEMY]=frames[frame].owner;
 for(const auto& entry:frames[frame].objects){saved.push_back({entry.first,ao[entry.first]});ao[entry.first]=entry.second;}
 const bool replay=nativeSkillObjectReplay;nativeSkillObjectReplay=true;
 for(const auto& entry:frames[frame].objects){OBJECT& o=ao[entry.first];o.x=o.x*scale-xOffset+rx;o.y=origin+o.y*scale;o.zoom*=scale;DrawObj(&o);}
 nativeSkillObjectReplay=replay;
 for(const auto& entry:saved)ao[entry.first]=entry.second;
}

bool planNativeEnemyProjectiles(int npc,int cmf){
 using namespace NativeEnemyProjectiles;
 const EnemyTurn original=enemyTurn;std::vector<Visual> collected;
 std::vector<std::pair<int,bool>> events;int totalSpawned=0,totalMoved=0,totalAnimated=0,totalUnsupported=0;
 const auto collect=[&](int who){
  totalSpawned+=spawned;totalMoved+=moved;totalAnimated+=animated;totalUnsupported+=unsupported;
  for(size_t n=0;n<contacts.size();++n)events.push_back({contacts[n],landed[n]});
  collected.push_back({who,scale,std::move(frames)});
 };
 const bool leadAlive=run.enemyHp>0&&(!run.tactical()||run.enemyDebuff[3]==0);
 if(leadAlive){
  if(planOneNativeEnemyProjectiles(npc,cmf))collect(npc);
  else for(int frame:original.impacts)events.push_back({frame,true});
 }
 if(run.groupCount>1)for(const auto& unit:run.monsterObjects)if(unit.hp>0&&(!run.tactical()||unit.debuff[3]==0)){
  const int who=run.memberNpc(unit.steps),body=enemyData[who*ENEMYDATASIZE+ENEMYDATA_CMF];
  if(cmfLoaded[body]!=body)CmfRead(body,body);
  resetNativeEnemyProjectiles();enemyTurn=original;
  enemyTurn.pattern=nativeEnemyPattern(who,body,0);enemyTurn.motion.clear();
  statusFrames(body,enemyTurn.pattern.attack,enemyTurn.motion,nullptr);
  enemyTurn.attackX=original.attackX-86*layout().scale*unit.steps;
  enemyTurn.homeX=original.homeX-86*layout().scale*unit.steps;
  enemyTurn.phases.begin(original.phases.approach,(int)enemyTurn.motion.size(),0,12);
  if(planOneNativeEnemyProjectiles(who,body,false))collect(who);
  else events.push_back({original.impacts.empty()?original.time.impact:original.impacts.front(),true});
 }
 enemyTurn=original;resetNativeEnemyProjectiles();
 if(collected.empty())return false;
 visuals=std::move(collected);enabled=true;spawned=totalSpawned;moved=totalMoved;animated=totalAnimated;unsupported=totalUnsupported;
 // Keep the primary stream available for exact native diagnostics.
 frames=visuals.front().frames;scale=visuals.front().scale;
 std::stable_sort(events.begin(),events.end(),[](const std::pair<int,bool>& a,const std::pair<int,bool>& b){return a.first<b.first;});
 for(const auto& event:events){contacts.push_back(event.first);landed.push_back(event.second);}
 for(size_t n=1;n<contacts.size();++n)contacts[n]=std::max(contacts[n],contacts[n-1]+1);
 enemyTurn.contactDriven=true;enemyTurn.impacts=run.counterContacts.active()?run.counterContacts.frames:contacts;
 enemyTurn.hits=(int)enemyTurn.impacts.size();enemyTurn.time.impact=enemyTurn.impacts.front();
 for(const auto& visual:visuals)enemyTurn.time.end=std::max(enemyTurn.time.end,(int)visual.frames.size());
 enemyTurn.time.end=std::max(enemyTurn.time.end,enemyTurn.impacts.back()+12);
 enemyTurn.contactOriginX=enemyTurn.attackX/layout().scale;enemyTurn.contactOriginY=0;
 if(run.counterContacts.active()){enemyTurn.hitsShown=run.counterContacts.delivered;enemyTurn.time.elapsed=enemyTurn.hitsShown?enemyTurn.impacts[enemyTurn.hitsShown-1]:0;enemyTurn.time.applied=enemyTurn.hitsShown>0;}
 return true;
}
void drawNativeEnemyProjectiles(){
 using namespace NativeEnemyProjectiles;
 if(!enabled||!enemyTurn.started||enemyTurn.complete)return;
 for(const auto& visual:visuals)drawNativeEnemyProjectileStream(visual);
}
