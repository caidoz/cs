#pragma once
#include <string>
#include <vector>
namespace Mailbox {
struct Reward {std::string kind;long long amount=0;};
struct Letter {std::string key,title,body,sender;std::vector<Reward> rewards;long long issued=0,expires=0,read=0,claimed=0;};
struct Service {std::string title,message;long long starts=0,ends=0;bool enabled=false;};
extern std::vector<Letter> letters;
extern Service service;
extern std::vector<Reward> reveal;
extern std::string notice;
extern bool opened,working,loaded;
extern int selected;
long long now();
bool maintenance();
bool modal();
bool claimable();
bool unread();
bool claimPending();
bool claimInFlight();
bool statusBusy();
void tick();
void open();
void refresh();
void read(int index);
void claim(int index);
void retryStatus();
void acceptStatus(const std::string& text);
void draw();
void drawHeader(int x,int top,int size);
bool touch(int phase,int id,float x,float y);
bool review(int step);
}
