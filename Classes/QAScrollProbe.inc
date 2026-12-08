// Actual Core gesture: a short deliberate drag must not receive maximum inertia.
static bool scrollProbeTour(){
 static int phase=0,hold=40,before=0;static bool measured=false;static int impulse=0,sample=0,after=0;
 if(stepVisibleDrag())return false;
 if(hold-->0)return false;hold=24;
 if(phase==0){if(TitleLoginBusy()||titleLobbyClock>=0)return false;GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);phase=1;return false;}
 if(phase==1){if(!tap(TOUCH_FUNC_SHOP))return false;phase=2;return false;}
 if(phase==2){if(!tap(TOUCH_FUNC_SHOP_MAIN_TAB+1))return false;phase=3;return false;}
 if(phase==3){before=scY[MENU_SHOP];const int y=DY/2;
  queueVisibleDrag({DX/2,y,24,24},{DX/2,y+40,24,24},[](){impulse=std::abs(scAccelY);sample=std::abs(touchPressedKey[0][1]-touchPressedKey[1][1]);after=scY[MENU_SHOP];measured=true;});phase=4;return false;}
 if(phase==4&&measured){
  const bool ok=impulse<=40&&impulse<=std::max(1,sample);
  char line[240];snprintf(line,sizeof(line),"OBS native scroll requested=40 sample=%d impulse=%d before=%d after=%d settled=%d maximum=%d",sample,impulse,before,after,scY[MENU_SHOP],TSIZE*3);trace(line);
  std::ofstream f(std::string(directory)+"scroll-probe.json");f<<"{\"requested\":40,\"sample\":"<<sample<<",\"impulse\":"<<impulse<<",\"before\":"<<before<<",\"after\":"<<after<<",\"settled\":"<<scY[MENU_SHOP]<<",\"maximum\":"<<TSIZE*3<<",\"passed\":"<<(ok?"true":"false")<<"}\n";
  capture("qa-short-scroll");trace(ok?"PASS short native Core drag keeps proportional inertia":"FAIL short native Core drag receives an excessive page fling");trace("DONE native scroll probe");return true;
 }
 return false;
}
