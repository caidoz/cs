#pragma once
#include "AdaptiveLayout.h"
// Shared logical640px geometry for header paint, touches and reward destinations.
namespace ResourceHeaderLayout {
struct Cell {int x,w;};
constexpr Cell Cells[4]={{4,92},{100,160},{264,112},{380,128}};
constexpr int Top=10,Height=56,StarX=Cells[0].x+8,StarSize=32,StarDrop=12;
inline int top(int width,int height){return height-(int)(Top*width/640.f)-AdaptiveUi::portraitTopInset(width,height);}
constexpr int StarCenterX=StarX+StarSize/2,StarCenterDrop=StarDrop+StarSize/2;
constexpr int BarX=StarX+StarSize+4,BarWidth=Cells[0].x+Cells[0].w-6-BarX,BarHeight=2,BarDrop=38;
constexpr int GlyphSize=40,GlyphDrop=8;
constexpr int AmountPixels=14,MinAmountPixels=12,LevelPixels=12,AmountHeight=32,AmountDrop=(Height-AmountHeight)/2;
inline int glyphX(int slot){return Cells[slot+1].x-4;}
inline int amountX(int slot){return Cells[slot+1].x+38;}
inline int amountWidth(int slot){return Cells[slot+1].w-64;}
}
