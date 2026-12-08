// Read-only merchandise navigation through actual Core callbacks and visible drags.
static bool gridCatalogTour(){
 static int phase=-1,hold=40,scrolls=0,stage=0;static std::string before;
 if(stepVisibleDrag())return false;
 if(hold-->0)return false;hold=24;
 const auto check=[](bool ok,const char* line){trace((std::string(ok?"PASS ":"FAIL ")+line).c_str());return ok;};
 if(phase<0){if(TitleLoginBusy()||titleLobbyClock>=0)return false;GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);phase=getenv("CS_QA_GRID_LANGUAGE")?100:0;hold=40;return false;}
 if(phase==100){if(!check(tap(TOUCH_FUNC_SETTING),"Core opens settings for grid language"))return true;phase=101;return false;}
 if(phase==101){if(!check(tap(TOUCH_FUNC_OPTION_LANGUAGE),"Core opens grid language picker"))return true;phase=102;return false;}
 if(phase==102){const int language=std::max(0,std::min(11,atoi(getenv("CS_QA_GRID_LANGUAGE"))));if(!check(tap(TOUCH_FUNC_OPTION_LANGUAGE_SELECT+language),"Core selects grid review language"))return true;phase=103;return false;}
 if(phase==103||phase==104){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE)||tap(TOUCH_FUNC_GAMEMENU_OUT),"Core closes grid language settings"))return true;phase=phase==103?104:0;return false;}
 if(phase==0){for(int v=0;v<10;++v)ProgressionHasClaimable(v);before=QAAccountSnapshot();if(!check(tap(TOUCH_FUNC_SHOP),"Core opens shop for grid catalog"))return true;phase=1;return false;}
 if(phase==1){Box box;bool absent=true;for(int n=150;n<154;++n)absent&=!RailStory::find(TOUCH_FUNC_PROGRESSION+n,&box);
  if(!check(absent,"treasure tab has no grid merchandise controls"))return true;capture("qa-grid-treasure-clean");phase=11;return false;}
 if(phase==11){if(!check(tap(TOUCH_FUNC_SHOP_MAIN_TAB+1),"Core selects package catalog"))return true;phase=2;return false;}
 if(phase==2){Box box;const int offer=TOUCH_FUNC_PROGRESSION+149+std::min(4,ProgressionGridLevel()+1);
  if(RailStory::find(offer,&box)){capture("qa-grid-permanent-offer");phase=21;return false;}
  if(++scrolls>50){check(false,"permanent grid offer reachable through real scrolling");return true;}
  queueVisibleDrag({DX/2,DY/2,24,24},{DX/2,DY/2+180,24,24});return false;}
 if(phase==21){const int offer=TOUCH_FUNC_PROGRESSION+149+std::min(4,ProgressionGridLevel()+1);if(!check(tap(offer),"Core opens permanent grid merchandise detail"))return true;phase=3;return false;}
 if(phase==3){if(!check(ProgressionActiveView()==6&&QAAccountSnapshot()==before,"grid detail preserves all owned assets"))return true;
  const int target=stage==0?1:stage==1?4:stage==2?2:3;
  if(!check(tap(TOUCH_FUNC_PROGRESSION+139+target),"Core selects grid stage preview"))return true;phase=4;return false;}
 if(phase==4){Box box;const int target=stage==0?1:stage==1?4:stage==2?2:3;
  const bool next=target==ProgressionGridLevel()+1;
  if(!check(QAAccountSnapshot()==before,"stage preview never spends or grants capacity"))return true;
  if(!next||robin.coin<Progression::gridCost(ProgressionGridLevel()))
   if(!check(!RailStory::find(TOUCH_FUNC_PROGRESSION+99+target,&box),"unaffordable or future grid has no enabled purchase target"))return true;
  char image[64];snprintf(image,sizeof(image),"qa-grid-stage-%d",target);capture(image);
  if(++stage<4){phase=3;return false;}phase=41;return false;}
 if(phase==41){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"Core returns from grid detail"))return true;phase=5;return false;}
 if(phase==5){if(!check(ProgressionActiveView()<0&&QAAccountSnapshot()==before,"grid back returns to catalog without changing assets"))return true;
  capture("qa-grid-returned-offer");trace("DONE grid catalog QA");return true;}
 return false;
}
