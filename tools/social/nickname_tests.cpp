#include "../../Classes/NicknamePolicy.h"
#include <cassert>
#include <iostream>
int main(){
 for(const char* s:{u8"달빛Knight",u8"ねこ기사7",u8"星Fox99",u8"Étoile",u8"e\u0301toile",u8"Straße",u8"Nguyễn",u8"ผู้กล้า7","Hero_7","1234",u8"가나다라마바사아자차카타"})assert(NicknamePolicy::validate(s)==NicknamePolicy::Valid);
 for(const char* s:{"","a","abcdefghijklmn","a b","a\tb","a\nb","ab@cd","<color>",u8"ab\u202Ecd",u8"ab\u200Bcd",u8"ab\u034Fcd",u8"\u0301ab",u8"😀기사","\xC0\xAF",u8"ab\uFE0F",u8"a\u0301\u0302\u0303b"})assert(NicknamePolicy::validate(s)!=NicknamePolicy::Valid);
 for(const auto& s:{std::string("\xE0\x80\x80"),std::string("\xED\xA0\x80"),std::string("\xF4\x90\x80\x80"),std::string("\xE3\x81")})assert(NicknamePolicy::validate(s)==NicknamePolicy::Encoding);
 std::cout<<"PASS mixed-script names, limits, combining marks, markup, invisible controls and malformed UTF-8\n";
}
