#pragma once
// User-authorized costume presentation only; board geometry and contacts stay native.
namespace BoomerangCostume {
inline float Scale(int detail) {
 const int late=detail>17?(detail<35?detail-17:17):0;
 return 1.f+late*.02f;
}
constexpr float HandLowering=18.f;
constexpr float HeldAngle=90.f;
}
