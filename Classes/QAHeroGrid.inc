static bool heroGridTour(){
 static int phase=0,hold=0;static long long expected=0,soloDamage=0,partyDamage=0;static std::string committed;
 if(stepVisibleDrag())return false;
 if(hold-->0)return false;hold=10;
 const auto check=[](bool ok,const char* text){trace(((ok?"PASS ":"FAIL ")+std::string(text)).c_str());return ok;};
 if(phase==0){
  const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("/output/rail-story/")==std::string::npos||std::string(path).find("debug-party-grid-account")==std::string::npos){trace("FAIL grid comparison needs isolated named account");return true;}
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);SetPlayerHero(ROBIN);configure();
  const auto singlePool=pool;const auto power=rosterPowerIndex();
  int before[GearCount][MaxLevel][2];for(int g=0;g<GearCount;++g)for(int l=1;l<=MaxLevel;++l){before[g][l-1][0]=MergeBoard::GearW(g,l);before[g][l-1][1]=MergeBoard::GearH(g,l);}
  GrantHeroFragments(DIANA,100,false);GrantHeroFragments(MAXX,100,false);robin.heroUnlockSeen=6;SetPlayerHero(ROBIN);configure();
  bool same=pool==singlePool&&rosterPowerIndex()==power&&stats.partyAttack[0]>0&&stats.partyAttack[1]>0;
  for(int g=0;g<GearCount;++g)for(int l=1;l<=MaxLevel;++l)same=same&&before[g][l-1][0]==MergeBoard::GearW(g,l)&&before[g][l-1][1]==MergeBoard::GearH(g,l);
  if(!check(same&&starterOnly(),"one/three hero native configuration keeps same six gear families, footprints, difficulty and sole owned wooden club"))return true;
  trace("FIXTURE hero fragments cross unlock threshold; no equipment, currency or paid grid entitlement granted");
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;SaveGame();phase=1;return false;
 }
 if(phase==1){if(entryChoiceOpen){capture("qa-party-shared-grid-preparation");phase=2;return false;}tapBox(lobbyStart(layout()));return false;}
 if(phase==2){tapBox(entryChoiceBox(1));phase=3;return false;}
 if(phase==3){
  if(!active||entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active()||run.attacking||animation||automaticMerge.active())return false;
  if(!run.tray.empty()||!run.boardResolved())return false;
  for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family!=Sword){queueVisibleDrag(visibleCell(i,layout()),rouletteTrash(layout()));phase=4;return false;}
  phase=5;return false;
 }
 if(phase==4){if(stepVisibleDrag())return false;phase=3;return false;}
 if(phase==5){
  if(!check(drawnPartyVisible[0]&&drawnPartyVisible[1]&&drawnPartyVisible[2]&&run.shape.width==4&&run.shape.height==4&&run.boardResolved(),"three heroes appear with unchanged unpaid sixteen-cell grid"))return true;
  capture("qa-party-shared-grid");phase=6;return false;
 }
 if(phase==6){
  run.enemyHp=run.enemyMax=1000000000;run.enemyGuard=0;run.enemyAttack=1;
  Stats single=stats;single.partyAttack[0]=single.partyAttack[1]=0;Run baseline=run;baseline.attack(single);while(baseline.step()){}soloDamage=1000000000-baseline.enemyHp;
  committed=QAAccountSnapshot();tapBox(layout().attack);phase=7;return false;
 }
 if(phase==7){
  if(!check(run.attacking&&run.battleEnergy==4,"Core attack costs one supply for all three heroes"))return true;
  Run probe=run;probe.enemyHp=1000000000;probe.enemyGuard=0;probe.nextShot=0;while(probe.step()){}expected=probe.enemyHp;partyDamage=1000000000-expected;phase=8;return false;
 }
 if(phase==8){
  if(run.attacking||animation)return false;
  if(!check(run.enemyHp==expected&&partyDamage>=soloDamage&&QAAccountSnapshot()==committed,"native three-hero contacts add damage without more cells, supply or equipment grants"))return true;
  char out[160];snprintf(out,sizeof(out),"OBS same board solo_damage=%lld three_hero_damage=%lld cells=16 energy_cost=1",soloDamage,partyDamage);trace(out);capture("qa-party-shared-grid-result");phase=9;return false;
 }
 if(phase==9){trace("PASS hero grid balance review");return true;}return false;
}
