#pragma once
#include <algorithm>
#include <cmath>
#include "AdaptiveLayout.h"

// All rectangles use the native bottom-up coordinates. Reserve space for the
// maximum inventory before fitting the battlefield, including on 4:3 devices.
namespace PortraitGame {
// Move the tracks to the back edge of the existing deck, without widening it.
inline int battleRailOffset(int width,float gauge){
 const float s=width/640.f;
 return (int)(std::ceil(std::max(40*s,gauge+12*s))-gauge-4*s);
}
inline int railLift(int width,int height){
 const float s=width/640.f;
 // Resolution alone fixes the rail. At 640-wide, its lower edge clears the
 // region panel by 21px at 850-high and 141px at 1408-high.
 const float t=std::max(0.f,std::min(1.f,(height/s-850.f)/(1408.f-850.f)));
 return (int)(120.f*s*t+.5f);
}
struct Battle {
    float scale;
    int cell,cellHeight,boardBottom,boardTop,slotTop,slotWidth,slotHeight,energyTop,actionTop,actionHeight;
    int statsTop,statsHeight,ground,headerBottom;
};
inline Battle battle(int width,int height,int rows=4,int columns=9) {
    const float s=width/640.f;
    Battle b={};b.scale=s;
    // Height changes only the battlefield above this bottom-anchored stack.
    b.actionTop=(int)(80*s);b.actionHeight=(int)(72*s);
    b.energyTop=(int)(108*s);
    const int originalSlotHeight=(int)((int)(348*s)*691.f/2064.f+.5f);
    b.slotWidth=(int)(384*s);
    b.slotHeight=(int)(b.slotWidth*691.f/2064.f+.5f);
    b.slotTop=(int)(128*s)+originalSlotHeight;
    // Enlarge only the reel into its existing gaps: deck, rail and world anchors stay fixed.
    b.boardBottom=(int)(136*s)+originalSlotHeight;
    b.cell=std::max(1,std::min((int)(64*s),(width-(int)(48*s))/std::max(1,columns)));
    b.cellHeight=b.cell;
    b.boardTop=b.boardBottom+rows*b.cell;
    b.statsHeight=(int)(48*s);b.statsTop=b.boardTop+(int)(60*s);
    b.ground=b.statsTop+(int)(18*s);b.headerBottom=height-(int)(78*s);
    b.ground+=std::min(railLift(width,height),std::max(0,b.headerBottom-b.ground-(int)(300*s)));
    if(AdaptiveUi::tabletop()){
        const int lower=(int)AdaptiveUi::state().layout.controlsHeight;
        b.actionHeight=std::max(80,(int)std::ceil(AdaptiveUi::minimumTouch()));
        b.actionTop=b.actionHeight+24;b.energyTop=b.actionTop+44;
        b.slotWidth=420;b.slotHeight=(int)(b.slotWidth*691.f/2064.f+.5f);
        b.slotTop=b.energyTop+40+b.slotHeight;b.boardBottom=b.slotTop+28;
        b.cell=std::max(1,std::min((width-48)/8,(lower-56-b.boardBottom)/4));
        b.cellHeight=b.cell;b.boardTop=b.boardBottom+rows*b.cell;
    }else if(AdaptiveUi::wideSiege()){
        // Two persistent native control canvases; never compress the battle actors.
        b.cell=std::min((int)(64*s),(width-(int)(48*s))/std::max(1,columns));
        b.cellHeight=b.cell;b.boardTop=b.boardBottom+rows*b.cell;
        b.statsTop=b.boardTop+(int)(60*s);b.ground=b.statsTop+(int)(74*s);
    }else if(AdaptiveUi::enabled()){
        // Reflow the control stack independently of the unchanged battle floor.
        // Inventory dimensions/ownership and native contact geometry stay intact.
        b.actionHeight=std::max(b.actionHeight,(int)std::ceil(AdaptiveUi::minimumTouch()));
        const int lowerStack=(int)(48*s)+b.slotHeight+(int)(16*s)+(int)(32*s)+b.actionHeight+(int)(24*s);
        rows=columns; // Four canonical rows become four display columns.
        const int heightCell=std::max(1,(height-2*lowerStack)/8);
        b.cell=std::max(1,std::min(heightCell,std::min((int)(120*s),(width-(int)(48*s))/4)));
        b.cellHeight=b.cell;
        b.boardBottom=(height-rows*b.cell)/2;
        b.boardTop=b.boardBottom+rows*b.cell;
        b.statsTop=std::min(height-(int)(180*s),std::max(b.boardTop+(int)(176*s),height-(int)(288*s)));
        b.actionTop=b.actionHeight+(int)(24*s);
        b.energyTop=b.actionTop+(int)(48*s);
        b.slotTop=std::min(b.boardBottom-(int)(24*s),b.energyTop+(int)(40*s)+b.slotHeight);
    }
    if(!AdaptiveUi::enabled()){
        const int bottom=AdaptiveUi::portraitBottomInset(width,height);
        b.actionTop+=bottom;b.energyTop+=bottom;b.slotTop+=bottom;
        b.boardBottom+=bottom;b.boardTop+=bottom;b.statsTop+=bottom;
        b.headerBottom-=AdaptiveUi::portraitTopInset(width,height);
    }
    (void)columns;
    return b;
}
// Fit the largest castle, including wheel contact, from the battle ground
// to the top at 1:2.2. Other aspect ratios retain this world scale.
inline float battleCastleScale(int width,float largestAssemblyHeight){
 const int referenceHeight=(int)(width*2.2f+.5f);
 return .90f*(referenceHeight-battle(width,referenceHeight).ground)/largestAssemblyHeight;
}
struct Lobby {int navTop,startTop,stageTop,manageTop,statsTop,ground;};
inline Lobby lobby(int width,int height) {
    const float s=width/640.f;
    const int bottom=AdaptiveUi::portraitBottomInset(width,height);
    return {(int)(84*s)+bottom,(int)(170*s)+bottom,(int)(280*s)+bottom,
            0,(int)(296*s)+bottom,(int)((height/s<1000?368:336)*s)+railLift(width,height)+(int)(48*s*std::max(0.f,std::min(1.f,(height/s-850.f)/558.f)))};
}
inline float castleScale(int width,int height,bool inLobby) {
    const float s=width/640.f;
    const float ground=inLobby?(float)lobby(width,height).ground:(float)battle(width,height).ground;
    const float room=std::max(60.f,height-86*s-ground);
    return std::min(width*.31f/916.f,room/1380.f);
}
}
