void bootsEnergyCaptionReview(const Layout& l){
 static int phase=0,warmup=0,healthPhase=0;static Run original;static Stats originalStats;static OBJECT originalHero;static std::string assets;
 if(reviewCapturePending||phase>=6)return;
 const auto check=[](bool ok,const char* label){reviewTrace((std::string(ok?"PASS ":"FAIL ")+label).c_str());return ok;};
 if(phase==0){
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();
  if(++warmup<120)return;
  if(warmup==120){original=run;originalStats=stats;originalHero=hero;assets=QAAccountSnapshot();}
  if(getenv("CS_BOOTS_NATIVE_HEALTH_REVIEW")){
   if(healthPhase==0){
    const auto quote=[&](int tier){
     run=original;stats=originalStats;hero=originalHero;run.board.clear();
     for(int g=0;g<GearCount;++g)hero.equip[costumeSlots[g]]=wornEquip[costumeSlots[g]];
     if(tier){Block b;b.family=Boots;b.level=tier;b.x=b.y=0;run.board.push_back(b);hero.equip[EQUIP_BOOTS]=treeEquipment[Boots-Sword][tier-1];}
     refreshHeroVitals();return hero.ps[PS_HP];
    };
    const long long base=quote(0);long long previous=base,top=base;
    for(int tier=1;tier<=MaxLevel;++tier){
     top=quote(tier);check(top>=previous,"native boot maximum health is monotone across tiers");previous=top;
     char line[160];snprintf(line,sizeof(line),"OBS native boots tier=%d base_hp=%lld max_hp=%lld energy=%d",tier,base,top,run.battleEnergy);reviewTrace(line);
    }
    check(top>base&&QAAccountSnapshot()==assets,"native boots increase maximum health without granting account assets");
    check(quote(0)==base,"removing boots restores the existing worn health baseline");
    quote(MaxLevel);healthPhase=1;return;
   }
   if(healthPhase==1){reviewCapture("boots-native-maximum-health");healthPhase=2;return;}
   run=original;stats=originalStats;hero=originalHero;
  }
 }
 if(phase%2==0){
  const int sample=phase/2;holdVitals=true;run=original;stats=originalStats;
  run.choosing=run.attacking=run.lost=false;run.wave=run.stage=0;run.tray.clear();run.board.clear();
  run.monsterStage=run.monsterWave=-1;run.configureGroup(ENEMY_SNAIL,1);run.enemyHp=run.enemyMax=1000000;
  run.setVitals(1000,0);run.lives=run.maxLives;run.guard=run.guardMax;run.battleEnergy=sample==0?0:sample==1?4:5;
  for(int h=0;h<2;++h)stats.partyAttack[h]=0;stats.realVitals=true;
  combatLog.clear();combatNumbers.clear();combatNotices.clear();combatTurnText.reset();
  guardDisplay=MergeCombat::AnimatedValue();guardDisplay.set(currentGuard());guardDisplay.advance(1);
  heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
  Block a;a.family=Boots;a.level=2;a.x=a.y=0;Block b=a;b.x=3;run.board={a,b};
  const int before=run.battleEnergy,nominal=run.bootSupply(a)+run.bootSupply(b),expected=std::min((int)Run::BattleEnergyMax-before,nominal);
  if(!check(run.attack(stats),"two boot instances use the real equipment attack plan"))return;
  int boots=0;
  for(int shot=0;shot<(int)run.shots.size();++shot){
   if(run.shots[shot].block.family!=Boots)continue;++boots;
   action=CombatAction();action.index=shot;action.contacts={1,2};action.time.elapsed=2;++damageNumberGroup;
   advanceCombatContacts(0);advanceCombatContacts(2);
  }
  const auto energyEntries=[](){return std::count_if(combatLog.entries.begin(),combatLog.entries.end(),[](const CombatLog::Entry& e){return e.kind==CombatLog::EnergyUp;});};
  if(!check(boots==2&&energyEntries()==0&&run.battleEnergy==before,"equipment contacts emit no fake zero or premature energy credit"))return;
  run.nextShot=(int)run.shots.size();run.counterResolved=true;finishCombatTurn();
  long long amount=0;for(const auto& e:combatLog.entries)if(e.kind==CombatLog::EnergyUp)amount+=e.amount;
  if(!check(run.battleEnergy==before+expected&&energyEntries()==(expected>0?1:0)&&amount==expected,"turn settlement emits exactly one actual capped energy gain or no event when full"))return;
  const auto count=energyEntries();finishCombatTurn();
  check(energyEntries()==count&&run.battleEnergy==before+expected,"repeated settlement cannot duplicate the energy caption or credit");
  check(QAAccountSnapshot()==assets,"boot effect preserves admission energy currency inventory and ownership");
  char line[180];snprintf(line,sizeof(line),"OBS boots sample=%d before=%d nominal=%d actual=%d energy_events=%d",sample,before,nominal,expected,(int)count);reviewTrace(line);
  combatLog.advance(.12f);++phase;return;
 }
 static const char* names[]={"boots-empty-actual-gain","boots-four-capped-gain","boots-full-no-zero"};
 static const char* healthNames[]={"boots-empty-no-refill","boots-four-no-refill","boots-full-no-refill"};
 reviewCapture(getenv("CS_BOOTS_NATIVE_HEALTH_REVIEW")?healthNames[phase/2]:names[phase/2]);++phase;
 if(phase==6){run=original;stats=originalStats;hero=originalHero;holdVitals=false;action=CombatAction();combatLog.clear();check(QAAccountSnapshot()==assets,"all boot caption fixtures preserve account assets");reviewTrace("DONE boots actual energy caption review");}
}
