// Approved square merchandise art; retain aspect ratio inside existing banner slots.
constexpr int ProductBannerWidth=512,ProductBannerHeight=128;
constexpr int PassBannerWidth=576,PassBannerHeight=192;
const char* passBannerFiles[]={"res/pass-banner-adventure-v1.png","res/pass-banner-companions-v1.png","res/pass-banner-boss-v1.png","res/pass-banner-growth-v1.png","res/pass-banner-energy-v1.png"};
void passBannerArt(int kind,int x,int top,int w,int h){
 MenuUi::panel(x,top,w,h,MenuUi::Surface,MenuUi::Edge);
 MenuUi::artwork(passBannerFiles[std::max(0,std::min(4,kind))],x+3,top-3,w-6,h-6,false);
}
const char* illustrationFiles[]={"res/promo-robin-illustration.png","res/promo-diana-illustration.png","res/promo-maxx-illustration.png","res/promo-laura-illustration.png"};
const char* packageBannerFiles[]={"res/package-banner-starter-v1.png","res/package-banner-robin-v1.png","res/package-banner-diana-v1.png","res/package-banner-maxx-v1.png"};
void packageBannerArt(int kind,int x,int top,int w,int h){
 MenuUi::panel(x,top,w,h,MenuUi::Surface,MenuUi::Edge);
 MenuUi::artwork(packageBannerFiles[std::max(0,std::min(3,kind))],x+3,top-3,w-6,h-6,false);
}
void passSaleArtwork(int pass,int x,int top){
 static const char* goals[]={u8"웨이브 승리로 진행",u8"동료 카드 수집으로 진행",u8"보스 격파로 진행"};
 pass=std::max(0,std::min(2,pass));
 passBannerArt(pass,x,top,PassBannerWidth,PassBannerHeight);
 DrawUiOutlinedText(goals[pass],x+22,top-58,PassBannerWidth*3/5-38,36,24,0xFFFFFF);
 DrawUiOutlinedText(u8"30일 시즌 · 20단계 보상",x+22,top-106,PassBannerWidth*3/5-38,32,18,0xE3D6AD);
 DrawUiClaimableFrame(x,top,PassBannerWidth,PassBannerHeight,ProgressionHasClaimable(pass));
}
void roundedReward(int x,int top,int w,int h,int fill=0x172B39,int edge=0x526B7B){
 const int radius=5;
 for(int row=0;row<h;++row){const int d=std::min(row,h-1-row),cut=d==0?4:d==1?2:d==2?1:0;
  MemRect(x+cut,top-row,w-cut*2,1,edge);
  if(row>=2&&row<h-2)MemRect(x+cut+2,top-row,w-cut*2-4,1,fill);
 }
}
// kind order is always gold, blue diamond, energy, chest, crafting material.
void rewardChip(int kind,long long amount,int x,int top,int w,int h=80,int detail=0){
 const int type=kind==0||kind==1?ITEM_GOLD:kind==2?ITEM_HEART:kind==3?ITEM_BOX:ITEM_IRON;
 DrawRewardIconCard(type,detail,GRADE_NORMAL,amount,x,top,w,h,false,kind==1?UiAction::GemResource:UiAction::NoResource);
}
void currencyRewards(const Progression::Reward& r,int x,int top,int w,int h=80){
 const long long amounts[]={r.gold,r.gems,r.energy};int count=0;for(auto amount:amounts)if(amount>0)++count;
 const int width=(w-6*std::max(0,count-1))/std::max(1,count);int slot=0;
 for(int kind=0;kind<3;++kind)if(amounts[kind]>0)rewardChip(kind,amounts[kind],x+(width+6)*slot++,top,width,h);
}
void illustration(int who,int x,int top,int w,int h,bool bust=false){
 auto* texture=cocos2d::Director::getInstance()->getTextureCache()->addImage(illustrationFiles[std::max(0,std::min(3,who))]);if(!texture)return;
 texture->setAliasTexParameters();const auto size=texture->getContentSizeInPixels();
 const int sourceH=(int)(size.height*(bust?.62f:1.f));
 const float z=std::min(w/size.width,h/(float)sourceH);
 DrawMenuBackdropCrop(texture,0,0,(int)size.width,sourceH,x+(int)((w-size.width*z)/2),top,(int)(size.width*z),(int)(sourceH*z));
}
// Square product icon fitted inside the existing 512x128 merchandise slot.
// Exact reward quantities belong exclusively to the separate chips below.
void productBanner(int who,int x,int top,bool starter=false,int pass=-1){
 if(pass>=0){passSaleArtwork(pass,x,top);return;}
 const int w=ProductBannerWidth,h=ProductBannerHeight;
 const int product=starter?IAP_STARTER:IAP_ROBIN_GROWTH+std::max(0,std::min(2,who));
 packageBannerArt(starter?0:1+std::max(0,std::min(2,who)),x,top,w,h);
 MenuUi::label(starter?u8"첫 모험을 위한 보급":u8"히어로와 함께 성장하는 보상",x+22,top-24,224,54,18,MenuUi::Light);
 MenuUi::label(starter?u8"계정당 1회":u8"달성 단계별 1회 수령",x+22,top-82,224,28,16,MenuUi::Light);
 DrawUiClaimableFrame(x,top,w,h,!starter&&ProgressionHasClaimable(3+who));
}
