#pragma once
#include "Data/SwordSprites.h"
#include "Data/SwordCells.inc"
#include "Data/InventoryGunShapes.h"
#include "Data/InventoryBoomerangShapes.h"
namespace EquipmentFootprint {
// Historical authored mask: 4-bit rows, bottom row first; zero means full rectangle.
struct Shape {int w=1,h=1;unsigned cells=0;};
inline bool at(const Shape& s,int x,int y){return x>=0&&y>=0&&x<s.w&&y<s.h&&(!s.cells||(s.cells&(1u<<((s.h-1-y)*4+x))));}
inline Shape turn(const Shape& s,bool clockwise=true){
 Shape r={s.h,s.w,0};if(!s.cells)return r;
 for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x)if(at(s,x,y)){
  const int nx=clockwise?s.h-1-y:y,ny=clockwise?x:s.w-1-x;
  r.cells|=1u<<((r.h-1-ny)*4+nx);
 }return r;
}
inline int count(const Shape& s){int n=0;for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x)n+=at(s,x,y);return n;}
inline int artworkTurns(int type){return type==2?2:0;}
inline Shape of(int type,int detail){
 if(type<0||type>17||detail<0||detail>=(type<3?35:8))return {};
 if(type==0){const auto* a=GetSwordSpriteInfo(detail);return {a->cols,a->rows,a->cells?a->cells:swordTileCells[detail]};}
 if(type==1){const auto& a=kInventoryGunShapes[detail];return {a.cols,a.rows,a.cells};}
 if(type==2){const auto& a=kInventoryBoomerangShapes[detail];Shape s={a.cols,a.rows,a.cells};return turn(turn(s));}
 // Existing non-weapon artwork exceeds one native cell. Keep its fixed zoom
 // and use two occupied cells, allowing artwork to extend beyond the card.
 return {1,2,0};
}
}
