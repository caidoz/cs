#include "../../Classes/PortraitGameLayout.h"
#include "../../Classes/MergeCastleTransition.h"
#include <cassert>
#include <cmath>
#include <iostream>

int main(){
 PortraitSafeInsets::setNative(640,96,56);
 for(int width:{320,640,960})for(float ratio:{1.33f,1.67f,2.2f}){
  const auto in=PortraitSafeInsets::calculate(width,(int)(width*ratio));
  assert(in.top==(int)(96*width/640.f+.5f));
  assert(in.bottom==(int)(56*width/640.f+.5f));
 }
 PortraitSafeInsets::setNative(640,20,10);
 assert(PortraitSafeInsets::calculate(640,1408).top==64);
 assert(PortraitSafeInsets::calculate(640,1408).bottom==48);
 PortraitSafeInsets::setNative(640,0,0);
 for(int width:{320,640,960}){
  int previousTop=-1,previousBottom=-1;
  for(int height=width; height<=width*3; ++height){
   const auto in=PortraitSafeInsets::calculate(width,height);
   assert(in.top>=previousTop&&in.bottom>=previousBottom);
   assert(in.top<=int(64*width/640.f+.5f)&&in.bottom<=int(48*width/640.f+.5f));
   if(height<=width*1.33f)assert(in.top==0&&in.bottom==0);
   previousTop=in.top;previousBottom=in.bottom;
  }
 }

 for(int width:{320,640,768})for(int rows:{4})for(int cols:{4,5,6,7,8,9}){
  const int shortHeight=width*850/640,tallHeight=width*1408/640;
  const auto a=PortraitGame::battle(width,shortHeight,rows,cols);
  const auto b=PortraitGame::battle(width,tallHeight,rows,cols);
  assert(a.cell==a.cellHeight&&a.cell<=64*width/640);
  const int inset=AdaptiveUi::portraitBottomInset(width,tallHeight)-AdaptiveUi::portraitBottomInset(width,shortHeight);
  assert(b.ground>a.ground&&a.statsTop+inset==b.statsTop);
  assert(b.ground-b.statsTop==int(18*b.scale)+PortraitGame::railLift(width,tallHeight)-AdaptiveUi::portraitBottomInset(width,tallHeight));
  assert(a.cell==b.cell&&a.boardBottom+inset==b.boardBottom&&a.boardTop+inset==b.boardTop);
  assert(a.slotTop+inset==b.slotTop&&a.slotWidth==b.slotWidth&&a.slotHeight==b.slotHeight);
  assert(a.energyTop+inset==b.energyTop&&a.actionTop+inset==b.actionTop&&a.actionHeight==b.actionHeight);
  assert(std::abs(a.slotWidth*691-a.slotHeight*2064)<=2064);
  assert(a.boardBottom>a.slotTop&&a.slotTop-a.slotHeight>a.energyTop);
  assert(a.energyTop-int(22*a.scale)>a.actionTop&&a.actionTop>a.actionHeight);
  assert(a.statsTop-a.statsHeight>a.boardTop&&a.ground<a.headerBottom);
  assert(a.cell*cols<=width&&a.boardTop-a.boardBottom==rows*a.cell);
 }
 for(int width:{320,640,768}){
  const float height=533.f+86.f*.58f;
  const float castle=PortraitGame::battleCastleScale(width,height);
  const int referenceHeight=int(width*2.2f+.5f);
  assert(std::abs(castle*height-.90f*(referenceHeight-PortraitGame::battle(width,referenceHeight).ground))<.001f);
  assert(std::abs(PortraitGame::battleActorScale(width,431)-width/(2.f*431)*1.2f/.85f)<.001f);
  const auto base=PortraitGame::lobby(width,width*850/640);int previous=base.ground;
  for(int height=width*850/640;height<=width*1408/640;++height){
   const auto l=PortraitGame::lobby(width,height);
   const int delta=AdaptiveUi::portraitBottomInset(width,height)-AdaptiveUi::portraitBottomInset(width,width*850/640);
   assert(l.ground>=previous&&l.navTop==base.navTop+delta&&l.startTop==base.startTop+delta&&l.stageTop==base.stageTop+delta);previous=l.ground;
  }
  const float s=width/640.f;
  const auto tall=PortraitGame::lobby(width,width*1408/640);
  const int compactGap=base.ground-int(19*s)-(base.stageTop+int(16*s));
  const int tallGap=tall.ground-int(19*s)-(tall.stageTop+int(16*s));
  assert(std::abs(compactGap/s-21)<3&&tallGap/s>=100&&tallGap/s<=162);
  assert(PortraitGame::railLift(width,width*1800/640)==int(120*s+.5f));
 }
 for(int count:{16,20,24,28,32,36,40,44,46,48}){
  for(int i=0;i<count;++i){
   const float start=MergeCastleTransition::TileLaunch(i,count),land=MergeCastleTransition::TileLand(i,count);
   assert(MergeCastleTransition::TileProgress(start-.001f,i,count)==0.f);
   assert(MergeCastleTransition::TileProgress(land+.001f,i,count)==1.f);
   assert(land+.09f<=MergeCastleTransition::Duration);
   if(i)assert(start>MergeCastleTransition::TileLaunch(i-1,count));
  }
 }
 std::cout<<"PASS square cells, translated bottom stack, resolution-only rail clearances, source aspect and complete staggered grid assembly\n";
}
