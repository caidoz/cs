#pragma once

namespace UiScrollKinetics {
// Preserve a deliberate small drag; only large release samples reach the cap.
inline int releaseImpulse(int sample, int limit) {
    if (limit <= 0) return 0;
    return sample < -limit ? -limit : sample > limit ? limit : sample;
}
}
