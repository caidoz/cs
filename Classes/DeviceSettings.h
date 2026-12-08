#pragma once
#include <string>
namespace DeviceSettings {
inline const char* supportEmail(){return "support@bigpixel.kr";}
constexpr int NotificationSettingsCommand=1900000941;
constexpr int AdPrivacyCommand=1900000942;
bool adPrivacyRequired();
void openAdPrivacy();
extern std::string lastExternalURL;
void openExternal(const char* url);
}
