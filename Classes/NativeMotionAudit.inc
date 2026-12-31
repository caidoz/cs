// Read-only, isolated audit of live loaded native tables and original handlers.
void nativeMotionAudit(){
 static bool done=false;if(done)return;done=true;
 int issues=0,rows=0,flights=0,steps=0;const auto saved=nativeSkill;
 const int sound=option.se;option.se=0;
 const char* folder=getenv("CS_MERGE_REVIEW_PATH");if(!folder)return;
 std::ofstream table(std::string(folder)+"status-motion.tsv");
 table<<"npc\tcmf\tpattern\tphase\tstatus\tframe\tmotion\tdx\tdy\n";
 {NativeSkillWorldScope speedWorld;
 for(int h=0;h<dx_walk_COUNT;++h){ao[CREW]=OBJECT();ao[CREW].type=h;ao[CREW].equip[EQUIP_BOOTS].type=EMPTY;if(GetSpeed(CREW)!=std::max(1,dx_walk[h]/(2*MOTIONDIV)))++issues;}
 for(int npc=ENEMY_SNAIL;npc<enemyData_COUNT/ENEMYDATASIZE;++npc){
  const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmf<0||cmf>=MAXCMF)continue;
  if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  for(int pattern=0;pattern<3;++pattern)for(int phase=GOING;phase<=COMING;++phase){
   const int status=enemyAttackPattern[npc*ATTACKPATTERNTOTALDATASIZE+2+pattern*ATTACKPATTERNDATASIZE+phase-GOING];
   if(status<0||status>=MAXSTATUS)continue;const auto* st=cmf_status_data[cmf][status];if(!st||st[0]<=0||st[0]>4096)continue;
   for(int frame=0;frame<st[0];++frame){const int motion=st[2+frame];
    if(motion<0||motion>=cmf_m_cnt[cmf]){++issues;continue;}
    ao[CREW]=OBJECT();ao[CREW].type=npc;ao[CREW].cmf=cmf;ao[CREW].etc=status;ao[CREW].frame=frame;
    const int raw=st[2+st[0]+frame];const int speed=std::abs(raw>=120?(raw-120)*_2X:raw>=100?(raw-100)*_2X:raw);
    if(GetSpeed(CREW)!=speed)++issues;
    table<<npc<<'\t'<<cmf<<'\t'<<pattern<<'\t'<<phase<<'\t'<<status<<'\t'<<frame<<'\t'<<motion<<'\t'<<st[2+st[0]+frame]<<'\t'<<st[2+2*st[0]+frame]<<'\n';++rows;
   }
  }
 }
 }
 {
  NativeSkillWorldScope rangeWorld;
  std::ofstream ranges(std::string(folder)+"hero-ranges.tsv");ranges<<"hero\tattack\tskill\tfirst\tlast\texpected\tactual\n";
  for(int h=ROBIN;h<=MAXX;++h){
   if(cmfLoaded[h]!=h)CmfRead(h,h);
   const auto* first=h==ROBIN?robinSkillStartFrame:h==DIANA?dianaSkillStartFrame:maxxSkillStartFrame;
   const auto* last=h==ROBIN?robinSkillClosingFrame:h==DIANA?dianaSkillClosingFrame:maxxSkillClosingFrame;
   const auto* script=h==ROBIN?robinSkillMotion:h==DIANA?dianaSkillMotion:maxxSkillMotion;
   const int count=h==MAXX?maxxSkillStartFrame_COUNT:h==DIANA?dianaSkillStartFrame_COUNT:robinSkillStartFrame_COUNT;
   const int scriptRows=(h==MAXX?maxxSkillMotion_COUNT:h==DIANA?dianaSkillMotion_COUNT:robinSkillMotion_COUNT)/4;
   for(int attack=ATTACK_NORMAL;attack<count;++attack){
    OBJECT& actor=ao[PLAYER];actor=OBJECT();actor.type=actor.cmf=h;actor.zoom=1;actor.attack=attack;actor.currentSkill=CombatSkill::nativeSkill(h,attack);actor.equip[EQUIP_WEAPON].type=EMPTY;
    int expected=attackRange[h];
    switch(actor.currentSkill){case SKILL_DIANA6:expected=std::max(expected,(int)dianaBulletData[3]);break;case SKILL_MAXX7:expected=2*TSIZE;break;case SKILL_MAXX10:expected=200;break;case SKILL_MAXX11:expected=160;break;case SKILL_MAXX12:expected=80;break;case SKILL_DIANA10:case SKILL_DIANA12:expected=320;break;default:if(GetPersistentBuffBySkill(actor.currentSkill)>=0)expected=320;break;}
    const int actual=GetAttackRange(PLAYER);if(actual!=expected)++issues;
    ranges<<h<<'\t'<<attack<<'\t'<<actor.currentSkill<<'\t'<<first[attack]<<'\t'<<last[attack]<<'\t'<<expected<<'\t'<<actual<<'\n';
   }
  }
 }
 std::ofstream flight(std::string(folder)+"boomerang-motion.tsv");
 flight<<"source\tattack\tlevel\tdirection\towner_zoom\tobject_zoom\ttick\tstate\tx\ty\tdx\tdy\tactive\n";
 if(cmfLoaded[MAXX]!=MAXX)CmfRead(MAXX,MAXX);
 {
  NativeSkillWorldScope world;
  nativeSkillObjectHit=[](int){return 0;};
  nativeSkillObjectScale=1;nativeSkillObjectFloor=1000;nativeSkillObjectCeiling=-1000;
  const int attacks[]={ATTACK_NORMAL,ATTACK_AIR,ATTACK_DOWN,MAXX_SKILL_SHORT,MAXX_SKILL_AIR,MAXX_SKILL_CAMPING,MAXX_SKILL_HORMING,MAXX_SKILL_CIRCLE,MAXX_SKILL_MEGA};
  for(int source:{PLAYER,MAXX,SOLDIER})for(int attack:attacks)for(int level:{0,1,7,15})for(int direction:{LEFT,RIGHT})for(float zoom:{.5f,1.f,1.5f}){
   std::fill(ao,ao+TOTALOBJECT,OBJECT());
   OBJECT& owner=ao[source];owner.active=true;owner.type=owner.cmf=MAXX;owner.zoom=zoom;owner.dirF=owner.dirX=direction;owner.x=DX/2;owner.y=0;owner.target=ENEMY;owner.currentSkill=CombatSkill::nativeSkill(MAXX,attack);if(owner.currentSkill<0)owner.currentSkill=SKILL_MAXX2;
   owner.attack=attack;owner.turnPosition=THERE;owner.skillLv[SKILL_MAXX2]=level;
   owner.motion=GetHeroLoopMotion(MAXX,HEROLOOP_NEUTRAL,0);InitMotion(&owner);
   // An unrelated slot must not determine the owner's passive level.
   ao[SKILL_DIANA1].skillLv[SKILL_MAXX2]=15-level;
   if(GetSkillLv(source,SKILL_MAXX2)!=level)++issues;
   ao[ENEMY].active=true;ao[ENEMY].hp=ao[ENEMY].maxhp=10000;ao[ENEMY].x=owner.x+DIR(direction)*150;ao[ENEMY].cx=ao[ENEMY].cy=40;
   AddObject(&owner,_ADDBOOMERANG);
   int object=-1;for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){object=i;break;}
   if(object<0){++issues;continue;}
   const auto& created=ao[object];const auto* row=maxxBoomerangData+(attack-ATTACK_NORMAL)*7;const auto* velocity=(attack==ATTACK_NORMAL||attack==ATTACK_AIR)?normalboomerangData+level*4:row+3;
   if(std::abs(created.zoom-owner.zoom*BATTLEZOOM)>.0001f)++issues;
   if(attack==MAXX_SKILL_HORMING&&(created.etc!=2||created.attackFrame!=ENEMY))++issues;
   if(created.target!=source||created.status!=level/2+1||created.dx!=velocity[0]*DIR(direction)||created.dy!=velocity[1]-(attack==ATTACK_AIR?2*_2X:0)||created.hp!=-velocity[2]*DIR(direction)||created.maxhp!=velocity[3])++issues;
   ++flights;
   for(int tick=0;tick<240&&ao[object].active;++tick){
    const OBJECT before=ao[object];if(tick==80){owner.attack=0;owner.turnPosition=COMING;}
    BulletBoomerangMove(&ao[object]);const auto& after=ao[object];++steps;
    // Outbound acceleration must be exactly the constructor's native data.
    if(before.etc==0&&after.active&&(after.x!=before.x+before.dx||after.y!=before.y+before.dy||after.dx!=before.dx+before.hp))++issues;
    if(before.etc==1&&after.active&&(after.x!=before.x+before.dx||after.y!=before.y+before.dy))++issues;
    flight<<source<<'\t'<<attack<<'\t'<<level<<'\t'<<direction<<'\t'<<zoom<<'\t'<<after.zoom<<'\t'<<tick<<'\t'<<after.etc<<'\t'<<after.x<<'\t'<<after.y<<'\t'<<after.dx<<'\t'<<after.dy<<'\t'<<(int)after.active<<'\n';
   }
   if(ao[object].active)++issues;
  }
  std::ofstream objects(std::string(folder)+"projectile-zoom.tsv");objects<<"source\tattack\tdirection\towner_zoom\tobject_zoom\thandler\n";
  if(cmfLoaded[DIANA]!=DIANA)CmfRead(DIANA,DIANA);
  for(int source:{PLAYER,DIANA,SOLDIER})for(int attack=DIANA_SKILL_3WAY;attack<=DIANA_SKILL_SATELLITESHOT;++attack)for(int direction:{LEFT,RIGHT})for(float zoom:{.5f,1.f,1.5f}){
   if(!dianaBulletData[(attack-DIANA_SKILL_3WAY)*5+1])continue;
   std::fill(ao,ao+TOTALOBJECT,OBJECT());auto& owner=ao[source];owner.active=true;owner.type=owner.cmf=DIANA;owner.zoom=zoom;owner.dirF=owner.dirX=direction;owner.attack=attack;owner.attackFrame=DIANA_SKILL_GUIDEDSHOT_START+36;owner.currentSkill=CombatSkill::nativeSkill(DIANA,attack);owner.target=ENEMY;owner.x=DX/2;
   ao[ENEMY].active=true;ao[ENEMY].hp=ao[ENEMY].maxhp=10000;ao[ENEMY].x=owner.x+DIR(direction)*150;ao[ENEMY].cx=ao[ENEMY].cy=40;
   AddObject(&owner,_ADDBULLET);int created=0;
   for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){++created;objects<<source<<'\t'<<attack<<'\t'<<direction<<'\t'<<zoom<<'\t'<<ao[i].zoom<<'\t'<<ao[i].moveHandler<<'\n';if(std::abs(ao[i].zoom-owner.zoom)>.0001f)++issues;}
   if(!created)++issues;
  }
  nativeSkillObjectHit=nullptr;
 }
 if(getenv("CS_NATIVE_PROJECTILE_REACH")){
  NativeSkillWorldScope world;
  std::ofstream reach(std::string(folder)+"projectile-reach.tsv");
  reach<<"hero\tattack\tskill\tnpc\tdirection\tenemy_zoom\tdistance\thandler\tspawned\tfirst_contact\tcontacts\tmax_forward\tmin_y\tmax_y\n";
  static int contacts=0,firstContact=-1,tick=0;
  nativeSkillObjectHit=[](int object)->int{const int before=nativeSkill.collisions;const int target=nativeSkillCollision(object);if(target){if(firstContact<0)firstContact=tick;contacts+=nativeSkill.collisions-before;}return target;};
  const auto savedAction=action;action=CombatAction();action.caster=hero;action.heroMotion.push_back(GetHeroLoopMotion(hero.cmf,HEROLOOP_NEUTRAL,0));
  nativeSkillAnchors();nativeSkillObjectCeiling-=nativeSkillObjectFloor;nativeSkillObjectFloor=0;action.caster.currentSkill=-1;
  for(int h:{ROBIN,DIANA,MAXX,CREW}){
   std::vector<int> attacks=h==ROBIN?std::vector<int>{ROBIN_SKILL_SOULCRASH}:h==DIANA?std::vector<int>{ATTACK_NORMAL,DIANA_SKILL_3WAY,DIANA_SKILL_LASER,DIANA_SKILL_BOMBSHOT,DIANA_SKILL_GUIDEDSHOT,DIANA_SKILL_SATELLITESHOT}:std::vector<int>{ATTACK_NORMAL,ATTACK_AIR,ATTACK_DOWN,MAXX_SKILL_SHORT,MAXX_SKILL_AIR,MAXX_SKILL_CAMPING,MAXX_SKILL_HORMING,MAXX_SKILL_CIRCLE,MAXX_SKILL_MEGA};
   if(h==CREW){attacks.clear();for(int skill=0;skill<gTotalSkill;++skill)if(SkillKind(skill)==CREWBULLET)attacks.push_back(skill);}
   for(int attack:attacks)for(int npc:{ENEMY_SNAIL,ENEMY_TREE,ENEMY_FROG})for(int direction:{LEFT,RIGHT})for(float enemyZoom:{.65f,1.3f})for(int distance=32;distance<=512;distance+=16){
    std::fill(ao,ao+TOTALOBJECT,OBJECT());contacts=0;firstContact=-1;
    nativeSkill.physicalTargets=false;nativeSkill.collisions=0;std::fill(nativeSkill.targetHit.begin(),nativeSkill.targetHit.end(),0);std::fill(nativeSkill.lastTargetHit.begin(),nativeSkill.lastTargetHit.end(),-10000);std::fill(nativeSkill.targetHits,nativeSkill.targetHits+3,0);for(auto& path:nativeSkill.paths)path.clear();nativeSkill.masks.clear();
    const int source=h==CREW?CREW:PLAYER;OBJECT& owner=ao[source];owner.active=true;owner.mom=source;owner.type=h==CREW?NPC_CAPTAIN:h;owner.cmf=h==CREW?enemyData[NPC_CAPTAIN*ENEMYDATASIZE+ENEMYDATA_CMF]:h;if(cmfLoaded[owner.cmf]!=owner.cmf)CmfRead(owner.cmf,owner.cmf);
    owner.zoom=1;owner.moveHandler=PLAYERMOVE;owner.dirF=owner.dirX=direction;owner.x=direction==RIGHT?48:DX/nativeSkillObjectScale-48;owner.y=0;owner.target=ENEMY;owner.attack=attack;owner.currentSkill=h==CREW?attack:CombatSkill::nativeSkill(h,attack);owner.attackFrame=DIANA_SKILL_GUIDEDSHOT_START+36;owner.turnPosition=THERE;owner.motion=h==CREW?crewPos[NPC_CAPTAIN*5]:GetHeroLoopMotion(h,HEROLOOP_NEUTRAL,0);InitMotion(&owner);
    OBJECT& target=ao[ENEMY];target.active=true;target.mom=ENEMY;target.type=npc;target.cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmfLoaded[target.cmf]!=target.cmf)CmfRead(target.cmf,target.cmf);
    target.zoom=enemyZoom;target.x=owner.x+DIR(direction)*distance;target.y=0;target.hp=target.maxhp=10000;target.dirF=direction==RIGHT?LEFT:RIGHT;target.motion=NativeRig::idle(npc,crewPos[npc*5]);InitMotion(&target);
    if(h==CREW){AddObject(&ao[BULLET],&owner,ADDOBJ_CREWBULLET);ao[BULLET].target=ENEMY;}else AddObject(&owner,h==ROBIN?_ADDBULLETROBIN:h==MAXX?_ADDBOOMERANG:_ADDBULLET);
    int spawned=0,handler=0,forward=-10000,minY=10000,maxY=-10000;
    for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){++spawned;handler=ao[i].moveHandler;}
    for(tick=0;tick<300;++tick){action.time.elapsed=tick;
     if(tick==80){owner.attack=0;owner.turnPosition=COMING;}
     bool alive=false;
     for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){alive=true;auto& object=ao[i];InitMotion(&object);nativeSkill.paths[i].push_back(NativeSkillPoint(object));
      switch(object.moveHandler){case BULLET3WAYMOVE:Bullet3wayMove(&object);break;case BULLETLASERMOVE:BulletLaserMove(&object);break;case BULLETBOMBMOVE:BulletBombMove(&object);break;case BULLETGUIDEDMOVE:BulletGuidedMove(&object);break;case BULLETSATELLITEMOVE:BulletSateliteMove(&object);break;case BULLETBOOMERANGMOVE:BulletBoomerangMove(&object);break;case FOLLOWMOVE:FollowMove(&object);break;default:++issues;object.active=false;break;}
      if(object.active){InitMotion(&object);forward=std::max(forward,DIR(direction)*(object.x-owner.x)+(direction==RIGHT?object.apx+object.ax:-object.apx));minY=std::min(minY,object.y+object.apy);maxY=std::max(maxY,object.y+object.apy+object.ay);}
     }
     if(!alive)break;
    }
    reach<<h<<'\t'<<attack<<'\t'<<owner.currentSkill<<'\t'<<npc<<'\t'<<direction<<'\t'<<enemyZoom<<'\t'<<distance<<'\t'<<handler<<'\t'<<spawned<<'\t'<<firstContact<<'\t'<<contacts<<'\t'<<forward<<'\t'<<minY<<'\t'<<maxY<<'\n';
   }
  }
  nativeSkillObjectHit=nullptr;action=savedAction;
 }
 nativeSkill=saved;option.se=sound;
 char line[240];snprintf(line,sizeof(line),"NATIVE_MOTION_AUDIT status_rows=%d boomerang_flights=%d native_steps=%d issues=%d",rows,flights,steps,issues);reviewTrace(line);
 reviewTrace(issues?"FAIL native status and boomerang motion audit":"DONE native status and boomerang motion audit");
}
