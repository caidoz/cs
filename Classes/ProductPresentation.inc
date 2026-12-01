// Content art and reward chips. Buttons remain exclusively in DrawUiActionButton.
constexpr int ProductBannerWidth=512,ProductBannerHeight=128;
const char* illustrationFiles[]={"res/promo-robin-illustration.png","res/promo-diana-illustration.png","res/promo-maxx-illustration.png","res/promo-laura-illustration.png"};
const char* passBannerFiles[]={"res/pass-sale-adventure.png","res/pass-sale-collection.png","res/pass-sale-boss.png"};
void passSaleArtwork(int pass,int x,int top){
 auto* texture=cocos2d::Director::getInstance()->getTextureCache()->addImage(passBannerFiles[std::max(0,std::min(2,pass))]);
 if(!texture)return;
 texture->setAliasTexParameters();
 DrawMenuBackdropCrop(texture,0,0,ProductBannerWidth,ProductBannerHeight,x,top,ProductBannerWidth,ProductBannerHeight);
}
void roundedReward(int x,int top,int w,int h,int fill=0x172B39,int edge=0x526B7B){
 const int radius=5;
 for(int row=0;row<h;++row){const int d=std::min(row,h-1-row),cut=d==0?4:d==1?2:d==2?1:0;
  MemRect(x+cut,top-row,w-cut*2,1,edge);
  if(row>=2&&row<h-2)MemRect(x+cut+2,top-row,w-cut*2-4,1,fill);
 }
}
// kind order is always gold, blue diamond, energy, chest, crafting material.
void rewardChip(int kind,long long amount,int x,int top,int w,int h=32,int detail=0){
 roundedReward(x,top,w,h);
 const int size=std::min(28,h-6),iy=top-(h-size)/2;
 if(kind<3)ShopSupplyIcon(kind==0?1:kind==1?0:2,x+6,iy,size);
 else if(kind==3){const int img=BOX0_IMG+BOX_PAID0+detail-BOX_CASTLE0;if(!sprite[img])LoadImg(img);DrawImage(510,512,0,0,x+6,iy,false,0,0,0,0,size/512.f,sprite[img],img);}
 else DrawIcon(GetItemIcon(ITEM_IRON,0,GRADE_NORMAL),x+6,iy,size/(float)ITEMICONSIZE,0,false,false,1);
 const auto value=UiAction::Sizing::amount(amount);
 DrawUiOutlinedText(value.c_str(),x+size+14,top,w-size-22,h,h<=30?16:20);
}
void currencyRewards(const Progression::Reward& r,int x,int top,int w,int h=34){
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
// Complete 512x128 illustration: quiet pixel room, character and stocked goods.
// Exact reward quantities belong exclusively to the separate chips below.
void productBanner(int who,int x,int top,bool starter=false,int pass=-1){
 if(pass>=0){passSaleArtwork(pass,x,top);return;}
 const int w=ProductBannerWidth,h=ProductBannerHeight;
 roundedReward(x,top,w,h,0x1B2B36,0x526B7B);
 MemRect(x+8,top-8,w-16,94,0x20343F);
 for(int bay=0;bay<4;++bay){const int bx=x+22+bay*122;
  MemRect(bx,top-16,104,76,0x182B35);MemRect(bx+8,top-10,88,8,0x182B35);
 }
 MemRect(x+6,top-104,w-12,18,0x41433F);MemRect(x+8,top-104,w-16,2,0x77715A);
 for(int seam=0;seam<8;++seam)MemRect(x+20+seam*64,top-110,1,10,0x303A38);
 DrawUiCurrencyPile(starter?UiAction::GemResource:UiAction::GoldResource,x+144,top-14,164,100);
 DrawUiCurrencyPile(UiAction::GemResource,x+300,top-26,124,88);
 for(int i=0;i<3;++i)DrawUiCurrencyIcon(UiAction::EnergyResource,x+416+i*20,top-54+(i%2)*18,42);
 illustration(starter?3:who,x+6,top-2,146,124,false);
 const int tier=starter?1:pass>=0?std::min(3,pass+1):0;
 if(starter||pass>=0){
  const int img=BOX0_IMG+BOX_PAID0+tier-BOX_CASTLE0;if(!sprite[img])LoadImg(img);
  DrawImage(510,512,0,0,x+210,top-10,false,0,0,0,0,100.f/512,sprite[img],img);
  if(starter){const int second=BOX0_IMG+BOX_PAID0-BOX_CASTLE0;if(!sprite[second])LoadImg(second);DrawImage(510,512,0,0,x+322,top-30,false,0,0,0,0,78.f/512,sprite[second],second);}
  else DrawIcon(GetItemIcon(ITEM_IRON,0,GRADE_NORMAL),x+348,top-52,48.f/ITEMICONSIZE,0,false,false,1);
 }
}
