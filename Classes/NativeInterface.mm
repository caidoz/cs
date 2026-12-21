#include "NativeInterface.h"
#include "AppleNativeBridge.h"
#include "NativeUtf8Copy.h"
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
#import <AVFoundation/AVFoundation.h>
#import <UserNotifications/UserNotifications.h>
#import <dispatch/dispatch.h>
#import <UIKit/UIKit.h>
#import <CoreHaptics/CoreHaptics.h>
#import <StoreKit/StoreKit.h>
#include <atomic>
namespace {
std::atomic<bool> notificationAllowed{false};
NSString* NotificationIdentifier(int tag){return [NSString stringWithFormat:@"castle-survivor.%d",tag];}
}
extern "C" bool CSHapticsSupported(){
 return [CHHapticEngine capabilitiesForHardware].supportsHaptics;
}
extern "C" void CSLightHaptic(){
 if(!CSHapticsSupported())return;
 dispatch_async(dispatch_get_main_queue(),^{
  if([UIApplication sharedApplication].applicationState!=UIApplicationStateActive)return;
  static UISelectionFeedbackGenerator* tick=nil;
  if(!tick)tick=[[UISelectionFeedbackGenerator alloc] init];
  [tick selectionChanged];[tick prepare];
 });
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
//=============================================================================
// App Store 결제 (StoreKit). Func_Iap.cpp 가 아래 extern "C" 함수만 부른다.
//
//   CSIapBuy(id)           결제창을 연다
//   CSIapPoll(buf,cap)     결과를 한 줄씩 꺼낸다 (OK/CANCEL/FAIL/IDLE, 없으면 0)
//   CSIapFinish(order,ok)  서버가 답한 뒤 거래를 끝낸다
//   CSIapInfo(buf,cap)     상품 이름과 가격(스토어가 현지화한 것)
//   CSIapRestore()         구매 복원 (비소모품)
//
// 안드로이드 PlayBilling.java 와 같은 약속이다. 서버가 지급을 끝내기 전에는
// 거래를 끝내지(finishTransaction) 않는다. 그 사이에 앱이 죽어도 StoreKit 이
// 다음 실행에 같은 거래를 다시 내놓는다.
//
// 거래 ID(transactionIdentifier)가 서버의 주문 ID 다. 서버는 이 값을 App Store
// Server API 에 직접 물어 확인한다(server/go/purchase_apple.go).
//=============================================================================
// 이 프로젝트는 ARC 를 쓰지 않는다. 아래 코드는 ARC 와 수동 참조 계산 양쪽에서 맞다.
#if __has_feature(objc_arc)
#define IAP_RELEASE(x)
#define IAP_HOLD(x) (x)
#else
#define IAP_RELEASE(x) [(x) release]
#define IAP_HOLD(x) ([[(x) retain] autorelease])   // 컨테이너에서 빼기 전에 붙들어 둔다
#endif

@interface CSIapStore : NSObject <SKProductsRequestDelegate, SKPaymentTransactionObserver>
@end

namespace {
NSObject* iapLock = nil;
NSMutableDictionary* iapProducts = nil;   // 상품 ID -> SKProduct
NSMutableDictionary* iapOpen = nil;       // 거래 ID -> 서버 답을 기다리는 SKPaymentTransaction
NSMutableArray* iapEvents = nil;
NSMutableSet* iapAnnounced = nil;
NSMutableSet* iapIgnored = nil;           // 서버가 거절한 거래. 이번 실행에서는 다시 알리지 않는다
NSString* iapLive = nil;                  // 결제창이 열려 있는 상품
CSIapStore* iapStore = nil;
SKProductsRequest* iapRequest = nil;      // 끝날 때까지 우리가 붙들고 있어야 한다
BOOL iapRequesting = NO, iapScanned = NO;
NSDate* iapStarted = nil;

void IapSetLive(NSString* value) {        // iapLock 안에서 부른다
 NSString* old = iapLive;
 iapLive = [value copy];
 IAP_RELEASE(old);
}

NSArray* IapIds() {
 return @[@"coin_01",@"coin_02",@"coin_03",@"coin_04",@"coin_05",@"coin_06",
          @"starter",@"pass_adventure",@"pass_collection",@"pass_boss",
          @"growth_robin",@"growth_diana",@"growth_maxx",@"grid"];
}
void IapRequestProducts() {
 @synchronized(iapLock) {
  if (iapRequesting) return;
  iapRequesting = YES;
 }
 SKProductsRequest* request = [[SKProductsRequest alloc] initWithProductIdentifiers:[NSSet setWithArray:IapIds()]];
 request.delegate = iapStore;
 @synchronized(iapLock) {
  SKProductsRequest* old = iapRequest;
  iapRequest = request;
  IAP_RELEASE(old);
 }
 [request start];
}
void IapHandle(SKPaymentTransaction* t) {
 NSString* productId = t.payment.productIdentifier;
 NSString* key = t.transactionIdentifier;
 if (!productId || !key || ![IapIds() containsObject:productId]) return;
 @synchronized(iapLock) {
  if ([iapIgnored containsObject:key]) return;
  iapOpen[key] = t;
  if (![iapAnnounced containsObject:key]) {
   [iapAnnounced addObject:key];
   [iapEvents addObject:[NSString stringWithFormat:@"OK\t%@\t%@\t%@", productId, key, key]];
  }
  if ([productId isEqualToString:iapLive]) IapSetLive(nil);
 }
}
void IapStart() {
 static dispatch_once_t once;
 dispatch_once(&once, ^{
  iapLock = [[NSObject alloc] init];
  iapProducts = [[NSMutableDictionary alloc] init];
  iapOpen = [[NSMutableDictionary alloc] init];
  iapEvents = [[NSMutableArray alloc] init];
  iapAnnounced = [[NSMutableSet alloc] init];
  iapIgnored = [[NSMutableSet alloc] init];
  iapStarted = [[NSDate alloc] init];
  iapStore = [[CSIapStore alloc] init];
  [[SKPaymentQueue defaultQueue] addTransactionObserver:iapStore];
 });
 // 상품 정보가 아직 없으면 (처음이거나 지난번에 실패했으면) 다시 묻는다.
 BOOL need;
 @synchronized(iapLock) { need = iapProducts.count == 0; }
 if (need) IapRequestProducts();
}
int IapCopy(NSString* text, char* out, int cap) {
 return NativeUtf8Copy::copy(text.UTF8String,out,cap);
}
}

@implementation CSIapStore
- (void)productsRequest:(SKProductsRequest*)request didReceiveResponse:(SKProductsResponse*)response {
 @synchronized(iapLock) {
  for (SKProduct* p in response.products) iapProducts[p.productIdentifier] = p;
  iapRequesting = NO;
 }
 for (NSString* bad in response.invalidProductIdentifiers) NSLog(@"Castle Survivor IAP: App Store 에 없는 상품 %@", bad);
}
- (void)request:(SKRequest*)request didFailWithError:(NSError*)error {
 NSLog(@"Castle Survivor IAP: 상품 정보 요청 실패: %@", error.localizedDescription);
 @synchronized(iapLock) { iapRequesting = NO; }
}
- (void)paymentQueue:(SKPaymentQueue*)queue updatedTransactions:(NSArray<SKPaymentTransaction*>*)transactions {
 for (SKPaymentTransaction* t in transactions) {
  NSString* productId = t.payment.productIdentifier;
  switch (t.transactionState) {
   case SKPaymentTransactionStatePurchasing:
    break;
   case SKPaymentTransactionStatePurchased:
   case SKPaymentTransactionStateRestored:
    IapHandle(t);
    break;
   case SKPaymentTransactionStateFailed: {
    const BOOL canceled = t.error.code == SKErrorPaymentCancelled;
    @synchronized(iapLock) {
     if (productId && [productId isEqualToString:iapLive]) {
      IapSetLive(nil);
      [iapEvents addObject:[NSString stringWithFormat:canceled ? @"CANCEL\t%@" : @"FAIL\t%@", productId]];
     }
    }
    [queue finishTransaction:t];   // 돈이 나가지 않은 거래다. 바로 끝낸다.
    break;
   }
   case SKPaymentTransactionStateDeferred:
    // 승인 대기(자녀 보호 등). 아직 돈이 나가지 않았다. 승인되면 다시 Purchased 로 온다.
    @synchronized(iapLock) {
     if (productId && [productId isEqualToString:iapLive]) {
      IapSetLive(nil);
      [iapEvents addObject:[NSString stringWithFormat:@"FAIL\t%@", productId]];
     }
    }
    break;
  }
 }
}
- (void)paymentQueue:(SKPaymentQueue*)queue restoreCompletedTransactionsFailedWithError:(NSError*)error {
 NSLog(@"Castle Survivor IAP: 구매 복원 실패: %@", error.localizedDescription);
}
@end

extern "C" void CSIapStart() { IapStart(); }

extern "C" bool CSIapBuy(const char* identifier) {
 IapStart();
 if (!identifier || ![SKPaymentQueue canMakePayments]) return false;
 NSString* productId = [NSString stringWithUTF8String:identifier];
 if (!productId) return false;
 SKProduct* product = nil;
 @synchronized(iapLock) {
  product = iapProducts[productId];
  if (!product || iapLive != nil) return false;
  IapSetLive(productId);
 }
 dispatch_async(dispatch_get_main_queue(), ^{
  [[SKPaymentQueue defaultQueue] addPayment:[SKPayment paymentWithProduct:product]];
 });
 return true;
}

// 한 줄: "OK\t상품\t거래ID\t거래ID", "CANCEL\t상품", "FAIL\t상품", "IDLE", 없으면 0.
extern "C" int CSIapPoll(char* out, int cap) {
 IapStart();
 NSString* line = nil;
 @synchronized(iapLock) {
  if (iapEvents.count > 0) {
   line = IAP_HOLD(iapEvents[0]);
   [iapEvents removeObjectAtIndex:0];
  } else {
   if (!iapScanned && iapProducts.count > 0 && [iapStarted timeIntervalSinceNow] < -3.0) iapScanned = YES;
   if (iapScanned && iapLive == nil) line = @"IDLE";
  }
 }
 return line ? IapCopy(line, out, cap) : 0;
}

// 서버가 끝냈다. ok 면 거래를 끝내고, 아니면 이번 실행에서는 다시 알리지 않는다(다음 실행에 다시 온다).
extern "C" void CSIapFinish(const char* order, bool ok) {
 if (!order) return;
 NSString* key = [NSString stringWithUTF8String:order];
 if (!key) return;
 SKPaymentTransaction* t = nil;
 @synchronized(iapLock) {
  t = iapOpen[key] ? IAP_HOLD(iapOpen[key]) : nil;
  [iapOpen removeObjectForKey:key];
  [iapAnnounced removeObject:key];
  if (!t) return;
  if (!ok) { [iapIgnored addObject:key]; return; }
 }
 dispatch_async(dispatch_get_main_queue(), ^{ [[SKPaymentQueue defaultQueue] finishTransaction:t]; });
}

// 줄마다 "상품\t이름\t가격".
extern "C" int CSIapInfo(char* out, int cap) {
 IapStart();
 static NSNumberFormatter* formatter = nil;
 static dispatch_once_t formatterOnce;
 dispatch_once(&formatterOnce, ^{
  formatter = [[NSNumberFormatter alloc] init];
  formatter.numberStyle = NSNumberFormatterCurrencyStyle;
 });
 NSMutableString* text = [NSMutableString string];
 @synchronized(iapLock) {
  for (NSString* productId in iapProducts) {
   SKProduct* p = iapProducts[productId];
   formatter.locale = p.priceLocale;
   NSString* price = [formatter stringFromNumber:p.price] ?: @"";
   NSString* title = [[p.localizedTitle stringByReplacingOccurrencesOfString:@"\t" withString:@" "]
                      stringByReplacingOccurrencesOfString:@"\n" withString:@" "];
   [text appendFormat:@"%@\t%@\t%@\n", productId, title, price];
  }
 }
 return IapCopy(text, out, cap);
}

// 구매 복원. 비소모품(starter, growth_*, grid)만 다시 내놓는다. 결과는 Poll 의 OK 로 온다.
extern "C" void CSIapRestore() {
 IapStart();
 dispatch_async(dispatch_get_main_queue(), ^{ [[SKPaymentQueue defaultQueue] restoreCompletedTransactions]; });
}
#endif
