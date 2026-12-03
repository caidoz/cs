#pragma once
// Alpha bounds of the selected 16-frame flame atlas; fixed fuel-contact anchors.
namespace CampfireFlames {
struct Frame {int x,y,w,h,anchorX;};
static const int SourceCell = 313;
static const Frame Frames[16]={
 {84,109,146,166,72},
 {393,95,152,180,78},
 {705,77,148,198,80},
 {1019,63,154,212,80},
 {76,364,154,224,80},
 {388,362,165,227,82},
 {699,372,172,217,85},
 {1014,386,172,202,83},
 {79,704,160,197,77},
 {392,719,161,182,78},
 {701,732,156,169,82},
 {1019,746,152,155,78},
 {76,1056,148,159,80},
 {393,1039,153,176,77},
 {702,1031,164,184,81},
 {1019,1012,161,203,77},
};
}
