// cl /EHsc /I Classes tools\support\test_support_code.cpp  (또는 g++)
#include "SupportCode.h"
#include <cstdio>
static int bad = 0;
static void expect(bool ok, const char* what) { if (!ok) { std::printf("FAIL %s\n", what); ++bad; } }
int main()
{
	expect(SupportCode::Encode(1) == "CS-0000-0017", "id 1");
	expect(SupportCode::Encode(987654321) == "CS-0XDW-T5H8", "id 987654321");
	expect(SupportCode::Encode(0).empty() && SupportCode::Encode(-3).empty(), "non-positive");
	const long long ids[] = { 1, 31, 32, 1000, 987654321, 1LL << 40 };
	for (long long id : ids) expect(SupportCode::Decode(SupportCode::Encode(id)) == id, "round trip");
	expect(SupportCode::Decode(" cs-0000-oo17 ") == 1, "lowercase and O");
	expect(SupportCode::Decode("CS-0000-0018") == 0, "bad check");
	std::printf(bad ? "FAIL\n" : "PASS\n");
	return bad ? 1 : 0;
}
