#pragma once
#include <cstdio>
#include <cstring>

// Preserve fixed save fields while avoiding partial UTF-8 at their boundary.
namespace BoundedUtf8 {
template <size_t N, typename... Args>
void format(char (&target)[N], const char* pattern, Args... args) {
    static_assert(N > 0, "A bounded string needs its terminator");
    const int result = std::snprintf(target, N, pattern, args...);
    target[N - 1] = '\0';
    if (result < 0) { target[0] = '\0'; return; }
    const size_t length = std::strlen(target);
    if (!length) return;
    size_t lead = length - 1;
    while (lead && (static_cast<unsigned char>(target[lead]) & 0xc0) == 0x80) --lead;
    const unsigned char byte = static_cast<unsigned char>(target[lead]);
    const size_t required = byte < 0x80 ? 1 : byte < 0xe0 ? 2 : byte < 0xf0 ? 3 : 4;
    if (lead + required > length) target[lead] = '\0';
}
}
