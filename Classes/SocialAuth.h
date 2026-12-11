#pragma once
#include <string>
namespace SocialAuth {
extern std::string message;
extern bool session,linkView;
extern bool linkedGoogle,linkedApple;
extern bool accountDeleteView,accountDeleteKnown;
extern long long accountDeleteAt;
void accountRequest(int action);
// 서버가 알려 준 소셜 표시 이름(구글 name). 게스트이거나 못 받았으면 비어 있다.
extern std::string profileName,profileProvider,profilePicture;
// 화면에 쓸 이름. 글자(UTF-8 코드포인트)가 maxChars 를 넘으면 …로 줄인다. 이름이 없으면 빈 문자열.
std::string profileLabel(int maxChars);
bool busy();
bool modal();
bool needsReauth();
bool available(int provider);
bool start(int provider,bool link=false);
void cancel();
void tick();
void refreshProviders();
void receiveURL(const char* url);
void draw();
bool touch(int phase,int id,float x,float y);
bool review(int step);
bool reviewAccount();
void prepareReview();
void expireReview();
}
const char* NetServerUrl();
