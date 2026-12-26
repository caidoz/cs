// Funded isolated Windows fixture: real Core input and native physical contacts.
#include "DeckLinksReview.inc"
void crewSkillTurnsReview(const Layout& l){
 if(getenv("CS_DECK_LINKS_REVIEW")){deckLinksReview(l);return;}
 static int phase=0,turn=0,age=0;static long long hp=0,quote=0;static bool checked=false;
 if(reviewCapturePending||phase==4)return;
 if(phase==0){
  run=Run();run.roster=&roster;run.choosing=false;run.stage=run.wave=0;run.setBattleShape(0);run.setVitals(1000000,0);run.lives=run.maxLives;run.guard=0;run.setCastleHealth(1000000);
  run.enemyHp=run.enemyMax=1000000000;run.enemyAttack=1;run.configureGroup(ENEMY_SNAIL,1);run.families[0]=MergeTrees::Role(6);run.families[1]=Sword;run.families[2]=Armor;
  for(int i=0;i<2;++i){Block b;b.family=MergeTrees::Role(6);b.crew=6;b.level=1;b.x=i==0?1:3;b.y=0;run.board.push_back(b);}
  Block sword;sword.family=Sword;sword.x=2;sword.y=0;sword.visualW=sword.visualH=1;sword.geometryExplicit=true;run.board.push_back(sword);
  entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();animation=0;spinFlightFrame=-1;pendingPass=false;holdVitals=true;
  enemyTurn=EnemyTurn();action=CombatAction();resetCastleSorties(true);deckReveal[6].age=MergeCombat::ResidentReveal::Duration;updateHeroCostume(false);
  phase=1;age=0;return;
 }
 if(phase==1){
  if(++age<35||deckArriving())return;
  reviewTrace(std::abs(drawnBattleCompanionZoom-MergeCombat::companionZoom(drawnBattleHeroZoom))<.0001f?"PASS fixed companion world scale without crowd fitting":"FAIL companion world scale");
  run.board[0].x=turn==2?0:1;
  hp=run.monsterHealth();quote=run.preview(stats);Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){reviewTrace("FAIL cooldown missing Core");phase=4;return;}
  cocos2d::Touch touch;touch.setTouchInfo(994,l.attack.x+l.attack.w/2,DY-(l.attack.y-l.attack.h/2));core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);
  int activeCrew=0;for(const auto& shot:run.shots)if(shot.block.crew==6&&shot.skillActive)++activeCrew;
  if(!run.attacking||activeCrew!=(turn==2?1:2)){reviewTrace("FAIL linked activation queue");phase=4;return;}
  checked=false;phase=2;return;
 }
 if(phase==2){
  if(run.attacking){if(!checked&&run.contactShot>=0){Run copy;copy.roster=&roster;const auto wire=run.encode();reviewTrace(copy.decode(wire)&&copy.encode()==wire?"PASS cooldown pending physical-contact save":"FAIL cooldown pending save");checked=true;}return;}
  char line[220];snprintf(line,sizeof(line),"COOLDOWN_TURN turn=%d active=%d remaining=%d forecast=%lld actual=%lld energy=%d",turn+1,turn==2?1:2,run.cooldown(run.board[0]),quote,hp-run.monsterHealth(),run.battleEnergy);reviewTrace(line);
  if(quote!=hp-run.monsterHealth()||run.battleEnergy!=Run::BattleEnergyMax-turn-1){reviewTrace("FAIL cooldown contact or paid action");phase=4;return;}
  if(turn<3)reviewCapture(turn==0?"cooldown-01-used":turn==1?"cooldown-02-waiting":"connections-03-detached");
  ++turn;age=0;
  if(turn==4){reviewTrace("PASS cooldown native casts have no cooldown and require linked weapons; duplicates cast independently");reviewTrace("DONE crew skill turns native review");phase=4;}
  else phase=1;
 }
}
