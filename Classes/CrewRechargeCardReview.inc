// Explicit visual cooldown fixture; gameplay activation is checked separately.
if(review&&std::getenv("CS_CREW_RECHARGE_CARD_REVIEW")){
 static int phase=0,hold=0;static bool started=false;
 if(reviewCapturePending||phase>=6)return;
 if(!started){started=true;run=Run();run.roster=&roster;run.choosing=false;crewRechargeVisual.clear();entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;}
 const int waits[6]={0,3,2,1,1,0};run.crewCooldown[3]=waits[phase];
 cocos2d::Director::getInstance()->setDisplayStats(false);UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x17252F);
 const char* names[6]={"READY / FIRST CAST","USED / DARK","CAST TURN / EMPTY","TURN ONE / FILLING","TURN ONE / ONE HALF","READY / COMPLETION GLOW"};
 label(names[phase],DX/2,DY-28,.6f,0xFFE071);
 Block card;card.family=MergeTrees::Role(3);card.crew=3;card.level=MergeTrees::Star(3);
 const bool gridSized=getenv("CS_RECHARGE_GRID_SIZED")!=nullptr;
 const int cw=gridSized?64:96,ch=gridSized?128:240;
 drawBlock(card,{65,DY-110,cw,ch});drawBlock(card,{210,DY-110,cw,ch});
 card.rot=true;drawBlock(card,{355,DY-160,ch,cw});
 auto& fx=crewRechargeVisual[&run].crew[3];
 const bool settled=phase==0||phase==1||phase==3?hold>=((phase==3)?7:3):phase==5?fx.readyAge>.55f:fx.age>=CrewRechargePresentation::FillSeconds;
 if(settled){
  char line[180];snprintf(line,sizeof(line),"RECHARGE phase=%d wait=%d amount=%.4f age=%.3f ready=%d",phase,waits[phase],fx.amount,fx.age,run.crewReady(3));reviewTrace(line);
  const bool valid=run.crewReady(3)==(waits[phase]==0)&&(phase!=2||std::abs(fx.amount)<.001f)&&(phase!=4||std::abs(fx.amount-.5f)<.001f);
  reviewTrace(valid?"PASS card recharge presentation preserves gameplay readiness":"FAIL recharge readiness or fraction");
  char name[48];snprintf(name,sizeof(name),"crew-recharge-%02d",phase);reviewCapture(name);hold=0;
  if(++phase==6)reviewTrace("DONE crew recharge card review");
 }else ++hold;
 return;
}
