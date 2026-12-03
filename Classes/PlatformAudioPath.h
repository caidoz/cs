#pragma once
#include <string>
// The Apple AudioEngine backend uses ExtAudioFile, which cannot decode the
// shipped Vorbis files. Preserve the original music/SFX; select approved AAC
// or PCM exports only on iOS. Other platforms retain the existing Ogg files.
inline std::string PlatformAudioPath(const std::string& source){
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 if(source.compare(0,4,"res/")==0&&source.size()>4&&source.compare(source.size()-4,4,".ogg")==0){
  const bool effect=source.compare(4,4,"sfx-")==0;
  return "res/ios-"+source.substr(4,source.size()-8)+(effect?".wav":".m4a");
 }
#endif
 return source;
}
