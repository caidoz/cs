// Pure projectile fixture, separate from the real endpoint victories/economy.
static bool partyProjectileTour(){
#if defined(_WIN32) && defined(_DEBUG)
 static int phase=0,hold=0;static long long expectedHp=0;
 static bool gunnerCaptured=false,targetCastleSelected=false;
 const char* path=getenv("CS_QA_ACCOUNT_PATH");
 if(!path||std::string(path).find("/output/rail-story/")==std::string::npos||std::string(path).find("debug-party-account-")==std::string::npos){trace("FAIL projectile fixture requires a named isolated fork");return true;}
 if(stepVisibleDrag())return false;
 if(hold>0){--hold;return false;}hold=8;
 if(phase==0){
  if(!IsGetHero(DIANA)||!IsGetHero(MAXX)){trace("FAIL projectile fixture requires actually unlocked heroes in its source");return true;}
  if(getenv("CS_QA_PARTY_TARGET_NPC")&&!targetCastleSelected){
   if(!CastleMenuModel::Owned(robin.castleProgress,7)){trace("FAIL specific projectile fixture needs already owned castle 7");return true;}
   if(active)leaveBattle(true);robin.castle=7;SetPlayerHero(ROBIN);GotoLobby();while(popUpCnt)ClosePopUp();titleLobbyClock=-1;
   targetCastleSelected=true;trace("FIXTURE selects already owned castle 7 for the observed native formation geometry; no castle ownership granted");return false;
  }
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}
  if(CastleConstructionPresentationActive()){tap(1900000300);return false;}
  if(CastleConstructionBusy())return false;
  if(!active){if(entryChoiceOpen)tapBox(entryChoiceBox(1));else tapBox(lobbyStart(layout()));return false;}
  if(entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active()||run.tray.size()||!run.boardResolved()||run.board.empty())return false;
  for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family!=Sword){const auto from=visibleCell(i,layout());if(from.w){queueVisibleDrag(from,rouletteTrash(layout()));return false;}}
  run.enemyHp=run.enemyMax=1000000000;run.enemyAttack=1;run.enemyGuard=0;
  trace("FIXTURE projectile target HP=1000000000, attack=1, native monster mechanics retained; no ownership or currency granted; not real boss/balance evidence");
  if(const char* npc=getenv("CS_QA_PARTY_TARGET_NPC")){
   const int target=atoi(npc);if(!MonsterParts::enemy(target)){trace("FAIL projectile target fixture NPC invalid");return true;}
   run.stage=7;run.wave=14;run.monsterNpc=target;run.monsterStage=run.stage;run.monsterWave=run.wave;enemyBodyKnown=false;
   trace("FIXTURE specific region-7 final-wave native target; drawn geometry settles before Core attack; no ownership/progression granted");phase=3;return false;
  }
  tapBox(layout().attack);phase=2;return false;
 }
 if(phase==3){if(!enemyBodyKnown)return false;tapBox(layout().attack);phase=2;return false;}
 if(phase==2){if(!run.attacking)return false;
  // Quote the immutable queue after Core consumes the release. Reading Stats
  // in the same frame as the final drag used a costume value from before redraw.
  Run probe=run;probe.clearContacts();probe.enemyHp=1000000000;probe.enemyGuard=0;probe.nextShot=0;probe.damageDone=0;probe.counterResolved=false;
  while(probe.step()){}if(probe.shouldCounterattack())probe.counterattack();probe.finish();expectedHp=probe.enemyHp;phase=1;return false;
 }
 if(phase==1){
  if(action.caster.type==DIANA&&nativeSkill.spawned>0&&!gunnerCaptured){
   gunnerCaptured=true;
   if(getenv("CS_QA_PARTY_TARGET_NPC")){
    float closest=1e20f;const NativeSkillFrame* frame=nullptr;const OBJECT* shot=nullptr;
    for(const auto& f:nativeSkillFrames)for(const auto& object:f.objects){const float dx=std::abs(object.second.x-f.target.x);if(dx<closest){closest=dx;frame=&f;shot=&object.second;}}
    if(frame&&shot){char msg[360];snprintf(msg,sizeof(msg),"OBS projectile nearest x=%.2f y=%.2f attack_box=%d,%d,%d,%d target_x=%.2f target_y=%.2f target_box=%d,%d,%d,%d contacts=%d scale=%.3f",(double)shot->x,(double)shot->y,shot->apx,shot->apy,shot->ax,shot->ay,(double)frame->target.x,(double)frame->target.y,frame->target.cpx,frame->target.cpy,frame->target.cx,frame->target.cy,(int)nativeSkill.contacts.size(),(double)nativeSkillObjectScale);trace(msg);}
   }
   capture("qa-gunner-basic-projectile");return false;
  }
  if(run.attacking||animation)return false;
  char out[180];snprintf(out,sizeof(out),"OBS actual projectile exchange enemy_hp=%lld expected=%lld delivered=%lld",run.enemyHp,expectedHp,1000000000-run.enemyHp);trace(out);
  const bool ok=run.enemyHp==expectedHp&&expectedHp<1000000000;trace(ok?"PASS actual party projectile exchange delivers exact model damage through real native contacts":"FAIL actual projectile playback misses or duplicates model damage");capture("qa-party-projectile-result");return true;
 }
 return false;
#else
 trace("FAIL projectile fixture unavailable outside Windows Debug");return true;
#endif
}
