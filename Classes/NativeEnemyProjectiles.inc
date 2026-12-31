// Replay original enemy projectile spawns and movement in one borrowed world.
// Only the turn model spends actions and applies the resulting contact budget.
namespace NativeEnemyProjectiles {
struct Frame {std::vector<std::pair<int,OBJECT>> objects;OBJECT owner={};int spawned=0;};
bool enabled=false;int spawned=0,moved=0,animated=0,unsupported=0,audioFrame=-1;
int sourceSlot=ENEMY;bool nativeParts=false;unsigned targetsHit=0;
float scale=1;std::vector<Frame> frames;std::vector<int> contacts;std::vector<bool> landed;
struct Visual {int npc=0;float scale=1;std::vector<Frame> frames;int seat=0;bool nativeParts=false,fullAction=false;};
std::vector<Visual> visuals;
std::vector<unsigned char> hit;
std::vector<OBJECT> previous;
int currentFrame=0;
int collision(int index){
 if(index<ENEMY||index==sourceSlot||index>=NEUTRAL||!ao[index].active||hit[index])return 0;
 switch(ao[index].moveHandler){case BAHAMUTNECKMOVE:case DEBRIONARMMOVE:case SHIPSUBMOVE:case FOLLOWMOMMOVE:return 0;case BAHAMUTHEADMOVE:if(ao[index].etc!=BAHAMUT_HEAD_ATTACK)return 0;break;default:break;}
 for(int heroSlot=PLAYER;heroSlot<TOTALCHAR;++heroSlot){
  auto& target=ao[heroSlot];if(!target.active||target.dead)continue;
  bool contact=AttackCrash(&ao[index],&target)||ObjCrash(&ao[index],&target);
  if(!contact&&index<(int)previous.size()){
   const auto& a=previous[index];const auto& b=ao[index];const bool weapon=b.ax>0&&b.ay>0;
   const int left=std::max(weapon?a.apx:a.cpx,weapon?b.apx:b.cpx),top=std::max(weapon?a.apy:a.cpy,weapon?b.apy:b.cpy);
   const int right=std::min(weapon?a.apx+a.ax:a.cpx+a.cx,weapon?b.apx+b.ax:b.cpx+b.cx),bottom=std::min(weapon?a.apy+a.ay:a.cpy+a.cy,weapon?b.apy+b.ay:b.cpy+b.cy);float at=0;
   contact=right>left&&bottom>top&&SkillSweepContact::crossing(a.x,a.y,b.x,b.y,PxlLeft(&target)-right,PxlUp(&target)-bottom,PxlRight(&target)-left,PxlDown(&target)-top,at);
  }
  if(contact){targetsHit|=1u<<heroSlot;hit[index]=1;contacts.push_back(currentFrame);landed.push_back(true);return heroSlot;}
 }
 return 0;
}

struct Scope {
 std::vector<OBJECT> saved=std::vector<OBJECT>(ao,ao+TOTALOBJECT);
 NativeSkillWorldScope auxiliary{false};
 int (*callback)(int)=nativeSkillObjectHit;float oldScale=nativeSkillObjectScale;
 int floor=nativeSkillObjectFloor,ceiling=nativeSkillObjectCeiling,sound=option.se;
 bool randomActive=nativeProjectileRandomActive;unsigned randomState=nativeProjectileRandomState;
 int handle=drawHandle,sequenceClock=sequenceFrame;unsigned char bars[sizeof(bar)];
 decltype(robin.playtime) playClock=robin.playtime;
 decltype(effect) savedEffect=effect;
 Scope(){std::memcpy(bars,bar,sizeof(bar));std::fill(ao,ao+TOTALOBJECT,OBJECT());nativeSkillObjectHit=collision;option.se=0;}
 ~Scope(){effect=savedEffect;robin.playtime=playClock;std::memcpy(bar,bars,sizeof(bar));drawHandle=handle;sequenceFrame=sequenceClock;std::copy(saved.begin(),saved.end(),ao);nativeSkillObjectHit=callback;nativeSkillObjectScale=oldScale;nativeSkillObjectFloor=floor;nativeSkillObjectCeiling=ceiling;option.se=sound;nativeProjectileRandomActive=randomActive;nativeProjectileRandomState=randomState;}
};
void initializeShip(OBJECT& owner,bool casting){
 const int slot=GetObjFromPtr(&owner),x=owner.x;
 owner.moveHandler=SHIPMAINMOVE;owner.etc=SHIP_MOVEIN;owner.attackFrame=1;owner.frame=0;drawHandle=MD_BATTLE;ShipMainMove(&owner);
 owner.x=x;owner.dx=owner.dy=0;owner.hp=owner.maxhp=100000000;owner.status=0;owner.frame=0;
 const bool exposed=run.ship.active&&run.ship.target()==4;
 // The turn arena has one rail rather than the original jumping platforms.
 // Keep the authored cannon offsets and size, anchored to that same rail.
 owner.y=nativeSkillObjectFloor+(exposed?52*_2X:0);
 owner.etc=casting?(exposed?(enemyTurn.pattern.index==2?SHIP_GUIDESHOT:SHIP_LASER):SHIP_CANNONATTACK):(exposed?SHIP_WEAK:SHIP_NEUTRAL);
 owner.motion=exposed?PO_C28_WEAK0:PO_C28_N0;
 for(int i=slot-4;i<slot;++i){
  const int part=i-slot+4;ao[i].mom=slot;ao[i].hp=ao[i].maxhp=10000000;ao[i].etc=SHIP_NEUTRAL;
  ShipSubMove(&ao[i]);
  if(run.ship.active&&run.ship.cannon[part]<=0){ao[i].active=false;ao[i].etc=SHIP_CANNONBREAK;ao[i].motion=ao[i].attack+3;}
 }
 InitMotion(&owner);
}
float shipExtent(int npc,int cmf,bool rightSide){
 static std::map<int,std::pair<float,float>> cache;const auto found=cache.find(cmf);if(found!=cache.end())return rightSide?found->second.second:found->second.first;
 Scope scope;auto& owner=ao[ENEMY+4];owner.active=true;owner.type=npc;owner.cmf=cmf;owner.zoom=1;owner.drawHandler=ENEMYDRAW;owner.dirF=owner.dirX=LEFT;
 initializeShip(owner,false);float left=0,right=0;
 for(int i=ENEMY;i<=ENEMY+4;++i){auto& part=ao[i];part.motion=i==ENEMY+4?PO_C28_N0:part.attack;InitMotion(&part);left=std::min(left,(float)PxlLeft(&part));right=std::max(right,(float)PxlRight(&part));}
 cache[cmf]={left,right};return rightSide?right:left;
}
void move(OBJECT& o){
 const OBJECT before=o;const int slot=GetObjFromPtr(&o);
 if(previous.size()!=TOTALOBJECT)previous.resize(TOTALOBJECT);previous[slot]=before;
 // The original dispatcher owns speed, gravity, animation and child handlers.
 InitMotion(&o);collision(slot);
 MoveObj(&o);
 if(review&&getenv("CS_MONSTER_AUDIT_TRACE")&&currentFrame<12){char row[360];snprintf(row,sizeof(row),"ENEMY_OBJECT tick=%d slot=%d replay=%d handler=%d/%d motion=%d/%d x=%d/%d y=%d/%d dx=%d dy=%d frame=%d/%d target=%d mom=%d active=%d",currentFrame,slot,nativeSkillObjectReplay,before.moveHandler,o.moveHandler,before.motion,o.motion,before.x,o.x,before.y,o.y,o.dx,o.dy,before.frame,o.frame,o.target,o.mom,o.active);reviewTrace(row);}
 if(o.active){if(o.x!=before.x||o.y!=before.y)++moved;if(o.motion!=before.motion)++animated;collision(slot);}
}

}
float nativeShipExtent(int npc,int cmf,bool rightSide){return NativeEnemyProjectiles::shipExtent(npc,cmf,rightSide);}
void resetNativeEnemyProjectiles(){
 using namespace NativeEnemyProjectiles;
 enabled=false;visuals.clear();targetsHit=0;spawned=moved=animated=unsupported=0;audioFrame=-1;frames.clear();contacts.clear();landed.clear();hit.assign(TOTALOBJECT,0);previous.assign(TOTALOBJECT,OBJECT());
}
bool nativeEnemyProjectileLanded(int index){
 using namespace NativeEnemyProjectiles;
 return !enabled||(index>=0&&index<(int)landed.size()&&landed[index]);
}
NativeEnemyProjectiles::Frame nativeShipDisplayFrame(int npc,int cmf,float x,float floor,float scale){
 using namespace NativeEnemyProjectiles;
 if(enemyTurn.started&&!enemyTurn.complete)for(const auto& visual:visuals)if(visual.seat==0&&visual.npc==npc&&enemyTurn.time.elapsed<(int)visual.frames.size())return visual.frames[enemyTurn.time.elapsed];
 Scope scope;nativeSkillObjectScale=scale;nativeSkillObjectFloor=264*_2X;nativeSkillObjectCeiling=0;
 auto& owner=ao[ENEMY+4];owner.active=true;owner.type=npc;owner.cmf=cmf;owner.zoom=1;owner.drawHandler=ENEMYDRAW;owner.dirF=owner.dirX=LEFT;owner.x=x/scale;owner.y=nativeSkillObjectFloor;owner.target=PLAYER;owner.hp=owner.maxhp=100000000;
 initializeShip(owner,false);
 const float origin=nativeSkillObjectFloor+floor/scale;
 Frame frame;frame.owner=owner;frame.owner.y-=origin;
 for(int i=ENEMY;i<ENEMY+4;++i)if(ao[i].active){auto shown=ao[i];shown.y-=origin;frame.objects.push_back({i,shown});}
 return frame;
}
NativeEnemyProjectiles::Frame nativeMultipartDisplayFrame(int npc,int cmf,float x,float floor,float zoom){
 using namespace NativeEnemyProjectiles;
 if(enemyTurn.started&&!enemyTurn.complete)for(const auto& visual:visuals)if(visual.seat==0&&visual.npc==npc&&!visual.frames.empty())return visual.frames[std::min(enemyTurn.time.elapsed,(int)visual.frames.size()-1)];
 Scope scope;auto& body=ao[ENEMY];body.active=true;body.type=npc;body.cmf=cmf;body.zoom=1;body.drawHandler=ENEMYDRAW;body.dirF=body.dirX=LEFT;body.hp=body.maxhp=100000000;
 body.x=x/zoom;body.y=264*_2X+NativeRig::groundBottom(npc,cmf);
 if(NativeRig::species(npc)==ENEMY_BAHAMUT){BahamutReady(&body);for(int i=ENEMY+1;i<ENEMY+4;++i)BahamutNeckMove(&ao[i]);}
 else {const int ox=body.x,oy=body.y;drawHandle=MD_BATTLE;SetEnemy(&body);const int dx=ox-body.x,dy=oy-body.y;for(int i=ENEMY;i<=ENEMY+4;++i){ao[i].x+=dx;ao[i].y+=dy;}}
 body.motion=NativeRig::idle(npc,crewPos[npc*5]);
 const float origin=264*_2X+floor/zoom;Frame frame;frame.owner=body;frame.owner.y-=origin;
 for(int i=ENEMY+1;i<=ENEMY+4;++i){auto part=ao[i];part.y-=origin;frame.objects.push_back({i,part});}
 return frame;
}
static bool planOneNativeEnemyProjectiles(int npc,int cmf,bool lead=true,int attempt=0,bool bug=false){
 using namespace NativeEnemyProjectiles;
 // Fogra, siege and field combat retain their separate native playback.
 if(siegeActive||run.field.active||NativeRig::species(npc)==ENEMY_FOGRA||FograCombat::enabled)return false;
 frames.clear();contacts.clear();landed.clear();targetsHit=0;hit.assign(TOTALOBJECT,0);spawned=moved=animated=unsupported=0;
 const Layout l=layout();scale=monsterZoom(l,npc,cmf,lead||bug)*NormalEncounterGroups::scale(run.groupCount);
 float advance=1e9f;std::vector<int> melee,meleeStarts;std::vector<std::vector<int>> meleeWindows;std::vector<float> meleeAdvance;bool meleeOpen=false;
 const float floor=l.ground+20*l.scale;
 const int nativeFloor=264*_2X;const float nativeOrigin=nativeFloor+floor/scale;
 const int species=NativeRig::species(npc);nativeParts=!bug&&(species==ENEMY_BAHAMUT||species==ENEMY_CASTLE_BOSS1||species==ENEMY_SHIP);
 const int minimum=species==ENEMY_SHIP?52:species==ENEMY_BAHAMUT?(enemyTurn.pattern.index==2?57:31):species==ENEMY_CASTLE_BOSS1?336:species==ENEMY_DARKDRAGON?64:species==ENEMY_DRAGON1?112:species==ENEMY_MACHINE?36:0;
 if((int)enemyTurn.motion.size()<minimum){enemyTurn.motion.resize(minimum,NativeRig::idle(npc,crewPos[npc*5]));enemyTurn.phases.begin(enemyTurn.phases.approach,minimum,enemyTurn.phases.returnFrames,std::max(12,(int)enemyTurn.rest.size()));}
 const int approach=enemyTurn.phases.approach,attackEnd=approach+(int)enemyTurn.motion.size();
 const bool targetCastle=run.heroDown();
 {
 Scope scope;nativeProjectileRandomActive=true;nativeProjectileRandomState=(0x9e3779b9u^(unsigned)(npc*2654435761u)^(unsigned)(run.stage*1009+run.wave*131+run.monsterActionTurn*7919))|1u;nativeSkillObjectScale=scale;nativeSkillObjectFloor=nativeFloor;nativeSkillObjectCeiling=0;
 OBJECT& target=ao[PLAYER];target=hero;target.active=true;target.dead=false;target.hp=target.maxhp=100000000;
 target.x=combatHeroHomeX(l)/scale;target.y=nativeFloor;target.cpx=-24*l.scale/scale;target.cpy=-76*l.scale/scale;target.cx=48*l.scale/scale;target.cy=76*l.scale/scale;
 const auto targetBody=[](OBJECT& body){InitMotion(&body);const int bottom=body.cpy+body.cy;body.cpy=std::min((int)body.cpy,(int)(cmfMotionImgSize[body.cmf][body.motion*4+1]*body.zoom));body.cy=bottom-body.cpy;};
 if(!targetCastle){target.zoom=combatActorZoom()/scale;target.dirF=target.dirX=RIGHT;target.motion=GetHeroLoopMotion(target.cmf,HEROLOOP_NEUTRAL,0);targetBody(target);}
 target.nx=target.x;target.ny=target.y;
 if(!targetCastle)for(int h=DIANA;h<=MAXX;++h)if(combatHeroAvailable(h)&&run.heroAlive(h)){
  auto& member=ao[h];member=target;member.type=member.cmf=h;if(cmfLoaded[h]!=h)CmfRead(h,h);member.x=(combatHeroHomeX(l)-MergeCombat::HeroRearSpacing*h*l.scale)/scale;member.nx=member.x;member.motion=GetHeroLoopMotion(h,HEROLOOP_NEUTRAL,0);targetBody(member);
 }
 if(targetCastle){const Box hull=portraitCastleBox(l);target.x=hull.x/scale;target.y=nativeOrigin-hull.y/scale;target.cpx=target.cpy=0;target.cx=hull.w/scale;target.cy=hull.h/scale;}
 sourceSlot=species==ENEMY_SHIP&&!bug?ENEMY+4:ENEMY;
 OBJECT& owner=ao[sourceSlot];owner.active=true;owner.type=npc;owner.cmf=cmf;owner.zoom=1;owner.drawHandler=ENEMYDRAW;owner.str=run.enemyAttack;owner.dirF=owner.dirX=LEFT;owner.target=PLAYER;owner.hp=owner.maxhp=100000000;owner.etc=enemyTurn.pattern.attack;
 owner.equip[EQUIP_WEAPON].type=EMPTY;
 owner.moveHandler=ENEMYMOVETURN;owner.turnPosition=THERE;owner.currentSkill=std::max(0,enemyTurn.pattern.index);owner.inTile=GROUND;owner.onTile=TILE_BLOCK;owner.nx=owner.x=enemyTurn.attackX/scale;owner.ny=owner.y=nativeFloor;
 if(NativeRig::special(npc)&&!bug){owner.y+=NativeRig::groundBottom(npc,cmf);owner.ny=owner.y;}
 if(bug){ao[SOLDIER]=owner;ao[SOLDIER].active=false;AddObject(&owner,&ao[SOLDIER],ADDOBJ_BOSS3BUG);owner.x=enemyTurn.homeX/scale;owner.y=nativeFloor;owner.nx=owner.x;owner.ny=owner.y;owner.inTile=GROUND;owner.onTile=TILE_BLOCK;owner.turnPosition=THERE;owner.hp=owner.maxhp=100000000;InitMotion(&owner);}
 if(species==ENEMY_BAHAMUT){BahamutReady(&owner);owner.hp=owner.maxhp=100000000;owner.etc=BAHAMUT_FIRE+std::max(0,enemyTurn.pattern.index);ao[owner.mom].etc=BAHAMUT_HEAD_FIRE+std::max(0,enemyTurn.pattern.index);}
 if(species==ENEMY_CASTLE_BOSS1){
  const int x=owner.x,y=owner.y;drawHandle=MD_BATTLE;SetEnemy(&owner);const int dx=x-owner.x,dy=y-owner.y;
  for(int i=ENEMY;i<NEUTRAL;++i)if(ao[i].active){ao[i].x+=dx;ao[i].y+=dy;ao[i].hp=ao[i].maxhp=100000000;}
  owner.etc=enemyTurn.pattern.attack;owner.frame=0;
 }
 if(species==ENEMY_SHIP&&!bug)initializeShip(owner,true);
 if(species==ENEMY_DRAGON1){owner.moveHandler=ENEMYMOVE;owner.frame=1;}
 if(species==ENEMY_MACHINE){owner.moveHandler=MACHINEBOSSMOVE;owner.status=ROOF_LEFT;owner.etc=1+run.monsterActionTurn%2;owner.frame=0;owner.attack=owner.motion=PO_C25_W0_L;owner.attackFrame=PO_C25_A0_L;owner.jumpFrame=PO_C25_DASH_L;owner.dx=-8*_2X;owner.dy=0;}
 if(species==ENEMY_CASTLE_BOSS3&&!bug&&enemyTurn.pattern.attack!=CASTLEBOSS3_BOMB)owner.attackFrame=std::max(0,(int)std::round((owner.x-50*_2X-target.x)/(35.f*_2X)));
 const int bugLimit=bug?2*(int)std::ceil(std::abs(owner.x-target.x)/std::max(1,std::abs((int)owner.dx)))+120:0;
 const int limit=bug?bugLimit:attackEnd+3*FPS;
 int bugContact=-1;const int bugHome=owner.x;
 int lastSpawn=-1;bool nativeActionFinished=false;
 const int flightHomeX=owner.x,flightHomeY=owner.y;
 for(currentFrame=0;currentFrame<=limit;++currentFrame){
  robin.playtime=scope.playClock+currentFrame;
  const int local=currentFrame-approach;
  // Native AllMove visits high slots first. A shot created by its lower-slot
  // parent is drawn this tick and first moves on the next tick.
  for(int i=NEUTRAL-1;i>sourceSlot;--i)if(ao[i].active&&!(species==ENEMY_CASTLE_BOSS1&&ao[i].moveHandler==DEBRIONARMMOVE))move(ao[i]);
  if(bug){
   turn=sourceSlot;attackSequence=ATTACKSEQUENCE_ACTION;drawHandle=MD_BATTLE;MoveObj(&owner);
   if(bugContact<0)for(int h=PLAYER;h<TOTALCHAR;++h)if(ao[h].active&&!ao[h].dead&&ObjCrash(&owner,&ao[h])){bugContact=currentFrame;melee.push_back(currentFrame);targetsHit|=1u<<h;owner.turnPosition=COMING;owner.dirX=owner.dirF=RIGHT;owner.dx=std::abs(owner.dx);break;}
   if(bugContact>=0&&owner.x>=bugHome){owner.x=bugHome;owner.dx=0;}
  }else if(local>=0&&local<(int)enemyTurn.motion.size()){
   std::vector<unsigned char> was(NEUTRAL-ENEMY);for(int i=ENEMY;i<NEUTRAL;++i)was[i-ENEMY]=ao[i].active;
   turn=sourceSlot;attackSequence=ATTACKSEQUENCE_ACTION;drawHandle=MD_BATTLE;
   if(species==ENEMY_MACHINE){if(!nativeActionFinished){MachineBossMove(&owner);nativeActionFinished=!owner.active;}}
   else if(species==ENEMY_BAHAMUT)BahamutBodyMove(&owner);
   else if(species==ENEMY_CASTLE_BOSS1){
    // Airborne arena transit replaces room-wall planting. All four limbs stay
    // attached; their original attack controllers still emit the projectiles.
    const bool flying=local<128||local>=208;
    const float t=local<128?local/128.f:local>=208?std::max(0.f,1-(local-208)/128.f):1.f;
    const float ease=t*t*(3-2*t);
    owner.x=flightHomeX-(int)((60+enemyTurn.pattern.index*30)*l.scale/scale*ease);
    owner.y=flightHomeY-(int)((24+enemyTurn.pattern.index*24)*l.scale/scale*ease);
    if(flying){owner.etc=CASTLEBOSS1_BODY_NEUTRAL;owner.frame=local%32;}
    if(local==128){owner.etc=enemyTurn.pattern.attack;owner.frame=0;}
    for(int i=sourceSlot+1;i<=sourceSlot+4;++i){auto& limb=ao[i];limb.x=owner.x;limb.y=owner.y;
     if(flying||local==128){limb.frame=flying?local%32:0;limb.etc=local==128&&enemyTurn.pattern.index==2?(i-sourceSlot<=2?CASTLEBOSS1_UARM_BULLET:CASTLEBOSS1_DARM_BULLET):(i-sourceSlot<=2?CASTLEBOSS1_UARM_NEUTRAL:CASTLEBOSS1_DARM_NEUTRAL);}
     DebrionArmMove(&limb);
    }
    DebrionBodyMove(&owner);
    if(review&&(local==0||local==64||local==128||local==208||local==272||local==335)){
     bool attached=true;for(int i=sourceSlot+1;i<=sourceSlot+4;++i)attached=attached&&ao[i].x==owner.x&&ao[i].y==owner.y;
     char row[200];snprintf(row,sizeof(row),"DEBRION_FLIGHT frame=%d pattern=%d x=%d y=%d home_x=%d home_y=%d attached=%d",local,enemyTurn.pattern.index,owner.x,owner.y,flightHomeX,flightHomeY,attached);reviewTrace(row);
    }
   }
   else if(species==ENEMY_SHIP)ShipMainMove(&owner);
   else if(species==ENEMY_DRAGON1){
    if(!nativeActionFinished){const int y=owner.y;EnemyMove(&owner);owner.y=y;TileCheckY2(&owner);InitMotion(&owner);nativeActionFinished=owner.etc==DRAGON1_NEUTRAL&&local>0;}
   }
   else {if(owner.moveHandler==ENEMYMOVETURN){int weapon=0;for(int k=1;k<(int)enemyTurn.weaponStarts.size();++k)if(local>=enemyTurn.weaponStarts[k])weapon=k;const auto& pattern=weapon<(int)enemyTurn.weaponPatterns.size()?enemyTurn.weaponPatterns[weapon]:enemyTurn.pattern;owner.frame=local-(weapon<(int)enemyTurn.weaponStarts.size()?enemyTurn.weaponStarts[weapon]:0)+1;owner.etc=pattern.attack;owner.currentSkill=std::max(0,pattern.index);owner.turnPosition=THERE;}else if(owner.moveHandler==MOBIUSMOVE){owner.frame=1;owner.motion=PO_C38_NHEAD0+(local/4)%4;}MoveObj(&owner);if(species==ENEMY_DARKDRAGON&&local==0){owner.frame=1;owner.motion=PO_C38_NHEAD0;owner.dirX=RIGHT;owner.dx=0;}}
   if(species==ENEMY_MACHINE){
    const int desiredY=nativeFloor+(int)NativeRig::groundBottom(npc,cmf,owner.motion);
    const int correction=desiredY-owner.y;owner.y=desiredY;owner.dy=0;InitMotion(&owner);
    for(int i=ENEMY;i<NEUTRAL;++i)if(i!=sourceSlot&&ao[i].active&&!was[i-ENEMY])ao[i].y+=correction;
    if(review&&getenv("CS_MONSTER_AUDIT_TRACE")&&owner.active){char row[180];snprintf(row,sizeof(row),"MACHINE_BASE frame=%d motion=%d origin=%d bottom=%.1f floor=%d",currentFrame,owner.motion,owner.y,owner.y-NativeRig::groundBottom(npc,cmf,owner.motion),nativeFloor);reviewTrace(row);}
   }
   for(int i=ENEMY;i<NEUTRAL;++i)if(i!=sourceSlot&&ao[i].active&&!was[i-ENEMY]){if(!ao[i].moveHandler&&!ao[i].drawHandler){++unsupported;ao[i].active=false;continue;}hit[i]=0;++spawned;lastSpawn=currentFrame;}
   const auto inspect=[&](OBJECT& attack){
    if(attack.ax<=0||attack.ay<=0){meleeOpen=false;return;}
    if(!meleeOpen){meleeWindows.emplace_back();meleeStarts.push_back(currentFrame);meleeAdvance.push_back(1e9f);meleeOpen=true;}
    if(review&&getenv("CS_MONSTER_AUDIT_TRACE")&&local==53){char row[400];snprintf(row,sizeof(row),"ENEMY_BODY npc=%d frame=%d source=%d,%d,%d,%d,%d,%d hero=%d,%d,%d,%d,%d,%d type=%d cmf=%d active=%d dead=%d",npc,currentFrame,attack.x,attack.y,attack.apx,attack.apy,attack.ax,attack.ay,ao[PLAYER].x,ao[PLAYER].y,ao[PLAYER].cpx,ao[PLAYER].cpy,ao[PLAYER].cx,ao[PLAYER].cy,ao[PLAYER].type,ao[PLAYER].cmf,ao[PLAYER].active,ao[PLAYER].dead);reviewTrace(row);}
    bool contact=false;
    for(int h=PLAYER;h<TOTALCHAR;++h)if(ao[h].active&&!ao[h].dead){auto& body=ao[h];const bool hit=AttackCrash(&attack,&body)!=0;if(hit)targetsHit|=1u<<h;contact=contact||hit;if(attack.y+attack.apy<PxlDown(&body)&&attack.y+attack.apy+attack.ay>PxlUp(&body)){const float gap=(attack.x+attack.apx-PxlRight(&body))*scale+1.f;advance=std::min(advance,gap);if(gap>0)meleeAdvance.back()=std::min(meleeAdvance.back(),gap);}}
    if(contact){melee.push_back(currentFrame);meleeWindows.back().push_back(currentFrame);}
   };
   inspect(owner);
  }
  for(int i=sourceSlot-1;i>=ENEMY;--i)if(ao[i].active)move(ao[i]);
  Frame sample;sample.spawned=spawned;sample.owner=owner;sample.owner.y-=nativeOrigin;bool active=false;
  for(int i=ENEMY;i<NEUTRAL;++i)if(i!=sourceSlot&&ao[i].active){
   const bool part=ao[i].moveHandler==BAHAMUTNECKMOVE||ao[i].moveHandler==BAHAMUTHEADMOVE||ao[i].moveHandler==DEBRIONARMMOVE||ao[i].moveHandler==SHIPSUBMOVE;
   if(!part)active=true;
   if(ao[i].active&&ao[i].ax>0&&ao[i].ay>0&&ao[i].y+ao[i].apy<PxlDown(&target)&&ao[i].y+ao[i].apy+ao[i].ay>PxlUp(&target))advance=std::min(advance,(ao[i].x+ao[i].apx-PxlRight(&target))*scale+1.f);
   if(!ao[i].active&&!hit[i]){hit[i]=1;contacts.push_back(currentFrame);landed.push_back(false);}
   if(ao[i].active){OBJECT shown=ao[i];shown.y-=nativeOrigin;sample.objects.push_back({i,shown});}
  }
  frames.push_back(std::move(sample));
  if(bug&&bugContact>=0&&owner.x>=bugHome)break;
  if(bug)continue;
  if(currentFrame>=attackEnd&&(!active||currentFrame>lastSpawn+2*FPS))break;
 }
 for(int i=ENEMY+1;i<NEUTRAL;++i)if(ao[i].active&&!hit[i]){hit[i]=1;contacts.push_back((int)frames.size()-1);landed.push_back(false);}
 }
 const int authoredContacts=BossAttack::get(npc,run.monsterActionTurn,enemyTurn.pattern.index).hits*std::max(1,(int)enemyTurn.weaponStarts.size());
 const bool meleeAction=!spawned&&!bug&&!meleeWindows.empty()&&BossAttack::get(npc,run.monsterActionTurn,enemyTurn.pattern.index).hits<=1;
 bool missingStrike=false;
 if(meleeAction){
  contacts.clear();landed.clear();float required=0;
  for(size_t w=0;w<meleeWindows.size();++w){const bool hit=!meleeWindows[w].empty();contacts.push_back(hit?meleeWindows[w].front():meleeStarts[w]);landed.push_back(hit);if(!hit){missingStrike=true;required=std::max(required,meleeAdvance[w]);}}
  if(missingStrike)advance=required;
  const int wanted=std::max((int)meleeWindows.size(),BossAttack::get(npc,run.monsterActionTurn,enemyTurn.pattern.index).hits*std::max(1,(int)enemyTurn.weaponStarts.size()));
  for(int frame:MergeCombat::contactFrames(melee,wanted))if((int)contacts.size()<wanted&&std::find(contacts.begin(),contacts.end(),frame)==contacts.end()){contacts.push_back(frame);landed.push_back(true);}
 }else if((!spawned||bug)&&!melee.empty()){
  std::sort(melee.begin(),melee.end());melee.erase(std::unique(melee.begin(),melee.end()),melee.end());
  contacts=MergeCombat::contactFrames(melee,bug?1:std::max(1,authoredContacts));landed.assign(contacts.size(),true);
 }
 const bool reaches=std::find(landed.begin(),landed.end(),true)!=landed.end();
 const bool canApproach=!enemyTurn.walkDistance.empty()&&enemyTurn.walkDistance.back()>0;
 if(!bug&&(!reaches||missingStrike)&&canApproach&&attempt<2&&advance>0&&advance<1e8f){
  // Re-run native hitboxes at the deeper contact position. Integer actor
  // origins must not round the first authored strike back outside its target.
  enemyTurn.attackX-=advance+SkillBodyBarrier::ContactInset*scale;
  return planOneNativeEnemyProjectiles(npc,cmf,lead,attempt+1);
 }
 // An authored fan can miss with its outer rays. Its attack-strength budget
 // belongs to actual target contacts, not to off-screen projectile expiries.
 if(reaches&&!meleeAction)for(int i=(int)landed.size()-1;i>=0;--i)if(!landed[i]){landed.erase(landed.begin()+i);contacts.erase(contacts.begin()+i);}
 // Every projectile that physically lands contributes its own timed contact.
 // The model divides the turn's damage budget across these contacts; a pattern's
 // nominal hit count must not collapse an authored volley to one early payment.
 // Keep the existing saved contact journal's 120-entry bound, sampling the
 // complete real contact interval rather than stopping at its first frames.
 if(reaches&&!meleeAction){contacts=MergeCombat::contactFrames(contacts,120);landed.assign(contacts.size(),true);}
 if(review&&!reaches&&getenv("CS_MONSTER_ALL_ATTACKS_REVIEW"))if(const char* folder=getenv("CS_MERGE_REVIEW_PATH")){
  std::ofstream out(std::string(folder)+"monster-miss-"+std::to_string(npc)+"-"+std::to_string(enemyTurn.pattern.index)+".tsv");out<<"frame\tobject\tmotion\tx\ty\tapx\tapy\tax\tay\tcpx\tcpy\tcx\tcy\n";
  for(size_t f=0;f<frames.size();++f){const auto write=[&](int slot,const OBJECT& o){out<<f<<'\t'<<slot<<'\t'<<o.motion<<'\t'<<o.x<<'\t'<<o.y<<'\t'<<o.apx<<'\t'<<o.apy<<'\t'<<o.ax<<'\t'<<o.ay<<'\t'<<o.cpx<<'\t'<<o.cpy<<'\t'<<o.cx<<'\t'<<o.cy<<'\n';};write(ENEMY,frames[f].owner);for(const auto& o:frames[f].objects)write(o.first,o.second);}
 }
 enabled=true;
 std::vector<std::pair<int,bool>> sorted;for(size_t n=0;n<contacts.size();++n)sorted.push_back({contacts[n],landed[n]});
 std::stable_sort(sorted.begin(),sorted.end(),[](const std::pair<int,bool>& a,const std::pair<int,bool>& b){return a.first<b.first;});
 for(size_t n=0;n<sorted.size();++n){contacts[n]=sorted[n].first;landed[n]=sorted[n].second;}
 // Native misses spend their action but never receive an invisible HP payment.
 if(contacts.empty()){contacts.push_back((int)frames.size()-1);landed.push_back(false);}
 enemyTurn.contactDriven=true;enemyTurn.impacts=run.counterContacts.active()?run.counterContacts.frames:contacts;
 enemyTurn.hits=(int)enemyTurn.impacts.size();enemyTurn.time.impact=enemyTurn.impacts.front();
 enemyTurn.time.end=std::max(enemyTurn.time.end,std::max((int)frames.size(),enemyTurn.impacts.back()+12));
 enemyTurn.contactOriginX=enemyTurn.attackX/l.scale;enemyTurn.contactOriginY=0;
 if(run.counterContacts.active()){enemyTurn.hitsShown=run.counterContacts.delivered;enemyTurn.time.elapsed=enemyTurn.hitsShown?enemyTurn.impacts[enemyTurn.hitsShown-1]:0;enemyTurn.time.applied=enemyTurn.hitsShown>0;}
 if(review||getenv("CS_QA_ENEMY_PROJECTILES")){char out[300];snprintf(out,sizeof(out),"ENEMY_PROJECTILES npc=%d pattern=%d spawned=%d moved=%d contacts=%d unsupported=%d frames=%d target_mask=%u movable=%d",npc,enemyTurn.pattern.index,spawned,moved,(int)contacts.size(),unsupported,(int)frames.size(),targetsHit,canApproach);reviewTrace(out);}
 return true;
}
void nativeEnemyProjectileAudio(){
 using namespace NativeEnemyProjectiles;
 if(!enabled||frames.empty())return;
 const int end=std::min(enemyTurn.time.elapsed,(int)frames.size()-1);
 for(int f=audioFrame+1;f<=end;++f)if(frames[f].spawned>(f?frames[f-1].spawned:0)&&NativeRig::species(combatEnemyNpc())==ENEMY_SPACE2)PlayMusic(M_MACHINE);
 audioFrame=end;
}
static void drawNativeEnemyFrame(const NativeEnemyProjectiles::Frame& frame,float scale,int shipParts=0){
 const int origin=STATUSWIN_Y+(rh-4)*TSIZE+OBJIMGGAP-ry;
 const int root=frame.owner.moveHandler==SHIPMAINMOVE?ENEMY+4:ENEMY;
 std::vector<std::pair<int,OBJECT>> saved;saved.push_back({root,ao[root]});ao[root]=frame.owner;
 for(const auto& entry:frame.objects){saved.push_back({entry.first,ao[entry.first]});ao[entry.first]=entry.second;}
 const bool replay=nativeSkillObjectReplay;nativeSkillObjectReplay=true;
 for(const auto& entry:saved){auto& o=ao[entry.first];o.x=o.x*scale-xOffset+rx;o.y=origin+o.y*scale;o.zoom*=scale;}
 for(const auto& entry:frame.objects){
  const int handler=entry.second.moveHandler;const bool part=handler==SHIPSUBMOVE||handler==BAHAMUTHEADMOVE||handler==BAHAMUTNECKMOVE||handler==DEBRIONARMMOVE;
  if(shipParts==1&&!part||shipParts==2&&part)continue;
  OBJECT& o=ao[entry.first];if(o.drawHandler==ENEMYDRAW)EnemyDraw(&o);else DrawObj(&o);
 }
 nativeSkillObjectReplay=replay;for(const auto& entry:saved)ao[entry.first]=entry.second;
}
static void drawNativeEnemyProjectileStream(const NativeEnemyProjectiles::Visual& visual){
 if(visual.frames.empty()||enemyTurn.time.elapsed>=(int)visual.frames.size())return;
 drawNativeEnemyFrame(visual.frames[enemyTurn.time.elapsed],visual.scale,visual.nativeParts?2:0);
}

bool planNativeEnemyProjectiles(int npc,int cmf){
 using namespace NativeEnemyProjectiles;
 if(run.groupCount>1||!run.monsterObjects.empty()){
  const EnemyTurn original=enemyTurn;std::vector<Visual> collected;std::vector<std::pair<int,bool>> events;
  int elapsed=0,totalSpawned=0,totalMoved=0,totalAnimated=0,totalUnsupported=0;
  EnemyTurn::Walker resolved[3];for(int seat=0;seat<3;++seat)resolved[seat]=original.walkers[seat];
  // Seats further left are physically in front. Finish their full native
  // action and return before starting the next living actor.
  for(int seat=2;seat>=0;--seat){
   bool alive=seat==0?run.enemyHp>0&&(!run.tactical()||run.enemyDebuff[3]==0):false;
   for(const auto& unit:run.monsterObjects)if(unit.steps==seat&&unit.hp>0&&(!run.tactical()||unit.debuff[3]==0))alive=true;
   if(!alive)continue;
   auto& walker=resolved[seat];const int who=walker.npc,body=enemyData[who*ENEMYDATASIZE+ENEMYDATA_CMF];
   enemyTurn=original;enemyTurn.pattern=walker.pattern;enemyTurn.motion=walker.motion;enemyTurn.rest=walker.rest;enemyTurn.phases=walker.phases;enemyTurn.attackX=walker.target;enemyTurn.homeX=walker.home;
   if(seat>0){enemyTurn.weaponStarts.assign(1,0);enemyTurn.weaponPatterns.assign(1,walker.pattern);}
   enemyTurn.time.begin(walker.phases.end(),walker.phases.impact(),0,1);
   resetNativeEnemyProjectiles();
   const bool bug=run.broodBoss()&&run.groupCount==1&&seat>0;
   const bool native=planOneNativeEnemyProjectiles(who,body,seat==0,0,bug);
   walker.motion=enemyTurn.motion;
   walker.target=enemyTurn.attackX;
   walker.returnFrom=walker.target;const int lastPose=std::min((int)frames.size()-1,enemyTurn.phases.returnStart()-1);if(lastPose>=0&&frames[lastPose].owner.active)walker.returnFrom=frames[lastPose].owner.x*scale;
   // Reuse the same authored stride paths for the validated casting position.
   std::vector<int> inPose,backPose;std::vector<float> inDistance,backDistance;
   statusFrames(body,walker.pattern.approach,inPose,&inDistance);statusFrames(body,walker.pattern.back,backPose,&backDistance);
   walker.inbound=NativeActorTravel::walk(inPose,inDistance,std::max(0.f,walker.home-walker.target),layout().scale,enemyTravelMinimum());
   walker.outbound=NativeActorTravel::walk(backPose,backDistance,std::abs(walker.home-walker.returnFrom),layout().scale,enemyTravelMinimum());
   const int oldApproach=walker.phases.approach;
   if(bug){const int contact=contacts.empty()?0:contacts.front();walker.phases.begin(contact,1,std::max(0,(int)frames.size()-contact-1),12);}
   else walker.phases.begin(std::max(walker.inbound.ticks(),walker.pattern.approach!=enemyAttackPattern[who*ATTACKPATTERNTOTALDATASIZE]?(int)inPose.size():0),(int)walker.motion.size(),walker.outbound.ticks(),std::max(12,(int)walker.rest.size()));
   const int shift=bug?0:walker.phases.approach-oldApproach;
   walker.start=elapsed;
   if(native){
    for(size_t n=0;n<contacts.size();++n)events.push_back({elapsed+contacts[n]+shift,landed[n]});
    if(shift>0)frames.insert(frames.begin(),shift,Frame());else if(shift<0)frames.erase(frames.begin(),frames.begin()+std::min((int)frames.size(),-shift));
    frames.insert(frames.begin(),elapsed,Frame());collected.push_back({who,scale,std::move(frames),seat,nativeParts,bug});
    totalSpawned+=spawned;totalMoved+=moved;totalAnimated+=animated;totalUnsupported+=unsupported;
   }else events.push_back({elapsed+walker.phases.impact(),false});
   int end=elapsed+walker.phases.end();if(!collected.empty())end=std::max(end,(int)collected.back().frames.size());
   if(review){char row[260];snprintf(row,sizeof(row),"ENEMY_SEQUENCE seat=%d npc=%d start=%d approach=%d return=%d end=%d home=%.2f cast=%.2f contacts=%d landed=%d",seat,who,elapsed,elapsed+walker.phases.approach,elapsed+walker.phases.returnStart(),end,walker.home,walker.target,(int)contacts.size(),(int)std::count(landed.begin(),landed.end(),true));reviewTrace(row);}
   elapsed=end;
  }
  enemyTurn=original;for(int seat=0;seat<3;++seat)enemyTurn.walkers[seat]=resolved[seat];
  enemyTurn.attackX=resolved[0].target;
  enemyTurn.moves=std::abs(resolved[0].home-resolved[0].target)>.01f||std::abs(resolved[0].home-resolved[0].returnFrom)>.01f;
  resetNativeEnemyProjectiles();visuals=std::move(collected);enabled=true;spawned=totalSpawned;moved=totalMoved;animated=totalAnimated;unsupported=totalUnsupported;
  std::stable_sort(events.begin(),events.end(),[](const std::pair<int,bool>& a,const std::pair<int,bool>& b){return a.first<b.first;});
  for(const auto& e:events){contacts.push_back(e.first);landed.push_back(e.second);}
  if(contacts.empty()){contacts.push_back(0);landed.push_back(false);}
  enemyTurn.contactDriven=true;enemyTurn.impacts=run.counterContacts.active()?run.counterContacts.frames:contacts;enemyTurn.hits=(int)enemyTurn.impacts.size();
  enemyTurn.time.begin(std::max(elapsed,enemyTurn.impacts.back()+12),enemyTurn.impacts.front(),0,1);
  if(run.counterContacts.active()){enemyTurn.hitsShown=run.counterContacts.delivered;enemyTurn.time.elapsed=enemyTurn.hitsShown?enemyTurn.impacts[enemyTurn.hitsShown-1]:0;}
  return true;
 }
 if(!planOneNativeEnemyProjectiles(npc,cmf))return false;
 auto& walker=enemyTurn.walkers[0];walker.start=0;
 walker.returnFrom=enemyTurn.attackX;const int lastPose=std::min((int)frames.size()-1,enemyTurn.phases.returnStart()-1);if(lastPose>=0&&frames[lastPose].owner.active)walker.returnFrom=frames[lastPose].owner.x*scale;
 if(std::abs(walker.target-enemyTurn.attackX)>.01f||std::abs(walker.returnFrom-walker.target)>.01f){
  const int oldApproach=enemyTurn.phases.approach;
  walker.target=enemyTurn.attackX;
  enemyTurn.moves=std::abs(walker.target-walker.home)>.01f||std::abs(walker.returnFrom-walker.home)>.01f;
  std::vector<int> inPose,backPose;std::vector<float> inDistance,backDistance;
  statusFrames(cmf,enemyTurn.pattern.approach,inPose,&inDistance);statusFrames(cmf,enemyTurn.pattern.back,backPose,&backDistance);
  walker.inbound=NativeActorTravel::walk(inPose,inDistance,std::max(0.f,walker.home-walker.target),layout().scale,enemyTravelMinimum());
  walker.outbound=NativeActorTravel::walk(backPose,backDistance,std::abs(walker.home-walker.returnFrom),layout().scale,enemyTravelMinimum());
  enemyTurn.phases.begin(std::max(walker.inbound.ticks(),enemyTurn.prepares?(int)inPose.size():0),(int)enemyTurn.motion.size(),walker.outbound.ticks(),std::max(12,(int)enemyTurn.rest.size()));
  walker.phases=enemyTurn.phases;
  const int shift=enemyTurn.phases.approach-oldApproach;
  for(int& contact:contacts)contact+=shift;
  if(shift>0)frames.insert(frames.begin(),shift,Frame());else if(shift<0)frames.erase(frames.begin(),frames.begin()+std::min((int)frames.size(),-shift));
  enemyTurn.impacts=run.counterContacts.active()?run.counterContacts.frames:contacts;
  enemyTurn.time.impact=enemyTurn.impacts.front();
  enemyTurn.time.end=std::max(enemyTurn.phases.end(),(int)frames.size());
 }
 walker.phases=enemyTurn.phases;visuals.push_back({npc,scale,frames,0,nativeParts});
 return true;
}

void drawNativeEnemyProjectiles(){
 using namespace NativeEnemyProjectiles;
 if(!enabled||!enemyTurn.started||enemyTurn.complete)return;
 for(const auto& visual:visuals)drawNativeEnemyProjectileStream(visual);
}
// One timing transform for the complete native boss action: body, parts,
// projectiles, release cadence and physical damage all use the same clock.
void slowBossEnemyTurn(){
 if(run.counterContacts.active()||!(run.bossWave()||RegionalEncounter::bossOnly(combatEnemyNpc())))return;
 const auto poses=[](std::vector<int>& values){std::vector<int> out;out.reserve(values.size()*2);for(int value:values){out.push_back(value);out.push_back(value);}values=std::move(out);};
 const auto path=[&](NativeActorTravel::Walk& value){std::vector<float> out{0};for(size_t i=1;i<value.distance.size();++i){out.push_back(std::min(value.distance[i],std::max(value.distance[i-1]+1.f,(value.distance[i-1]+value.distance[i])*.5f)));out.push_back(value.distance[i]);}value.distance=std::move(out);poses(value.motion);};
 const auto phases=[](MergeCombat::EnemyPhases& p){p.approach*=2;p.attack*=2;p.returnFrames*=2;p.recovery*=2;};
 poses(enemyTurn.motion);poses(enemyTurn.walk);poses(enemyTurn.back);poses(enemyTurn.rest);phases(enemyTurn.phases);
 for(auto& w:enemyTurn.walkers){if(w.start>=0)w.start*=2;phases(w.phases);path(w.inbound);path(w.outbound);poses(w.motion);poses(w.rest);}
 const auto midpoint=[](OBJECT& a,const OBJECT& b){if(a.active&&b.active&&a.moveHandler==b.moveHandler){a.x=(a.x+b.x)/2;a.y=(a.y+b.y)/2;}};
 const auto stream=[&](std::vector<NativeEnemyProjectiles::Frame>& frames){
  std::vector<NativeEnemyProjectiles::Frame> out;out.reserve(frames.size()*2);
  for(size_t i=0;i<frames.size();++i){out.push_back(frames[i]);auto middle=frames[i];if(i+1<frames.size()){const auto& next=frames[i+1];midpoint(middle.owner,next.owner);for(auto& part:middle.objects)for(const auto& after:next.objects)if(part.first==after.first){midpoint(part.second,after.second);break;}}out.push_back(std::move(middle));}frames=std::move(out);
 };
 stream(NativeEnemyProjectiles::frames);for(auto& visual:NativeEnemyProjectiles::visuals)stream(visual.frames);
 if(FograCombat::enabled){
  std::vector<FograCombat::Frame> out;out.reserve(FograCombat::frames.size()*2);
  const auto blend=[](FograCombat::Sprite& a,const FograCombat::Sprite& b){a.x=(a.x+b.x)*.5f;a.y=(a.y+b.y)*.5f;};
  for(size_t i=0;i<FograCombat::frames.size();++i){const auto& f=FograCombat::frames[i];out.push_back(f);auto middle=f;if(i+1<FograCombat::frames.size()){const auto& next=FograCombat::frames[i+1];blend(middle.body,next.body);for(int j=0;j<2;++j)blend(middle.satellite[j],next.satellite[j]);if(middle.shots.size()==next.shots.size())for(size_t j=0;j<middle.shots.size();++j)blend(middle.shots[j],next.shots[j]);if(middle.beam.active&&next.beam.active){middle.beam.left=(middle.beam.left+next.beam.left)*.5f;middle.beam.top=(middle.beam.top+next.beam.top)*.5f;}}out.push_back(std::move(middle));}FograCombat::frames=std::move(out);for(int& t:FograCombat::physicalContacts)t*=2;FograCombat::impact*=2;
 }
 for(int& t:NativeEnemyProjectiles::contacts)t*=2;for(int& t:enemyTurn.impacts)t*=2;
 enemyTurn.time.end*=2;enemyTurn.time.release*=2;enemyTurn.time.impact*=2;
 if(review){char row[160];snprintf(row,sizeof(row),"BOSS_HALF_SPEED npc=%d frames=%d contacts=%d",combatEnemyNpc(),enemyTurn.time.end,enemyTurn.hits);reviewTrace(row);}
}
