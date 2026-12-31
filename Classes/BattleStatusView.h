#pragma once
#include <algorithm>
#include <vector>
#include "CombatFeedbackSizing.h"
// Read-only views of committed effects. Drawing never applies a status or ticks it.
namespace BattleStatusView {
enum Kind { Petrified, Blind, Poisoned, Stunned, Cursed, Burning, Bleeding, Chilled,
            Shocked, Exposed, Delayed, Empowered, Guarded, OngoingDamage, Count };
enum Unit { Turns, Seconds, Stacks, Percent };
inline bool dotKind(int kind){return kind==Poisoned||kind==Burning||kind==Bleeding;}
struct Entry {int kind=0,value=1,unit=Turns;};
using List=std::vector<Entry>;
inline void add(List& list,int kind,int value,int unit=Turns){
 if(kind<0||kind>=Count||value<=0)return;
 for(auto& e:list)if(e.kind==kind&&e.unit==unit){e.value=std::max(e.value,value);return;}
 Entry e;e.kind=kind;e.value=value;e.unit=unit;list.push_back(e);
}
inline int legacyKind(int index){return index>=0&&index<5?index:-1;}
struct Tile {float x=0,y=0,size=0;};
inline std::vector<Tile> layout(int count,float x,float head,float width,float ceiling,float scale,int maxColumns=5){
 std::vector<Tile> tiles;if(count<=0||width<=0||scale<=0)return tiles;
 const int columns=std::min(std::max(1,maxColumns),count),rows=(count+columns-1)/columns;
 const float size=CombatFeedbackSizing::Icon*scale,pitch=CombatFeedbackSizing::Pitch*scale,span=(columns-1)*pitch+size;
 x=std::max(span/2+4*scale,std::min(width-span/2-4*scale,x));
 const float first=std::min(head+4*scale+size/2,ceiling-size/2-(rows-1)*pitch);
 for(int i=0;i<count;++i){Tile t;t.x=x-(columns-1)*pitch/2+(i%columns)*pitch;t.y=first+(i/columns)*pitch;t.size=size;tiles.push_back(t);}
 return tiles;
}
}
