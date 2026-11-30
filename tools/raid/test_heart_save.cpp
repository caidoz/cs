// Reuse the raid shop save/resume assertions, including an in-flight hostile heart bolt.
#define main raidShopSuiteMain
#include "test_raid_shop.cpp"
#undef main
int main(){resume();std::printf(failures?"FAIL heart cannon save/resume\n":"PASS heart cannon save/resume\n");return failures?1:0;}
