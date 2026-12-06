#pragma once
#include <string>
namespace GameLocalization {
class RawScope {public:RawScope();~RawScope();RawScope(const RawScope&)=delete;RawScope& operator=(const RawScope&)=delete;};
constexpr int Count=12;
int normalized(int language);
const char* code(int language);
const char* name(int language);
const char* text(const char* source,int language=-1);
std::string render(const char* source,int language=-1);
const char* font(const char* text);
int entries();
}
