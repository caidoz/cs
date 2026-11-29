// Both lobby rails use the same painted, unframed 64px icon presentation.
namespace RetroLobbyArt {
static void Draw(int id,const Box& b,bool pressed){
 if(id<0||id>=36)return;
 static cocos2d::Texture2D* sheets[2]={};
 static const char* names[2]={"res/lobby-event-icons.png","res/lobby-package-icons.png"};
 const int column=id/18,index=id%18;
 auto*& sheet=sheets[column];
 if(!sheet){
  const auto path=cocos2d::FileUtils::getInstance()->fullPathForFilename(names[column]);
  if(!path.empty())sheet=cocos2d::Director::getInstance()->getTextureCache()->addImage(path);
  if(sheet)sheet->setAliasTexParameters();
 }
 if(!sheet)return;
 const int size=std::max(1,(int)(64*DX/640.f));
 const int shift=pressed?std::max(1,4*DX/640):0;
 DrawMenuBackdropCrop(sheet,(index%6)*64,(index/6)*64,64,64,b.x+(b.w-size)/2,b.y-6*DX/640-shift,size,size);
}
}
