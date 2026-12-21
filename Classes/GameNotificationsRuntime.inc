#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
#include "platform/android/jni/JniHelper.h"
#endif
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
#include "NativeInterface.h"
#include "AppleNativeBridge.h"
#endif
namespace GameNotifications {
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
static bool method(cocos2d::JniMethodInfo& m,const char* name,const char* signature){return cocos2d::JniHelper::getStaticMethodInfo(m,"org/cocos2dx/cpp/AppActivity",name,signature);}
static void call(const char* name){cocos2d::JniMethodInfo m;if(method(m,name,"()V")){m.env->CallStaticVoidMethod(m.classID,m.methodID);m.env->DeleteLocalRef(m.classID);}}
#endif
bool supported(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID || CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 return true;
#else
 return false;
#endif
}
bool allowed(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 cocos2d::JniMethodInfo m;if(!method(m,"notificationsAllowed","()Z"))return false;
 const bool yes=m.env->CallStaticBooleanMethod(m.classID,m.methodID);m.env->DeleteLocalRef(m.classID);return yes;
#elif CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 return CSNotificationAllowed();
#else
 return false;
#endif
}
void requestPermission(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 call("requestNotificationPermission");
#elif CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 NativeInterface::Noti_init();
#endif
}
void openSettings(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 call("openNotificationSettings");
#elif CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 CSNotificationSettings();
#endif
}
void cancel(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 call("cancelGameReminders");
#elif CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 NativeInterface::Noti_cancel(EnergyTag);NativeInterface::Noti_cancel(ConstructionTag);NativeInterface::Noti_cancel(RepairTag);
#endif
}
void background(){
 if(!supported())return;cancel();if(robin.lv<=0||!option.pushAlarm)return;
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 if(!allowed())return;
#endif
 Input input;input.enabled=true;input.off=option.pushAlarmOff;input.now=MC_knlCurrentTimeStamp();input.energy=robin.heart;input.cap=GetInitHeart();input.energyStamp=robin.heartTimeStamp;input.amount=GetHeartAmount();input.interval=CastleEnergyRecoverySeconds();
 input.construction=CastleConstructionBusy();input.committed=robin.castleConstruction.committed!=0;input.until=robin.castleConstruction.until;
 // Repairs share the construction opt-out, but have their own OS identifier.
 // Only one repair can run at a time; choose the last deadline defensively.
 for(const auto until:robin.castleRepair.until)if(until>input.repairUntil)input.repairUntil=until;
 for(const auto& item:plan(input)){
  const char* body=GameLocalization::text(item.kind==Energy?u8"에너지가 모두 회복되었습니다.":(item.kind==Repair?u8"성 수리가 완료되었습니다.":u8"성 공사가 완료되었습니다."));
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
  cocos2d::JniMethodInfo m;if(method(m,"scheduleGameReminder","(Ljava/lang/String;Ljava/lang/String;II)V")){
   jstring title=m.env->NewStringUTF(GameLocalization::text(u8"캐슬 서바이버")),message=m.env->NewStringUTF(body);
   m.env->CallStaticVoidMethod(m.classID,m.methodID,title,message,item.seconds,item.tag);
   m.env->DeleteLocalRef(title);m.env->DeleteLocalRef(message);m.env->DeleteLocalRef(m.classID);
  }
#elif CC_TARGET_PLATFORM == CC_PLATFORM_IOS
  NativeInterface::Noti_show(body,item.seconds,item.tag);
#endif
 }
}
}
