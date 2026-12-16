#pragma once
// 고객센터 문의 코드. 서버 user_id 를 사람이 읽고 불러 주기 쉬운 문자열로 바꾼다.
//
//   CS-0000-1Z4M  (Crockford base32: I L O U 없음, 끝 한 글자는 검사 문자)
//
// 되돌릴 수 있는 변환이라 서버에 열을 더하지 않는다. 관리자 쪽은
// server/go/supportcode.go 의 supportCodeDecode 로 user_id 를 얻는다.
// 코드만으로는 계정에 접근할 수 없다. 두 구현은 같은 시험 값을 쓴다
// (tools/support/test_support_code.cpp 와 supportcode_test.go).
#include <string>

namespace SupportCode {

inline const char* Alphabet() { return "0123456789ABCDEFGHJKMNPQRSTVWXYZ"; }

inline int Check(const std::string& digits)
{
	int sum = 0;
	for (size_t i = 0; i < digits.size(); ++i) {
		const char* p = 0;
		for (const char* a = Alphabet(); *a; ++a) if (*a == digits[i]) p = a;
		sum += (int)(p - Alphabet()) * (int)(i + 1);
	}
	return sum % 32;
}

// 0 이하(로그인 전)는 빈 문자열.
inline std::string Encode(long long id)
{
	if (id <= 0) return std::string();
	std::string digits;
	for (long long v = id; v > 0; v /= 32) digits.insert(digits.begin(), Alphabet()[v % 32]);
	while (digits.size() < 7) digits.insert(digits.begin(), '0');
	digits.push_back(Alphabet()[Check(digits)]);
	std::string out = "CS";
	for (size_t i = 0; i < digits.size(); ++i) {
		if (i % 4 == 0) out.push_back('-');
		out.push_back(digits[i]);
	}
	return out;
}

// 틀린 코드는 0.
inline long long Decode(const std::string& text)
{
	std::string digits;
	size_t start = 0;
	while (start < text.size() && text[start] == ' ') ++start;
	if (start + 1 < text.size() && (text[start] == 'C' || text[start] == 'c') && (text[start + 1] == 'S' || text[start + 1] == 's')) start += 2;
	for (size_t i = start; i < text.size(); ++i) {
		char c = text[i];
		if (c == '-' || c == ' ') continue;
		if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
		if (c == 'O') c = '0';
		if (c == 'I' || c == 'L') c = '1';
		bool ok = false;
		for (const char* a = Alphabet(); *a; ++a) if (*a == c) ok = true;
		if (!ok) return 0;
		digits.push_back(c);
	}
	if (digits.size() < 3 || digits.size() > 14) return 0;
	const std::string body = digits.substr(0, digits.size() - 1);
	if (Alphabet()[Check(body)] != digits.back()) return 0;
	long long id = 0;
	for (size_t i = 0; i < body.size(); ++i) {
		int v = 0;
		for (const char* a = Alphabet(); *a; ++a) if (*a == body[i]) v = (int)(a - Alphabet());
		id = id * 32 + v;
	}
	return id;
}

}
