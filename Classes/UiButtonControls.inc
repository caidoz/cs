// Included by Func_Graphics.cpp. All button captions pass through these two APIs.
namespace UiControls {
int pointer=-1;float pointerX=0,pointerY=0,originX=0,originY=0;

float width(const std::string& text){
 static std::unordered_map<std::string,float> cache;
 const auto found=cache.find(text);if(found!=cache.end())return found->second;
 static cocos2d::Label* measure=nullptr;
 if(!measure){measure=cocos2d::Label::createWithTTF("", "fonts/neodgm.ttf",FONT_HEIGHT+_2X);measure->retain();}
 measure->setString(text);const float result=measure->getContentSize().width;
 if(cache.size()>2048)cache.clear();cache[text]=result;return result;
}
struct Metrics {float height=0,topToInkCenter=0;};
Metrics font(){
 static Metrics value;
 if(!value.height){
  auto* sample=cocos2d::Label::createWithTTF(u8"Ag가", "fonts/neodgm.ttf",FONT_HEIGHT+_2X);
  value.height=sample->getContentSize().height;
  float lo=value.height,hi=0;
  for(int i=0;i<3;++i)if(auto* glyph=sample->getLetter(i)){
   const auto b=glyph->getBoundingBox();lo=std::min(lo,b.getMinY());hi=std::max(hi,b.getMaxY());
  }
  value.topToInkCenter=value.height-(lo+hi)*.5f;
 }
 return value;
}
std::vector<std::string> lines(const char* text,int width,float zoom){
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
 if(w<=0||h<=0)return;
 corner=std::min(corner,std::min(w,h)/2);
 MemRect(x,top-corner,w,h-2*corner,color);
 for(int i=0;i<corner;++i){const int trim=corner-i;MemRect(x+trim,top-i,w-2*trim,1,color);MemRect(x+trim,top-h+i+1,w-2*trim,1,color);}
}
void rounded(int x,int top,int w,int h,int color,int radius){
 if(w<=0||h<=0)return;const int r=std::max(0,std::min(radius,std::min(w,h)/2));
 if(!r){MemRect(x,top,w,h,color);return;}
 MemRect(x,top-r,w,h-2*r,color);
 for(int row=0;row<r;++row){const float d=r-row-.5f;const int trim=std::max(0,(int)(r-std::sqrt(std::max(0.f,r*r-d*d))));
  MemRect(x+trim,top-row,w-2*trim,1,color);MemRect(x+trim,top-h+row+1,w-2*trim,1,color);}
}
void raised(int x,int top,int w,int h,int fill,bool enabled,bool pressed,bool selected){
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
 const auto inside=[&](float px,float py){return px>=x&&px<=x+w&&py<=top&&py>=top-h;};
 return UiControls::pointer>=0&&inside(UiControls::originX,UiControls::originY)&&inside(UiControls::pointerX,UiControls::pointerY);
}
// Popup panels remain independent from action-button surfaces.
void DrawUiPanel(int x,int top,int w,int h,int fill,int edge){
 (void)fill;(void)edge;DrawUiPopupFrame(x,top,w,h);
}
//---- 단순 팝업(확인 / 예·아니오) ----
//
//게임의 모든 단순 팝업은 이 한 모양이다(2026-11-23 통일): 어두운 청록 판 + 금 테두리, 제목·본문·주의 세 줄, 아래에
//금테 단추 1~3개. 자리는 UiDialogRect / UiDialogButtonRect 가 정하므로 터치를 따로 받는 쪽도 같은 네모를 쓴다.
//funcs 가 null 이거나 0 이면 터치 영역을 잡지 않는다(부르는 쪽이 UiDialogButtonRect 로 직접 받는다).
void UiDialogRect(int* x,int* top,int* w,int* h){
 const auto r=RetroUi::Dialog(DX,DY);if(x)*x=r.x;if(top)*top=r.top;if(w)*w=r.w;if(h)*h=r.h;
}
void UiDialogButtonRect(int index,int count,int* x,int* top,int* w,int* h){
 const float s=DX/640.f;count=std::max(1,count);index=std::max(0,std::min(count-1,index));
 int dx,dtop,dw,dh;UiDialogRect(&dx,&dtop,&dw,&dh);
 const int pad=(int)(20*s),gap=(int)(20*s),bw=(dw-2*pad-gap*(count-1))/count;
 if(x)*x=dx+pad+index*(bw+gap);if(top)*top=dtop-dh+(int)(90*s);if(w)*w=bw;if(h)*h=(int)(64*s);
}
void DrawUiDialog(const char* title,const char* message,const char* note,int buttonCount,const char* const* labels,const int* funcs,const int* fills,const bool* enabled){
 const float s=DX/640.f;
 const int alpha=m_lgrpAlpha;
 SetAlpha(23);MemRect(0,DY,DX,DY,0);SetAlpha(ALPHA_MAX);
 int x,top,w,h;UiDialogRect(&x,&top,&w,&h);
 DrawUiPanel(x,top,w,h,0x163C46,0xE4C374);
 const int tx=(int)(x+20*s),tw=(int)(w-40*s);
 if(title&&title[0]){
  DrawUiTextBox(title,tx,(int)(top-16*s),tw,(int)(48*s),0xFFF0CD);
  if(message&&message[0])DrawUiTextBox(message,tx,(int)(top-84*s),tw,(int)(64*s),0xFFFFFF);
  if(note&&note[0])DrawUiTextBox(note,tx,(int)(top-158*s),tw,(int)(96*s),0xD6DBD6);
 }else{
  if(message&&message[0])DrawUiTextBox(message,tx,(int)(top-24*s),tw,(int)(64*s),0xFFF0CD);
  if(note&&note[0])DrawUiTextBox(note,tx,(int)(top-112*s),tw,(int)(112*s),0xFFFFFF);
 }
 for(int i=0;i<buttonCount;++i){
  int bx,btop,bw,bh;UiDialogButtonRect(i,buttonCount,&bx,&btop,&bw,&bh);
  UiButtonStyle style;style.fill=fills?fills[i]:0x17444A;
  DrawUiButton(bx,btop,bw,bh,labels&&labels[i]?labels[i]:"",funcs?funcs[i]:0,false,enabled?enabled[i]:true,style);
 }
 SetAlpha(alpha);
}
float UiMinimumTextZoom(){return DX/640.f;}
float UiTextLineHeight(float zoom){return (FONT_HEIGHT+6*_2X)*std::max(zoom,UiMinimumTextZoom());}
int UiWrappedTextHeight(const char* text,int width,float zoom){
 zoom=std::max(zoom,UiMinimumTextZoom());
 return (int)std::ceil(UiControls::lines(text,width,zoom).size()*UiTextLineHeight(zoom));
}
void DrawUiTextBox(const char* text,int x,int top,int w,int h,int color,float zoom){
 zoom=std::max(zoom,UiMinimumTextZoom());
 const auto lines=UiControls::lines(text,w,zoom);if(lines.empty())return;
 const float pitch=UiTextLineHeight(zoom),center=top-h*.5f;
 const float first=center+(lines.size()-1)*pitch*.5f+UiControls::font().topToInkCenter*zoom;
 const int previous=fontColor;SetFontColor(color);
 for(size_t i=0;i<lines.size();++i)CenterTextStrSolid(lines[i].c_str(),x+w/2,(int)std::round(first-i*pitch),zoom);
 SetFontColor(previous);
}
// One renderer owns frame, label, icon layout, input and grayscale in every scene.
void DrawUiActionButton(int x,int top,int w,int h,const UiAction::Button& b){
 if(w<=0||h<=0)return;
 const int oldAlpha=m_lgrpAlpha,oldColor=baseColor,oldGray=grayScale,oldFont=fontColor;
 const float s=DX/640.f;
 const int pad=std::max(2,std::min((int)(12*s),w/12)),gap=std::max(2,(int)(8*s));
 const int vpad=std::max(1,std::min((int)(6*s),h/6));
 const int size=std::max(1,std::min((int)(b.iconSize*s),std::min(h-2*vpad,(w-3*pad)/ (b.content==UiAction::SplitIcons?3:2))));
 const bool pressed=b.enabled&&(b.pressed||UiButtonPressed(x,top,w,h));
 const int down=pressed?RaisedButton::press(h,RetroUi::Pixel(DX)):0;
 SetColor(0);grayScale=b.enabled?0:32;
 if(b.surface==UiAction::Raised)UiControls::raised(x,top,w,h,b.fill,b.enabled,pressed,b.selected);
 else if(b.surface==UiAction::PopupClose){
  const int cell=std::max(1,std::min(w,h)/12),extent=9*cell,left=x+(w-extent)/2,upper=top-(h-extent)/2;
  for(int row=0;row<9;++row)for(int col=0;col<9;++col)
   if(std::abs(row-col)<=1||std::abs(row+col-8)<=1)MemRect(left+col*cell,upper-row*cell,cell,cell,b.enabled?0xE85454:0x888888);
 }
 else if(b.surface==UiAction::LobbyNavigation){
  const int source=b.navigationIndex==2?5:0,edge=std::min(std::min(w,h)/3,std::max(1,(int)(10*s)));
  MemRect(x+edge,top-edge,w-edge*2,h-edge*2,b.enabled?(b.navigationIndex==2?0x442665:0x3A4775):0x454545);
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
 const char* text=b.text?b.text:"";
 float zoom=std::max(.25f*s,b.textZoom*s);
 const int room=std::max(1,w-2*pad-(b.content==UiAction::Text?0:b.content==UiAction::SplitIcons?2*size+2*gap:size+gap));
 float measured=UiControls::width(text)*zoom;
 if(measured>room)zoom*=room/measured;
 zoom=std::min(zoom,(h-2*vpad)/std::max(1.f,UiControls::font().height));
 // DrawUiTextBox normally enforces body-text minimum. Button captions fit their exact hit bounds.
 const auto paintText=[&](const char* value,int px,int py,int pw,int ph,float z){
  const int edge=std::max(1,RetroUi::Pixel(DX));
  auto lines=UiControls::lines(value,std::max(1,pw),z);if(lines.empty())return;
  z=std::min(z,ph/(std::max(1.f,(float)lines.size())*UiControls::font().height));
  const float pitch=UiControls::font().height*z;
  const float cy=py-ph*.5f+UiControls::font().topToInkCenter*z+(lines.size()-1)*pitch*.5f;
  for(size_t i=0;i<lines.size();++i){
   const int fitHeight=std::max(1,(int)(UiControls::font().height*z));
   SetFontColor(0x262626);FittedTextStrSolid(lines[i].c_str(),px+pw/2+edge,(int)(cy-i*pitch-edge),pw,fitHeight,z,CENTER,false);
   SetFontColor(b.enabled?b.textColor:0xD0D0D0);FittedTextStrSolid(lines[i].c_str(),px+pw/2,(int)(cy-i*pitch),pw,fitHeight,z,CENTER,false);
  }
 };
 const auto icon=[&](const UiAction::Icon& art,int ix,int iy,int n){
  grayScale=b.enabled?0:32;SetColor(0);
  if(art.paint)art.paint(ix,iy,n,art.tag);
  else if(art.legacyPaint)art.legacyPaint(ix,iy,n);
  else if(art.image>0)DrawIcon(art.image,ix,iy,n/(float)ITEMICONSIZE,0,false,false,1.f);
  grayScale=b.enabled?0:32;
 };
 if(b.surface==UiAction::Shortcut){
  const int n=std::min((int)(b.iconSize*s),std::min(w,h)),caption=std::max(0,h-n-(int)(6*s));
  icon(b.primary,x+(w-n)/2,top-down,n);
  if(text[0])paintText(text,x,top-n-(int)(6*s)-down,w,caption,b.textZoom*s);
 }else if(b.surface==UiAction::LobbyNavigation){
  const int caption=b.selected?(int)(24*s):0,n=std::max(1,std::min(w-2*pad,h-caption-2));
  icon(b.primary,x+(w-n)/2,top-std::max(1,(h-caption-n)/2)-down,n);
  if(b.selected){paintText(text,x,top-h+caption,w,caption,.6f*s);
   MemRect(x+w/2-(int)(10*s),top+(int)(2*s),std::max(1,(int)(20*s)),std::max(1,(int)(3*s)),0xFFF0AD);}
 }else{
  const int tw=(int)std::ceil(UiControls::width(text)*zoom);
  const auto pos=UiAction::place(b.content,w,size,tw,pad,gap);
  if(b.content!=UiAction::Text)icon(b.primary,x+pos.primary,top-(h-size)/2-down,size);
  if(b.content==UiAction::SplitIcons)icon(b.secondary,x+pos.secondary,top-(h-size)/2-down,size);
  if(text[0])paintText(text,x+pos.text,top-down,pos.width,h,zoom);
 }
 if(b.title&&b.title[0]){
  float z=b.titleZoom*s;const float width=UiControls::width(b.title)*z;
  if(width>w)z*=w/width;
  const int tw=std::min(w,(int)std::ceil(UiControls::width(b.title)*z));
  const int tx=b.titleAlign==UiAction::TitleRight?x+w-tw:b.titleAlign==UiAction::TitleLeft?x:x+(w-tw)/2;
  paintText(b.title,tx,top+(int)(30*s),tw,(int)(26*s),z);
 }
 grayScale=oldGray;SetColor(oldColor);SetAlpha(oldAlpha);SetFontColor(oldFont);
}
void DrawUiButton(int x,int top,int w,int h,const char* text,int func,bool on,bool enabled,const UiButtonStyle& style){
 UiAction::Button b;b.text=text;b.command=func;b.selected=on;b.enabled=enabled;b.fill=style.fill;b.textZoom=style.zoom;b.textColor=style.text==0xFFF0CD?0xFFFFFF:style.text;
 DrawUiActionButton(x,top,w,h,b);
}
void DrawUiButtonIcon(int x,int top,int w,int h,int image,const char* text,int func,bool on,bool enabled,const UiButtonStyle& style){
 UiAction::Button b;b.content=UiAction::IconText;b.primary.image=image;b.primary.legacyPaint=style.icon;
 b.text=text;b.command=func;b.selected=on;b.enabled=enabled;b.fill=style.fill;b.textZoom=style.zoom;b.iconSize=style.iconSize;b.textColor=style.text==0xFFF0CD?0xFFFFFF:style.text;
 if(style.stacked){b.title=text;b.text="";}
 DrawUiActionButton(x,top,w,h,b);
}
void DrawUiButton(int x,int top,int w,int h,const char* text,int func,bool on,bool enabled){
 DrawUiButton(x,top,w,h,text,func,on,enabled,UiButtonStyle());
}
void DrawUiButtonIcon(int x,int top,int w,int h,int icon,const char* text,int func,bool on,bool enabled){
 DrawUiButtonIcon(x,top,w,h,icon,text,func,on,enabled,UiButtonStyle());
}
