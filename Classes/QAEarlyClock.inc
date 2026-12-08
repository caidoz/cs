// Explicitly requested long-running QA. No progression, wallet or timer injection.
static bool earlyClockTour(){
 using Clock=std::chrono::steady_clock;
 static bool initialized=false,done=false;static auto began=Clock::now(),lastInput=began,lastReport=began;
 static int initial=0,last=0,phase=0;static double idleAt=0;static int idleSeconds=0;
 if(done)return true;
 const auto now=Clock::now();const double elapsed=std::chrono::duration<double>(now-began).count();
 const bool idle=getenv("CS_QA_EARLY_CLOCK_IDLE")!=nullptr;
 const auto report=[&](const char* label){char line[320];snprintf(line,sizeof(line),"OBS early clock %s wall=%.3f seconds=%d initial=%d version=%d legacy=%d cost=%d energy=%lld story=%d",label,std::chrono::duration<double>(Clock::now()-began).count(),robin.earlyProgression.seconds,initial,robin.earlyProgression.version,robin.earlyProgression.legacy,EarlyBattleEntryCost(),robin.heart,robin.railStory);trace(line);};
 if(!initialized){
  if(robin.railStory<18||drawHandle!=MD_LOBBY)return false;
  if(resumePromptOpen){tapBox(resumeChoiceBox(1));return false;}
  EarlyProgressionEnsure();initial=last=robin.earlyProgression.seconds;began=lastInput=lastReport=now;
  if(robin.earlyProgression.version!=1||robin.earlyProgression.legacy||(initial>=EarlyProgression::FreeSeconds&&!getenv("CS_QA_EARLY_CLOCK_COLD_PROBE"))){trace("FAIL clock QA requires genuine new-account early state");done=true;return true;}
  // A harmless empty-world pointer exercises the actual input activity hook.
  tapBox({DX-2,(int)(DY*.45f),1,1});initialized=true;report("begin");capture("qa-early-clock-begin");
  if(getenv("CS_QA_EARLY_CLOCK_COLD_PROBE")){trace(EarlyBattleEntryCost()==(initial>=EarlyProgression::FreeSeconds?5:0)?"PASS cold clock restores its actual entry quote":"FAIL cold clock restores a different entry quote");trace("DONE early clock QA");done=true;return true;}return false;
 }
 if(robin.earlyProgression.seconds<last){trace("FAIL cumulative early clock moved backward");done=true;return true;}last=robin.earlyProgression.seconds;
 if(std::chrono::duration<double>(now-lastReport).count()>=60){report("minute");lastReport=now;}
 if(idle){
  if(phase==0&&elapsed>=132){idleAt=elapsed;idleSeconds=last;phase=1;report("idle-stopped");}
  if(phase==1&&elapsed-idleAt>=12){
   if(last!=idleSeconds||last-initial<117||last-initial>122){trace("FAIL inactive clock did not stop at the real two-minute boundary");done=true;return true;}
   trace("PASS inactive clock stops after two real foreground minutes");tapBox({DX-2,(int)(DY*.45f),1,1});idleAt=elapsed;idleSeconds=last;phase=2;
  }
  if(phase==2&&elapsed-idleAt>=31){
   if(last-idleSeconds<28||last-idleSeconds>33){trace("FAIL actual Core pointer did not resume cumulative clock");done=true;return true;}
   trace("PASS real Core pointer resumes cumulative clock without a timer grant");
   MergeRouletteSuspend();NetSuspend();report("suspended");capture("qa-early-clock-suspended");trace("DONE early clock QA");done=true;return true;
  }
 }else{
  if(std::chrono::duration<double>(now-lastInput).count()>=30){tapBox({DX-2,(int)(DY*.45f),1,1});lastInput=now;}
  // Foreground frame time can lag wall time under load; never accelerate it.
  if(last>=EarlyProgression::FreeSeconds){
   if(EarlyBattleEntryCost()!=5){trace("FAIL real four-hour boundary did not restore ordinary admission quote");done=true;return true;}
   trace("PASS real cumulative four-hour boundary restores paid quote without touching wallet");
   MergeRouletteSuspend();NetSuspend();report("suspended");capture("qa-early-clock-four-hours");trace("DONE early clock QA");done=true;return true;
  }
 }
 return false;
}
