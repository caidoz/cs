#pragma once
// One declaration shared by the C++ caller and Objective-C++ implementation.
// Objective-C BOOL/NSInteger never cross this boundary.
static_assert(sizeof(int)==4 && sizeof(bool)==1,"Apple bridge requires 32-bit int and C++ bool");
extern "C" {
bool CSHapticsSupported();
void CSLightHaptic();
bool CSNotificationAllowed();
void CSNotificationSettings();
void CSIapStart();
bool CSIapBuy(const char* identifier);
int CSIapPoll(char* out,int capacity);
void CSIapFinish(const char* order,bool ok);
int CSIapInfo(char* out,int capacity);
void CSIapRestore();
}
