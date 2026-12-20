// Isolated native battle-input handler regression; never run against a campaign.
void discardProtectionReview(const Layout& l){
 static int sample=0,phase=0,wait=0,gesture=0,selected=-1;static std::string before,owned;
 if(reviewCapturePending)return;
 if(sample>=6){if(phase!=9){reviewTrace("DONE protected weapon discard review");phase=9;}return;}
 if(wait-->0)return;
 const int who=sample/2;const bool trayOnly=sample%2!=0;
 if(phase==0){
  run=Run();run.roster=&roster;run.choosing=false;run.setShape(castleShape(0));
  Block weak;weak.family=Sword;weak.level=1;weak.weaponHero=who;
  if(who){weak.visualW=1;weak.visualH=2;}
  if(trayOnly)run.tray={weak};
  else{weak.x=0;weak.y=0;Block worn=weak;worn.level=2;worn.x=2;run.board={weak,worn};}
  run.enemyHp=run.enemyMax=1000000;run.setVitals(10000,0);
  entryElapsed=introElapsed=-1;animation=0;spinFlightFrame=-1;spinDrops.clear();
  // No paid turn is pending: a resolved board must remain idle for the gesture.
  automaticMerge=AutomaticMerge();pendingPass=false;picked=finger=-1;
  resetCastleSorties(true);action=CombatAction();enemyTurn=EnemyTurn();
  message.clear();messageTime=0;phase=1;gesture=0;wait=8;return;
 }
 if(phase==1){
  Box source={l.slot.x,l.slot.y,l.slot.w/3,l.slot.h};
  if(!trayOnly){const Block& b=run.board[1];bool found=false;
   for(int y=0;y<Tall(b)&&!found;++y)for(int x=0;x<Wide(b)&&!found;++x)
    if(Occupies(b,x,y)){source=gridBox(b.x+x,b.y+y,1,1,l);found=true;}
  }
  const Box trash=rouletteTrash(l);
  if(gesture==0){MergeRouletteTouch(0,996,source.x+source.w/2,source.y-source.h/2);selected=picked;gesture=1;wait=3;return;}
  if(gesture==1){MergeRouletteTouch(1,996,trash.x+trash.w/2,trash.y-trash.h/2);gesture=2;wait=3;return;}
  before=run.encode();owned=QAAccountSnapshot();MergeRouletteTouch(2,996,trash.x+trash.w/2,trash.y-trash.h/2);
  const bool valid=run.encode()==before&&QAAccountSnapshot()==owned&&picked==-1&&messageTime>0&&
   !std::strcmp(run.lastFail,trayOnly?"last_weapon":"equipped_weapon");
  if(!valid){char info[300];std::snprintf(info,sizeof(info),"OBS discard sample=%d selected=%d picked=%d reason=%s message=%.2f sameRun=%d sameOwned=%d entering=%d intro=%d deck=%d wave=%d",sample,selected,picked,run.lastFail,messageTime,run.encode()==before,QAAccountSnapshot()==owned,entering(),introActive(),deckArriving(),waveTransition.active());reviewTrace(info);}
  reviewTrace(valid?"PASS battle touch handler rejects protected weapon without changing combat or ownership":"FAIL protected weapon battle touch discard");
  phase=2;wait=3;return;
 }
 if(phase==2){
  char name[80];std::snprintf(name,sizeof(name),"protected-weapon-%d-%s",who,trayOnly?"last":"equipped");
  reviewCapture(name);++sample;phase=0;
 }
}
