namespace DeviceSettings {
bool adPrivacyRequired(){
#ifdef GAMEDEBUG
 if(getenv("CS_QA_STORE_REVIEW")){const char* path=getenv("CS_QA_ACCOUNT_PATH");if(path&&std::string(path).find("/output/store-review/")!=std::string::npos)return true;}
#endif
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 cocos2d::JniMethodInfo method;
 if(cocos2d::JniHelper::getStaticMethodInfo(method,"org/cocos2dx/cpp/AppActivity","adPrivacyOptionsRequired","()Z")){
  const bool required=method.env->CallStaticBooleanMethod(method.classID,method.methodID);method.env->DeleteLocalRef(method.classID);return required;
 }
#endif
 return false;
}
void openAdPrivacy(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 cocos2d::JniMethodInfo method;
 if(cocos2d::JniHelper::getStaticMethodInfo(method,"org/cocos2dx/cpp/AppActivity","showAdPrivacyOptions","()V")){
  method.env->CallStaticVoidMethod(method.classID,method.methodID);method.env->DeleteLocalRef(method.classID);
 }
#endif
}
std::string lastExternalURL;
void openExternal(const char* url){
 if(!url||!*url)return;lastExternalURL=url;
 // Native Core QA records the intended handoff; never launches another app.
 if(getenv("CS_QA_SETTINGS")&&getenv("CS_CASTLE_REVIEW_PATH"))return;
 cocos2d::Application::getInstance()->openURL(url);
}
}
bool DeviceOptionKey(int key){
 bool handled=true,changed=true;
 if(key==AVK_OPTION_BGM){option.bgm=!option.bgm;if(option.bgm)TimerMusic();else Stop();}
 else if(key==AVK_OPTION_SE){option.se=!option.se;if(!option.se)StopGameSfx();}
 else if(key==AVK_OPTION_VIBRATION){if(!VibrationSupported()){systemKey=0;return true;}option.vibration=!option.vibration;vibrationFrame=0;if(option.vibration)LightHaptic();}
 else if(key==AVK_OPTION_NICKNAME){Nickname::openRequested=true;changed=false;}
 else if(key>=AVK_OPTION_LANGUAGE_SELECT&&key<AVK_OPTION_LANGUAGE_SELECT+TOTALLANGUAGE){const auto language=(unsigned char)(key-AVK_OPTION_LANGUAGE_SELECT);if(language!=option.language){option.language=language;RefreshLocalizedTextLayout();}}
 else if(key>=AVK_OPTION_PUSHALARM_TYPE&&key<AVK_OPTION_PUSHALARM_TYPE+TOTAL_PUSHALARM){
  if(!GameNotifications::supported()){systemKey=0;return true;}
  const int index=key-AVK_OPTION_PUSHALARM_TYPE;
  if(index==0){option.pushAlarm=!option.pushAlarm;if(option.pushAlarm)GameNotifications::requestPermission();}
  else option.pushAlarmOff^=(1<<index);
  GameNotifications::cancel();
 }
 else if(key==AVK_OPTION_HELP_MAIL){DeviceSettings::openExternal("mailto:support@bigpixel.kr?subject=Castle%20Survivor%20Support");changed=false;}
 else if(key==AVK_OPTION_POLICY){DeviceSettings::openExternal(NetTermsUrl(false));changed=false;}
 else if(key==AVK_OPTION_PRIVACY){DeviceSettings::openExternal(NetTermsUrl(true));changed=false;}
 else if(key==AVK_OPTION_RATES){DeviceSettings::openExternal(NetRatesUrl());changed=false;}
 else handled=false;
 if(!handled)return false;
 if(changed)SaveOption();mustRefresh=true;PlayMusic(M_BUTTON);systemKey=0;return true;
}
