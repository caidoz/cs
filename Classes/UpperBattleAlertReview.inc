static void upperBattleAlertReview(const Layout& l){
 static int warmup=0,phase=0;static std::string model,account;
 if(reviewCapturePending||phase>=3)return;
 if(warmup++<60){entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();combatTurnText.reset();return;}
 if(phase==0){model=run.encode();account=QAAccountSnapshot();}
 const auto header=combatProgressHeaderBox(l);const float rail=portraitRailGround>0?portraitRailGround-portraitCameraY:l.ground-portraitCameraY;
 const float expected=rail+(header.y-header.h-rail)*2.f/3.f;
 reviewTrace(std::abs(expected-combatAlertCenterY(l))<.01f?"PASS alert center is two thirds from rail toward progress header":"FAIL alert anchor fraction");
 int height=0;
 if(phase<2){const int width=(int)std::round(std::min(DX-48*l.scale,568*l.scale)*.70f);height=combatAlertFitHeight(l,(int)std::round(width*340.f/1320.f));drawTurnCallout(l,phase==1,CombatText::Enter+.5f);}
 else {const auto oldAge=bossArrivalAge;const auto oldName=bossArrivalName;bossArrivalAge=.8f;bossArrivalName=u8"\ub2aa\uc758 \uc8fc\uc778";height=(int)(combatBossBannerWidth(l)/3.f);drawBossArrival(l);bossArrivalAge=oldAge;bossArrivalName=oldName;}
 const int top=combatAlertTop(l,height);
 reviewTrace(top<=header.y-header.h-(int)(8*l.scale)+1?"PASS native alert stays below fixed stage progress":"FAIL alert overlaps progress");
 reviewTrace(run.encode()==model&&QAAccountSnapshot()==account?"PASS alert placement preserves combat journal and account":"FAIL alert placement changed state");
 char text[240];snprintf(text,sizeof(text),"ALERT_GEOMETRY kind=%d rail=%.2f header_bottom=%d desired_center=%.2f actual_center=%.2f top=%d height=%d",phase,rail,header.y-header.h,expected,top-height*.5f,top,height);reviewTrace(text);
 const char* names[]={"upper-player-turn","upper-enemy-turn","upper-boss"};reviewCapture(names[phase]);
 if(++phase==3)reviewTrace("DONE upper battle alert review");
}
