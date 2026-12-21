// Isolated native QA: every settings action uses Core pointer release dispatch.
static bool settingsTour(){
 static int stage=0,delay=60,index=0,scene=0,savedBgm=0,savedSe=0,savedVibration=0,starts=0,linkIndex=0;
 static long long gold=0;static bool failed=false;static int headerWait=0;
 if(delay-->0)return false;
 const auto check=[&](bool yes,const char* message){trace((std::string(yes?"PASS ":"FAIL ")+message).c_str());failed|=!yes;};
 const auto click=[&](int command){const bool yes=tap(command);if(!yes){char state[320];snprintf(state,sizeof(state),"OBS settings missing target cmd=%d stage=%d draw=%d menu=%d depth=%d popups=%d touchIndex=%d titleCamp=%d construction=%d completion=%d title=%.2f",command,stage,drawHandle,curMenu,menuDepth,popUpCnt,touchIndex,titleCampOnly,CastleConstructionBusy(),CastleConstructionPresentationActive(),titleLobbyClock);trace(state);if(stage==1)capture("qa-settings-missing-header");}check(yes,"settings control reached through real Core pointer callbacks");delay=12;};
 if(stage==0){
  if(robin.lv<=0&&ao[PLAYER].lv<=0&&robin.charData[ROBIN].equip[EQUIP_WEAPON].id<=0)return false;
  if(const char* mode=getenv("CS_QA_SETTINGS_RELOAD")){
   char out[180];snprintf(out,sizeof(out),"OBS persisted options language=%d bgm=%d se=%d vibration=%d size=%d language_offset=%d",option.language,option.bgm,option.se,option.vibration,(int)sizeof(option),(int)offsetof(OPTION,language));trace(out);
   check(option.language==0,"startup uses Korean even when another language was saved");
   check(!option.bgm&&!option.se&&option.vibration,"device sound and vibration preferences survive cold load and account creation");return true;
  }
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;gold=robin.gold;stage=1;delay=30;return false;
 }
 if(stage==1){
  // A real paid construction may finish during the previous sortie. Its
  // completion presentation owns input until the player acknowledges it.
  if(CastleConstructionPresentationActive()){
   if(CastleCompletionScene::age>=19&&tap(1900000300))trace("OBS settings acknowledged actual elapsed construction through Core input");
   return false;
  }
  // Only the isolated copied run is ended; the source account stays intact.
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));trace("OBS settings fixture ends copied pending battle through real Core input");delay=30;return false;}
  // GotoLobby/load acknowledgement may clear hit targets between update and
  // draw. Wait for the actual rendered header, with a bounded failure timeout.
  Box headerTarget;if(!RailStory::find(TOUCH_FUNC_SETTING,&headerTarget)&&++headerWait<180)return false;
  click(TOUCH_FUNC_SETTING);stage=2;return false;
 }
 if(stage==2){
  check(!GameNotifications::supported(),"desktop excludes unsupported mobile reminder controls");
  Box box;check(!RailStory::find(TOUCH_FUNC_OPTION_PUSHALARM,&box)&&!RailStory::find(TOUCH_FUNC_OPTION_PUSHALARM_TYPE,&box),"unsupported reminders have no reserved input targets");
  savedBgm=option.bgm;savedSe=option.se;savedVibration=option.vibration;
  Box target;if(RailStory::find(TOUCH_FUNC_OPTION_BGM,&target)){
   Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
   if(core){cocos2d::Touch pointer;pointer.setTouchInfo(997,target.x+target.w/2,DY-target.y+target.h/2);core->onTouchBegan(&pointer,nullptr);core->onTouchCancelled(&pointer,nullptr);check(option.bgm==savedBgm,"cancelled settings press does not toggle");}
  }
  const int canary=AudioEngine::play2d("res/lobby-embers-at-rest.ogg",true,0);
  click(TOUCH_FUNC_OPTION_BGM);check(canary>=0&&AudioEngine::getState(canary)!=AudioEngine::AudioState::ERROR,"music toggle does not stop an unrelated active audio voice");AudioEngine::stop(canary);stage=3;return false;
 }
 if(stage==3){check(option.bgm!=savedBgm,"music toggles once on release");check(option.se==savedSe,"music toggle preserves effect setting");check(option.bgm||GameBgmVoiceCount()==0,"music mute stops current and crossfade voices");click(TOUCH_FUNC_OPTION_BGM);stage=4;return false;}
 if(stage==4){check(option.bgm==savedBgm,"music toggle restores original setting");click(TOUCH_FUNC_OPTION_SE);stage=5;return false;}
 if(stage==5){check(option.se!=savedSe,"sound effect toggle works");click(TOUCH_FUNC_OPTION_SE);stage=6;return false;}
 if(stage==6){check(option.se==savedSe,"effect toggle restores original setting");
  if(!VibrationSupported()){Box b;check(!RailStory::find(TOUCH_FUNC_OPTION_VIBRATION,&b),"unsupported haptics has no setting target");stage=8;return false;}
  click(TOUCH_FUNC_OPTION_VIBRATION);stage=7;return false;}
 if(stage==7){check(option.vibration!=savedVibration,"vibration toggle works in current scene");click(TOUCH_FUNC_OPTION_VIBRATION);stage=8;return false;}
 if(stage==8){check(option.vibration==savedVibration,"vibration restores original setting");starts=GameBgmStartCount();capture(scene?"qa-title-settings":"qa-lobby-settings");stage=9;delay=20;return false;}
 if(stage==9){check(GameBgmStartCount()==starts,"settings redraw does not restart music");click(TOUCH_FUNC_OPTION_LANGUAGE);stage=10;return false;}
 if(stage==10){
  bool all=true;Box b;for(int i=0;i<12;++i)all&=RailStory::find(TOUCH_FUNC_OPTION_LANGUAGE_SELECT+i,&b);
  check(all,"all twelve language choices remain reachable");char name[64];snprintf(name,sizeof(name),"qa-languages-%02d-%s",scene,GameLocalization::code(index));capture(name);stage=11;return false;
 }
 if(stage==11){click(TOUCH_FUNC_OPTION_LANGUAGE_SELECT+index);stage=12;return false;}
 if(stage==12){check(option.language==index,"language selection applies through Core");check(GameLocalization::entries()>=56,"bundled locale catalog is loaded");check(index==0||strcmp(GameLocalization::text(u8"설정"),u8"설정")!=0,"selected locale changes visible settings text");
  char name[64];snprintf(name,sizeof(name),"qa-selected-%02d-%s",scene,GameLocalization::code(index));capture(name);stage=13;return false;}
 if(stage==13){
  // Selection keeps the picker open; close that modal through its actual X.
  click(TOUCH_FUNC_POPUP_CLOSE);++index;stage=index<12?9:14;return false;
 }
 if(stage==14){
  linkIndex=0;stage=20;return false;
 }
 if(stage==15){click(TOUCH_FUNC_TITLE_OPTION);stage=2;return false;}
 if(stage==16){
  check(robin.gold==gold,"settings QA never spends account gold");
  // Persist a recognizable option combination for independent process reload QA.
  if(option.bgm){click(TOUCH_FUNC_OPTION_BGM);return false;}
  if(option.se){click(TOUCH_FUNC_OPTION_SE);return false;}
  if(!option.vibration){
   if(VibrationSupported()){click(TOUCH_FUNC_OPTION_VIBRATION);return false;}
   // Isolated persistence fixture also covers stored options from capable devices.
   option.vibration=true;SaveOption();
  }
  char out[200];snprintf(out,sizeof(out),"OBS option layout size=%d language_offset=%d language=%d bgm=%d se=%d vibration=%d",(int)sizeof(option),(int)offsetof(OPTION,language),option.language,option.bgm,option.se,option.vibration);trace(out);
  trace(failed?"FAIL settings tour":"PASS title and lobby settings actions and all locales");return true;
 }
 if(stage==20){const int commands[]={TOUCH_FUNC_OPTION_POLICY,TOUCH_FUNC_OPTION_PRIVACY,TOUCH_FUNC_OPTION_RATES};DeviceSettings::lastExternalURL.clear();click(commands[linkIndex]);stage=21;return false;}
 if(stage==21){const char* expected=linkIndex==2?NetRatesUrl():NetTermsUrl(linkIndex==1);check(DeviceSettings::lastExternalURL==expected&&!DeviceSettings::lastExternalURL.empty(),"policy/privacy/rates buttons hand off configured URL without launching external apps in QA");if(++linkIndex<3)stage=20;else{click(TOUCH_FUNC_OPTION_HELP);stage=22;}return false;}
 if(stage==22){capture(scene?"qa-title-support":"qa-lobby-support");click(TOUCH_FUNC_OPTION_HELP_MAIL);stage=23;return false;}
 if(stage==23){check(DeviceSettings::lastExternalURL.find("mailto:support@bigpixel.kr?")==0,"support opens a mail draft handoff without sending or attaching account data");click(TOUCH_FUNC_POPUP_CLOSE);stage=24;return false;}
 if(stage==24){
  if(!scene){while(popUpCnt)ClosePopUp();GotoTitle();curMenu=MENU_LOGIN;titleLobbyClock=-1;scene=1;index=0;delay=150;stage=15;return false;}
  stage=16;return false;
 }
 return false;
}
