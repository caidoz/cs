#pragma once
#include <algorithm>
// Approved v2 composition. Presentation coordinates only, never inventory cells.
namespace PixelScene {
struct Rect{int x,top,w,h;};
struct Lobby{Rect deck,primary,utility[3];int ground;};
inline Lobby lobby(int width,int height,float zoom=1,bool wide=false){
 const int nav=(int)(92*zoom),gap=(int)(16*zoom);
 const int w=std::min(width-32,(int)((wide?760:592)*zoom));
 const int h=std::min(height/3,(int)((wide?228:380)*zoom));
 Lobby l={};l.deck={(width-w)/2,nav+gap+h,w,h};
 const float u=h/(wide?228.f:380.f);
 const int pad=(int)(20*zoom),primaryH=(int)((wide?72:112)*u),smallH=(int)((wide?64:96)*u);
 l.primary={l.deck.x+pad,l.deck.top-(int)((wide?46:86)*u),w-2*pad,primaryH};
 const int smallW=(w-2*pad-2*gap)/3,top=l.deck.top-(int)((wide?139:228)*u);
 for(int i=0;i<3;++i)l.utility[i]={l.deck.x+pad+i*(smallW+gap),top,smallW,smallH};
 l.ground=l.deck.top+(int)(100*zoom);return l;
}
}
