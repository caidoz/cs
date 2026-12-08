#include "../../Classes/UiScrollKinetics.h"
#include <cassert>
#include <climits>
#include <cstdio>

int main() {
    using UiScrollKinetics::releaseImpulse;
    // A 40px deliberate gesture had an 8px last sample, but flung 483px.
    assert(releaseImpulse(8, 96) == 8);
    assert(releaseImpulse(-8, 96) == -8);
    assert(releaseImpulse(0, 96) == 0);
    assert(releaseImpulse(INT_MIN, 96) == -96);
    assert(releaseImpulse(INT_MAX, 96) == 96);
    for (int cap = 1; cap <= 512; ++cap) {
        int previous = -cap;
        for (int sample = -1024; sample <= 1024; ++sample) {
            const int value = releaseImpulse(sample, cap);
            assert(value >= -cap && value <= cap);
            assert(value >= previous);
            assert(value == -releaseImpulse(-sample, cap));
            if (sample >= -cap && sample <= cap) assert(value == sample);
            previous = value;
        }
    }
    assert(releaseImpulse(40, 0) == 0);
    std::puts("PASS proportional scroll: direction, deliberate small motion, cap, monotonicity, zero and integer extremes");
}
