// All native enemy variants, enlarged through the same raid renderer used in combat.
namespace BossRaidScene {
void monsterAuditRun(){
 static std::vector<int> npcs;static int sample=0,hold=0,checked=0,patterns=0;static bool prepared=false,finished=false;
 if(finished||reviewCapturePending)return;
 const char* path=std::getenv("CS_MERGE_REVIEW_PATH");if(!path)return;
 if(npcs.empty()){
  // NPC_CAPTAIN starts the non-monster townsfolk / companion range.
  for(int npc=TOTALCHAR;npc<std::min(gTotalEnemy,(int)NPC_CAPTAIN);++npc)npcs.push_back(npc);
  FILE* csv=fopen((std::string(path)+"monster-audit.csv").c_str(),"w");
  if(csv){fprintf(csv,"npc,name,cmf,move_handler,patterns,native_frames,repaired_frames,target_controls,jump_commands,issues,resolution\n");fclose(csv);}
  FILE* waves=fopen((std::string(path)+"wave-list.csv").c_str(),"w");
  if(waves){fprintf(waves,"region,boss_npc,boss_name,total,wave,seconds,count,spawn_spacing,move_speed,normal_npc_1,normal_npc_2,normal_npc_3,normal_npc_4\n");
   for(int region=0;region<BossRaidWaves::Count;++region){const auto& list=BossRaidWaves::Get(region);const auto& roster=kRegionRoster[region];
    for(int w=0;w<3;++w){const auto& wave=list.waves[w];fprintf(waves,"%d,%d,\"%s\",%d,%d,%.1f,%d,%.2f,%.2f,%d,%d,%d,%d\n",region,roster.boss[2],textId[TEXT_MONSTERNAME_START+roster.boss[2]],list.total,w+1,wave.at,wave.count,wave.spacing,wave.speed,roster.normal[0],roster.normal[1],roster.normal[2],roster.normal[3]);}}
   fclose(waves);}
  configure();castle=0;geometry();
  cocos2d::Director::getInstance()->setDisplayStats(false);
 }
 if(sample>=(int)npcs.size()){
  char text[160];snprintf(text,sizeof(text),"PASS raid audit %d monsters %d native patterns with finite in-range poses",checked,patterns);reviewTrace(text);reviewTrace("DONE raid monster audit");finished=true;return;
 }
 const int npc=npcs[sample];auto& profile=raidMotionProfile(npc);
 if(profile.cmf<0||profile.cmf>=MAXCMF||cmf_m_cnt[profile.cmf]<=0){reviewTrace("FAIL raid monster has no renderable CMF");finished=true;return;}
 if(!prepared){
  int nativeFrames=0,invalid=0,controls=0,jumps=0,rootMotion=0,returns=0;
  for(const auto& p:profile.patterns){for(const auto* clip:{&p.approach,&p.attack,&p.back,&p.rest}){
    nativeFrames+=(int)clip->frames.size();invalid+=clip->invalid;controls+=clip->controls;jumps+=clip->jumps;
   }rootMotion+=p.attack.distance>0;returns+=!p.back.frames.empty();}
  // Exercise a real raid state for a minute, including all successive native attacks.
  BossRaid::State simulation;simulation.begin({},100,10000,0);simulation.spawn=simulation.rush=10000;simulation.hero=0;
  Look probe;probe.npc=npc;probe.cmf=profile.cmf;probe.zoom=std::min(260.f/profile.width,300.f/profile.height);
  float recovery=0;bool valid=true;int mask=0;
  for(int tick=0;tick<3600&&!simulation.over();++tick){
   auto* boss=simulation.boss();if(!boss)break;
   const auto pose=raidActorPose(probe,*boss,recovery);boss->stride=pose.stride;
   valid=valid&&pose.motion>=0&&pose.motion<cmf_m_cnt[profile.cmf]&&std::isfinite(pose.shift)&&std::isfinite(pose.lift)&&std::isfinite(boss->x)&&boss->x>=BossRaidRules::BossStandX-.001f;
   if(boss->windup>0&&pose.pattern>=0)mask|=1<<pose.pattern;
   simulation.step(1.f/60);recovery=std::max(0.f,recovery-1.f/60);
   for(const auto& event:simulation.events)if(event.type==BossRaid::CastleHit)recovery=.35f;
  }
  int expected=0;for(const auto& p:profile.patterns)if(p.native.index>=0)expected|=1<<p.native.index;
  valid=valid&&(mask&expected)==expected;
  if(!valid){char text[120];snprintf(text,sizeof(text),"FAIL raid native playback npc=%d mask=%d expected=%d",npc,mask,expected);reviewTrace(text);finished=true;return;}
  std::string issues;
  if(profile.patterns.size()>1)issues+="FIRST_PATTERN_ONLY;";
  if(jumps||controls)issues+="MV_CONTROL_IGNORED;";
  if(rootMotion)issues+="ATTACK_ROOT_IGNORED;";
  if(returns)issues+="RETURN_REST_SKIPPED;";
  if(invalid)issues+="INVALID_MOTION_REFERENCE;";
  if(profile.segmented)issues+="SCRIPTED_HANDLER_STATIC;";
  if(profile.cinematic)issues+="CINEMATIC_ROOT_SCALE;";
  if(profile.floorPoses)issues+="FLOOR_PENETRATION;";
  const auto* idleBounds=cmfMotionImgSize[profile.cmf]+profile.idle*4;
  if(profile.width>idleBounds[2]*1.3f||profile.height>idleBounds[3]*1.3f)issues+="POSE_BOUNDS_CLIP;";
  FILE* csv=fopen((std::string(path)+"monster-audit.csv").c_str(),"a");
  if(csv){fprintf(csv,"%d,\"%s\",%d,%d,%d,%d,%d,%d,%d,\"%s\",\"native phases; bounded root; grounded shadow; safe frame fallback\"\n",npc,textId[TEXT_MONSTERNAME_START+npc],profile.cmf,enemyData[npc*ENEMYDATASIZE+ENEMYDATA_MOVEHANDLER],(int)profile.patterns.size(),nativeFrames,invalid,controls,jumps,issues.c_str());fclose(csv);}
  ++checked;patterns+=(int)profile.patterns.size();prepared=true;
 }
 SetAlpha(32);SetColor(0);grayScale=0;UnSectionClip(false);MemRect(0,DY,DX,DY,0x101A25);
 char title[160];snprintf(title,sizeof(title),"%03d  %s  (%d/%d)",npc,textId[TEXT_MONSTERNAME_START+npc],sample+1,(int)npcs.size());
 DrawUiTextBox(title,12,DY-12,DX-24,42,0xF2CE79,.8f);
 const int savedGround=ground,savedHero=heroX;heroX=40;
 static const char* labels[]={"APPROACH / MV", "ATTACK / NATIVE", "IMPACT / NATIVE", "RETURN / NATIVE"};
 for(int slot=0;slot<4;++slot){
  const int x=16+(slot%2)*(DX/2),top=DY-74-(slot/2)*((DY-100)/2),w=DX/2-32,h=(DY-124)/2;
  DrawUiRetroSurface(x,top,w,h,false,true);DrawUiTextBox(labels[slot],x+8,top-8,w-16,28,0x91B5C8,.52f);
  Look v;v.npc=npc;v.cmf=profile.cmf;v.zoom=std::min((w-36)/profile.width,(h-70)/profile.height);
  BossRaid::Enemy enemy;enemy.id=1;enemy.boss=true;enemy.x=BossRaidRules::BossStandX;enemy.age=1.2f;
  enemy.walking=slot==0;enemy.windup=slot==1?BossRaidRules::BossWindup*.6f:slot==2?.02f:0;enemy.attacks=slot==3?1:0;
  ground=top-h+24;const auto pose=raidActorPose(v,enemy,slot==3?.17f:0);
  const int wanted=x+w/2+(int)pose.shift;
  const int center=(int)std::max(x+12-profile.left*v.zoom,std::min(x+w-12-profile.right*v.zoom,(float)wanted));
  SetSectionClip(x+4,top-36,w-8,h-40,false);
  drawEnemy(v,pose.motion,center,1.f,(int)pose.lift,0,pose.headMotion);UnSectionClip(false);
 }
 ground=savedGround;heroX=savedHero;
 if(++hold>=2){char name[64];snprintf(name,sizeof(name),"monster-%03d",npc);reviewCapture(name);hold=0;prepared=false;++sample;}
}
}
