#pragma once
// Some open lids extend left of x=512 in the shared 1024x512 artwork.
// Split in the transparent gutter instead of cutting through the lid.
namespace ChestAtlasFrames {
inline int Seam(int index){
 switch(index){case 19:return 499;case 21:return 500;case 22:return 489;case 27:return 488;default:return 512;}
}
}
