// Actual captured public state, replayed only on an isolated practice account.
static bool pvpFallenReplayTour(){
 const char* forecastProfile=getenv("CS_QA_PVP_FORECAST_PROFILE");
 static int phase=0,hold=30,wait=0;static std::string assets;static long long initialHp=0,shell=0;static bool cannonShot=false;
 static long long initialTarget=0,expectedDamage=0;static int initialEnergy=0;
 static int resultTimer=0,resultWait=0,capturedTurn=0;static std::string settledResult;
 const auto unchanged=[](){auto value=QAAccountSnapshot();size_t a=value.find(',');a=value.find(',',a+1);const auto b=value.find(',',a+1);value.replace(a+1,b-a-1,"natural-energy");return value;};
 const auto check=[](bool ok,const char* yes,const char* no){trace(ok?yes:no);return ok;};
 if(hold-->0)return false;hold=8;
 if(++wait>1800){trace("FAIL fallen-castle public-state recovery timed out");return true;}
 if(phase==0){if(robin.railStory!=18){trace("FAIL public-board replay needs completed earned account");return true;}GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;assets=unchanged();phase=1;return false;}
 if(phase==1){if(CastleConstructionBusy()||CastleConstructionPresentationActive())return false;if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}tapBox(lobbyPvp(layout()));phase=2;return false;}
 if(phase==2){
  if(!active||!siegeActive)return false;
  if(SiegeGuide::session.running()){if(SiegeGuide::session.readable())tapBox({DX/2-8,DY/2+8,16,16});return false;}
  if(Siege::swapped||Siege::phase!=0||entering()||introActive()||spinFlying()||deckArriving()||run.attacking||animation||automaticMerge.active()||Siege::bannerAge<Siege::BannerEnd)return false;
  std::ifstream input(forecastProfile?forecastProfile:getenv("CS_QA_PVP_FALLEN_PROFILE"));std::string line;Run player,opponent;Stats playerStats,opponentStats;int found=0,turn=1;
  const auto readStats=[](const std::string& value,Stats& stats){std::istringstream s(value);int real=0;s>>real>>stats.heroHealth>>stats.heroArmor>>stats.weapon>>stats.partyAttack[0]>>stats.partyAttack[1];stats.realVitals=real!=0;
   for(auto& row:stats.armor)for(auto& amount:row)s>>amount;for(auto& crew:stats.crew){int trait=0,summon=0;s>>crew.power>>trait>>summon;crew.trait=(Trait)trait;crew.summon=summon!=0;}return !s.fail();};
  const auto readPracticeRun=[](const std::string& value,Run& state){
   // Practice disables the normal monster counter (enemyAttack=0). Its public
   // snapshot is not a resumable normal battle: validate with 1, then restore
   // the exact unused counter and require byte-for-byte canonical equivalence.
   std::istringstream in(value);std::vector<std::string> words;std::string word;while(in>>word)words.push_back(word);
   size_t at=17+3+2+Height;for(int list=0;list<2;++list){if(at>=words.size())return false;const int n=atoi(words[at++].c_str());if(n<0||n>Cells+3)return false;at+=12*n;}
   if(at>=words.size())return false;int n=atoi(words[at++].c_str());if(n<0||n>96)return false;at+=5*n+11;
   if(at>=words.size())return false;n=atoi(words[at++].c_str());if(n<0||n>34)return false;at+=7*n+3;
   if(at>=words.size()||words[at]!="0")return false;words[at]="1";std::ostringstream normalized;for(size_t i=0;i<words.size();++i)normalized<<(i?" ":"")<<words[i];
   if(!state.decode(normalized.str()))return false;state.enemyAttack=0;return state.encode()==value;
  };
  while(std::getline(input,line)){const auto tab=line.find('\t');if(tab==std::string::npos)continue;const auto key=line.substr(0,tab),value=line.substr(tab+1);
   if(key=="turn")turn=atoi(value.c_str());
   if(key=="actual-health-damage")expectedDamage=atoll(value.c_str());
   if(key=="player-run"){player.roster=&roster;if(readPracticeRun(value,player))found|=1;}
   if(key=="opponent-run"){opponent.roster=&roster;if(readPracticeRun(value,opponent))found|=2;}
   if(key=="player-stats"&&readStats(value,playerStats))found|=4;
   if(key=="opponent-stats"&&readStats(value,opponentStats))found|=8;
  }
  trace((std::string("OBS captured profile fields ")+std::to_string(found)+" player-resolved "+std::to_string(player.boardResolved())+" opponent-resolved "+std::to_string(opponent.boardResolved())).c_str());
  if(!check(found==15&&player.boardResolved()&&opponent.boardResolved(),"PASS captured public board and exact stats decode","FAIL captured public board fixture decode"))return true;
  run=player;run.roster=&roster;stats=playerStats;Siege::foe=opponent;Siege::foe.roster=&roster;Siege::foeStats=opponentStats;Siege::turnNo=turn;capturedTurn=turn;
  // Resting is session-only and is absent from normal Run save strings.
  // Derive it from the captured public HP and the unchanged actual entry pool.
  Siege::markFallen();
  if(!check(run.resting&&Siege::foe.resting,"PASS both captured heroes are fallen with surviving castle pools","FAIL captured HP does not reproduce fallen heroes"))return true;
  if(forecastProfile){
   const auto hit=SiegeOpponent::forecast(run,stats,Siege::playerCannonDamage,false);
   SiegeOpponent::Mind mind;mind.begin(1);
   if(!check(expectedDamage>0&&hit.legal&&!hit.lethal&&hit.health==expectedDamage&&SiegeOpponent::decide(run,stats,Siege::playerCannonDamage,0,mind).action==SiegeOpponent::Cannon,
      "PASS captured fallen party forecasts the measured companion damage and chooses a real cannon finish","FAIL captured fallen party forecast remains inflated"))return true;
   initialTarget=run.enemyHp;initialHp=run.lives;initialEnergy=run.battleEnergy;
   trace("FIXTURE exact captured public board/HP/stats; original endpoint ownership retained, no new inventory or economic grant");
   capture("qa-forecast-replay-start");tapBox(layout().attack);phase=3;wait=0;return false;
  }
  run.enemyGuard=run.enemyGuardMax=Siege::guardOf(Siege::foe,Siege::foeStats);
  Siege::foe.enemyGuard=Siege::foe.enemyGuardMax=Siege::guardOf(run,stats);
  initialHp=run.lives;shell=Siege::foeCannonDamage;
  const auto forecast=SiegeOpponent::forecast(Siege::foe,Siege::foeStats,shell,true);
  if(!check(run.enemyGuard==0&&Siege::foe.enemyGuard==0&&forecast.health==shell,"PASS fallen equipment no longer renews either castle guard; exact cannon forecast","FAIL fallen castle still blocks cannon"))return true;
  trace("FIXTURE actual captured stalled board and public HP; resting derived from real entry pool, no owned assets or powers granted");
  capture("qa-fallen-castle-start");Siege::startFoeTurn();phase=3;wait=0;return false;
 }
 if(phase==3){
  if(forecastProfile){
   if(!Siege::swapped&&Siege::phase!=2)return false;
   const long long actual=initialTarget-Siege::sideHp(false);
   char line[180];snprintf(line,sizeof(line),"OBS captured forecast predicted=%lld actual=%lld target=%lld remaining=%lld",expectedDamage,actual,initialTarget,Siege::sideHp(false));trace(line);
   if(!check(actual==expectedDamage&&Siege::sideHp(true)==initialHp&&(Siege::swapped?Siege::foe:run).battleEnergy==initialEnergy-1&&unchanged()==assets,
     "PASS actual captured formation HP matches its corrected forecast without compensation or owned-asset changes","FAIL captured formation damage or assets differ"))return true;
   capture("qa-forecast-replay-settled");phase=getenv("CS_QA_PVP_FORECAST_FINISH")?5:4;return false;
  }
  if(Siege::swapped&&Siege::step==Siege::Attacking&&Siege::selectedAction==ChoiceCannon&&!cannonShot){
   cannonShot=true;capture("qa-fallen-castle-cannon");return false;
  }
  if(Siege::swapped||Siege::phase!=0)return false;
  const bool valid=cannonShot&&run.lives==initialHp-shell&&Siege::foe.battleEnergy==4&&unchanged()==assets;
  if(!check(valid,"PASS actual native cannon removes exact castle HP with one action and owned assets intact","FAIL actual fallen-castle recovery contract"))return true;
  capture("qa-fallen-castle-recovered");phase=4;return false;
 }
 if(phase==5){
  if(Siege::swapped&&(Siege::step==Siege::Pressing||Siege::step==Siege::Attacking)&&Siege::selectedAction!=ChoiceSpin&&!cannonShot){cannonShot=true;char line[120];snprintf(line,sizeof(line),"OBS captured surviving foe actual counter action=%d",Siege::selectedAction);trace(line);capture("qa-forecast-replay-fatal-counter");return false;}
  if(!Siege::resultShown())return false;
  char line[220];snprintf(line,sizeof(line),"OBS captured counter result lost=%d own_hp=%lld foe_energy=%d action=%d observed=%d assets_match=%d turn=%d expected_turn=%d",run.lost,Siege::sideHp(true),Siege::foe.battleEnergy,Siege::selectedAction,cannonShot,unchanged()==assets,Siege::turnNo,capturedTurn+1);trace(line);
  if(!check(run.lost&&Siege::sideHp(true)==0&&Siege::actedThisTurn&&Siege::turnNo==capturedTurn+1&&unchanged()==assets,"PASS captured nonlethal formation naturally reaches an actual one-turn opponent defeat","FAIL captured formation follow-up result or assets differ"))return true;
  resultTimer=Siege::timer;settledResult=run.encode();resultWait=0;capture("qa-forecast-replay-defeat");phase=6;return false;
 }
 if(phase==6){
  if(++resultWait<12)return false;
  if(!check(Siege::timer>resultTimer&&run.encode()==settledResult&&unchanged()==assets,"PASS captured defeat freezes combat while the result presentation clock continues","FAIL captured defeat clock freezes or combat continues"))return true;
  tapBox(Siege::resultButton());phase=7;return false;
 }
 if(phase==7){
  if(!check(!active&&!siegeActive&&drawHandle==MD_LOBBY&&unchanged()==assets,"PASS captured defeat confirms through actual Core and returns to lobby with owned assets intact","FAIL captured defeat return or assets differ"))return true;
  capture("qa-forecast-replay-return");trace("DONE fallen-party forecast defeat return");return true;
 }
 if(phase==4){if(forecastProfile){trace("DONE fallen-party forecast recovery");return true;}trace("PASS fallen-castle public-state recovery");trace("DONE fallen-castle public-state recovery");return true;}

 return false;
}
