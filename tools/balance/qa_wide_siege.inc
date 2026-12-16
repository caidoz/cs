namespace QAWideSiegeAudit {
bool started=false,done=false,enemySeen=false,opponentBlocked=false;int stage=0,age=0;
void prepare(){
 if(!getenv("CS_QA_WIDE_SIEGE_AUDIT")||!crewSampleReady||started)return;
 HeroFragmentsEnsure();robin.heroFragments[DIANA]=robin.heroFragments[MAXX]=100;
 Siege::begin();run.choosing=Siege::foe.choosing=false;Siege::phase=0;
 run.lives=run.maxLives=run.enemyHp=run.enemyMax=1000000;
 Siege::foe.lives=Siege::foe.maxLives=Siege::foe.enemyHp=Siege::foe.enemyMax=1000000;
 entryElapsed=introElapsed=-1;startEventElapsed=-1;animation=0;resetCastleSorties(true);
 started=true;age=0;reviewTrace("INFO prepared isolated PVP profiles; real Core input and actual opponent; no natural acquisition or timer claim");
}
void pointer(const Box& b){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return;
 cocos2d::Touch t;t.setTouchInfo(985,b.x+b.w/2,DY-(b.y-b.h/2));core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);}
void draw(){
 if(!getenv("CS_QA_WIDE_SIEGE_AUDIT")||!started||done||reviewCapturePending)return;
 if(++age>6000){reviewTrace("FAIL wide PVP audit timeout");done=true;return;}
 const auto l=layout();
 if(stage==0){
  if(age<90||entering()||introActive()||deckArriving())return;
  if(!AdaptiveUi::wideSiege()||AdaptiveUi::controlOrigin()!=0){reviewTrace("FAIL wide PVP left friendly controls");done=true;return;}
  reviewCapture("wide-pvp-friendly");
  const auto own=run.encode(),other=Siege::foe.encode();Box right=l.attack;right.x+=(int)AdaptiveUi::siegeSideX(true);pointer(right);
  opponentBlocked=run.encode()==own&&Siege::foe.encode()==other;
  reviewTrace(opponentBlocked?"PASS opponent pane Core tap leaves both actual boards unchanged":"FAIL opponent pane accepted player input");
  stage=1;age=0;return;
 }
 if(stage==1){if(age<30)return;pointer(l.cannon);if(!run.attacking){reviewTrace("FAIL wide PVP actual friendly action input");done=true;return;}reviewTrace("PASS wide PVP real Core left action starts actual attack");stage=2;age=0;return;}
 if(stage==2){
  if(Siege::swapped&&!enemySeen){enemySeen=true;reviewCapture("wide-pvp-opponent");
   reviewTrace(AdaptiveUi::controlOrigin()==AdaptiveUi::siegeSideX(true)&&!Siege::panelPlan().compact?"PASS opponent active controls stay right with both persistent panels":"FAIL opponent pane moved or compacted");return;}
  if(enemySeen&&!Siege::swapped&&Siege::phase==0&&!run.attacking){reviewCapture("wide-pvp-return");reviewTrace("DONE wide PVP native audit");done=true;}
 }
}
}
