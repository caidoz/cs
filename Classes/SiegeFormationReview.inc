// Isolated native fixture: never used by the natural campaign.
if(getenv("CS_SIEGE_FORMATION_REVIEW")){
 static int sample=0,hold=0;static long long before=0;
 if(sample>=6)return;
 if(sample==0&&hold==0){
  if(Siege::phase!=0||introActive()||entering()||animation||run.attacking)return;
  const char* path=getenv("CS_QA_ACCOUNT_PATH");
  if(!path||std::string(path).find("debug-siege-account")==std::string::npos){reviewTrace("FAIL formation fixture account gate");return;}
  GrantHeroFragments(1,100,false);GrantHeroFragments(2,100,false);
 }
 if(sample<4){
  if(hold++==0){
   Siege::heroMax=Siege::foeHeroMax=300;Siege::castleMax=Siege::foeCastleMax=100000;
   run.maxLives=run.enemyMax=Siege::foe.maxLives=Siege::foe.enemyMax=100300;
   run.lives=run.enemyHp=Siege::foe.lives=Siege::foe.enemyHp=100300-sample*100;
   Siege::turnNo=sample*5+1;Siege::markFallen();return;
  }
  if(hold<6)return;
  const unsigned expected=sample==0?7:sample==1?6:sample==2?4:0;
  unsigned friendly=0,enemy=0;
  for(int h=0;h<3;++h){if(drawnPartyVisible[h])friendly|=1u<<h;if(Siege::defenderPartyVisible[h])enemy|=1u<<h;}
  reviewTrace(friendly==expected&&enemy==expected?"PASS native both sides hide dead heroes and retain living heroes":"FAIL native living visibility");
  if(sample==1)reviewTrace(std::abs(drawnPartyX[1]-combatHeroHomeX(layout()))<1?"PASS native next hero occupies front seat":"FAIL native formation advance");
  if(sample==2)reviewTrace(std::abs(drawnPartyX[2]-combatHeroHomeX(layout()))<1?"PASS native last hero occupies front seat":"FAIL native last hero advance");
  reviewTrace(run.siegeDamageMultiplier==sample+1&&Siege::foe.siegeDamageMultiplier==sample+1?"PASS native round escalation applies symmetrically":"FAIL native round multiplier");
  char name[64];snprintf(name,sizeof(name),"formation-stage-%d",sample);reviewCapture(name);
  if(sample==3){before=run.enemyHp;run.enemyGuard=run.enemyGuardMax=0;reviewTrace(enemyBodyX>DX/2?"PASS native all fallen targets actual opposing castle":"FAIL native castle target");}
  ++sample;hold=0;return;
 }
 if(!hold){
  before=run.enemyHp;
  if(sample==4){
   // Restore only this isolated fixture's attackers to prove native melee contacts.
   Siege::fallenHeroes[0]=0;run.lives=run.maxLives;Siege::markFallen();
   reviewTap(layout().attack);
  }else reviewTap(layout().cannon);
  hold=1;return;
 }
 if(run.attacking||animation)return;
 if(run.enemyHp<before){
  if(sample==4){reviewTrace("PASS native melee physically reduces castle HP");reviewCapture("formation-castle-melee");sample=5;hold=0;return;}
  reviewTrace("PASS native final cannon physically reduces castle HP");reviewCapture("formation-castle-impact");reviewTrace("DONE siege formation review");sample=6;
 }
 return;
}
