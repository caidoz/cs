// Resolve the queued model once. Hero skills commit at a native collision or
// utility event; cannon volleys present their exact integer result across hits.
int skillObjectsDrawn=0,skillModelCommits=0;
void prepareCombatPresentation(){
 resetNativeSkillObjects();action.contacts.clear();action.contactIndex=0;action.planned=false;skillModelCommits=0;
 const Block& b=run.shots[action.index].block;
 if(b.family<0){
  if(turretFire.type==TurretAttack::Laser){for(int i=0;i<3;++i)action.contacts.push_back(turretFire.release+turretFire.flight+i*5);}
  else for(int i=0;i<turretFire.count;++i)action.contacts.push_back(turretFire.launch(i)+turretFire.flight);
 }else if(!action.heroMotion.empty()){
  action.heroVisual=true;
  action.visual=action.caster.currentSkill>=0?CombatSkill::profile(action.caster.type,action.caster.attack):CombatSkill::Profile();
  action.heroStart=std::min(36,std::max(16,action.crewFrames));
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
 }else action.contacts.push_back(action.time.impact);
 action.time.impact=action.contacts.front();if(!action.heroVisual)action.time.end=std::max(action.time.end,action.contacts.back()+18);
 if(action.heroVisual)planNativeSkillContacts();
}
ImpactKind combatImpactKind(const Block& b,bool heroVisual=false){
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
  if(stats.crew[b.crew].trait==Burn)return ImpactKind::Fire;
  if(stats.crew[b.crew].trait==Chill)return ImpactKind::Ice;
 }
 return b.crew>=0&&b.crew<64&&stats.crew[b.crew].trait==Volley?ImpactKind::Pierce:ImpactKind::Blunt;
}
long long applySkillHealing(long long amount){
 const long long healed=std::max(0LL,std::min(amount,run.maxLives-run.lives));
 run.lives+=healed;heroHpHold=-1;heroHealthDisplay.set(run.lives);
 if(healed>0){combatNumbers.push_back({"+"+std::to_string(healed),(float)allyBodyX,(float)(layout().ground+70*DX/640.f),0x8EF4B6,0,false,true});}
 cuteBurst((float)allyBodyX,(float)allyBodyY,0x80F0B0,1.f,true);PlayMusic(M_POWERUP);return healed;
}
void applySkillUtility(){
 const int id=action.caster.currentSkill;const int value=id>=0?skillData[id*SKILLDATASIZE+SKILLDATA_VALUE]:25;
 const auto kind=action.visual.kind;
 if(kind==CombatSkill::Heal)applySkillHealing(CombatSkill::healing(run.lives,run.maxLives,value>0?value:25));
 else{
  const int buff=GetPersistentBuffBySkill(id);
  if(buff>=0)ActivateBuff(&hero,buff,std::max(1,value));
  if(kind==CombatSkill::Cleanse)std::memset(hero.debuf,0,sizeof(hero.debuf));
  cuteBurst(allyBodyX,allyBodyY,action.visual.color,.85f,true);PlayMusic(M_POWERUP);
 }
}
void advanceCombatContacts(int before){
 for(int i=action.contactIndex;i<(int)action.contacts.size();++i){
  if(action.contacts[i]>action.time.elapsed)break;
  if(action.contacts[i]<=before){action.contactIndex=i+1;continue;}
  if(!action.planned){
   const long long hp=run.enemyHp,guard=run.enemyGuard;run.step();++skillModelCommits;
   action.plannedDamage=hp-run.enemyHp;action.plannedGuard=guard-run.enemyGuard;
   run.enemyHp=hp;run.enemyGuard=guard;action.planned=true;action.time.applied=true;action.time.impact=action.time.elapsed;
  }
  const int n=(int)action.contacts.size();
  const long long damage=CombatSkill::share(action.plannedDamage,i,n),guard=CombatSkill::share(action.plannedGuard,i,n);
  run.enemyHp=std::max(0LL,run.enemyHp-damage);run.enemyGuard=std::max(0LL,run.enemyGuard-guard);
  if(std::getenv("CS_CONTACT_SHARE_REVIEW")){
   char trace[240];snprintf(trace,sizeof(trace),"CONTACT_SHARE skill=%d hit=%d count=%d frame=%d total=%lld damage=%lld guard_total=%lld guard=%lld",action.caster.currentSkill,i+1,n,action.time.elapsed,action.plannedDamage,damage,action.plannedGuard,guard);reviewTrace(trace);
  }
  if(action.heroVisual&&action.visual.utility())applySkillUtility();
  else{
   floatingDamage(damage,true);cuteHitBurst(enemyBodyX,enemyBodyY,action.heroVisual?action.visual.color:0xE098FF,run.shots[action.index].block.family<0?1.25f:1.f,combatImpactKind(run.shots[action.index].block,action.heroVisual));
   const bool cannon=run.shots[action.index].block.family<0;
   const bool strong=cannon||(action.heroVisual&&!action.visual.utility());
   const bool final=i==n-1;
   cuteImpactPower=strong?(final?1.25f:.8f):.75f;
   cuteRecoilAge=0;cuteHitStop=std::max(cuteHitStop,final?(strong?6:4):2);flash=strong&&final?10:6;
   if((cannon&&final)||(!cannon&&strong&&i==0))cuteCamera(cannon?.045f:.032f,(allyBodyX+enemyBodyX)*.5f,layout().ground+55*DX/640.f);
PlayMusic(run.shots[action.index].block.family<0?M_BANG:M_SWORDHIT);

  }
  action.contactIndex=i+1;
  if(action.contactIndex==n)save();
 }
}
void drawCannonBlockBeam(const Layout& l,int targetX,int targetY){
 SolidRects batch;const int age=turretFire.age,release=turretFire.release,alpha=m_lgrpAlpha;const float s=l.scale;
 const int beams=CastleTurrets::Of(turretFire.castle).portCount;
 const int tone=turretFire.castle==15?0x93DFFF:0xDA78FF;
 for(int beam=0;beam<beams;++beam){
 const auto port=cannonMuzzle(l,turretFire.castle,siegeActive&&Siege::swapped,age,beam);
 const float x=port.x,y=port.y;
 if(age<release){
  const float t=age/(float)std::max(1,release);
  for(int i=0;i<8;++i){float a=i*.785398f+age*.035f,r=(12+26*(1-t))*s;cuteCube(x+std::cos(a)*r,y+std::sin(a)*r,(2+3*t)*s,tone,true);}
  cuteCube(x,y,(4+7*t)*s,0xFFF1FF);continue;
 }
 const float progress=(age-release)/(float)std::max(1,turretFire.flight);
 SetAlpha((int)(alpha*std::max(0.f,1.f-std::max(0,age-action.contacts.back())/18.f)));
 cuteBeam(x,y,(float)targetX,(float)targetY,progress,tone,(15+3*std::sin(age*.8f))*s/std::sqrt((float)beams),age);
 // Segmented muzzle halo rather than a painted stretched flare.
 for(int i=0;i<12;++i){float a=i*.523599f,r=23*s;cuteCube(x+std::cos(a)*r,y+std::sin(a)*r,2.6f*s,tone,true);}
 }
 SetAlpha(alpha);++skillObjectsDrawn;
}
void drawCombatSkill(const Layout& l,int targetX,int targetY){
 if(!action.heroVisual)return;
 drawNativeSkillObjects();
}
