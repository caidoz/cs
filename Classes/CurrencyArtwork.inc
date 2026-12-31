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
void DrawHeroFragmentRewardBorder(int x,int top,int w,int h,float scale,float angle){
 if(w<8||h<8)return;
 static const auto born=std::chrono::steady_clock::now();
 const float phase=std::fmod(std::chrono::duration<float>(std::chrono::steady_clock::now()-born).count()*.28f,1.f);
 static const int colors[]={0xFF6363,0xFFCA55,0xA6E65B,0x53DED6,0x6CA6FF,0xBE82F5,0xFF6363};
 const float r=Max(3.f,Min(w,h)/9.f-2),left=x+2.f,right=x+w-2.f,upper=top-2.f,lower=top-h+2.f;
 const float perimeter=2*(right-left+upper-lower-4*r)+6.2831853f*r;
 const float cx=x+w*.5f,cy=top-h*.5f,a=-angle*.0174532925f,co=std::cos(a),si=std::sin(a);
 static std::vector<cocos2d::DrawNode*> pool;static unsigned lastFrame=0;static size_t slot=0;
 const unsigned currentFrame=cocos2d::Director::getInstance()->getTotalFrames();if(currentFrame!=lastFrame){slot=0;lastFrame=currentFrame;}
 if(slot==pool.size()){auto* node=cocos2d::DrawNode::create();node->retain();pool.push_back(node);}auto* trail=pool[slot++];trail->clear();
 float distance=0;
 const auto point=[&](float px,float py,float at){
  float hue=std::fmod(at/perimeter-phase+100.f,1.f)*6;const int n=(int)hue;const float t=hue-n;
  const int first=colors[n],last=colors[n+1],red=(int)(((first>>16)&255)*(1-t)+((last>>16)&255)*t),green=(int)(((first>>8)&255)*(1-t)+((last>>8)&255)*t),blue=(int)((first&255)*(1-t)+(last&255)*t);
  const float dx=(px-cx)*scale,dy=(py-cy)*scale;const int size=Max(2,(int)std::ceil(4*scale));
  const float drawX=cx+dx*co-dy*si,drawY=cy+dx*si+dy*co;
  const float lx=Max((float)clipX,drawX-size*.5f),rx=Min((float)clipX2,drawX+size*.5f),ty=Min((float)clipY,drawY+size*.5f),by=Max((float)clipY2,drawY-size*.5f);
  if(rx>lx&&ty>by)trail->drawSolidRect({lx,by},{rx,ty},{red/255.f,green/255.f,blue/255.f,m_lgrpAlpha/32.f});
 };
 const auto line=[&](float ax,float ay,float bx,float by){const float length=std::sqrt((bx-ax)*(bx-ax)+(by-ay)*(by-ay));const int steps=Max(1,(int)std::ceil(length/2));for(int n=0;n<steps;++n){const float t=n/(float)steps;point(ax+(bx-ax)*t,ay+(by-ay)*t,distance+length*t);}distance+=length;};
 const auto arc=[&](float ax,float ay,float from,float to){const int steps=Max(2,(int)std::ceil(r*1.5707963f/2));for(int n=0;n<steps;++n){const float t=n/(float)steps,a=from+(to-from)*t;point(ax+std::cos(a)*r,ay+std::sin(a)*r,distance+t*r*1.5707963f);}distance+=r*1.5707963f;};
 line(left+r,upper,right-r,upper);arc(right-r,upper-r,1.5707963f,0);line(right,upper-r,right,lower+r);arc(right-r,lower+r,0,-1.5707963f);
 line(right-r,lower,left+r,lower);arc(left+r,lower+r,-1.5707963f,-3.1415927f);line(left,lower+r,left,upper-r);arc(left+r,upper-r,3.1415927f,1.5707963f);
 AdaptiveUi::visit(trail);
}
void DrawRewardIconCard(int type,int detail,int grade,long long count,int x,int top,int w,int h,bool cardFrame,UiAction::Resource currency,const char* amountText){
 if(w<=0||h<=0)return;
 // Reward identity is a square tile even when the old outer-card flag is off.
 // Price/header/world-drop artwork uses DrawUiCurrencyIcon/DrawIcon instead.
 const bool fullCard=cardFrame&&h>w*1.2f;
 if(fullCard)DrawIllustratedCardFrame(x,top,w,h,1,false,type,type==ITEM_GOLD?3:0,-1);
 else{const int side=std::min(w,h);x+=(w-side)/2;top-=(h-side)/2;w=h=side;DrawRenewalPanel(x,top,w,h,0x172732,0x89969E);}
 const int caption=std::min(32,std::max(24,h/3)),gap=4;
 const int size=std::max(1,std::min(64,std::min(w-10,h-caption-gap-6)));
 const int left=x+(w-size)/2,iy=top-std::max(3,(h-size-gap-caption)/2);
 if(currency==UiAction::NoResource){if(type==ITEM_GOLD)currency=UiAction::GoldResource;else if(type==ITEM_HEART)currency=UiAction::EnergyResource;}
 if(currency!=UiAction::NoResource)DrawUiCurrencyIcon(currency,left,iy,size);
 else {
  UiAction::Icon art;art.tag=GetItemIcon(type,detail,grade);
  if(type==ITEM_BOX){art.tag=detail;art.paint=[](int px,int py,int n,int tier){
   const int img=ChestImageId(BOX_PAID0+tier);if(!sprite[img])LoadImg(img);
   if(sprite[img])DrawChestAtlasFrame(img,false,px,py,false,n/512.f);
  };}else art.paint=[](int px,int py,int n,int icon){DrawIcon(icon,px,py,n/(float)ITEMICONSIZE,0,false,false,true);};
  DrawUiOutlinedIcon(art,left,iy,size,true);
 }
 const auto value=amountText?std::string(amountText):UiAction::Sizing::amount(count);
 DrawUiOutlinedText(value.c_str(),x+2,fullCard?top-h+caption+4:iy-size-gap,w-4,caption,std::min(UiAction::Sizing::RewardNumberFont,caption));
}

void DrawClippedRewardIconCard(int type,int detail,int grade,long long count,int x,int top,int w,int h,UiAction::Resource currency){
 const int left=Max(x,clipX),right=Min(x+w,clipX2),upper=Min(top,clipY),bottom=Max(top-h,clipY2);
 if(left>=right||upper<=bottom)return;
 if(left==x&&right==x+w&&upper==top&&bottom==top-h){DrawRewardIconCard(type,detail,grade,count,x,top,w,h,false,currency);return;}
 // Snapshot the complete icon AND native number label, then crop that single
 // composite. A partially visible card must never turn into an empty frame.
 struct Entry{cocos2d::RenderTexture* image;unsigned used;};
 static std::map<std::string,Entry> cache;
 const unsigned stamp=cocos2d::Director::getInstance()->getTotalFrames();
 std::ostringstream key;key<<type<<':'<<detail<<':'<<grade<<':'<<count<<':'<<w<<':'<<h<<':'<<(int)currency<<':'<<DX<<':'<<option.language;
 auto found=cache.find(key.str());
 if(found==cache.end()){
  if(cache.size()>=128){for(auto old=cache.begin();old!=cache.end();++old)if(old->second.used!=stamp){old->second.image->release();cache.erase(old);break;}}
  auto* image=cocos2d::RenderTexture::create(w,h);if(!image)return;image->retain();
  const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2,alpha=m_lgrpAlpha,color=baseColor,gray=grayScale,font=fontColor;
  const float mx=uiSceneMotionX,my=uiSceneMotionY;uiSceneMotionX=uiSceneMotionY=0;
  {AdaptiveUi::Bypass bypass;PushRenderTarget(image,nullptr,true);SetSectionClip(0,h,w,h,true);SetAlpha(32);SetColor(0);grayScale=0;
   DrawRewardIconCard(type,detail,grade,count,0,h,w,h,false,currency);PopRenderTarget();}
  clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;SetAlpha(alpha);SetColor(color);grayScale=gray;SetFontColor(font);uiSceneMotionX=mx;uiSceneMotionY=my;
  found=cache.emplace(key.str(),Entry{image,stamp}).first;
 }
 found->second.used=stamp;
 static std::vector<cocos2d::Sprite*> pool;static unsigned frame=~0u;static size_t slot=0;
 if(frame!=stamp){frame=stamp;slot=0;}
 auto* texture=found->second.image->getSprite()->getTexture();texture->setAliasTexParameters();
 if(slot==pool.size()){auto* sprite=cocos2d::Sprite::createWithTexture(texture);sprite->retain();pool.push_back(sprite);}
 auto* sprite=pool[slot++];sprite->setTexture(texture);sprite->setFlippedY(true);
 sprite->setTextureRect(cocos2d::Rect(left-x,h-(top-upper)-(upper-bottom),right-left,upper-bottom));
 sprite->setAnchorPoint({0,1});sprite->setPosition({(float)left,(float)upper});sprite->setScale(1);
 sprite->setColor(cocos2d::Color3B::WHITE);sprite->setOpacity(m_lgrpAlpha*255/32);sprite->setBlendFunc(cocos2d::BlendFunc::ALPHA_PREMULTIPLIED);
 sprite->setGLProgram(cocos2d::GLProgramCache::getInstance()->getGLProgram(grayScale?"grayscale":cocos2d::GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));
 AuditDrawnTexture(texture);AdaptiveUi::visit(sprite);
}

void DrawHeroUnitCard(int hero,int x,int top,int w,int h,float portraitZoom,bool selected){
 if(hero<0||hero>=3)return;
 const bool owned=IsGetHero(hero);const float s=DX/640.f;
 DrawIllustratedCardFrame(x,top,w,h,4,selected,ITEM_CREW,5,0xABB1C1);
 OBJECT portrait=ao[PLAYER];portrait.type=portrait.cmf=hero;
 if(cmfLoaded[hero]!=hero)CmfRead(hero,hero);
 for(int e=0;e<TOTALEQUIP;++e){portrait.equip[e]=robin.charData[hero].equip[e];portrait.equipImg[e]=portrait.equip[e].type==EMPTY?0:portrait.equip[e].detail+1;}
 const int oldGray=grayScale;grayScale=owned?0:32;
 DrawPlayer(&portrait,Max(0,GetHeroNeutralMotion(hero,frame)),x+w/2,top-h+(int)(65*s),RIGHT,portraitZoom,false,false,true);
 grayScale=oldGray;
 DrawUiOutlinedText(HeroDisplayName(hero),x+6,top-h+(int)(58*s),w-12,(int)(24*s),18*s);
 const int level=HeroGrowthLevel(hero),need=owned?HeroFragmentGrowth::fragments(level):HeroFragmentRequired(hero);
 const int have=owned?HeroGrowthAvailableFragments(hero):HeroFragmentCount(hero);
 DrawUnitCardProgress(x+(int)(8*s),top-h+(int)(31*s),w-(int)(16*s),(int)(23*s),have,need);
 if(owned){const auto caption=std::string("Lv.")+std::to_string(level);DrawUiOutlinedText(caption.c_str(),x+8,top-8,w-16,(int)(20*s),14*s,0xFFF0B7);}
 DrawHeroFragmentRewardBorder(x,top,w,h);
}
void DrawHeroFragmentRewardCard(int hero,int count,int x,int top,int w,int h,bool cardFrame,bool animatedBorder){
 if(hero<0||hero>2||w<=0||h<=0)return;
 const bool fullCard=cardFrame&&h>w*1.2f;
 if(fullCard)DrawIllustratedCardFrame(x,top,w,h,1,false,ITEM_CREW,5,0xABB1C1);
 else{const int side=std::min(w,h);x+=(w-side)/2;top-=(h-side)/2;w=h=side;DrawIllustratedCardFrame(x,top,w,h,1,false,ITEM_CREW,5,0xABB1C1);}
 const bool compact=w<144;const int footer=compact?32:54,body=Max(1,h-footer-12);
 OBJECT portrait=ao[PLAYER];portrait.type=portrait.cmf=hero;
 if(cmfLoaded[hero]!=hero)CmfRead(hero,hero);
 for(int e=0;e<TOTALEQUIP;++e){portrait.equip[e]=robin.charData[hero].equip[e];portrait.equipImg[e]=portrait.equip[e].type==EMPTY?0:portrait.equip[e].detail+1;}
 const float z=std::min(body/64.f,(w-16)/64.f);
 const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;clipX=Max(cx,x+6);clipX2=Min(cx2,x+w-6);clipY=Min(cy,top-6);clipY2=Max(cy2,top-h+footer);
 if(clipX2>clipX&&clipY>clipY2)DrawPlayer(&portrait,0,x+w/2,top-body-6,RIGHT,z,false,false,true);
 clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
 if(!compact)DrawUiOutlinedText(HeroDisplayName(hero),x+4,top-h+footer,w-8,28,PixelTextStyle::Small);
 const std::string amount=std::string(u8"\uC870\uAC01 ")+std::to_string(count);
 DrawUiOutlinedText(compact?std::to_string(count).c_str():amount.c_str(),x+4,top-h+30,w-8,28,PixelTextStyle::Small,0xFFFFFF);
 if(animatedBorder)DrawHeroFragmentRewardBorder(x,top,w,h);
}
