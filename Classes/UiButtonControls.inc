// Included by Func_Graphics.cpp. All button captions pass through these two APIs.
#include <chrono>
#include <cstring>
#include "PixelTextStyle.h"
#include "DeviceSettings.h"
#include "SignInButtonMetrics.h"
#include "UiLayoutProbe.h"
namespace UiControls {
float standardTextZoom(float requested){return UiTextSizeZoom(PixelTextStyle::NearestSize(requested*(FONT_HEIGHT+_2X)/(DX/640.f)));}
int pointer=-1;float pointerX=0,pointerY=0,originX=0,originY=0;
UiAction::Surface surface(int command){
 const auto within=[&](int first,int end){return command>=first&&command<end;};
 if(within(TOUCH_FUNC_SHOP_MAIN_TAB,TOUCH_FUNC_SHOP_MAIN_TAB_END)||within(TOUCH_FUNC_CODEX_TAB,TOUCH_FUNC_CODEX_TAB_END)
  ||within(TOUCH_FUNC_EQUIPTAB,TOUCH_FUNC_EQUIPTAB_END)||within(TOUCH_FUNC_CASTLETAB,TOUCH_FUNC_CASTLETAB_END)
  ||within(TOUCH_FUNC_LOADOUT_TAB,TOUCH_FUNC_LOADOUT_TAB_END)||within(TOUCH_FUNC_SHOP_TAB,TOUCH_FUNC_SHOP_TAB_END)
  ||within(TOUCH_FUNC_SOCIAL_TAB_FRIENDS,TOUCH_FUNC_SOCIAL_TAB_INVITE+1)
  ||within(TOUCH_FUNC_SOCIAL_RANK_FRIEND,TOUCH_FUNC_SOCIAL_RANK_GLOBAL+1)
  ||within(TOUCH_FUNC_SOCIAL_INVITE_RECEIVED,TOUCH_FUNC_SOCIAL_INVITE_RECOMMEND+1)
  ||within(TOUCH_FUNC_TABMENU1,TOUCH_FUNC_TABMENU4+1)||within(TOUCH_FUNC_TABMENUX_1,TOUCH_FUNC_TABMENUX_3+1)
  ||within(TOUCH_FUNC_OPTION_LANGUAGE_SELECT,TOUCH_FUNC_OPTION_LANGUAGE_SELECT+TOTALLANGUAGE))return UiAction::SelectionTab;
 const int progression=command-TOUCH_FUNC_PROGRESSION;
 if(progression==0||progression==16||progression==18||progression==130||progression==131
  ||command==TOUCH_FUNC_OPTION_LANGUAGE||command==TOUCH_FUNC_OPTION_PUSHALARM
  ||command==TOUCH_FUNC_OPTION_HELP||command==TOUCH_FUNC_OPTION_POLICY||command==TOUCH_FUNC_OPTION_PRIVACY
  ||command==TOUCH_FUNC_OPTION_RATES||command==DeviceSettings::AdPrivacyCommand||command==DeviceSettings::RestorePurchasesCommand||command==TOUCH_FUNC_POPUP_CLOSE
  ||command==TOUCH_FUNC_OPTION_BGM||command==TOUCH_FUNC_OPTION_SE||command==TOUCH_FUNC_OPTION_VIBRATION
  ||within(TOUCH_FUNC_OPTION_PUSHALARM_TYPE,TOUCH_FUNC_OPTION_PUSHALARM_TYPE+TOTAL_PUSHALARM)
  ||command==TOUCH_FUNC_EQUIPTAB_MERGE||command==TOUCH_FUNC_SHOP_IAP_CANCEL
  ||command==TOUCH_FUNC_CASTLE_NEW_CANCEL||command==TOUCH_FUNC_SOCIAL_BACK||command==TOUCH_ALERT_NO)return UiAction::Secondary;
 return UiAction::Raised;
}

float width(const std::string& source){
 const std::string text=GameLocalization::render(source.c_str());
 static std::unordered_map<std::string,float> cache;
 const auto found=cache.find(text);if(found!=cache.end())return found->second;
 static cocos2d::Label* measure=nullptr;
 if(!measure){measure=cocos2d::Label::createWithTTF("", "fonts/MaplestoryBold.ttf",FONT_HEIGHT+_2X);measure->retain();}
 auto config=measure->getTTFConfig();const char* selected=GameLocalization::font(text.c_str());if(config.fontFilePath!=selected){config.fontFilePath=selected;measure->setTTFConfig(config);}
 measure->setString(text);const float result=measure->getContentSize().width;
 if(cache.size()>2048)cache.clear();cache[text]=result;return result;
}
struct Metrics {float height=0,topToInkCenter=0;};
Metrics font(){
 static Metrics value;
 if(!value.height){
  auto* sample=cocos2d::Label::createWithTTF(u8"Ag가", "fonts/MaplestoryBold.ttf",FONT_HEIGHT+_2X);
  value.height=sample->getContentSize().height;
  float lo=value.height,hi=0;
  for(int i=0;i<3;++i)if(auto* glyph=sample->getLetter(i)){
   const auto b=glyph->getBoundingBox();lo=std::min(lo,b.getMinY());hi=std::max(hi,b.getMaxY());
  }
  value.topToInkCenter=value.height-(lo+hi)*.5f;
 }
 return value;
}
struct InkMetrics {float topToCenter=0,centerOffsetX=0,height=0;};
InkMetrics ink(const std::string& text){
 static std::unordered_map<std::string,InkMetrics> cache;
 const auto found=cache.find(text);if(found!=cache.end())return found->second;
 auto* label=cocos2d::Label::createWithTTF(text,GameLocalization::font(text.c_str()),FONT_HEIGHT+_2X);
 const auto size=label->getContentSize();float lo=size.height,hi=0,left=size.width,right=0;int index=0;
 for(const char* p=text.c_str();*p;p+=CharByteLen(p),++index)if(auto* glyph=label->getLetter(index)){
  const auto r=glyph->getBoundingBox();lo=std::min(lo,r.getMinY());hi=std::max(hi,r.getMaxY());left=std::min(left,r.getMinX());right=std::max(right,r.getMaxX());
 }
 InkMetrics result;result.height=std::max(0.f,hi-lo);result.topToCenter=hi>lo?size.height-(lo+hi)*.5f:font().topToInkCenter;
 result.centerOffsetX=right>left?(left+right-size.width)*.5f:0;
 if(cache.size()>2048)cache.clear();cache[text]=result;return result;
}
std::vector<std::string> lines(const char* text,int width,float zoom){
 const std::string localized=GameLocalization::render(text);text=localized.c_str();
 std::vector<std::string> result;std::string line;
 if(!text)return result;
 for(const char* p=text;*p;){
  const int n=CharByteLen(p);
  if(*p=='\n'||*p=='@'){result.push_back(line);line.clear();++p;continue;}
  const std::string glyph(p,n);p+=n;
  if(!line.empty()&&UiControls::width(line+glyph)*zoom>width){result.push_back(line);line.clear();}
  if(line.empty()&&glyph==" ")continue;
  line+=glyph;
 }
 if(!line.empty())result.push_back(line);
 return result;
}
int blend(int a,int b,float t){
 const int r=(int)(((a>>16)&255)*(1-t)+((b>>16)&255)*t),g=(int)(((a>>8)&255)*(1-t)+((b>>8)&255)*t),c=(int)((a&255)*(1-t)+(b&255)*t);
 return (r<<16)|(g<<8)|c;
}
// 모서리를 깎은 네모. 합성 전투의 bevel 과 같은 모양이다(위·아래 corner 줄을 한 줄씩 좁혀 그린다).
void bevel(int x,int top,int w,int h,int color,int corner){
 UiSolidBatch batch;
 if(w<=0||h<=0)return;
 corner=std::min(corner,std::min(w,h)/2);
 MemRect(x,top-corner,w,h-2*corner,color);
 for(int i=0;i<corner;++i){const int trim=corner-i;MemRect(x+trim,top-i,w-2*trim,1,color);MemRect(x+trim,top-h+i+1,w-2*trim,1,color);}
}
void rounded(int x,int top,int w,int h,int color,int radius){
 UiSolidBatch batch;
 if(w<=0||h<=0)return;const int r=std::max(0,std::min(radius,std::min(w,h)/2));
 if(!r){MemRect(x,top,w,h,color);return;}
 MemRect(x,top-r,w,h-2*r,color);
 for(int row=0;row<r;++row){const float d=r-row-.5f;const int trim=std::max(0,(int)(r-std::sqrt(std::max(0.f,r*r-d*d))));
  MemRect(x+trim,top-row,w-2*trim,1,color);MemRect(x+trim,top-h+row+1,w-2*trim,1,color);}
}
void raised(int x,int top,int w,int h,int fill,bool enabled,bool pressed,bool selected){
 UiSolidBatch batch;
 if(w<4||h<4)return;
 const int previous=baseColor,p=RetroUi::Pixel(DX);SetColor(0);
 const auto colors=RaisedButton::palette(fill,enabled);
 const int outline=std::max(1,p),rim=std::max(2,2*p),radius=std::max(3,std::min(7*p,h/9));
 const int depth=RaisedButton::depth(h,p),down=pressed&&enabled?RaisedButton::press(h,p):0;
 rounded(x,top,w,h,colors.edge,radius);
 rounded(x+outline,top-outline,w-2*outline,h-2*outline,colors.depth,std::max(1,radius-outline));
 const int faceTop=top-rim-down,faceH=std::max(1,h-2*rim-depth),face=pressed?blend(colors.face,colors.depth,.12f):colors.face;
 rounded(x+rim,faceTop,w-2*rim,faceH,face,std::max(1,radius-rim));
 const int inset=radius+rim,shine=std::max(1,2*p);
 if(w>2*inset){
  MemRect(x+inset,faceTop-p,w-2*inset,shine,colors.light);
  MemRect(x+inset,faceTop-faceH+p,w-2*inset,p,blend(face,colors.light,.25f));
  MemRect(x+inset,top-h+3*p,w-2*inset,p,blend(colors.depth,colors.edge,.28f));
 }
 if(faceH>2*radius)MemRect(x+rim,faceTop-radius,p,faceH-2*radius,colors.light);
 if(selected&&enabled&&w>2*inset)MemRect(x+inset,top-h+4*p,w-2*inset,p,0xFFF2A4);
 SetColor(previous);
}

}
void UiButtonPointer(int phase,int id,float x,float y){
 if(phase==0&&UiControls::pointer<0){UiControls::pointer=id;UiControls::originX=x;UiControls::originY=y;}
 if(id!=UiControls::pointer)return;
 UiControls::pointerX=x;UiControls::pointerY=y;
 if(phase==2||phase==3)UiControls::pointer=-1;
}
bool UiButtonPressed(int x,int top,int w,int h){
 if(AdaptiveUi::enabled()&&!AdaptiveUi::inWorld()&&(AdaptiveUi::state().uiScale!=1||(AdaptiveUi::wideLobby()&&AdaptiveUi::state().uiOffsetX!=0))){
  const auto& ui=AdaptiveUi::state();x=(int)(ui.uiAnchorX+(x-ui.uiAnchorX)*ui.uiScale+(AdaptiveUi::wideLobby()?ui.uiOffsetX:0));top=(int)(ui.uiAnchorY+(top-ui.uiAnchorY)*ui.uiScale);w=(int)(w*ui.uiScale);h=(int)(h*ui.uiScale);
 }
 const auto inside=[&](float px,float py){return px>=x&&px<=x+w&&py<=top&&py>=top-h;};
 return UiControls::pointer>=0&&inside(UiControls::originX,UiControls::originY)&&inside(UiControls::pointerX,UiControls::pointerY);
}
// Popup panels remain independent from action-button surfaces.
bool DrawUiPanel(int x,int top,int w,int h,int fill,int edge,UiPanelStyle style){
 if(style==TranslucentPopupPanel){
  const int alpha=m_lgrpAlpha;SetAlpha(alpha*3/4);
  UiPopupSurface(x,top,w,h);SetAlpha(alpha);return true;
 }
 if(style==ContentPanel||style==NeutralPanel)return UiContentSurface(x,top,w,h,fill,edge,style==NeutralPanel);
 UiPopupSurface(x,top,w,h);return true;
}
//---- 단순 팝업(확인 / 예·아니오) ----
//
//게임의 모든 단순 팝업은 이 한 모양이다(2026-11-23 통일): 어두운 청록 판 + 금 테두리, 제목·본문·주의 세 줄, 아래에
//금테 단추 1~3개. 자리는 UiDialogRect / UiDialogButtonRect 가 정하므로 터치를 따로 받는 쪽도 같은 네모를 쓴다.
//funcs 가 null 이거나 0 이면 터치 영역을 잡지 않는다(부르는 쪽이 UiDialogButtonRect 로 직접 받는다).
float UiTextSizeZoom(PixelTextStyle::Size size){return (int)size/(float)(FONT_HEIGHT+_2X)*DX/640.f;}
void UiDialogRect(int* x,int* top,int* w,int* h){
 const auto r=RetroUi::Dialog(DX,DY);if(x)*x=r.x;if(top)*top=r.top;if(w)*w=r.w;if(h)*h=r.h;
}
void UiDialogButtonRect(int index,int count,int* x,int* top,int* w,int* h){
 const float s=DX/640.f;count=std::max(1,count);index=std::max(0,std::min(count-1,index));
 int dx,dtop,dw,dh;UiDialogRect(&dx,&dtop,&dw,&dh);
 const int pad=(int)(20*s),gap=(int)(20*s),bw=std::min((int)(176*s),(dw-2*pad-gap*(count-1))/count);
 const int left=dx+(dw-count*bw-(count-1)*gap)/2;
 const int buttonHeight=80; // Preserve this face height through the shared role adapter.
 if(x)*x=left+index*(bw+gap);if(top)*top=dtop-dh+(int)((42+buttonHeight)*s);if(w)*w=bw;if(h)*h=(int)(buttonHeight*s);
}
void DrawUiDialog(const char* title,const char* message,const char* note,int buttonCount,const char* const* labels,const int* funcs,const int* fills,const bool* enabled){
 const float s=DX/640.f;
 const int alpha=m_lgrpAlpha;
 SetAlpha(23);MemRect(0,DY,DX,DY,0);SetAlpha(ALPHA_MAX);
 int x,top,w,h;UiDialogRect(&x,&top,&w,&h);
 DrawUiPanel(x,top,w,h,0x163C46,0xE4C374);
 const int tx=(int)(x+20*s),tw=(int)(w-40*s);
 const bool titled=title&&title[0];
 if(titled)DrawUiTextBox(title,tx,(int)(top-16*s),tw,(int)(48*s),0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Large));
 int textTop=(int)(top-(titled?84:24)*s);
 if(message&&message[0]){
  const float zoom=UiTextSizeZoom(PixelTextStyle::Medium);const int height=UiWrappedTextHeight(message,tw,zoom);
  DrawUiTextBox(message,tx,textTop,tw,height,0xFFFFFF,zoom);textTop-=height+(int)(20*s);
 }
 if(note&&note[0]){
  const float zoom=UiTextSizeZoom(PixelTextStyle::Small);const int height=UiWrappedTextHeight(note,tw,zoom);
  DrawUiTextBox(note,tx,textTop,tw,height,0xFFFFFF,zoom);
 }
 for(int i=0;i<buttonCount;++i){
  int bx,btop,bw,bh;UiDialogButtonRect(i,buttonCount,&bx,&btop,&bw,&bh);
  UiAction::Button action;action.widthRole=UiAction::MediumWidth;action.surface=UiAction::PopupAction;action.fill=i==0?RaisedButton::Blue:RaisedButton::Yellow;
  action.text=labels&&labels[i]?labels[i]:"";action.command=funcs?funcs[i]:0;action.enabled=enabled?enabled[i]:true;
  DrawUiActionButton(bx,btop,bw,bh,action);
 }
 SetAlpha(alpha);
}
float UiMinimumTextZoom(){return UiTextSizeZoom(PixelTextStyle::Small);}
float UiTextLineHeight(float zoom){return (FONT_HEIGHT+6*_2X)*UiControls::standardTextZoom(zoom);}
int UiWrappedTextHeight(const char* text,int width,float zoom){
 zoom=UiControls::standardTextZoom(zoom);
 return (int)std::ceil(UiControls::lines(text,width,zoom).size()*UiTextLineHeight(zoom));
}
void DrawUiTextBox(const char* text,int x,int top,int w,int h,int color,float zoom){
 zoom=UiControls::standardTextZoom(zoom);
 const auto lines=UiControls::lines(text,w,zoom);if(lines.empty())return;
 const float pitch=UiTextLineHeight(zoom),center=top-h*.5f;
 const float first=center+(lines.size()-1)*pitch*.5f+UiControls::font().topToInkCenter*zoom;
 const int previous=fontColor;SetFontColor(color);
 for(size_t i=0;i<lines.size();++i)CenterTextStrSolid(lines[i].c_str(),x+w/2,(int)std::round(first-i*pitch),zoom);
 SetFontColor(previous);
}
std::string UiNameDisplay(const std::string& name,int width,float zoom){
 GameLocalization::RawScope raw;zoom=UiControls::standardTextZoom(zoom);
 if(UiControls::width(name)*zoom<=width)return name;
 if(UiControls::width("...")*zoom>width)return "";
 std::string prefix;
 for(const char* at=name.c_str();*at;){const int n=CharByteLen(at);const std::string glyph(at,n);at+=n;
  if(UiControls::width(prefix+glyph+"...")*zoom>width)break;
  prefix+=glyph;
 }
 return prefix+"...";
}
void DrawUiNetworkError(bool connecting,int retryCommand){
 ResetRectPoint();MemRect(0,DY,DX,DY,0x101820);
 const char* labels[]={u8"다시 시도"};const int commands[]={retryCommand};
 const int fills[]={0x4BA76C};const bool enabled[]={!connecting};
 DrawUiDialog(u8"알림",connecting?u8"서버에 연결하고 있습니다":u8"서버에 연결하지 못했습니다. 다시 시도해 주세요.",nullptr,1,labels,commands,fills,enabled);
}
namespace UiControls {
// Button and ordinary captions share the same single-pass regular font.
void outlinedText(const char* value,int px,int py,int pw,int ph,float z,int color,bool stroke=false){
  const std::string localized=GameLocalization::render(value);value=localized.c_str();
  const bool numeric=value&&value[0]&&std::strspn(value,"0123456789,~./%+- KMBT")==std::strlen(value);
  if(numeric)z=std::min(z,std::max(1,pw)/std::max(1.f,UiControls::width(value)));
  auto lines=numeric?std::vector<std::string>{value}:UiControls::lines(value,std::max(1,pw),z);if(lines.empty())return;
  z=std::min(z,ph/(std::max(1.f,(float)lines.size())*UiControls::font().height));
  const float pitch=UiControls::font().height*z;
  for(size_t i=0;i<lines.size();++i){
   const auto ink=UiControls::ink(lines[i]);
   const float cy=py-ph*.5f+ink.topToCenter*z+(lines.size()-1)*pitch*.5f;
   const int fitHeight=std::max(1,(int)std::round(UiControls::font().height*z));
   const int cx=(int)std::round(px+pw*.5f-ink.centerOffsetX*z),yy=(int)std::round(cy-i*pitch);
   SetFontColor(color);FittedTextStrSolid(lines[i].c_str(),cx,yy,pw,fitHeight,z,CENTER,false);
  }
}
}
void DrawUiOutlinedText(const char* text,int x,int top,int w,int h,int fontPixels,int color){
 const int old=fontColor;UiControls::outlinedText(text,x,top,w,h,UiTextSizeZoom(PixelTextStyle::NearestSize((float)fontPixels)),color);SetFontColor(old);
}
void DrawUiOutlinedIcon(const UiAction::Icon& art,int x,int top,int size,bool enabled){
 if(DrawCachedUiArtwork(art,x,top,size,enabled))return;
 const int oldColor=baseColor,oldGray=grayScale;
 const int edge=std::max(1,UiAction::Sizing::px(UiAction::Sizing::InkOutline,DX/640.f));
 const auto paint=[&](int px,int py){if(art.paint)art.paint(px,py,size,art.tag);else if(art.legacyPaint)art.legacyPaint(px,py,size);else if(art.image>0)DrawIcon(art.image,px,py,size/(float)ITEMICONSIZE,0,false,false,1.f);};
 grayScale=enabled?0:32;SetColor(0x101010);
 for(int ox=-1;ox<=1;++ox)for(int oy=-1;oy<=1;++oy)if(ox||oy)paint(x+ox*edge,top+oy*edge);
 SetColor(0);paint(x,top);grayScale=oldGray;SetColor(oldColor);
}
void DrawUiClaimableFrame(int x,int top,int w,int h,bool claimable){
 if(!claimable||w<8||h<8)return;
 const int oldAlpha=m_lgrpAlpha,oldColor=baseColor,oldGray=grayScale;
 const int pixel=std::max(1,(int)std::round(DX/640.f)),pad=3*pixel,cut=4*pixel;
 x-=pad;top+=pad;w+=pad*2;h+=pad*2;grayScale=0;SetColor(0);
 UiSolidBatch solids;
 SetAlpha(oldAlpha*24/32);
 MemRect(x+cut,top,w-2*cut,pixel,0xFFD46C);MemRect(x+cut,top-h+pixel,w-2*cut,pixel,0xFFD46C);
 MemRect(x,top-cut,pixel,h-2*cut,0xFFD46C);MemRect(x+w-pixel,top-cut,pixel,h-2*cut,0xFFD46C);
 for(int i=0;i<4;++i){const int d=i*pixel;MemRect(x+cut-d,top-d,pixel,pixel,0xFFD46C);MemRect(x+w-cut+d-pixel,top-d,pixel,pixel,0xFFD46C);
  MemRect(x+cut-d,top-h+d+pixel,pixel,pixel,0xFFD46C);MemRect(x+w-cut+d-pixel,top-h+d+pixel,pixel,pixel,0xFFD46C);}
 static const auto start=std::chrono::steady_clock::now();
 const double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
 const float perimeter=2.f*(w+h),head=(float)std::fmod(seconds/2.4,1.)*perimeter;
 const auto dot=[&](float distance,int size,int color){
  distance=std::fmod(distance+perimeter,perimeter);float px=x,py=top;
  if(distance<w)px+=distance;else if((distance-=w)<h){px+=w;py-=distance;}else if((distance-=h)<w){px+=w-distance;py-=h;}else{distance-=w;py-=h-distance;}
  // Keep the trail on the same clipped, stepped corner silhouette as the rim.
  px=std::max((float)x,std::min((float)(x+w-pixel),px));py=std::min((float)top,std::max((float)(top-h+pixel),py));
  const float dx=std::min(px-x,x+w-px),dy=std::min(top-py,py-(top-h));
  if(dx<cut&&dy<cut){const float inset=(cut-dx-dy)*.5f;if(inset>0){px+=px<x+w/2?inset:-inset;py+=py>top-h/2?-inset:inset;}}
  MemRect((int)std::round(px)-size/2,(int)std::round(py)+size/2,size,size,color);
 };
 for(int i=13;i>=0;--i){SetAlpha(oldAlpha*(28-i)/32);dot(head-i*3*pixel,2*pixel,i<4?0xFFEBA8:0xECAF3F);}
 SetAlpha(oldAlpha);dot(head,3*pixel,0xFFFFFF);
 solids.finish();
 grayScale=oldGray;SetColor(oldColor);SetAlpha(oldAlpha);
}
// One renderer owns frame, label, icon layout, input and grayscale in every scene.
void DrawUiRedDot(int x,int y,bool visible){
 if(!visible)return;
 const int a=m_lgrpAlpha,color=baseColor,gray=grayScale;
 grayScale=0;SetColor(COLOR_WHITE);
 const int r=std::max(5,(int)(6.f*DX/640.f));
 UiControls::rounded(x-r-1,y+r+1,2*r+2,2*r+2,0x24151C,r+1);
 UiControls::rounded(x-r,y+r,2*r,2*r,0xF0444D,r);
 MemRect(x-r/2,y+r/2,2,2,0xFFC4B9);
 grayScale=gray;SetColor(color);SetAlpha(a);
}
void DrawUiVideoArtwork(int x,int top,int size,int){
 UiSolidBatch solids;
 const int p=std::max(1,size/16),w=14*p,h=10*p,left=x+(size-w)/2,upper=top-(size-h)/2;
 const int light=baseColor?baseColor:0xF0F5F3,dark=baseColor?baseColor:0x162B38;
 UiControls::rounded(left,upper,w,h,light,p);
 for(int row=0;row<7;++row){const int half=3-std::abs(row-3);MemRect(left+5*p,upper-(2+row)*p,(half+1)*p,p,dark);}
 for(int side=0;side<2;++side)for(int row=0;row<3;++row)MemRect(left+(side?12:1)*p,upper-(2+row*3)*p,p,p,dark);
}
void DrawUiSettingsArtwork(int x,int top,int size,int){
 const int img=PORTRAIT_ICONS_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto source=sprite[img]->getTexture()->getContentSizeInPixels();
 const int ch=(int)source.height/3,w=324-77,h=282-36;
 const float z=std::min(size/(float)w,size/(float)h);
 const int dw=(int)(w*z),dh=(int)(h*z);
 DrawImageScale(w,h,77,2*ch+36,x+(size-dw)/2,top-(size-dh)/2,
  false,0,0,0,0,dw/(float)w,dh/(float)h,sprite[img],img);
}
int UiSignInProviderImage(bool apple){
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 return apple?LOGIN_APPLE_IOS_IMG:LOGIN_GOOGLE_IOS_IMG;
#else
 return apple?LOGIN_APPLE_WEB_IMG:LOGIN_GOOGLE_WEB_IMG;
#endif
}
void DrawUiActionButton(int x,int top,int w,int h,const UiAction::Button& requested){
 UiAction::Button button=requested;
 if(button.surface==UiAction::Raised)button.surface=UiControls::surface(button.command);
 if(button.surface==UiAction::SelectionTab&&button.selected)button.enabled=true;
 if(button.surface==UiAction::Raised||button.surface==UiAction::Secondary||button.surface==UiAction::PopupAction){
  const int n=button.command-TOUCH_FUNC_PROGRESSION;
  // One common policy: blue opens/views, yellow spends/starts, green grants or
  // confirms, red abandons/deletes. Actual disabled paint remains grayscale.
  if((n>=10&&n<=19)||n==0||n==16||n==18||n==130||n==131)button.fill=RaisedButton::Blue;
  else if(button.command==TOUCH_FUNC_SHOP_MONTHLY_CLAIM
   ||n==120||(n>=40&&n<80)||(n>=90&&n<94)||(n>=160&&n<191))button.fill=RaisedButton::Green;
  else if((button.command>=TOUCH_FUNC_SHOP_BUYBOX1&&button.command<=TOUCH_FUNC_SHOP_BUYBOX6)
   ||(button.command>=TOUCH_FUNC_SHOP_IAP&&button.command<TOUCH_FUNC_SHOP_IAP+TOTALIAPPRODUCT)
   ||(button.command>=TOUCH_FUNC_SHOP_GOLD&&button.command<=TOUCH_FUNC_SHOP_GOLD_END)
   ||(button.command>=TOUCH_FUNC_SHOP_ENERGY&&button.command<=TOUCH_FUNC_SHOP_ENERGY_END)
   ||button.command==TOUCH_FUNC_SHOP_IAP_CONFIRM||button.command==TOUCH_FUNC_CASTLE_NEW_CONFIRM||n==4||(n>=100&&n<=103))button.fill=RaisedButton::Yellow;
  else if(button.command==TOUCH_FUNC_EQUIPTAB_SELL||button.command==TOUCH_FUNC_BATTLE_ABANDON||button.command==TOUCH_FUNC_TITLE_RESET_SAVE)button.fill=RaisedButton::Red;
  else if(button.text&&RaisedButton::tone(button.fill)!=RaisedButton::RedTone
   &&(!strcmp(button.text,u8"확인")||!strcmp(button.text,u8"저장")||!strcmp(button.text,u8"적용")||!strcmp(button.text,"OK")||!strcmp(button.text,"Save")||!strcmp(button.text,"Apply")))button.fill=RaisedButton::Green;
  else if(RaisedButton::tone(button.fill)==RaisedButton::NeutralTone)button.fill=RaisedButton::Blue;
 }
 const auto& b=button;
 if(w<=0||h<=0)return;
 const int requestedX=x,requestedTop=top,requestedWidth=w,requestedHeight=h;
 const int oldAlpha=m_lgrpAlpha,oldColor=baseColor,oldGray=grayScale,oldFont=fontColor;
 const float s=DX/640.f;
 const bool raised=b.surface==UiAction::Raised||b.surface==UiAction::PopupAction||b.surface==UiAction::Secondary;
 const bool flat=b.surface==UiAction::SelectionTab;
 int providerPaintHeight=h;
 if(b.surface==UiAction::SignInProvider){
  h=SignInButtonMetrics::targetHeight(h,AdaptiveUi::state().dpPerLogical);
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
  providerPaintHeight=SignInButtonMetrics::paintHeight(h,AdaptiveUi::state().dpPerLogical,true);
  float aspect=188.f/44.f;
#else
  providerPaintHeight=h;
  float aspect=4.5f;
#endif
  if(b.primary.image>0){
   if(!sprite[b.primary.image])LoadImg(b.primary.image);
   if(sprite[b.primary.image]){const auto n=sprite[b.primary.image]->getTexture()->getContentSizeInPixels();aspect=n.width/n.height;}
  }
  const int faceWidth=(int)std::round(providerPaintHeight*aspect);x+=(w-faceWidth)/2;w=faceWidth;
 }
 if(b.surface==UiAction::LobbyNavigation)h=UiAction::Sizing::navigationHeight(h,b.selected);
 const std::string amount=b.amount>=0?UiAction::Sizing::amount(b.amount):b.text?b.text:"";
 const char* text=amount.c_str();
 UiAction::SizeRole role=b.sizeRole;
 if(role==UiAction::AutoSize&&b.content==UiAction::IconText&&!text[0]&&w<=UiAction::Sizing::MinWidth*s)role=UiAction::ToolSize;
 if(raised||flat){
  const bool currency=b.resource!=UiAction::NoResource;
  const int logicalH=UiAction::Sizing::height(role,(int)std::round(h/s));
  const int fontPixels=b.fontPixels>0?b.fontPixels:currency?UiAction::Sizing::PriceNumberFont:UiAction::Sizing::font(logicalH);
  const int iconPixels=currency?UiAction::Sizing::CurrencyIcon:UiAction::Sizing::actionIcon(logicalH);
  const int artwork=b.content==UiAction::Text?0:b.content==UiAction::SplitIcons?iconPixels+UiAction::Sizing::CurrencyIcon+2*UiAction::Sizing::Gap:iconPixels+UiAction::Sizing::Gap;
  const int preferred=2*UiAction::Sizing::Padding+artwork+(int)std::ceil(UiControls::width(text)*fontPixels/(FONT_HEIGHT+_2X));
  const auto r=b.inlineTitle&&role==UiAction::LobbyUtilitySize?
   UiAction::Sizing::Bounds{x,top,w,UiAction::Sizing::px(UiAction::Sizing::LobbyUtilityHeight,s)}:
   UiAction::Sizing::bounds(x,top,w,h,role,s,preferred,b.widthRole,currency);x=r.x;top=r.top;w=r.w;h=r.h;
  // A caller that reserved a full touch-sized tool must not be shrunk back
  // to the legacy 40px icon target by the shared role adapter.
  if(AdaptiveUi::enabled()&&role==UiAction::ToolSize){
   const int edge=(int)std::ceil(AdaptiveUi::minimumTouch());
   if(requestedWidth>=edge&&requestedHeight>=edge){x+=(w-edge)/2;top+=(edge-h)/2;w=h=edge;}
  }
 }else if(b.surface==UiAction::PopupClose){
  int edge=AdaptiveUi::centeredMenu()?std::max(UiAction::Sizing::px(UiAction::Sizing::CloseEdge,s),std::min(w,h)):UiAction::Sizing::px(UiAction::Sizing::CloseEdge,s);
  const int minimum=(int)std::ceil(48.f/std::max(.1f,AdaptiveUi::state().dpPerLogical));
  if(requestedWidth>=minimum&&requestedHeight>=minimum)edge=std::max(edge,minimum);
  x+=(w-edge)/2;top+=(edge-h)/2;w=h=edge;
 }
 const int pad=UiAction::Sizing::px(role==UiAction::ToolSize?UiAction::Sizing::Gap:UiAction::Sizing::Padding,s),gap=UiAction::Sizing::px(role==UiAction::BattleActionSize?12:UiAction::Sizing::Gap,s);
 const int vpad=std::max(1,std::min((int)(role==UiAction::HeaderToolSize?2*s:h<=32*s?4*s:6*s),h/6));
 const int baseSize=(raised||flat)?(role==UiAction::HeaderToolSize?52:role==UiAction::ToolSize?24:b.resource!=UiAction::NoResource?UiAction::Sizing::CurrencyIcon:UiAction::Sizing::actionIcon((int)std::round(h/s))):b.iconSize;
 const int size=std::max(1,std::min((int)(baseSize*s),h-2*vpad));
 const int second=std::min(size,UiAction::Sizing::px(UiAction::Sizing::CurrencyIcon,s));
 // Normalize legacy input rectangles too, including adapters with command=0.
 if(raised||flat||b.surface==UiAction::PopupClose){
  const auto screenRect=[&](int rx,int ry,int rw,int rh){
   int l=std::max(rx,clipX),t=std::min(ry,clipY),r=std::min(rx+rw,clipX2),b=std::max(ry-rh,clipY2);
   if(AdaptiveUi::enabled()&&!AdaptiveUi::inWorld()){
    const auto& ui=AdaptiveUi::state();
    l=(int)std::floor(ui.uiAnchorX+(l-ui.uiAnchorX)*ui.uiScale+ui.uiOffsetX);
    r=(int)std::ceil(ui.uiAnchorX+(r-ui.uiAnchorX)*ui.uiScale+ui.uiOffsetX);
    t=(int)std::ceil(ui.uiAnchorY+(t-ui.uiAnchorY)*ui.uiScale);
    b=(int)std::floor(ui.uiAnchorY+(b-ui.uiAnchorY)*ui.uiScale);
   }
   return UiAction::Sizing::Bounds{l,t,r-l,t-b};
  };
  const auto slot=screenRect(requestedX,requestedTop,requestedWidth,requestedHeight),face=screenRect(x,top,w,h);
  for(int i=0;i<touchIndex;++i)if(touchRect[i][0]==slot.x&&touchRect[i][1]==slot.top&&touchRect[i][2]==slot.w&&touchRect[i][3]==slot.h){
   touchRect[i][0]=face.x;touchRect[i][1]=face.top;touchRect[i][2]=face.w;touchRect[i][3]=face.h;
   if(!b.enabled)touchRect[i][4]=0;
  }
  UiAction::inputBounds().push_back({{requestedX,requestedTop,requestedWidth,requestedHeight},{x,top,w,h},b.enabled});
 }
 if(UiLayoutProbe::enabled()&&gRenderTarget==gScreenBuffer){
  float px=(float)x,py=(float)top;AdaptiveUi::point(px,py);
  const float z=AdaptiveUi::scale();
  const float vw=std::max(0,std::min(x+w,clipX2)-std::max(x,clipX));
  const float vh=std::max(0,std::min(top,clipY)-std::max(top-h,clipY2));
  UiLayoutProbe::items().push_back({px,py,w*z,h*z,vw*z,vh*z,button.command,(int)button.surface,button.enabled,button.text?button.text:""});
 }
 const bool pressed=b.enabled&&(b.pressed||UiButtonPressed(x,top,w,h));
 const int down=pressed&&raised?RaisedButton::press(h,RetroUi::Pixel(DX)):0;
 if(b.surface==UiAction::SignInProvider){
  // Official complete artwork owns typography, mark, colors and corner radii.
  // Never recolor, outline, stretch or replace a provider's identity.
  const int paintTop=top-(h-providerPaintHeight)/2,paintHeight=providerPaintHeight;
  SetColor(0);grayScale=0;
  if(b.primary.image>0&&sprite[b.primary.image]){
   sprite[b.primary.image]->getTexture()->setAntiAliasTexParameters();
   const auto n=sprite[b.primary.image]->getTexture()->getContentSizeInPixels();
   DrawImage((int)n.width,(int)n.height,0,0,x,paintTop,false,0,0,0,0,paintHeight/n.height,sprite[b.primary.image],b.primary.image);
  }else{
   UiControls::rounded(x,paintTop,w,paintHeight,0x78828E,std::max(2,paintHeight/10));
   UiControls::rounded(x+1,paintTop-1,w-2,paintHeight-2,pressed?0x303740:0x414953,std::max(1,paintHeight/10-1));
   SetFontColor(COLOR_WHITE);
   GameLocalization::RawScope english;
   // Provider art grows with its dp-sized face; the native guest caption must too.
   // Size/center actual glyph ink, without a fixed logical-font or height-fit penalty.
   const auto ink=UiControls::ink(text);
   const float captionZoom=std::min(paintHeight*.42f/std::max(1.f,ink.height),
       std::max(1.f,w-32*s)/std::max(1.f,UiControls::width(text)));
   const int captionX=(int)std::round(x+w*.5f-ink.centerOffsetX*captionZoom);
   const int captionTop=(int)std::round(paintTop-paintHeight*.5f+ink.topToCenter*captionZoom);
   FittedTextStrSolid(text,captionX,captionTop,(int)std::max(1.f,w-32*s),
       paintHeight,captionZoom,CENTER);
  }
  if(b.command&&b.enabled)SetRectPoint(x,top,w,h,b.command);
#ifdef GAMEDEBUG
  if(const char* directory=getenv("CS_TITLE_BRAND_REVIEW_PATH")){
   FILE* audit=fopen((std::string(directory)+"buttons.tsv").c_str(),"a");
   if(audit){fprintf(audit,"%d\t%d\t%d\t%d\t%d\t%d\t%d\t%.5f\t%d\t%s\t%s\n",option.language,b.command,x,top,w,h,b.primary.image,AdaptiveUi::state().dpPerLogical,b.enabled?1:0,b.text?b.text:"",b.primary.image?GetResourceName(RES_IMG,b.primary.image).c_str():"guest");fclose(audit);}
  }
#endif
  grayScale=oldGray;SetColor(oldColor);SetAlpha(oldAlpha);SetFontColor(oldFont);return;
 }
 if(b.surface==UiAction::AuthenticationLink){
  GameLocalization::RawScope english;
  SetColor(0);SetFontColor(COLOR_WHITE);
  FittedTextStrSolid(text,x+w/2,top-h/2+8,w-16,16,.5f*s,CENTER);
  const int line=std::min(w-16,(int)(UiControls::width(text)*.5f*s));
  MemRect(x+(w-line)/2,top-h/2-10,line,1,COLOR_WHITE);
  if(b.command&&b.enabled)SetRectPoint(x,top,w,h,b.command);
  grayScale=oldGray;SetColor(oldColor);SetAlpha(oldAlpha);SetFontColor(oldFont);return;
 }
 const bool paintEnabled=b.enabled&&!b.locked;
 SetColor(0);grayScale=paintEnabled?0:32;
 if(raised)UiControls::raised(x,top,w,h,b.fill,paintEnabled,pressed,b.selected);
 else if(flat){
  const bool selected=b.selected;
  UiControls::raised(x,top,w,h,selected?RaisedButton::Yellow:RaisedButton::Blue,b.enabled,pressed,selected);
 }
 else if(b.surface==UiAction::PopupClose){
  UiControls::raised(x,top,w,h,RaisedButton::Blue,b.enabled,pressed,false);
  UiAction::Icon arrow;arrow.paint=DrawMenuBackArrow;
  const int inset=std::max(1,(int)(2*s)),edge=std::min(w,h)-2*inset;
  DrawUiOutlinedIcon(arrow,x+(w-edge)/2,top-(h-edge)/2-(pressed?RaisedButton::press(h,RetroUi::Pixel(DX)):0),edge,b.enabled);
 }
 else if(b.surface==UiAction::LobbyNavigation){
  const int source=b.selected?5:0,edge=std::min(std::min(w,h)/3,std::max(1,(int)(10*s)));
  MemRect(x+edge,top-edge,w-edge*2,h-edge*2,b.enabled?(b.selected?0x442665:0x3A4775):0x454545);
  if(!sprite[BOTTOMMENU_IMG])LoadImg(BOTTOMMENU_IMG);
  if(sprite[BOTTOMMENU_IMG])for(int row=0;row<3;++row)for(int col=0;col<3;++col){
   if(row==1&&col==1)continue;
   const int sx=source*128+(col==0?0:col==1?16:112),sy=row==0?0:row==1?16:112;
   const int tx=x+(col==0?0:col==1?edge:w-edge),ty=top-(row==0?0:row==1?edge:h-edge);
   DrawImageScale(col==1?96:16,row==1?96:16,sx,sy,tx,ty,false,false,false,false,false,
    (col==1?w-2*edge:edge)/(float)(col==1?96:16),(row==1?h-2*edge:edge)/(float)(row==1?96:16),sprite[BOTTOMMENU_IMG],BOTTOMMENU_IMG);
  }
 }
 if(b.command&&b.enabled)SetRectPoint(x,top,w,h,b.command);
 const int fontSize=b.fontPixels>0?b.fontPixels:b.resource!=UiAction::NoResource?(h<=UiAction::Sizing::MinHeight*s?UiAction::Sizing::StandardFont:UiAction::Sizing::PriceNumberFont):UiAction::Sizing::font((int)std::round(h/s));
 float zoom=(raised||flat)?fontSize/(float)(FONT_HEIGHT+_2X)*s:std::max(.25f*s,b.textZoom*s);
 const int room=std::max(1,w-2*pad-(b.content==UiAction::Text?0:b.content==UiAction::SplitIcons?size+second+2*gap:size+gap));
 float measured=UiControls::width(text)*zoom;
 if(measured>room)zoom=std::max(UiAction::Sizing::CompactFont/(float)(FONT_HEIGHT+_2X)*s,zoom*room/measured);
 zoom=std::min(zoom,(h-2*vpad)/std::max(1.f,UiControls::font().height));
 // DrawUiTextBox normally enforces body-text minimum. Button captions fit their exact hit bounds.
 const int faceColor=RaisedButton::palette(flat?(b.selected?RaisedButton::Yellow:RaisedButton::Blue):b.fill,paintEnabled).face;
 const int textInk=!paintEnabled?UiButtonColorPolicy::DisabledText:(raised||flat)?PixelTextStyle::On(faceColor):PixelTextStyle::Light;
#ifdef GAMEDEBUG
 if(const char* directory=getenv("CS_BUTTON_COLOR_REVIEW_PATH")){
  FILE* audit=fopen((std::string(directory)+"button-colors.tsv").c_str(),"a");
  if(audit){fprintf(audit,"%d\t%d\t%d\t%d\t%d\t%s\n",b.command,(int)b.surface,faceColor,textInk,paintEnabled?1:0,text);fclose(audit);}
 }
#endif
 const auto paintText=[&](const char* value,int px,int py,int pw,int ph,float z){PixelTextStyle::CaptionInkScope ink(textInk);UiControls::outlinedText(value,px,py,pw,ph,z,textInk);};
 const auto icon=[&](const UiAction::Icon& art,int ix,int iy,int n){
  if(&art==&b.primary)UiAction::primaryIconBounds()={ix,iy,n,n};
  DrawUiOutlinedIcon(art,ix,iy,n,paintEnabled);
  if(&art==&b.primary){if(b.surface==UiAction::Shortcut&&b.compactCaption){const int inset=n*7/64;DrawUiClaimableFrame(ix+n/8,iy-inset,n*3/4,std::max(1,n-(int)(b.captionLift*s)-inset),b.claimable&&b.enabled);}else DrawUiClaimableFrame(ix,iy,n,n,b.claimable&&b.enabled);}
 };
 if(b.surface==UiAction::Shortcut){
  const int n=std::min((int)(b.iconSize*s),std::min(w,h)),caption=std::max(0,h-n-(int)(6*s));
  icon(b.primary,x+(w-n)/2,top-down,n);
  if(text[0]&&b.compactCaption){
   const auto captions=UiControls::lines(text,w,b.textZoom*s);float upper=top-n+(b.captionLift-2)*s-down;
   for(const auto& line:captions){const auto ink=UiControls::ink(line);const float z=b.textZoom*s,height=ink.height*z;
    PixelTextStyle::CaptionInkScope captionInk(textInk);
    SetFontColor(textInk);FittedTextStrSolid(line.c_str(),x+w/2-(int)(ink.centerOffsetX*z),(int)std::round(upper+(ink.topToCenter-ink.height*.5f)*z),w,(int)std::ceil(UiControls::font().height*z),z,CENTER,false);
    upper-=height+2*s;
   }
  }else if(text[0])paintText(text,x,top-n-(int)(6*s)-down,w,caption,b.textZoom*s);
 }else if(b.surface==UiAction::LobbyNavigation){
  const float pop=std::min(1.f,h/((b.selected?90.f:74.f)*s));
  const int n=std::max(1,std::min((int)((b.selected?80.f:76.f)*s*pop),std::min(w-(int)(12*s*pop),h-(int)(12*s*pop))));
  icon(b.primary,x+(w-n)/2,top-(h-n)/2-(int)(4*s*pop)-down,n);
  if(b.selected){
   MemRect(x+w/2-(int)(10*s*pop),top+(int)(2*s*pop),std::max(1,(int)(20*s*pop)),std::max(1,(int)(3*s*pop)),0xFFF0AD);}
 }else if(b.inlineTitle&&b.title&&b.title[0]){
  const int tw=(int)std::ceil(UiControls::width(text)*zoom);
  const int costLeft=x+w-pad-tw;
  const int titleLeft=x+pad+size+gap;
  const int titleRight=costLeft-gap-(b.content==UiAction::SplitIcons?second+gap:0);
  float labelZoom=(role==UiAction::LobbyStartSize?UiAction::Sizing::PrimaryFont:UiAction::Sizing::StandardFont)/(float)(FONT_HEIGHT+_2X)*s;
  const float labelWidth=std::max(1.f,UiControls::width(b.title));
  const float minimum=UiAction::Sizing::CompactFont/(float)(FONT_HEIGHT+_2X)*s;
  if(titleRight-titleLeft>=labelWidth*minimum){
   labelZoom=std::min(labelZoom,(titleRight-titleLeft)/labelWidth);
   icon(b.primary,x+pad,top-(h-size)/2-down,size);
   paintText(b.title,titleLeft,top-down,titleRight-titleLeft,h,labelZoom);
   if(b.content==UiAction::SplitIcons)icon(b.secondary,costLeft-gap-second,top-(h-second)/2-down,second);
   if(text[0])paintText(text,costLeft,top-down,tw,h,zoom);
  }else{
   // Keep full grouped amounts inside the same hit face, even at the income cap.
   const int titleHeight=UiAction::Sizing::px(24,s),rowHeight=std::max(1,h-titleHeight-2*vpad);
   const int n=std::min(size,rowHeight),n2=std::min(second,rowHeight);
   const float amountZoom=std::min(zoom,rowHeight/std::max(1.f,UiControls::font().height));
   const int amountWidth=(int)std::ceil(UiControls::width(text)*amountZoom);
   const int group=n+gap+amountWidth+(b.content==UiAction::SplitIcons?n2+gap:0);
   const int left=x+(w-group)/2,rowTop=top-vpad-titleHeight-down;
   paintText(b.title,x+pad,top-vpad-down,w-2*pad,titleHeight,labelZoom);
   icon(b.primary,left,rowTop,n);
   if(b.content==UiAction::SplitIcons)icon(b.secondary,left+n+gap,rowTop,n2);
   paintText(text,left+group-amountWidth,rowTop,amountWidth,rowHeight,amountZoom);
  }
 }else{
  const int tw=(int)std::ceil(UiControls::width(text)*zoom);
  auto pos=UiAction::place(b.content,w,size,tw,pad,gap);
  // Selection lists reserve one fixed icon column and a left-aligned label.
  if(b.surface==UiAction::SelectionTab&&b.content==UiAction::IconText){
   pos.primary=pad;pos.text=pad+size+gap;pos.width=std::min(tw,std::max(1,w-pad-pos.text));
  }
  if(b.content==UiAction::IconText&&!text[0])pos.primary=(w-size)/2;
  // Action artwork can accompany a collected amount too (castle chest).
  // Keep its quantity right-aligned without shrinking it to a currency glyph.
  if((b.resource!=UiAction::NoResource||b.amount>=0)&&b.content==UiAction::IconText){pos.primary=pad;pos.text=w-pad-tw;pos.width=tw;}
  if(b.content==UiAction::SplitIcons){pos.secondary=w-pad-tw-gap-second;}
  if(b.content!=UiAction::Text)icon(b.primary,x+pos.primary,top-(h-size)/2-down,size);
  if(b.content==UiAction::SplitIcons)icon(b.secondary,x+pos.secondary,top-(h-second)/2-down,second);
  if(text[0])paintText(text,x+pos.text,top-down,pos.width,h,zoom);
 }
 if(b.title&&b.title[0]&&!b.inlineTitle){
  float z=raised?UiAction::Sizing::StandardFont/(float)(FONT_HEIGHT+_2X)*s:b.titleZoom*s;
  const int titleMax=b.titleAlign==UiAction::TitleRight?std::min(w,(int)(112*s)):w;
  const float width=UiControls::width(b.title)*z;if(width>titleMax)z*=titleMax/width;
  const int tw=std::min(w,(int)std::ceil(UiControls::width(b.title)*z));
  const int tx=b.titleAlign==UiAction::TitleRight?x+w-tw:b.titleAlign==UiAction::TitleLeft?x:x+(w-tw)/2;
  UiControls::outlinedText(b.title,tx,top+UiAction::Sizing::px(UiAction::Sizing::TitleHeight+UiAction::Sizing::TitleGap,s),tw,UiAction::Sizing::px(UiAction::Sizing::TitleHeight,s),z,PixelTextStyle::Light);
 }
 if(b.enabled&&b.surface!=UiAction::PopupClose)
  DrawUiRedDot(x+w-std::max(8,(int)(10*s)),top-std::max(8,(int)(10*s)),b.claimable||UiHasAttention(b.command));
 grayScale=oldGray;SetColor(oldColor);SetAlpha(oldAlpha);SetFontColor(oldFont);
}
void DrawUiButton(int x,int top,int w,int h,const char* text,int func,bool on,bool enabled,const UiButtonStyle& style){
 UiAction::Button b;b.text=text;b.command=func;b.selected=on;b.enabled=enabled;b.fill=style.fill;b.textZoom=style.zoom;b.textColor=style.text==0xFFF0CD?0xFFFFFF:style.text;
 const std::string label=text?text:"";
 if(label=="X"){b.surface=UiAction::PopupClose;b.text="";}
 else if(label=="<"||label==">"||label==u8"\u2039"||label=="+"||label=="-"||label=="II"||label=="?"||func==TOUCH_FUNC_WAREHOUSE_UP||func==TOUCH_FUNC_WAREHOUSE_DOWN)b.sizeRole=UiAction::ToolSize;
 DrawUiActionButton(x,top,w,h,b);
}
void DrawUiTabButton(int x,int top,int w,int h,const char* text,int command,bool selected,bool enabled){
 UiAction::Button b;b.surface=UiAction::SelectionTab;b.text=text;b.command=command;b.selected=selected;b.enabled=enabled;
 DrawUiActionButton(x,top,w,h,b);
}
void DrawUiButtonIcon(int x,int top,int w,int h,int image,const char* text,int func,bool on,bool enabled,const UiButtonStyle& style){
 UiAction::Button b;b.content=UiAction::IconText;b.primary.image=image;b.primary.legacyPaint=style.icon;
 b.text=text;b.command=func;b.selected=on;b.enabled=enabled;b.fill=style.fill;b.textZoom=style.zoom;b.iconSize=style.iconSize;b.textColor=style.text==0xFFF0CD?0xFFFFFF:style.text;
 long long amount=0;
 if(UiAction::Sizing::parseAmount(text,amount)){
  b.resource=image==ICON_GOLD?UiAction::GoldResource:image==ITEM_PREMIUM_DIAMOND_ICON?UiAction::GemResource:image==ICON_HEART?UiAction::EnergyResource:UiAction::NoResource;
  if(b.resource!=UiAction::NoResource)b.amount=amount;
 }
 if(style.stacked){b.title=text;b.text="";}
 DrawUiActionButton(x,top,w,h,b);
}
void DrawUiButton(int x,int top,int w,int h,const char* text,int func,bool on,bool enabled){
 DrawUiButton(x,top,w,h,text,func,on,enabled,UiButtonStyle());
}
void DrawUiButtonIcon(int x,int top,int w,int h,int icon,const char* text,int func,bool on,bool enabled){
 DrawUiButtonIcon(x,top,w,h,icon,text,func,on,enabled,UiButtonStyle());
}
