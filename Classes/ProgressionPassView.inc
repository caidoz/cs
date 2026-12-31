// Included inside ProgressionUi. Reward tiles are interactive content cards,
// not action buttons; activation/navigation still use DrawUiActionButton.
int firstVisibleTier=0,lastVisibleTier=0;
bool passAutoScroll=false;
constexpr int PassChipSize=94,PassChipGap=8;
int passRewardCount(const Progression::Reward& r){return (r.gold>0)+(r.gems>0)+(r.energy>0)+(r.boxes>0)+(r.material>0);}
int passTierHeight(int pass,int tier){
 const int count=std::max(passRewardCount(Progression::reward(pass,tier,false)),passRewardCount(Progression::reward(pass,tier,true)));
 return 28+((std::max(1,count)+1)/2)*(PassChipSize+PassChipGap)-PassChipGap;
}
int passTierOffset(int pass,int tier){int offset=0;for(int i=0;i<tier;++i)offset+=passTierHeight(pass,i)+32;return offset;}
void passMark(int cx,int cy,int number,bool reached){
 const int radius=23,edge=reached?0xE6BE5A:0x597688;
 for(int dy=-radius;dy<=radius;++dy){const int half=radius-std::abs(dy);
  MemRect(cx-half,cy+dy,2*half+1,1,0x0B141D);
  if(half>3)MemRect(cx-half+3,cy+dy,2*half-5,1,edge);
 }
 const auto value=std::to_string(number);DrawUiOutlinedText(value.c_str(),cx-22,cy+16,44,32,22);
}
void passCheck(int x,int top){
 MemRect(x,top,25,25,0x289B61);MemRectFrameThick(x,top,25,25,0x134F3C,2);
 for(int i=0;i<6;++i)MemRect(x+4+i,top-10-i,3,3,0xFFFFFF);
 for(int i=0;i<10;++i)MemRect(x+10+i,top-16+i,3,3,0xFFFFFF);
}
void passLock(int x,int top){
 MemRectFrameThick(x+6,top,13,13,0xAAB6C0,3);
 DrawPixelPanel(x+2,top-9,22,17,0x718594,0x243543);
 MemRect(x+11,top-14,3,7,0x182532);
}
void passReward(int pass,int tier,bool paid,int cx,int top){
 const int width=216,height=passTierHeight(pass,tier),left=cx-width/2;
 const auto reward=Progression::reward(pass,tier,paid);
 const int claims=robin.progression[(paid?Progression::PaidClaims:Progression::FreeClaims)+pass];
 const bool claimed=(claims&(1<<tier))!=0,owned=!paid||SeasonPass::owned(robin.progressionOwned[pass],MC_knlCurrentTimeStamp());
 const bool reached=SeasonPass::progress(robin.progression,pass,MC_knlCurrentTimeStamp())>=Progression::threshold(pass,tier);
 const bool ready=owned&&reached&&!claimed;
 const int border=ready?0xE9CA76:claimed?0x539B78:paid?0x927A4D:0x506E82;
 DrawPixelPanel(left,top,width,height,paid?0x302B22:0x192F40,border);
 MemRectFrameThick(left,top,width,height,border,3);
 const int columns=2,chipW=PassChipSize,chipH=PassChipSize,gap=PassChipGap;int slot=0;
 const auto chip=[&](int kind,long long amount,int detail=0){if(amount<=0)return;const int index=slot++;
  const int chipTop=top-18-(index/columns)*(chipH+gap);
  const int type=kind==0||kind==1?ITEM_GOLD:kind==2?ITEM_HEART:kind==3?ITEM_BOX:ITEM_IRON;
  DrawClippedRewardIconCard(type,detail,GRADE_NORMAL,amount,left+10+(index%columns)*(chipW+gap),chipTop,chipW,chipH,kind==1?UiAction::GemResource:UiAction::NoResource);
 };
 chip(0,reward.gold);chip(1,reward.gems);chip(2,reward.energy);chip(3,reward.boxes,reward.boxTier);chip(4,reward.material);
 if(claimed)passCheck(left+width-26,top+4);else if(!owned)passLock(left+width-26,top+2);
 else if(ready){MemRect(left+7,top-7,4,4,0xFFE8A1);MemRect(left+width-48,top-2,46,24,0x276844);DrawUiOutlinedText(u8"수령",left+width-48,top-2,46,24,17);}
 if(ready)SetRectPoint(left,top,width,height,command(40+(paid?20:0)+tier));
 DrawUiRedDot(left+width-9,top-9,ready);
}
void passView(int x,int top,int w,int bottom){
 const int pass=view,progress=SeasonPass::progress(robin.progression,pass,MC_knlCurrentTimeStamp());
 int done=0;while(done<Progression::Tiers&&progress>=Progression::threshold(pass,done))++done;
 char label[160]; // The shared page header owns the single title.
 const bool owned=SeasonPass::owned(robin.progressionOwned[pass],MC_knlCurrentTimeStamp());
 productBanner(pass,x+(w-PassBannerWidth)/2,top-64,false,pass);
 const int previous=done?Progression::threshold(pass,done-1):0;
 const int next=done<Progression::Tiers?Progression::threshold(pass,done):previous;
 const float fraction=next>previous?std::min(1.f,(progress-previous)/(float)(next-previous)):1.f;
 const int barX=x+24,barY=top-64-PassBannerHeight-14,barW=w-96;
 DrawPixelPanel(barX,barY,barW,30,0x172735,0x4C6A7E);
 MemRect(barX+3,barY-3,(int)((barW-6)*fraction),24,0xC4A44F);
 std::snprintf(label,sizeof(label),done==Progression::Tiers?u8"20단계 완료":pass==0?u8"웨이브 승리 %d / %d":pass==1?u8"동료 카드 %d / %d":u8"보스 격퇴 %d / %d",progress-previous,next-previous);
 DrawUiOutlinedText(label,barX+8,barY-2,barW-16,28,20);
 passMark(x+w-43,barY-15,std::min(Progression::Tiers,done+1),true);
 const int offset=(w+40)/4,left=DX/2-offset,right=DX/2+offset;
 DrawPixelPanel(x+12,barY-44,w/2-44,35,0x1B3447,0x50768D);
 DrawPixelPanel(DX/2+32,barY-44,w/2-44,35,0x382D1A,0x8D7847);
 text(u8"무료 보상",left,barY-51,232,.52f);text(u8"프리미엄 보상",right,barY-51,232,.52f,0xFFE28A);
 const int listTop=barY-90,listBottom=bottom+104,visible=std::max(1,listTop-listBottom);
 const int content=passTierOffset(pass,Progression::Tiers)+32;
 scT[MENU_SHOP]=std::max(0,content-visible);
 if(passAutoScroll){scY[MENU_SHOP]=passTierOffset(pass,std::max(0,done-2));passAutoScroll=false;scRecoveryFrameY=0;}
 scY[MENU_SHOP]=std::max(0,std::min(scY[MENU_SHOP],scT[MENU_SHOP]));
 SetSectionClip(x+10,listTop,w-20,visible,false);
 const int start=listTop-14+scY[MENU_SHOP],boundary=start-passTierOffset(pass,done)+16;
 MemRect(DX/2-3,start+16,6,content,0x365568);
 if(done)MemRect(DX/2-3,start+16,6,passTierOffset(pass,done)+4,0xD4B052);
 firstVisibleTier=Progression::Tiers;lastVisibleTier=-1;
 for(int tier=0;tier<Progression::Tiers;++tier){const int row=start-passTierOffset(pass,tier),height=passTierHeight(pass,tier);
  if(row<listBottom||row-height>=listTop)continue;
  firstVisibleTier=std::min(firstVisibleTier,tier);lastVisibleTier=tier;
  MemRect(x+12,row-height-24,w-24,1,0x294251);
  passReward(pass,tier,false,left,row);passReward(pass,tier,true,right,row);
  passMark(DX/2,row-height/2,tier+1,tier<done);
 }
 MemRect(x+12,boundary+2,w-24,3,0xD4B052);
 for(int dy=-14;dy<=14;++dy){const int half=(int)std::sqrt(196.f-dy*dy);MemRect(DX/2-half,boundary+dy,half*2+1,1,0x6E5832);
  if(std::abs(dy)<=11){const int inner=(int)std::sqrt(121.f-dy*dy);MemRect(DX/2-inner,boundary+dy,inner*2+1,1,0xC5A54E);}}
 const auto step=std::to_string(done);DrawUiOutlinedText(step.c_str(),DX/2-14,boundary+14,28,28,20);
 UnSectionClip(false);
 const int thumb=std::max(28,visible*visible/content);
 MemRect(x+w-6,listTop,3,visible,0x2E485B);
 if(scT[MENU_SHOP])MemRect(x+w-6,listTop-scY[MENU_SHOP]*(visible-thumb)/scT[MENU_SHOP],3,thumb,0xC6AE72);
 if(owned){int ready=0;for(int tier=0;tier<Progression::Tiers;++tier)for(int paid=0;paid<2;++paid)ready+=Progression::canClaim(progress,robin.progression[(paid?Progression::PaidClaims:Progression::FreeClaims)+pass],pass,tier,true);
  std::snprintf(label,sizeof(label),u8"프리미엄 활성 · 수령 가능 %d개",ready);roundedReward(x+w/2-190,bottom+66,380,40,0x1A3B30,0x5A9E78);text(label,DX/2,bottom+58,364,.43f,0x8DDEAE);}
 else MenuUi::action(price(IAP_ADV_PASS+pass),x+16,bottom+80,w-32,48,command(4),RaisedButton::Yellow,!IapIsBusy(),UiAction::MediumWidth,UiAction::PriceSize);
 const long long leftTime=SeasonPass::remaining(MC_knlCurrentTimeStamp());
 if(leftTime>=86400)std::snprintf(label,sizeof(label),u8"시즌 %d · 종료까지 %lld일 %02lld시간",SeasonPass::id(MC_knlCurrentTimeStamp()),leftTime/86400,leftTime/3600%24);
 else{const long long minutes=(leftTime+59)/60;std::snprintf(label,sizeof(label),u8"시즌 %d · 종료까지 %02lld시간 %02lld분",SeasonPass::id(MC_knlCurrentTimeStamp()),minutes/60,minutes%60);}
 text(label,DX/2,bottom+30,w-24,.38f,0xFFE284);
}
