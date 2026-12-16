#pragma once
// Presentation only. Saves, recipes and combat formation retain canonical cells.
namespace CombatGridProjection {
struct Rect {int x,y,w,h;};
struct Point {float x,y;};
inline Rect display(bool upright,int columns,int x,int y,int w,int h){
 return upright?Rect{y,columns-x-w,h,w}:Rect{x,y,w,h};
}
inline Point logical(bool upright,int columns,float x,float y){
 return upright?Point{columns-y,x}:Point{x,y};
}
}
