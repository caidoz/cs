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
