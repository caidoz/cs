// Read-only menu tour after an actual Core language selection. No purchases/claims.
static bool localizationTour(){
 static int phase=0,wait=60,language=0,page=0;static long long gold=0;
 if(wait-->0)return false;
 const auto click=[&](int command){if(!tap(command)){char line[160];snprintf(line,sizeof(line),"FAIL localization control missing phase=%d page=%d language=%d command=%d",phase,page,language,command);trace(line);return false;}wait=14;return true;};
 const auto close=[&](){Box b;if(RailStory::find(TOUCH_FUNC_POPUP_CLOSE,&b))return click(TOUCH_FUNC_POPUP_CLOSE);if(RailStory::find(TOUCH_FUNC_GAMEMENU_OUT,&b))return click(TOUCH_FUNC_GAMEMENU_OUT);trace("FAIL localized menu has no Core back target");return false;};
 if(phase==0){if(TitleLoginBusy()||titleLobbyClock>=0)return false;GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);gold=robin.gold;phase=1;wait=30;return false;}
 if(phase==1){if(!click(TOUCH_FUNC_SETTING))return true;phase=2;return false;}
 if(phase==2){if(!click(TOUCH_FUNC_OPTION_LANGUAGE))return true;phase=3;return false;}
 if(phase==3){if(!click(TOUCH_FUNC_OPTION_LANGUAGE_SELECT+language))return true;phase=4;return false;}
 if(phase==4){if(option.language!=language){trace("FAIL localization language release lost");return true;}if(language==1)capture("qa-native-language-picker");if(!close())return true;phase=5;return false;}
 if(phase==5){if(!close())return true;phase=6;return false;}
 if(phase==6){char image[80];snprintf(image,sizeof(image),"localized-%02d-lobby",language);capture(image);page=0;phase=7;return false;}
 if(phase==7){const int commands[]={TOUCH_FUNC_SHOP,TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_POPUP_CREWLIST,TOUCH_FUNC_POPUP_CASTLEMENU};if(!click(commands[page]))return true;phase=8;wait=24;return false;}
 if(phase==8){char name[80];snprintf(name,sizeof(name),"localized-%02d-menu-%d",language,page);capture(name);phase=9;return false;}
 if(phase==9){if(!close())return true;phase=10;return false;}
 if(phase==10){if(robin.gold!=gold){trace("FAIL localization menu preview spends gold");return true;}if(++page<4){phase=7;return false;}
  char line[120];snprintf(line,sizeof(line),"PASS localized Core menu tour language=%d code=%s",language,GameLocalization::code(language));trace(line);
  if(++language<12){phase=1;return false;}phase=11;return false;
 }
 if(phase==11){trace("PASS localized menus through real Core");return true;}
 return false;
}
