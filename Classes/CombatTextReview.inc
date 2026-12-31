#include "NativeVanishStrideReview.inc"
#include "HeroHomeReview.inc"
#include "TreeBossIdentityReview.inc"
#include "UpperBattleAlertReview.inc"
void armorSupportReview(const Layout& l){
 static int phase=0,warmup=0;static Run original;static Stats originalStats;static std::string account;
 if(reviewCapturePending||phase>=6)return;
 if(phase==0){
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();
  if(++warmup<120)return;
  original=run;originalStats=stats;account=QAAccountSnapshot();
 }
 if(phase%2==0){
  const int sample=phase/2;holdVitals=true;run=original;stats=originalStats;
  run.choosing=run.attacking=run.lost=false;run.wave=0;run.stage=0;run.tray.clear();run.board.clear();
  run.monsterStage=run.monsterWave=-1;run.configureGroup(ENEMY_SNAIL,1);run.enemyHp=run.enemyMax=1000000;
  run.setVitals(1000,0);run.lives=run.maxLives;run.guard=sample==0?run.guardMax:sample==1?run.guardMax-1:0;
  const long long beforeGuard=run.guard;
  for(int h=0;h<2;++h)stats.partyAttack[h]=0;
  stats.realVitals=true;
  combatLog.clear();combatNumbers.clear();combatTurnText.reset();
  for(auto& side:statPulses)for(auto& pulse:side)pulse=MergeCombat::StatPulse();
  heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
  for(int family:{Armor,Helm,Pants}){
   Block b;b.family=family;b.level=1;b.x=b.y=0;run.board={b};stats.armor[family-Sword][0]=64;
   guardDisplay=MergeCombat::AnimatedValue();guardDisplay.set(currentGuard());guardDisplay.advance(1);
   run.attacking=false;run.clearContacts();
   if(!run.attack(stats)){reviewTrace("FAIL armor support attack");return;}
   action=CombatAction();action.index=0;action.contacts={1};action.time.elapsed=1;
   ++damageNumberGroup;const auto expected=run.armorOf(b,stats);const size_t entries=combatLog.entries.size();
   advanceCombatContacts(0);updateGuardDisplay(1.f/60);
   const bool exact=combatLog.entries.size()==entries+1&&combatLog.entries.back().kind==CombatLog::ShieldRestored&&combatLog.entries.back().amount==expected&&run.guard==beforeGuard;
   char line[200];snprintf(line,sizeof(line),"%s armor contact family=%d sample=%d nominal=%lld guard=%lld/%lld one_event=%d",exact?"PASS":"FAIL",family,sample,expected,run.guard,run.guardMax,exact);reviewTrace(line);
   const auto count=combatLog.entries.size();advanceCombatContacts(1);updateGuardDisplay(1.f/60);
   reviewTrace(combatLog.entries.size()==count?"PASS repeated contact emits no duplicate support number":"FAIL repeated armor number");
   run.attacking=false;run.shots.clear();run.clearContacts();action=CombatAction();
  }
  // Use a real weapon to check the tactical forecast's busy rejection without changing damage.
  {const Run armorRun=run;Block sword;sword.family=Sword;sword.level=1;sword.x=sword.y=0;run.board={sword};
   run.attacking=false;const long long expected=currentAttackQuote();const auto before=run.encode();
   const bool started=run.attack(stats);const auto committed=run.encode();
   reviewTrace(started&&expected>0&&run.preview(stats)==0&&currentAttackQuote()==expected&&run.encode()==committed?"PASS attack HUD retains idle forecast through busy tactical playback without mutating combat":"FAIL attack HUD busy forecast");
   run=armorRun;combatAttackQuote=-1;}
  if(getenv("CS_GEAR_SUPPORT_BEFORE"))for(auto& e:combatLog.entries)e.amount=0; // Previous contact display, reconstructed only in review.
  combatLog.advance(.12f);++phase;return;
 }
 static const char* names[]={"armor-full","armor-one-missing","armor-empty"};
 reviewCapture(names[phase/2]);++phase;
 if(phase==6){run=original;stats=originalStats;holdVitals=false;action=CombatAction();
  reviewTrace(account==QAAccountSnapshot()?"PASS armor presentation preserves ownership":"FAIL armor presentation ownership");
  reviewTrace("DONE armor support review");
 }
}
#include "BootsEnergyCaptionReview.inc"
void turnTimelineReview(const Layout& l){
 static int phase=0,warmup=0;static std::string model,account;
 static const float times[]={.02f,.06f,.10f,.14f,.20f,.34f,.64f,1.04f,1.29f,1.36f,1.44f,1.52f,1.57f};
 enum { Frames=sizeof(times)/sizeof(times[0]) };
 if(reviewCapturePending||phase>=Frames*4)return;
 if(warmup<120){entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();run.choosing=run.attacking=false;
  if(++warmup==120){combatLog.clear();combatNumbers.clear();combatNotices.clear();combatTurnText.reset();model=run.encode();account=QAAccountSnapshot();}
  return;
 }
 const int frame=phase/2;const bool enemy=frame>=Frames;
 if(phase%2==0){combatTurnText.reset();combatTurnText.show(enemy);combatTurnText.age=times[frame%Frames];++phase;return;}
 char name[64];snprintf(name,sizeof(name),"srpg-%s-%02d",enemy?"enemy":"hero",frame%Frames);
 reviewCapture(name);++phase;
 if(phase==Frames*4){
  reviewTrace(model==run.encode()&&account==QAAccountSnapshot()?"PASS SRPG turn timeline preserves combat model and ownership":"FAIL SRPG turn timeline mutated model");
  reviewTrace("DONE SRPG turn timeline");
 }
}
void combatTextReview(const Layout& l){
 if(getenv("CS_HERO_HOME_REVIEW")){heroHomeReview(l);return;}
 if(getenv("CS_NATIVE_VANISH_STRIDE_REVIEW")){nativeVanishStrideReview(l);return;}
 if(getenv("CS_TREE_BOSS_IDENTITY_REVIEW")){treeBossIdentityReview(l);return;}
 if(getenv("CS_UPPER_BATTLE_ALERT_REVIEW")){upperBattleAlertReview(l);return;}
 if(getenv("CS_BOOTS_ENERGY_CAPTION_REVIEW")){bootsEnergyCaptionReview(l);return;}
 if(getenv("CS_GEAR_SUPPORT_REVIEW")){armorSupportReview(l);return;}
 if(getenv("CS_TURN_TIMELINE_REVIEW")){turnTimelineReview(l);return;}
 static int phase=0,warmup=0;static std::string model,account;
 if(reviewCapturePending||phase>=14)return;
 if(phase==0){
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;
  waveTransition=MergeCombat::WaveTransition();run.choosing=false;run.attacking=false;
  if(++warmup<120)return; // Let the real boarding/costume/vitals synchronization settle first.
  combatNumbers.clear();combatNotices.clear();combatLog.clear();combatTurnText.reset();
  model=run.encode();account=QAAccountSnapshot();++damageNumberGroup;
  const bool zero=std::getenv("CS_COMBAT_ZERO_REVIEW")!=nullptr;
  combatLog.push(CombatLog::Healing,2,zero?0:122,damageNumberGroup);
  combatLog.push(CombatLog::StrengthUp,2,37,damageNumberGroup);
  combatLog.push(CombatLog::ShieldRestored,2,zero?0:64,damageNumberGroup);
  if(getenv("CS_COMBAT_CASTLE_GAIN_REVIEW")){
   combatLog.clear();combatLog.push(CombatLog::Healing,3,zero?0:123,damageNumberGroup);
  }
  combatLog.advance(.12f);
  reviewTrace(model==run.encode()&&account==QAAccountSnapshot()?"PASS stat sprite feed preserves combat model and ownership":"FAIL stat sprite model changed");
  phase=1;return;
 }
 if(phase==1){reviewCapture("combat-text-stats");phase=2;return;}
 const int step=(phase-2)/2;
 if(phase%2==0){
  combatLog.clear();combatTurnText.reset();combatTurnText.show(step>=3);
  combatTurnText.age=step%3==0?CombatText::Enter*.6f:step%3==1?CombatText::Enter+CombatText::Hold*.5f:CombatText::Enter+CombatText::Hold+CombatText::Leave*.4f;
  ++phase;return;
 }
 static const char* names[]={"player-turn-in","player-turn-hold","player-turn-out","enemy-turn-in","enemy-turn-hold","enemy-turn-out"};
 reviewCapture(names[step]);++phase;
 if(phase==14){
  if(model!=run.encode()){reviewTrace(("MODEL before "+model).c_str());reviewTrace(("MODEL after "+run.encode()).c_str());}
  reviewTrace(model==run.encode()&&account==QAAccountSnapshot()?"PASS turn sprite motion preserves combat model and ownership":"FAIL turn sprite model changed");
  reviewTrace("DONE combat text sprite review");
 }
}
