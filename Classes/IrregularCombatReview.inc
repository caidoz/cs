// Explicitly prepared isolated fixture. Real Core drags/taps and native contacts.
void irregularCombatReview(const Layout& l){
 static int phase=0,age=0;static long long hp=0,quote=0;static bool checked=false;static cocos2d::Touch finger;static float sx=0,sy=0,ex=0,ey=0;
 if(reviewCapturePending||phase==7)return;
 const auto fail=[&](const char* note){reviewTrace(note);phase=7;};
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
 if(!core){fail("FAIL irregular missing Core");return;}
 const auto pointer=[&](int kind,float x,float y){finger.setTouchInfo(989,x,DY-y);if(kind==0)core->onTouchBegan(&finger,nullptr);else if(kind==1)core->onTouchMoved(&finger,nullptr);else core->onTouchEnded(&finger,nullptr);};
 if(phase==0){
  run=Run();run.roster=&roster;run.choosing=false;run.stage=run.wave=0;run.setBattleShape(0);run.setVitals(1000000,0);run.guard=0;run.setCastleHealth(1000000);run.enemyHp=run.enemyMax=1000000000;run.enemyAttack=1;run.configureGroup(ENEMY_SNAIL,1);run.families[0]=Sword;run.families[1]=Boots;run.families[2]=Armor;
  Block sword;sword.family=Sword;sword.x=3;sword.y=0;run.stampGeometry(sword);run.board.push_back(sword);
  Block a;a.family=Boots;a.x=a.y=1;a.level=1;run.stampGeometry(a);run.board.push_back(a);
  Block b=a;b.level=2;b.x=b.y=-1;b.rot=true;run.stampGeometry(b);run.tray.push_back(b);
  entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();animation=0;spinFlightFrame=-1;pendingPass=false;holdVitals=true;enemyTurn=EnemyTurn();action=CombatAction();resetCastleSorties(true);updateHeroCostume(false);
  reviewTrace("OBS prepared isolated L-boot interlock fixture; no natural-account grants");phase=1;age=0;return;
 }
 if(phase==1){if(++age<40||deckArriving())return;
  reviewCapture("irregular-before-drag");const auto from=slotWindow(l.slot,0);sx=from.x+from.w*.5f;sy=from.y-from.h*.5f;
  const auto to=gridBox(AdaptiveUi::uprightGrid()?Wide(run.tray[0])-1:0,0,1,1,l);ex=to.x+to.w*.5f;ey=to.y-to.h*.5f;
  pointer(0,sx,sy);if(picked<0||!pickedTray){fail("FAIL irregular Core tray pickup");return;}phase=2;age=0;return;
 }
 if(phase==2){const float t=std::min(1.f,++age/18.f);pointer(1,sx+(ex-sx)*t,sy+(ey-sy)*t);if(age<22)return;pointer(2,ex,ey);phase=3;age=0;return;}
 if(phase==3){if(++age<8)return;
  if(run.attacking||pendingPass||run.board.size()!=3||!run.tray.empty()||!run.boardResolved()||OverlapCells(run.board[1],run.board[2])||run.freeCells()!=12||run.battleEnergy!=Run::BattleEnergyMax){fail("FAIL irregular Core interlock or free-arrange clock");return;}
  const auto& a=run.board[1];const auto& b=run.board[2];const int overlap=std::max(0,std::min(a.x+Wide(a),b.x+Wide(b))-std::max(a.x,b.x))*std::max(0,std::min(a.y+Tall(a),b.y+Tall(b))-std::max(a.y,b.y));
  if(overlap<=0){fail("FAIL irregular rectangles did not interlock");return;}
  reviewTrace("PASS Core drag fits native L-boots inside the other footprint hole; no merge, spend or turn");reviewCapture("irregular-interlocked");
  const auto cell=gridBox(run.board[2].x,run.board[2].y,1,1,l);pointer(0,cell.x+cell.w*.5f,cell.y-cell.h*.5f);pointer(2,cell.x+cell.w*.5f,cell.y-cell.h*.5f);phase=4;age=0;return;
 }
 if(phase==4){if(++age<8)return;if(QuarterTurns(run.board[2])!=2||!run.boardResolved()||run.battleEnergy!=Run::BattleEnergyMax){fail("FAIL irregular square Core rotation or clock");return;}
  reviewTrace("PASS square L-boot rotates through actual Core tap; mask/image remain aligned");reviewCapture("irregular-rotated");hp=run.monsterHealth();quote=run.preview(stats);phase=5;age=0;return;
 }
 if(phase==5){if(++age<5)return;pointer(0,l.attack.x+l.attack.w*.5f,l.attack.y-l.attack.h*.5f);pointer(2,l.attack.x+l.attack.w*.5f,l.attack.y-l.attack.h*.5f);
  if(!run.attacking||quote<=0||run.battleEnergy!=Run::BattleEnergyMax-1){fail("FAIL irregular native attack input");return;}phase=6;return;
 }
 if(phase==6){if(run.attacking){if(!checked&&run.contactShot>=0){Run copy;copy.roster=&roster;const auto wire=run.encode();if(!copy.decode(wire)||copy.encode()!=wire){fail("FAIL irregular queued-contact geometry save");return;}reviewTrace("PASS irregular geometry and queued native contact survive save/reload");checked=true;}return;}
  char note[160];snprintf(note,sizeof(note),"IRREGULAR_COMBAT forecast=%lld actual=%lld energy=%d",quote,hp-run.monsterHealth(),run.battleEnergy);reviewTrace(note);
  if(quote!=hp-run.monsterHealth()||run.battleEnergy!=Run::BattleEnergyMax||!checked){fail("FAIL irregular native physical damage or payment");return;}
  reviewTrace("PASS interlocked gear participates in real native combat with exact damage, one paid action and existing boot supply restoration");reviewCapture("irregular-native-contact");reviewTrace("DONE irregular native combat review");phase=7;
 }
}
