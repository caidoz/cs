#pragma once
#include <string>
namespace Nickname {
extern bool busy;
extern bool openRequested;
extern int result; // 0 none, 1 available, 2 taken, 3 claimed, -1 retry, -2 invalid
extern std::string name;
bool request(const char* action,const std::string& value);
bool qaPending();
}
