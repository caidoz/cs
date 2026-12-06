// Pure projectile fixture, separate from the real endpoint victories/economy.
static bool partyProjectileTour(){
#if defined(_WIN32) && defined(_DEBUG)
 static int phase=0,hold=0;static long long expectedHp=0;
 static bool gunnerCaptured=false;
 const char* path=getenv("CS_QA_ACCOUNT_PATH");
 if(!path||std::string(path).find("/output/rail-story/")==std::string::npos||std::string(path).find("debug-party-account-")==std::string::npos){trace("FAIL projectile fixture requires a named isolated fork");return true;}
 if(stepVisibleDrag())return false;
 if(hold>0){--hold;return false;}hold=8;
 if(phase==0){
  if(!IsGetHero(DIANA)||!IsGetHero(MAXX)){trace("FAIL projectile fixture requires actually unlocked heroes in its source");return true;}
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}
  if(CastleConstructionPresentationActive()){tap(1900000300);return false;}
  if(CastleConstructionBusy())return false;
  if(!active){if(entryChoiceOpen)tapBox(entryChoiceBox(1));else tapBox(lobbyStart(layout()));return false;}
  if(entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active()||run.tray.size()||!run.boardResolved()||run.board.empty())return false;
  for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family!=Sword){const auto from=visibleCell(i,layout());if(from.w){queueVisibleDrag(from,rouletteTrash(layout()));return false;}}
  run.enemyHp=run.enemyMax=1000000000;run.enemyAttack=1;run.enemyGuard=0;
  trace("FIXTURE projectile target HP=1000000000, attack=1, native monster mechanics retained; no ownership or currency granted; not real boss/balance evidence");
  tapBox(layout().attack);phase=2;return false;
 }
 if(phase==2){if(!run.attacking)return false;
  // Quote the immutable queue after Core consumes the release. Reading Stats
  // in the same frame as the final drag used a costume value from before redraw.
  Run probe=run;probe.enemyHp=1000000000;probe.enemyGuard=0;probe.nextShot=0;probe.damageDone=0;probe.counterResolved=false;
  while(probe.step()){}if(probe.shouldCounterattack())probe.counterattack();probe.finish();expectedHp=probe.enemyHp;phase=1;return false;
 }
 if(phase==1){
  if(action.caster.type==DIANA&&nativeSkill.spawned>0&&!gunnerCaptured){gunnerCaptured=true;capture("qa-gunner-basic-projectile");return false;}
  if(run.attacking||animation)return false;
  char out[180];snprintf(out,sizeof(out),"OBS actual projectile exchange enemy_hp=%lld expected=%lld delivered=%lld",run.enemyHp,expectedHp,1000000000-run.enemyHp);trace(out);
  const bool ok=run.enemyHp==expectedHp&&expectedHp<1000000000;trace(ok?"PASS actual party projectile exchange delivers exact model damage through real native contacts":"FAIL actual projectile playback misses or duplicates model damage");capture("qa-party-projectile-result");return true;
 }
 return false;
#else
 trace("FAIL projectile fixture unavailable outside Windows Debug");return true;
#endif
}
