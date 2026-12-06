#pragma once
#include <string>
namespace DeviceSettings {
inline const char* supportEmail(){return "support@bigpixel.kr";}
constexpr int NotificationSettingsCommand=1900000941;
extern std::string lastExternalURL;
void openExternal(const char* url);
}
