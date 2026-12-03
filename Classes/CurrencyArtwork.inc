// One existing source per currency; sizes describe the common visible bounds.
void DrawUiCurrencyArtwork(UiAction::Resource resource,int x,int top,int size){
 int img=PORTRAIT_ICONS_IMG,sx=0,sy=0,sw=0,sh=0;
 if(resource==UiAction::GemResource){img=ITEM_IMG+7;sx=2;sy=5;sw=30;sh=23;}
 else if(resource==UiAction::GoldResource||resource==UiAction::EnergyResource){
  if(!sprite[img])LoadImg(img);if(!sprite[img])return;
  const auto dim=sprite[img]->getTexture()->getContentSizeInPixels();
  const int glyph=resource==UiAction::GoldResource?6:3;
  sx=(glyph%4)*(int)(dim.width/4)+(glyph==6?59:67);
  sy=(glyph/4)*(int)(dim.height/3)+(glyph==6?75:106);
  sw=glyph==6?205:180;sh=glyph==6?209:216;
 }else return;
 if(!sprite[img])LoadImg(img);if(!sprite[img]||size<=0)return;
 sprite[img]->getTexture()->setAliasTexParameters();
 const float z=size/(float)std::max(sw,sh);
 DrawImage(sw,sh,sx,sy,x+(int)((size-sw*z)/2),top-(int)((size-sh*z)/2),false,0,0,0,0,z,sprite[img],img);
}
void DrawUiCurrencyIcon(UiAction::Resource resource,int x,int top,int size,bool enabled){
 UiAction::Icon art;art.tag=resource;
 art.paint=[](int px,int py,int n,int tag){DrawUiCurrencyArtwork((UiAction::Resource)tag,px,py,n);};
 DrawUiOutlinedIcon(art,x,top,size,enabled);
}
void DrawUiCurrencyPile(UiAction::Resource resource,int x,int top,int w,int h){
 const int n=std::max(1,(int)std::min(w/4.6f,h/2.4f));
 const int firstTop=top-h+(int)(2.2f*n);
 for(int row=0;row<3;++row){const int count=3+row*2,width=n+(int)((count-1)*n*.6f);
  for(int col=0;col<count;++col)DrawUiCurrencyIcon(resource,x+(w-width)/2+(int)(col*n*.6f),firstTop-(int)(row*n*.6f),n);
 }
}
void DrawRewardIconCard(int type,int detail,int grade,long long count,int x,int top,int w,int h,bool cardFrame,UiAction::Resource currency,const char* amountText){
 if(w<=0||h<=0)return;
 // Reward identity is a square tile even when the old outer-card flag is off.
 // Price/header/world-drop artwork uses DrawUiCurrencyIcon/DrawIcon instead.
 (void)cardFrame;
 const int side=std::min(w,h);x+=(w-side)/2;top-=(h-side)/2;w=h=side;
 DrawRenewalPanel(x,top,w,h,0x172732,0x89969E);
 const int caption=std::min(32,std::max(24,h/3)),gap=4;
 const int size=std::max(1,std::min(64,std::min(w-10,h-caption-gap-6)));
 const int left=x+(w-size)/2,iy=top-std::max(3,(h-size-gap-caption)/2);
 if(currency==UiAction::NoResource){if(type==ITEM_GOLD)currency=UiAction::GoldResource;else if(type==ITEM_HEART)currency=UiAction::EnergyResource;}
 if(currency!=UiAction::NoResource)DrawUiCurrencyIcon(currency,left,iy,size);
 else {
  UiAction::Icon art;art.tag=GetItemIcon(type,detail,grade);
  if(type==ITEM_BOX){art.tag=detail;art.paint=[](int px,int py,int n,int tier){
   const int img=BOX0_IMG+BOX_PAID0+tier-BOX_CASTLE0;if(!sprite[img])LoadImg(img);
   if(sprite[img])DrawImage(510,512,0,0,px,py,false,0,0,0,0,n/512.f,sprite[img],img);
  };}else art.paint=[](int px,int py,int n,int icon){DrawIcon(icon,px,py,n/(float)ITEMICONSIZE,0,false,false,true);};
  DrawUiOutlinedIcon(art,left,iy,size,true);
 }
 const auto value=amountText?std::string(amountText):UiAction::Sizing::amount(count);
 DrawUiOutlinedText(value.c_str(),x+2,iy-size-gap,w-4,caption,std::min(UiAction::Sizing::RewardNumberFont,caption));
}

void DrawHeroFragmentRewardCard(int hero,int count,int x,int top,int w,int h,bool cardFrame){
 if(hero<1||hero>2||w<=0||h<=0)return;
 (void)cardFrame;
 const int side=std::min(w,h);x+=(w-side)/2;top-=(h-side)/2;w=h=side;
 DrawRenewalPanel(x,top,w,h,0x172732,0x89969E);
 const bool compact=w<64;const int caption=Max(16,Min(23,h/5)),body=Max(1,h-caption*(compact?1:2)-8);
 OBJECT portrait=ao[PLAYER];portrait.type=portrait.cmf=hero;
 for(int e=0;e<TOTALEQUIP;++e){portrait.equip[e]=robin.charData[hero].equip[e];portrait.equipImg[e]=portrait.equip[e].type==EMPTY?0:portrait.equip[e].detail+1;}
 const float z=std::min(body/64.f,(w-12)/64.f);
 DrawPlayer(&portrait,0,x+w/2,top-body-3,RIGHT,z,false,false,true);
 if(!compact)DrawUiOutlinedText(HeroDisplayName(hero),x+3,top-body-7,w-6,caption,Min(16,caption));
 const std::string amount=std::string(u8"\uC870\uAC01 ")+std::to_string(count);
 DrawUiOutlinedText(compact?std::to_string(count).c_str():amount.c_str(),x+3,top-h+caption+(compact?3:8),w-6,caption,Min(18,caption),0xFFE284);
}
