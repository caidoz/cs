#pragma once

// Display names only. Keep save IDs, character IDs and store product IDs stable.
#define HERO_NAME_SWORD "검사"
#define HERO_NAME_GUNNER "거너"
#define HERO_NAME_HUNTER "부메랑헌터"
inline const char* HeroDisplayName(int hero) {
    static const char* const names[] = {HERO_NAME_SWORD, HERO_NAME_GUNNER, HERO_NAME_HUNTER};
    return hero >= 0 && hero < 3 ? names[hero] : "";
}
