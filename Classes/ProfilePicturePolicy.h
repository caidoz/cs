#pragma once
#include <string>
namespace ProfilePicturePolicy {
inline bool allowed(const std::string& url){
 if(url.size()>2048||url.compare(0,8,"https://")!=0)return false;
 for(unsigned char c:url)if(c<=32||c==127||c=='\\')return false;
 const auto end=url.find_first_of("/?#",8);std::string host=url.substr(8,end==std::string::npos?std::string::npos:end-8);
 for(char& c:host){if(c>='A'&&c<='Z')c+=(char)('a'-'A');if((unsigned char)c<=32||c=='@'||c=='\\')return false;}
 if(host.size()>4&&host.substr(host.size()-4)==":443")host.resize(host.size()-4);
 const std::string suffix=".googleusercontent.com";
 if(!(host=="googleusercontent.com"||(host.size()>suffix.size()&&host.compare(host.size()-suffix.size(),suffix.size(),suffix)==0)))return false;
 return url.find('#')==std::string::npos;
}
}
