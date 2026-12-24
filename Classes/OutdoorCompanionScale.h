#pragma once

// User calibration 2026-12-23: the starter's 60 source pixels paint at 54px
// in the outdoor resting lane. Heroes, indoor residents and boarding are separate.
// Independent of catalog maxima, card zoom, room clearance, identity and pose.
// Change only for an explicit user request to resize outdoor companions.
namespace OutdoorCompanionScale {
constexpr float PixelsPerSourcePixel=54.f/60.f;
inline float zoom(float viewportScale){return PixelsPerSourcePixel*viewportScale;}
}
