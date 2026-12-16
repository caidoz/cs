// Explicit native review fixture. No account I/O; invoked only by its review flag.
void complexMonsterAudit(){
 static bool initialized=false,finished=false;static std::vector<int> focused;static int sample=0,hold=0;
 if(finished||reviewCapturePending)return;const char* path=getenv("CS_MERGE_REVIEW_PATH");if(!path)return;
 if(!initialized){
  initialized=true;FILE* csv=fopen((std::string(path)+"motion-checks.csv").c_str(),"w");
  if(csv)fprintf(csv,"npc,cmf,mode,parts,patterns,result,repair\n");
  int checked=0;bool valid=true;
  for(int npc=3;npc<std::min(gTotalEnemy,(int)NPC_CAPTAIN);++npc){
   const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
   auto& profile=BossRaidScene::raidMotionProfile(npc);
   reviewEnemyNpc=npc;run=Run();run.enemyHp=run.enemyMax=1000000;run.configureMonster(npc);beginEnemyTurn();
   bool turnOk=!enemyTurn.motion.empty(),raidOk=!profile.patterns.empty();
   if(FograCombat::fogra(npc)){
    turnOk=!FograCombat::frames.empty();
    for(const auto& f:FograCombat::frames){for(const auto& p:{f.body,f.satellite[0],f.satellite[1]})turnOk=turnOk&&p.motion>=0&&p.motion<cmf_m_cnt[cmf]&&std::isfinite(p.x)&&std::isfinite(p.y);for(const auto& p:f.shots)turnOk=turnOk&&p.motion>=0&&p.motion<cmf_m_cnt[cmf]&&std::isfinite(p.x)&&std::isfinite(p.y);}
   }
   const auto regular=BossRaidScene::battleLook(npc,false),boss=BossRaidScene::battleLook(npc,true);
   const float authored=enemyZoom[NativeRig::species(npc)]*DX/640.f*BossRaidScene::storeOverviewScale();
   raidOk=raidOk&&std::abs(regular.zoom-DX/640.f*BossRaidScene::storeOverviewScale()*1.2f)<.0001f&&std::abs(boss.zoom-DX/640.f*BossRaidScene::storeOverviewScale()*1.5f)<.0001f;
   turnOk=turnOk&&std::abs(monsterZoom(layout(),npc,cmf)-DX/640.f*1.2f)<.0001f;
   for(int motion:enemyTurn.motion)turnOk=turnOk&&motion>=0&&motion<cmf_m_cnt[cmf];
   for(const auto& p:profile.patterns){
    for(const auto* clip:{&p.approach,&p.attack,&p.back,&p.rest})for(const auto& frame:clip->frames)raidOk=raidOk&&frame.motion>=0&&frame.motion<cmf_m_cnt[cmf]&&std::isfinite(frame.x)&&std::isfinite(frame.y);
    for(int status:{p.native.approach,p.native.attack,p.native.back,p.native.rest})for(int frame=0;frame<20;++frame)turnOk=turnOk&&std::isfinite(NativeRig::vertical(cmf,status,frame/20.f));
   }
   int count=FograCombat::fogra(npc)?3:1;
   if(NativeRig::special(npc)){
    focused.push_back(npc);const int root=NativeRig::idle(npc,crewPos[npc*5]);
    count=(int)NativeRig::parts(npc,cmf,root,1,-1,0).size();
    for(int pattern=0;pattern<4;++pattern)for(int t=0;t<61;++t)for(const auto& part:NativeRig::parts(npc,cmf,root,t/30.f,t/60.f,pattern)){
     const bool ok=part.motion>=0&&part.motion<cmf_m_cnt[cmf]&&std::isfinite(part.x)&&std::isfinite(part.y);
     turnOk=turnOk&&ok;raidOk=raidOk&&ok;
     if(NativeRig::species(npc)==ENEMY_MACHINE)turnOk=turnOk&&part.motion>=PO_C25_W0_L&&part.motion<=PO_C25_DIS_L3;
    }
   }
   const int species=NativeRig::species(npc);
   const char* fix=species==ENEMY_MACHINE?"spirit only; no fixed-room walls":species==ENEMY_DARKDRAGON?"head and four delayed followers":species==ENEMY_BAHAMUT?"head controller and three interpolated neck joints":species==ENEMY_CASTLE_BOSS1?"body and four independently animated arms":species==ENEMY_CASTLE_BOSS3?"skins and durable targetable bugs":"native phased motion";
   if(csv){fprintf(csv,"%d,%d,turn,%d,%d,%s,\"%s\"\n",npc,cmf,count,(int)enemyTurn.weaponActions.size(),turnOk?"PASS":"FAIL",fix);fprintf(csv,"%d,%d,realtime,%d,%d,%s,\"%s\"\n",npc,cmf,count,(int)profile.patterns.size(),raidOk?"PASS":"FAIL",fix);}
   valid=valid&&turnOk&&raidOk;++checked;
  }
  if(csv)fclose(csv);reviewEnemyNpc=-1;enemyTurn=EnemyTurn();
  char line[160];snprintf(line,sizeof(line),"%s complex audit %d enemies both modes; %d multipart palette variants",valid?"PASS":"FAIL",checked,(int)focused.size());reviewTrace(line);
  if(!valid||focused.size()!=35){finished=true;return;}
  configure();cocos2d::Director::getInstance()->setDisplayStats(false);
 }
 const int closeups=(int)focused.size()*2;
 if(sample>=closeups+15){reviewTrace("DONE complex monster audit");finished=true;return;}
 if(sample>=closeups){
  static const int types[]={ENEMY_DARKDRAGON,ENEMY_MACHINE,ENEMY_BAHAMUT,ENEMY_CASTLE_BOSS1,ENEMY_CASTLE_BOSS3};
  const int actor=(sample-closeups)/3,mode=(sample-closeups)%3,npc=types[actor];
  reviewEnemyNpc=npc;run=Run();run.stage=0;run.wave=0;run.realVitals=true;run.lives=run.maxLives=10000;run.enemyHp=run.enemyMax=7000;run.choosing=false;run.configureMonster(npc);
  run.setShape(castleShape(0));entryElapsed=introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();action=CombatAction();enemyTurn=EnemyTurn();siegeActive=false;active=true;
  BossRaidScene::open=false;SetAlpha(32);SetColor(0);UnSectionClip(false);MemRect(0,DY,DX,DY,0x07121D);
  if(mode==0){beginEnemyTurn();enemyTurn.time.elapsed=enemyTurn.phases.approach+(int)(enemyTurn.phases.attack*.7f);
   if(actor==4){Run::DurableEnemy e;e.hp=600;e.maxHp=1000;e.steps=2;run.monsterObjects.push_back(e);}
   drawWorld(layout(),true);
  }else if(mode==1){
   run.beginField(100,7000,1,0);run.field.enemies.clear();run.field.bossNpc=npc;run.field.spawn(FieldRules::Boss,5);run.field.enemies[0].fresh=false;
   if(actor==4){run.field.spawn(FieldRules::Mini,3);auto& bug=run.field.enemies.back();bug.npc=npc;bug.hp=600;bug.maxHp=1000;}
   run.syncField();fieldViewReset();fieldFx.started=true;fieldFx.age=FieldStrike+8;fieldFx.melee.push_back(run.field.enemies[0].id);
   const auto l=layout();for(const auto& e:run.field.enemies){auto& v=fieldSprite(l,e);v.alpha=1;}
   drawWorld(l,true);
  }else{
   using namespace BossRaidScene;castle=0;geometry();state.begin({},100,10000,0,0);shop.begin(state,{},1,123);state.holdBoss();state.boss()->windup=BossRaidRules::BossWindup*.3f;state.boss()->age=2;
   bossLook=battleLook(npc,true);bugLook=bossLook;bugLook.zoom=actorZoom()*.75f;bugLook.bug=true;
   for(auto& look:minionLook)look=battleLook(ENEMY_SNAIL,false);
   if(actor==4)state.summonBug(.7f,1000);guide.stop();members.clear();setupHeroes();draw();
  }
  if(++hold>=3){char name[80];snprintf(name,sizeof(name),"arena-%03d-%d",npc,mode);reviewCapture(name);hold=0;++sample;}return;
 }
 const int npc=focused[sample/2],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF],snapshot=sample%2;
 auto& profile=BossRaidScene::raidMotionProfile(npc);const int root=profile.idle;
 SetAlpha(32);SetColor(0);UnSectionClip(false);MemRect(0,DY,DX,DY,0x101A25);
 char title[160];snprintf(title,sizeof(title),"NPC %d / CMF %d / %s / sample %d",npc,cmf,textId[TEXT_MONSTERNAME_START+npc],snapshot+1);
 DrawUiTextBox(title,12,DY-10,DX-24,38,0xF7DA9A,.60f);
 const int oldGround=BossRaidScene::ground;
 for(int slot=0;slot<4;++slot){
  const int x=12+(slot%2)*(DX/2),top=DY-60-(slot/2)*((DY-80)/2),w=DX/2-24,h=(DY-100)/2;
  DrawUiRetroSurface(x,top,w,h,false,true);
  const char* labels[]={"TURN / IDLE","TURN / ATTACK","RAID / APPROACH","RAID / ATTACK"};
  DrawUiTextBox(labels[slot],x+8,top-8,w-16,24,0xB1CBD4,.46f);
  const float seconds=1.2f+snapshot*.55f,phase=slot%2?(snapshot?.80f:.37f):-1.f;
  const int pattern=snapshot?2:0;
  float left,right,up,down;NativeRig::bounds(npc,cmf,left,right,up,down);
  const float z=std::min((w-24)/std::max(1.f,right-left),(h-62)/std::max(1.f,up-down));
  const auto* b=cmfMotionImgSize[cmf]+root*4;const int origin=x+w/2-(int)((left+right)*.5f*z),ground=top-h+18;
  SetSectionClip(x+4,top-32,w-8,h-36,false);
  if(slot<2){drawDeckShadow(cmf,x+w/2,ground,z);NativeRig::draw(npc,cmf,root,origin,ground-(int)(down*z),LEFT,z,seconds,phase,pattern);}
  else {BossRaidScene::Look look;look.npc=npc;look.cmf=cmf;look.zoom=z;BossRaidScene::ground=ground;
   const int center=origin+(int)((b[0]+b[2]*.5f)*z);
   const int motion=phase>=0?NativeRig::pose(cmf,profile.patterns[pattern%profile.patterns.size()].native.attack,(int)(phase*30),root):root;
   BossRaidScene::drawEnemy(look,motion,center,1,0,0,-1,seconds,phase,pattern);
  }
  if(NativeRig::species(npc)==ENEMY_CASTLE_BOSS3){
   BossRaidScene::Look bug;bug.npc=npc;bug.cmf=cmf;bug.zoom=std::min(z,.9f*DX/640.f);bug.bug=true;
   BossRaidScene::ground=ground;BossRaidScene::drawEnemy(bug,PO_C50_BUG0,x+42,1,0,0,-1,seconds);
   MemRect(x+20,ground+44,44,4,0x4A2838);MemRect(x+20,ground+44,snapshot?26:44,4,0xEF93B3);
  }
  UnSectionClip(false);
 }
 BossRaidScene::ground=oldGround;
 if(++hold>=2){char name[80];snprintf(name,sizeof(name),"rig-%03d-%d",npc,snapshot);reviewCapture(name);hold=0;++sample;}
}
