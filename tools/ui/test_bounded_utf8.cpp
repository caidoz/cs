#include "../../Classes/BoundedUtf8.h"
#include <cassert>
#include <string>
#include <iostream>
int main() {
    const char* korean = "\xea\xb0\x80";
    const char* emoji = "\xf0\x9f\x8f\xb0";
    char one[1], two[2], three[3], four[4], five[5];
    BoundedUtf8::format(one, "%s", korean); assert(!one[0]);
    BoundedUtf8::format(two, "%s", korean); assert(!two[0]);
    BoundedUtf8::format(three, "%s", korean); assert(!three[0]);
    BoundedUtf8::format(four, "%s", korean); assert(std::string(four) == korean);
    BoundedUtf8::format(four, "%s", emoji); assert(!four[0]);
    BoundedUtf8::format(five, "%s", emoji); assert(std::string(five) == emoji);
    struct Field { char name[40]; unsigned sentinel; } field = {{0}, 0xabcdef12};
    std::string longName;
    for (int i = 0; i < 40; ++i) longName += korean;
    BoundedUtf8::format(field.name, "|b%s", longName.c_str());
    assert(field.sentinel == 0xabcdef12);
    assert(std::strlen(field.name) == 38);
    assert(std::string(field.name) == "|b" + longName.substr(0, 36));
    BoundedUtf8::format(field.name, "%s %d", "club", 1);
    assert(std::string(field.name) == "club 1");
    BoundedUtf8::format(field.name, "%s", ""); assert(!field.name[0]);
    std::cout << "PASS fixed item-name buffer, UTF-8 boundaries, adjacent save fields\n";
}
