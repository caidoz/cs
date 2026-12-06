#include "NativeInterface.h"
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
#import <AVFoundation/AVFoundation.h>
#import <UserNotifications/UserNotifications.h>
#import <dispatch/dispatch.h>
#import <UIKit/UIKit.h>
#include <atomic>
namespace {
std::atomic<bool> notificationAllowed{false};
NSString* NotificationIdentifier(int tag){return [NSString stringWithFormat:@"castle-survivor.%d",tag];}
}
extern "C" bool CSNotificationAllowed(){
 [[UNUserNotificationCenter currentNotificationCenter] getNotificationSettingsWithCompletionHandler:^(UNNotificationSettings* settings){
  notificationAllowed.store(settings.authorizationStatus==UNAuthorizationStatusAuthorized||settings.authorizationStatus==UNAuthorizationStatusProvisional);
 }];return notificationAllowed.load();
}
extern "C" void CSNotificationSettings(){dispatch_async(dispatch_get_main_queue(),^{
 [[UIApplication sharedApplication] openURL:[NSURL URLWithString:UIApplicationOpenSettingsURLString] options:@{} completionHandler:nil];
});}
void NativeInterface::Jni_callSpeakString(const char* text,int voiceType){
 static const float voices[5][3]={{0,0,0},{.6f,.5f,.9f},{.4f,1.f,1.f},{.6f,.5f,.9f},{.8f,.5f,1.f}};
 if(!text||voiceType<=0||voiceType>=5)return;
 NSString* message=[NSString stringWithUTF8String:text];if(!message)return;
 dispatch_async(dispatch_get_main_queue(),^{
  static AVSpeechSynthesizer* synthesizer=nil;
  if(!synthesizer)synthesizer=[[AVSpeechSynthesizer alloc] init];
  AVSpeechUtterance* utterance=[AVSpeechUtterance speechUtteranceWithString:message];
  utterance.voice=[AVSpeechSynthesisVoice voiceWithLanguage:@"ko-KR"];
  utterance.rate=voices[voiceType][0];utterance.pitchMultiplier=voices[voiceType][1];utterance.volume=voices[voiceType][2];
  [synthesizer speakUtterance:utterance];
 });
}
void NativeInterface::Noti_show(std::string message,int interval,int tag){
 if(interval<=0||message.empty())return;
 NSString* body=[NSString stringWithUTF8String:message.c_str()];if(!body)return;
 UNMutableNotificationContent* content=[[UNMutableNotificationContent alloc] init];
 content.title=[[NSBundle mainBundle] objectForInfoDictionaryKey:@"CFBundleDisplayName"]?:@"Castle Survivor";
 content.body=body;content.sound=[UNNotificationSound defaultSound];
 UNTimeIntervalNotificationTrigger* trigger=[UNTimeIntervalNotificationTrigger triggerWithTimeInterval:interval repeats:NO];
 UNNotificationRequest* request=[UNNotificationRequest requestWithIdentifier:NotificationIdentifier(tag) content:content trigger:trigger];
 // Replaces only this tag; energy, production and construction can coexist.
 [[UNUserNotificationCenter currentNotificationCenter] addNotificationRequest:request withCompletionHandler:^(NSError* error){
  if(error)NSLog(@"Castle Survivor notification scheduling failed: %@",error.localizedDescription);
 }];
#if !__has_feature(objc_arc)
 [content release];
#endif
}
void NativeInterface::Noti_cancel(int tag){
 NSArray* ids=@[NotificationIdentifier(tag)];
 [[UNUserNotificationCenter currentNotificationCenter] removePendingNotificationRequestsWithIdentifiers:ids];
 [[UNUserNotificationCenter currentNotificationCenter] removeDeliveredNotificationsWithIdentifiers:ids];
}
void NativeInterface::Noti_init(){
 [[UNUserNotificationCenter currentNotificationCenter] requestAuthorizationWithOptions:(UNAuthorizationOptionAlert|UNAuthorizationOptionSound)
  completionHandler:^(BOOL granted,NSError* error){
   notificationAllowed.store(granted);
   if(error)NSLog(@"Castle Survivor notification authorization failed: %@",error.localizedDescription);
  }];
}
#endif
