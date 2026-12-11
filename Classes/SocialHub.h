#pragma once
#include <string>
#include <vector>
namespace SocialHub {
struct Person{long long id=0;int castle=0,level=0,rank=0;bool sent=false,leader=false;std::string name,code,status,picture;};
struct Gift{long long id=0,sender=0,claimed=0;int gold=0,energy=0;std::string name;};
struct Guild{long long id=0,leader=0,score=0;int members=0;std::string name;};
struct Help{long long id=0,user=0,expires=0;int given=0;bool helped=false;std::string name;};
extern std::vector<Person> people,members;extern std::vector<Gift> gifts;extern std::vector<Guild> guilds;extern std::vector<Help> help;
extern Guild guild;extern bool busy;extern int result,sent,received,friendCount,pendingFriends,pendingGifts;
extern long long next,giftsNext,nextHelp,serverNow;extern std::string code,notice,lastAction;
bool online();bool holding();bool unread();void tick();void cancel();void refresh();
long long currentServerTime();
bool request(const std::string& action,long long target=0,long long id=0,const std::string& text="",const std::string& scope="",long long cursor=0);
bool claim(long long id);
}
void SocialHubOpen();bool SocialHubIsOpen();bool SocialHubDraw();bool SocialHubTouch(int phase,int id,float x,float y);bool SocialHubBack();
