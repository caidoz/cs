#pragma once

// Release baseline: The starter companion's 60 native pixels paint as its established 63 logical pixels outdoors.
// Independent of catalog maxima, card zoom, room clearance, identity and pose.
// Change only for an explicit user request to resize outdoor companions.
namespace OutdoorCompanionScale {
constexpr float PixelsPerSourcePixel=63.f/60.f;
inline float zoom(float viewportScale){return PixelsPerSourcePixel*viewportScale;}
}
