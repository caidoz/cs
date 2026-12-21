#pragma once
#include "AdaptiveLayout.h"
// Shared logical640px geometry for header paint, touches and reward destinations.
namespace ResourceHeaderLayout {
struct Cell {int x,w;};
constexpr Cell Cells[4]={{12,132},{148,112},{264,112},{380,128}};
constexpr int Top=10,Height=56,StarX=14,StarSize=44,StarDrop=6;
inline int top(int width,int height){return height-(int)(Top*width/640.f)-AdaptiveUi::portraitTopInset(width,height);}
constexpr int StarCenterX=StarX+StarSize/2,StarCenterDrop=StarDrop+StarSize/2;
constexpr int BarX=64,BarWidth=74,BarHeight=28,BarDrop=(Height-BarHeight)/2;
constexpr int AmountPixels=28,AmountHeight=34,AmountDrop=(Height-AmountHeight)/2;
inline int glyphX(int slot){return Cells[slot+1].x+4;}
inline int amountX(int slot){return Cells[slot+1].x+30;}
inline int amountWidth(int slot){return Cells[slot+1].w-54;}
}
