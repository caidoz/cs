// Approved square merchandise art; retain aspect ratio inside existing banner slots.
constexpr int ProductBannerWidth=512,ProductBannerHeight=128;
const char* illustrationFiles[]={"res/promo-robin-illustration.png","res/promo-diana-illustration.png","res/promo-maxx-illustration.png","res/promo-laura-illustration.png"};
void passSaleArtwork(int pass,int x,int top){
 static const char* paths[]={"res/menu-pass-adventure-v2.png","res/menu-pass-companions-v2.png","res/menu-pass-boss-v2.png"};
 MenuUi::artwork(paths[std::max(0,std::min(2,pass))],x,top,ProductBannerWidth,ProductBannerHeight);
 DrawUiClaimableFrame(x,top,ProductBannerWidth,ProductBannerHeight,ProgressionHasClaimable(pass));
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
 MenuUi::artwork("res/menu-growth-supply-v2.png",x,top,w,h);
 if(!starter)illustration(who,x+w-140,top,128,h);
 DrawUiClaimableFrame(x,top,w,h,!starter&&ProgressionHasClaimable(3+who));
}
