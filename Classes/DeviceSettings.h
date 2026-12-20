#pragma once
#include <string>
namespace DeviceSettings {
inline const char* supportEmail(){return "support@bigpixel.kr";}
constexpr int NotificationSettingsCommand=1900000941;
constexpr int AdPrivacyCommand=1900000942;
constexpr int RestorePurchasesCommand=1900000943;   //구매 복원(iOS 설정). App Store 규정상 비소모품이 있으면 필요하다
bool adPrivacyRequired();
void openAdPrivacy();
extern std::string lastExternalURL;
void openExternal(const char* url);
}
