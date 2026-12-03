#ifndef _NATIVE_INTERFACE_H_
#define _NATIVE_INTERFACE_H_

#include "Def.h"

#if defined(TTS) || defined(LOCALPUSH)

#include "NativeInterface.h"

using namespace cocos2d;

#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID

#include <android/log.h>
#include "platform/android/jni/JniHelper.h"
#include <jni.h>

#define  LOG_TAG    "NativeInterface"
#define  LOGD(...)  __android_log_print(ANDROID_LOG_DEBUG,LOG_TAG,__VA_ARGS__)
#define  CLASS_NAME "org/cocos2dx/cpp/AppActivity"
#define SpeakFunc "SpeakString"

void Jni_callSpeakString(const char *javaString, int voiceType) {
	//return;
	if (voiceType == VOICE_NOVOICE)
		return;

	cocos2d::JniMethodInfo methodInfo;
	if (!cocos2d::JniHelper::getStaticMethodInfo(methodInfo, CLASS_NAME, SpeakFunc, "(Ljava/lang/String;)V"), voiceType)
	{
		return;
	}
	jstring stringArg = methodInfo.env->NewStringUTF(javaString);
	methodInfo.env->CallStaticVoidMethod(methodInfo.classID, methodInfo.methodID, stringArg);
	methodInfo.env->DeleteLocalRef(stringArg);
	methodInfo.env->DeleteLocalRef(methodInfo.classID);
}

static bool getJNIStaticMethodInfo(cocos2d::JniMethodInfo &methodinfo,
	const char *methodName,
	const char *paramCode) {
	return cocos2d::JniHelper::getStaticMethodInfo(methodinfo,
		CLASS_NAME,
		methodName,
		paramCode);
}

void Noti_show(std::string message, int interval, int tag)
{
	cocos2d::JniMethodInfo methodInfo;

	if (!getJNIStaticMethodInfo(methodInfo, "showLocalNotification", "(Ljava/lang/String;II)V")) {
		return;
	}

	jstring stringArg = methodInfo.env->NewStringUTF(message.c_str());
	methodInfo.env->CallStaticVoidMethod(methodInfo.classID, methodInfo.methodID, stringArg, interval, tag);
	methodInfo.env->DeleteLocalRef(stringArg);
	methodInfo.env->DeleteLocalRef(methodInfo.classID);
}

void Noti_cancel(int tag)
{
	cocos2d::JniMethodInfo methodInfo;

	if (!getJNIStaticMethodInfo(methodInfo, "cancelLocalNotification", "(I)V")) {
		return;
	}

	methodInfo.env->CallStaticVoidMethod(methodInfo.classID, methodInfo.methodID, tag);
	methodInfo.env->DeleteLocalRef(methodInfo.classID);
}

void Noti_init(void)
{

}
#endif // Android implementations; Apple code belongs in NativeInterface.mm.
#endif // TTS
#endif // _NATIVE_INTERFACE_H_
