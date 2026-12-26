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
 flight<<"source\tattack\tlevel\tdirection\ttick\tstate\tx\ty\tdx\tdy\tactive\n";
 if(cmfLoaded[MAXX]!=MAXX)CmfRead(MAXX,MAXX);
 {
  NativeSkillWorldScope world;
  nativeSkillObjectHit=[](int){return 0;};
  nativeSkillObjectScale=1;nativeSkillObjectFloor=1000;nativeSkillObjectCeiling=-1000;
  const int attacks[]={ATTACK_NORMAL,ATTACK_AIR,ATTACK_DOWN,MAXX_SKILL_SHORT,MAXX_SKILL_AIR,MAXX_SKILL_CAMPING,MAXX_SKILL_HORMING,MAXX_SKILL_CIRCLE,MAXX_SKILL_MEGA};
  for(int source:{PLAYER,MAXX,SOLDIER})for(int attack:attacks)for(int level:{0,1,7,15})for(int direction:{LEFT,RIGHT}){
   std::fill(ao,ao+TOTALOBJECT,OBJECT());
   OBJECT& owner=ao[source];owner.active=true;owner.type=owner.cmf=MAXX;owner.zoom=1;owner.dirF=owner.dirX=direction;owner.x=DX/2;owner.y=0;owner.target=ENEMY;owner.currentSkill=CombatSkill::nativeSkill(MAXX,attack);if(owner.currentSkill<0)owner.currentSkill=SKILL_MAXX2;
   owner.attack=attack;owner.turnPosition=THERE;owner.skillLv[SKILL_MAXX2]=level;
   // An unrelated slot must not determine the owner's passive level.
   ao[SKILL_DIANA1].skillLv[SKILL_MAXX2]=15-level;
   if(GetSkillLv(source,SKILL_MAXX2)!=level)++issues;
   ao[ENEMY].active=true;ao[ENEMY].hp=ao[ENEMY].maxhp=10000;ao[ENEMY].x=owner.x+DIR(direction)*150;ao[ENEMY].cx=ao[ENEMY].cy=40;
   AddObject(&owner,_ADDBOOMERANG);
   int object=-1;for(int i=BULLET;i<ENEMY;++i)if(ao[i].active){object=i;break;}
   if(object<0){++issues;continue;}
   const auto& created=ao[object];const auto* row=maxxBoomerangData+(attack-ATTACK_NORMAL)*7;const auto* velocity=(attack==ATTACK_NORMAL||attack==ATTACK_AIR)?normalboomerangData+level*4:row+3;
   if(attack==MAXX_SKILL_HORMING&&(created.etc!=2||created.attackFrame!=ENEMY))++issues;
   if(created.target!=source||created.status!=level/2+1||created.dx!=velocity[0]*DIR(direction)||created.dy!=velocity[1]-(attack==ATTACK_AIR?2*_2X:0)||created.hp!=-velocity[2]*DIR(direction)||created.maxhp!=velocity[3])++issues;
   ++flights;
   for(int tick=0;tick<240&&ao[object].active;++tick){
    const OBJECT before=ao[object];if(tick==80){owner.attack=0;owner.turnPosition=COMING;}
    BulletBoomerangMove(&ao[object]);const auto& after=ao[object];++steps;
    // Outbound acceleration must be exactly the constructor's native data.
    if(before.etc==0&&after.active&&(after.x!=before.x+before.dx||after.y!=before.y+before.dy||after.dx!=before.dx+before.hp))++issues;
    if(before.etc==1&&after.active&&(after.x!=before.x+before.dx||after.y!=before.y+before.dy))++issues;
    flight<<source<<'\t'<<attack<<'\t'<<level<<'\t'<<direction<<'\t'<<tick<<'\t'<<after.etc<<'\t'<<after.x<<'\t'<<after.y<<'\t'<<after.dx<<'\t'<<after.dy<<'\t'<<(int)after.active<<'\n';
   }
   if(ao[object].active)++issues;
  }
  nativeSkillObjectHit=nullptr;
 }
 nativeSkill=saved;option.se=sound;
 char line[240];snprintf(line,sizeof(line),"NATIVE_MOTION_AUDIT status_rows=%d boomerang_flights=%d native_steps=%d issues=%d",rows,flights,steps,issues);reviewTrace(line);
 reviewTrace(issues?"FAIL native status and boomerang motion audit":"DONE native status and boomerang motion audit");
}
