// Resolve the queued model once. Hero skills commit at a native collision or
// utility event; cannon volleys present their exact integer result across hits.
int skillObjectsDrawn=0,skillModelCommits=0;
void rememberSkillTargetBudgets(){
 action.targetBudgets=run.contactTargets;action.displayTargetBudgets=run.contactDisplayTargets.empty()?run.contactTargets:run.contactDisplayTargets;action.displayDamage=0;for(auto value:action.displayTargetBudgets)action.displayDamage+=value;action.targetSeats.clear();
 for(size_t t=0;t<action.targetBudgets.size();++t)action.targetSeats.push_back(run.ship.active?(int)t:t<run.monsterObjects.size()?run.monsterObjects[t].steps:0);
}
void prepareCombatPresentation(){
 ++damageNumberGroup;
 resetNativeSkillObjects();action.contacts.clear();action.contactIndex=0;action.planned=false;skillModelCommits=0;
 const Block& b=run.shots[action.index].block;
 if(b.family<0){
  if(turretFire.type==TurretAttack::Laser){for(int i=0;i<3;++i)action.contacts.push_back(turretFire.release+turretFire.flight+i*TurretEnergy::look(turretFire.castle).gap);}
  else for(int i=0;i<turretFire.count;++i)action.contacts.push_back(turretFire.launch(i)+turretFire.flight);
 }else if(!action.heroMotion.empty()){
  action.heroVisual=true;
  action.visual=action.caster.currentSkill>=0?CombatSkill::profile(action.caster.type,action.caster.attack):CombatSkill::Profile();
  action.handoff=b.family>=0&&b.family<Roles&&b.crew>=0&&b.crew<64&&action.skill>=0&&
      (action.kind==HEROSKILL||action.kind==SUMMONHERO);
  action.heroStart=action.handoff?SkillHandoff::HeroStart:std::min(36,std::max(16,action.crewFrames));
  action.heroPlayback=std::max(1,(int)action.heroMotion.size()*MOTIONDIV);
  int first=0;for(int i=0;i<(int)action.heroEvents.size();++i){const int e=action.heroEvents[i];if(e==_ADDBULLET||e==_ADDBULLETROBIN||e==_ADDBOOMERANG||e==_ADDHEAL||e==_DIRECTHEAL||e==_ADDBUFF){first=i;break;}}
  const int release=action.heroStart+first*MOTIONDIV;
  int hits=1;
  if(action.caster.type==DIANA&&(action.caster.attack==DIANA_SKILL_GUIDEDSHOT||action.caster.attack==DIANA_SKILL_LASER)){
   hits=0;for(int e:action.heroEvents)if(e==_ADDBULLET)++hits;
   if(action.caster.attack==DIANA_SKILL_GUIDEDSHOT)hits=std::min(hits,(int)NativeGuidedShotLimit);
  }
  action.contacts.assign(std::max(1,hits),1000000); // Filled by actual native collisions.
  action.time.begin(action.heroStart+action.heroPlayback,release,0,12);
  if(action.visual.utility())run.shots[action.index].damage=0;
 }else if(action.nativeCrewProjectile||action.nativeCrewSummon){
  action.heroStart=action.nativeCrewSummon?0:action.time.release;action.heroPlayback=action.nativeCrewSummon?10*FPS:1;
  action.caster.currentSkill=action.skill;
  action.contacts.assign(1,1000000);
 }else{
  if(b.family>=0&&b.family<Roles)action.time.end=std::max(action.time.end,action.time.impact+30);
  action.contacts.push_back(action.time.impact);
 }
 action.time.impact=action.contacts.front();if(!action.heroVisual&&!action.nativeCrewProjectile&&!action.nativeCrewSummon)action.time.end=std::max(action.time.end,action.contacts.back()+18);
 if(action.heroVisual||action.nativeCrewProjectile||action.nativeCrewSummon)planNativeSkillContacts();
 if(run.contactShot==action.index){
  action.planned=true;action.time.applied=true;
  action.plannedDamage=run.contactDamage;action.plannedGuard=run.contactGuard;
  rememberSkillTargetBudgets();
 }
 skillAuditBegin();
}
ImpactKind combatImpactKind(const Block& b,bool heroVisual=false){
 if(action.index>=0&&action.index<(int)run.shots.size()){const auto& hit=run.shots[action.index];if(hit.status==2)return ImpactKind::Poison;if(hit.fire)return ImpactKind::Fire;if(hit.element==CombatElement::Frost)return ImpactKind::Ice;}
 if(b.family<0){
  if(turretFire.type==TurretAttack::Laser||turretFire.type==TurretAttack::Magnetic||turretFire.type==TurretAttack::Bolt)return ImpactKind::Energy;
  if(turretFire.type==TurretAttack::Rapid)return ImpactKind::Pierce;
  return turretFire.type==TurretAttack::Stone?ImpactKind::Blunt:ImpactKind::Blast;
 }
 if(heroVisual){
  switch(action.visual.kind){
   case CombatSkill::Flame:return ImpactKind::Fire;
   case CombatSkill::Beam:case CombatSkill::Bolt:case CombatSkill::Satellite:return ImpactKind::Energy;
   case CombatSkill::Rockets:return ImpactKind::Blast;
   case CombatSkill::Slash:case CombatSkill::Orbit:return ImpactKind::Slash;
   default:return ImpactKind::Pierce;
  }
 }
 if(b.crew>=0&&b.crew<64){
  if(stats.crew[b.crew].fire)return ImpactKind::Fire;
  if(stats.crew[b.crew].status==2)return ImpactKind::Poison;
  if(stats.crew[b.crew].trait==Chill)return ImpactKind::Ice;
 }
 return b.crew>=0&&b.crew<64&&stats.crew[b.crew].trait==Volley?ImpactKind::Pierce:ImpactKind::Blunt;
}
long long applySkillHealing(long long amount){
 if(run.tactical()&&run.heroDebuff[4]>0)amount/=2;
 const long long healed=std::max(0LL,std::min(amount,run.maxLives-run.lives));
 run.lives+=healed;heroHpHold=-1;heroHealthDisplay.set(run.lives);
 combatLog.push(CombatLog::Healing,2,healed,damageNumberGroup);
 if(healed>0){combatNumbers.push_back({"+"+std::to_string(healed),(float)allyBodyX,(float)(layout().ground+70*DX/640.f),0x8EF4B6,0,false,true});}
 cuteBurst((float)allyBodyX,(float)allyBodyY,0x80F0B0,1.f,true);PlayMusic(M_BUFF_PINK);return healed;
}
void clearCombatAilments(){
 run.cleanseHero();
 std::memset(hero.debuf,0,sizeof(hero.debuf));
 std::memset(hero.debufRemainTurn,0,sizeof(hero.debufRemainTurn));
 std::memset(hero.debufOwner,0,sizeof(hero.debufOwner));
}
void applySkillUtility(){
 const int id=action.caster.currentSkill;const int value=id>=0?skillData[id*SKILLDATASIZE+SKILLDATA_VALUE]:25;
 const auto kind=action.visual.kind;
 if(action.index>=0&&action.index<(int)run.shots.size()&&run.cleanserShot(run.shots[action.index]))clearCombatAilments();
 if(kind==CombatSkill::Heal&&run.monsterNpc>=0&&!run.field.active&&action.index>=0&&BattleStrategy::healer(run.shots[action.index].block.crew)){combatLog.push(CombatLog::Healing,2,0,damageNumberGroup);cuteBurst(allyBodyX,allyBodyY,0x80F0B0,1.f,true);PlayMusic(M_BUFF_PINK);return;}
 if(kind==CombatSkill::Heal)applySkillHealing(CombatSkill::healing(run.lives,run.maxLives,value>0?value:25));
 else{
  const int buff=GetPersistentBuffBySkill(id);
  if(buff>=0)ActivateBuff(&hero,buff,std::max(1,value));
  if(kind==CombatSkill::Cleanse)clearCombatAilments();
  cuteBurst(allyBodyX,allyBodyY,action.visual.color,.85f,true);PlayMusic(kind==CombatSkill::Empower?M_BUFF_RED:kind==CombatSkill::Cleanse?M_BUFF_YELLOW:kind==CombatSkill::Leech?M_BUFF_PINK:M_BUFF_BLUE);
 }
}
//---- 눈금 전투의 타격 ----
//
//모델은 마지막 타격에 한 번만 바꾼다. 그 전의 타격은 사본으로 미리 셈한 몫을 적마다 나눠 보여 준다.
void fieldPlan(){
 fieldHits.clear();action.plannedDamage=action.plannedGuard=0;
 Run probe=run;probe.step();
 for(const auto& event:probe.field.events)if(event.type==FieldBattle::Hit){fieldHits.push_back({event.id,event.displayDamage>0?event.displayDamage:event.amount});action.plannedDamage+=event.amount;}
}
void fieldCommit(){
 if(action.index<0||run.nextShot!=action.index)return;
 if(run.step())++skillModelCommits;
 for(auto& entry:fieldSprites)entry.second.pending=0;
 fieldHits.clear();
}
void fieldContact(int i,int n,bool rapid,float power){
 const float s=DX/640.f;
 for(const auto& hit:fieldHits){
  const auto found=fieldSprites.find(fieldKey(hit.first));if(found==fieldSprites.end())continue;
  FieldSprite& v=found->second;const long long share=CombatSkill::share(hit.second,i,n);
  v.pending+=share;v.hurt=8;
  int cx=0,cy=0,top=0;fieldBody(v,cx,cy,top);
  if(share>0){damagePause.begin();accumulateCombatDamage(share,100+hit.first,(float)cx,(float)top,0xFFE19A);}
  cuteHitBurst(cx+(rapid?(i%3-1)*9*s:0),cy,action.heroVisual?action.visual.color:0xE098FF,power,combatImpactKind(run.shots[action.index].block,action.heroVisual),rapid,action.heroVisual?action.caster.type:-1);
 }
}
void advanceCombatContacts(int before){
 for(int i=action.contactIndex;i<(int)action.contacts.size();++i){
  if(action.contacts[i]>action.time.elapsed)break;
  if(action.contacts[i]<=before){action.contactIndex=i+1;continue;}
  if(!action.planned){
   if(fieldCombat())fieldPlan();
   else{
    unsigned eligible=~0u;
    if((action.heroVisual||action.nativeCrewProjectile||action.nativeCrewSummon)&&nativeSkill.physicalTargets&&nativeSkill.masks.size()==action.contacts.size()){eligible=0;for(auto mask:nativeSkill.masks)eligible|=mask;}
    run.planContact(action.index,eligible);++skillModelCommits;
    action.plannedDamage=run.contactDamage;action.plannedGuard=run.contactGuard;
    rememberSkillTargetBudgets();
   }
   action.planned=true;action.time.applied=true;action.time.impact=action.time.elapsed;
  }
  const int n=(int)action.contacts.size();
  const bool nativeHits=action.heroVisual&&!action.visual.utility();
  long long damage=nativeHits?SkillContactPresentation::share(action.plannedDamage,i,n):CombatSkill::share(action.plannedDamage,i,n);
  const bool physical=(action.heroVisual||action.nativeCrewProjectile||action.nativeCrewSummon)&&nativeSkill.physicalTargets&&nativeSkill.masks.size()==action.contacts.size();
  const bool separateTargets=!fieldCombat()&&!siegeActive&&!defenseOn()&&(run.groupCount>1||run.ship.active||run.broodBoss())&&(physical||std::count_if(action.targetBudgets.begin(),action.targetBudgets.end(),[](long long v){return v>0;})>1);
  std::vector<long long> targetShares;
  if(separateTargets){damage=0;for(size_t target=0;target<action.targetBudgets.size();++target){
    const auto total=action.targetBudgets[target];long long share=0;
    if(physical){const unsigned bit=1u<<action.targetSeats[target];int count=0,ordinal=0;
      for(int k=0;k<n;++k)if(nativeSkill.masks[k]&bit){++count;if(k<i)++ordinal;}
      if(nativeSkill.masks[i]&bit)share=nativeHits?SkillContactPresentation::share(total,ordinal,std::max(1,count)):CombatSkill::share(total,ordinal,std::max(1,count));
    }else share=nativeHits?SkillContactPresentation::share(total,i,n):CombatSkill::share(total,i,n);
    targetShares.push_back(share);damage+=share;
  }}
  long long displayDamage=nativeHits?SkillContactPresentation::share(action.displayDamage,i,n):CombatSkill::share(action.displayDamage,i,n);
  std::vector<long long> displayShares;
  if(separateTargets){displayDamage=0;for(size_t target=0;target<action.displayTargetBudgets.size();++target){const auto total=action.displayTargetBudgets[target];long long share=0;
    if(physical){const unsigned bit=1u<<action.targetSeats[target];int count=0,ordinal=0;for(int k=0;k<n;++k)if(nativeSkill.masks[k]&bit){++count;if(k<i)++ordinal;}if(nativeSkill.masks[i]&bit)share=nativeHits?SkillContactPresentation::share(total,ordinal,std::max(1,count)):CombatSkill::share(total,ordinal,std::max(1,count));}
    else share=nativeHits?SkillContactPresentation::share(total,i,n):CombatSkill::share(total,i,n);
    displayShares.push_back(share);displayDamage+=share;
  }}
  const long long guard=nativeHits?SkillContactPresentation::share(action.plannedGuard,i,n):CombatSkill::share(action.plannedGuard,i,n);
  if(!fieldCombat()){
   const int prior=run.shots[action.index].statusTargets;
   const long long healthBefore=run.lives,guardBefore=run.guard;
   run.deliverContact(damage,guard,separateTargets?&targetShares:nullptr);
   if(run.lives>healthBefore)combatLog.push(CombatLog::Healing,2,run.lives-healthBefore,damageNumberGroup);
   // The common guard-display bridge reports every actual recovery once,
   // including the single recovery committed at attack/cannon start.
   const auto& hit=run.shots[action.index];
   if(!run.attackGuardRecovery&&hit.block.family>=Roles&&hit.block.family!=Sword){
    if(DefensiveGear(hit.block.family)){
     // Equipment activation advertises its authored value even at full guard.
     // Preserve the already-paid legacy action's original feedback only.
     if(!siegeActive&&!defenseOn()&&run.monsterNpc>=0){
      if(i==0&&hit.skillActive&&run.heroAlive(0))combatLog.push(CombatLog::ShieldRestored,2,run.armorOf(hit.block,stats),damageNumberGroup);
      guardDisplay.set(currentGuard()); // Do not report this contact again via the actual-recovery bridge.
     }
     else if(run.guard==guardBefore)combatLog.push(CombatLog::ShieldRestored,2,0,damageNumberGroup);
    }
    // Boots apply native maximum-health equipment stats through refreshHeroVitals,
    // not battle-energy recovery or an extra per-contact heal.
   }
   if(hit.statusTargets!=prior&&hit.status>=0&&hit.status<5)combatStatusNotice(hit.status,enemyBodyX,enemyBodyY+92*DX/640.f,true);
   if(i==0&&damage>0&&hit.piercing)combatStatusNotice(5,enemyBodyX,enemyBodyY+124*DX/640.f,true);
  }
  if(std::getenv("CS_CONTACT_SHARE_REVIEW")){
   char trace[240];snprintf(trace,sizeof(trace),"CONTACT_SHARE skill=%d hit=%d count=%d frame=%d total=%lld damage=%lld guard_total=%lld guard=%lld",action.caster.currentSkill,i+1,n,action.time.elapsed,action.plannedDamage,damage,action.plannedGuard,guard);reviewTrace(trace);
  }
  if(i==0&&run.cleanserShot(run.shots[action.index])){
   clearCombatAilments();cuteBurst(allyBodyX,allyBodyY,0x89F1B5,.85f,true);
   combatStatusNotice(6,(float)allyBodyX,(float)(allyBodyY+60*DX/640.f));
  }
  if(action.heroVisual&&action.visual.utility())applySkillUtility();
  else if(run.shots[action.index].block.family>=Roles&&run.shots[action.index].block.family!=Sword){
   // Body gear restores or strengthens allies; it never strikes the enemy.
   const int family=run.shots[action.index].block.family;
   const int color=DefensiveGear(family)?0x9ED6FF:family==Boots?0xFF8CA6:0xA5F0AF;
   cuteBurst(allyBodyX,allyBodyY,color,.85f,true);PlayMusic(M_POWERUP);
   if(review){char trace[180];snprintf(trace,sizeof(trace),"GEAR_SUPPORT family=%d target=ally x=%d y=%d guard=%lld damage=%lld",family,allyBodyX,allyBodyY,guard,damage);reviewTrace(trace);}
  }
  else{
   const bool cannon=run.shots[action.index].block.family<0;
   const bool rapid=cannon&&turretFire.type==TurretAttack::Rapid;
   const bool laser=cannon&&turretFire.type==TurretAttack::Laser;
   const float cannonPower=rapid?.65f:laser?.4f+TurretEnergy::look(turretFire.castle).width/80.f:turretFire.type==TurretAttack::Mortar?1.4f:turretFire.type==TurretAttack::Magnetic?1.4f:1.15f;
   const float s=DX/640.f;
   float impactX=(float)enemyBodyX,impactY=(float)enemyBodyY;
   if(nativeHits)nativeSkillImpactPoint(nativeSkill.physicalTargets?nativeSkill.seats[0]:0,impactX,impactY);
   if(fieldCombat())fieldContact(i,n,rapid,cannon?cannonPower*.8f:.75f);
   else{
    if(separateTargets){
     for(size_t target=0;target<targetShares.size();++target)if(action.targetBudgets[target]>0&&(!physical||(nativeSkill.masks[i]&(1u<<action.targetSeats[target])))){
      const int seat=action.targetSeats[target],key=seat==0?1:100+seat;
      float x=regionalLeaderHeadX-seat*MergeCombat::EnemyFormationSpacing*s,y=regionalLeaderHeadY;
      for(const auto& anchor:skillEnemyAnchors)if(anchor.seat==seat){x=anchor.x;y=anchor.y;break;}
      nativeSkillImpactPoint(seat,x,y);
      accumulateCombatDamage(displayShares[target],key,x,y+22*s,0xFFE19A,true);
      for(auto& number:combatNumbers)if(number.group==damageNumberGroup&&number.target==key)number.areaTarget=true;
      cuteHitBurst(x,y-20*s,action.heroVisual?action.visual.color:0xE098FF,.6f,combatImpactKind(run.shots[action.index].block,action.heroVisual),rapid,action.heroVisual?action.caster.type:-1);
     }
     if(damage>0){damagePause.begin();cuteRecoilAge=0;}
    }else if(nativeHits||(run.shots[action.index].block.family>=0&&run.shots[action.index].block.family<Roles&&(run.shots[action.index].damage>0||action.bulletIcon>=0))){
     // HIT counts every physical contact, including an integer share of zero.
     if(damage>0){damagePause.begin();cuteRecoilAge=0;}
     float hitX=(float)enemyBodyX,hitY=(float)enemyBodyY;nativeSkillImpactPoint(nativeSkill.physicalTargets?nativeSkill.seats[0]:0,hitX,hitY);
     accumulateCombatDamage(displayDamage,1,hitX,hitY+48*s,0xFFE19A,true);
    }else floatingDamage(displayDamage,true);
    if(!separateTargets)cuteHitBurst(impactX+(rapid?(i%3-1)*11*s:0),impactY+(rapid?(i%4-1.5f)*12*s:0),action.heroVisual?action.visual.color:0xE098FF,cannon?cannonPower:1.f,combatImpactKind(run.shots[action.index].block,action.heroVisual),rapid,action.heroVisual?action.caster.type:-1);
   }
   if(rapid){cuteRapidAge=0;cuteRapidDir=i%2?1:-1;}
   const bool strong=cannon||(action.heroVisual&&!action.visual.utility());
   const bool final=i==n-1;
   cuteImpactPower=rapid?.55f:strong?(final?1.25f:.8f):.75f;
   // Dense native hitboxes can report over a hundred real contacts. Freezing
   // every contact doubles their playback; keep all damage/checkpoints, but
   // use the same continuous cadence as beams until the finishing impact.
   const bool denseNative=action.heroVisual&&n>8;
   cuteRecoilAge=0;cuteHitStop=rapid?(final?4:0):laser?(final?5:0):denseNative?(final?7:0):std::max(cuteHitStop,final?(strong?8:6):3);flash=rapid?2:laser?3:strong&&final?10:6;
   if(combatFocusGain<=.001f&&(((rapid||laser)&&i==0)||(cannon&&!rapid&&!laser&&final)||(!cannon&&strong&&i==0)))cuteCamera(rapid?.012f:laser?.018f:cannon?.045f:.032f,(allyBodyX+enemyBodyX)*.5f,layout().ground+55*DX/640.f);
   if(action.heroVisual){
    static int soundGroup=-1,lastSoundFrame=-10000;
    if(soundGroup!=damageNumberGroup){soundGroup=damageNumberGroup;lastSoundFrame=-10000;}
    if(SkillAudio::contactDue(i,n,action.time.elapsed,lastSoundFrame)){
     lastSoundFrame=action.time.elapsed;
     const int cue=SkillAudio::impact(action.caster.type,action.visual.kind),played=GameSfxPlayedCount();
     DispatchGameSfxGain(cue,final?.85f:.45f);
     if(review&&getenv("CS_SKILL_FULL_AUDIT")){char trace[220];snprintf(trace,sizeof(trace),"SKILL_AUDIO skill=%d phase=contact frame=%d cue=%d played=%d",action.caster.currentSkill,action.time.elapsed,cue,GameSfxPlayedCount()-played);reviewTrace(trace);}
    }
   }else PlayMusic(rapid?M_SWORDHIT:cannon?M_BANG:M_SWORDHIT);

  }
  action.contactIndex=i+1;
  if(fieldCombat()&&action.contactIndex==(int)action.contacts.size())fieldCommit();
  if(std::getenv("CS_GATLING_REVIEW")&&run.shots[action.index].block.family<0&&turretFire.type==TurretAttack::Rapid){
   char trace[240];snprintf(trace,sizeof(trace),"GATLING_HIT hit=%d count=%d frame=%d damage=%lld total=%lld hp=%lld stop=%d",i+1,n,action.time.elapsed,damage,action.plannedDamage,run.enemyHp,cuteHitStop);reviewTrace(trace);
  }
  if(!fieldCombat()){
   if(action.contactIndex==n)run.clearContacts();
   save(); // Keep the lifecycle checkpoint current at each physical contact.
  }else if(action.contactIndex==n)save();
 }
}
#include "TurretEnergyFx.inc"
void drawCannonBlockBeam(const Layout& l,int targetX,int targetY){
 SolidRects batch;const int age=turretFire.age,release=turretFire.release,alpha=m_lgrpAlpha;const float s=l.scale;
 const int castle=turretFire.castle,beams=CastleTurrets::Of(castle).portCount;
 const auto look=TurretEnergy::look(castle);
 for(int channel=raidCastleView&&castle==18?beams-1:0;channel<beams;++channel){
  const auto port=cannonMuzzle(l,castle,siegeActive&&Siege::swapped,age,raidCastleView&&castle==18?-1:channel);
  if(age<release){drawTurretEnergyCharge(l,port,castle,age,release,channel);continue;}
  const float progress=std::min(1.f,(age-release)/(float)std::max(1,turretFire.flight));
  const float dx=targetX-port.x,dy=targetY-port.y;
  const float x=port.x+dx*progress,y=port.y+dy*progress;
  const float fade=std::max(0.f,1.f-std::max(0,age-action.contacts.back())/14.f);
  const float pulseScale=1.f+.12f*std::sin(age*.8f+channel);
  const float width=look.width*1.35f*pulseScale*s*TurretAttack::UpgradeVisual(turretFire.grade).beamScale;
  SetAlpha((int)(alpha*fade));
  const float beamLength=std::max(1.f,std::sqrt((x-port.x)*(x-port.x)+(y-port.y)*(y-port.y)));
  const float angle=-std::atan2(dy,dx)*57.29578f;
  energyAtlas(0,(port.x+x)/2,(port.y+y)/2,beamLength,width*1.5f,angle);
  // Muzzle rings rotate against each other; traveling rings expand toward impact.
  energyAtlas(1,port.x,port.y,width*.76f,width*1.65f,age*2.3f);
  for(int ring=0;ring<3;++ring){const float t=std::fmod((age-release)*.022f+ring/3.f,1.f);
   if(t>progress)continue;const float diameter=width*(1.1f+.7f*t);
   SetAlpha((int)(alpha*fade*(.75f-.4f*t)));energyAtlas(1,port.x+dx*t,port.y+dy*t,diameter*.35f,diameter,-age*2.f+ring*47);
  }
  SetAlpha((int)(alpha*fade));
  if(progress>=1){const float hitPulse=1.f+.20f*std::sin(age*.9f);energyAtlas(2,x,y,width*2.3f*hitPulse,width*2.3f*hitPulse,age*3.f);}
  for(int cube=0;cube<12;++cube){const float t=std::fmod(cube*.127f+(age-release)*.016f,1.f);if(t>progress)continue;
   const float side=cube%2?1.f:-1.f,offset=side*width*(.7f+.5f*std::sin(age*.045f+cube));
   energyAtlas(3,port.x+dx*t,port.y+dy*t+offset,(12+cube%3*5)*s,(12+cube%3*5)*s,age*2.f+cube*31);
  }
  const float length=std::max(1.f,std::sqrt(dx*dx+dy*dy)),nx=-dy/length,ny=dx/length;
  // Separate moving filaments and outward spray keep the beam alive along its length.
  for(int k=0;k<24;++k){
   const float t=std::fmod((age-release)*(.019f+.002f*(k%3))+k*.137f+channel*.11f,1.f);
   if(t>progress)continue;
   const float side=k%2?1.f:-1.f,spread=side*width*(.30f+.50f*std::fmod(k*.37f+age*.035f,1.f));
   const float px=port.x+dx*t+nx*spread,py=port.y+dy*t+ny*spread;
   SetAlpha((int)(alpha*fade*(.55f+.15f*(k%3))));
   cuteLine(px,py,px+dx/length*(9+k%4*4)*s+nx*side*7*s,py+dy/length*(9+k%4*4)*s+ny*side*7*s,(2+k%3)*s,k%3?look.color:look.core);
  }
  SetAlpha((int)(alpha*fade));
  if(castle==13||castle==16){
   for(int side=-1;side<=1;side+=2){float px=port.x,py=port.y;
    for(int j=1;j<=12;++j){const float t=progress*j/12.f,offset=j==12?0.f:side*(width*.6f+(j%2?7:-4)*s);
     const float qx=port.x+dx*t+nx*offset,qy=port.y+dy*t+ny*offset;
     cuteLine(px,py,qx,qy,3*s,look.core);px=qx;py=qy;
    }
   }
  }
  // The textured core and portal provide the muzzle flash; no opaque block overlays.
  if(progress>=1){
   for(int k=0;k<18;++k){const float a=k*2.399963f+age*.08f,r=(width*.35f+(age%10)*(3+k%3)*s);
    const float qx=x+std::cos(a)*r,qy=y+std::sin(a)*r;
    cuteLine(qx,qy,qx+std::cos(a)*22*s,qy+std::sin(a)*22*s,(3+k%3)*s,k%2?look.color:look.core);
   }
  }
 }
 SetAlpha(alpha);++skillObjectsDrawn;
}
void drawCombatSkill(const Layout& l,int targetX,int targetY){
 if(!action.heroVisual)return;
 drawNativeSkillObjects();
}
