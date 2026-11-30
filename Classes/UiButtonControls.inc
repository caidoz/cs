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
int captionColor(const UiButtonStyle& style,bool enabled){
 if(!enabled)return 0xD0D7DD;
 return style.text==0xFFF0CD?0xFFFFFF:style.text;
}
void caption(const char* text,int x,int top,int w,int h,const UiButtonStyle& style,bool enabled,float zoom){
 //단추 안 글자는 짙은 회색 테두리를 두른다. 밝은 단추 면 위에서도 읽힌다.
 const int edge=std::max(1,2*RetroUi::Pixel(DX));
 for(int dx=-1;dx<=1;dx+=2)for(int dy=-1;dy<=1;dy+=2)DrawUiTextBox(text,x+dx*edge,top+dy*edge,w,h,0x262B31,zoom);
 DrawUiTextBox(text,x,top,w,h,captionColor(style,enabled),zoom);
}
void frame(int x,int top,int w,int h,int func,bool on,bool enabled,const UiButtonStyle& style){
 const int alpha=m_lgrpAlpha,color=baseColor;
 SetAlpha(ALPHA_MAX);SetColor(0);
 if(style.frame)style.frame(x,top,w,h,enabled,style.fill);
 else raised(x,top,w,h,style.fill,enabled,UiButtonPressed(x,top,w,h),on);
 if(func&&enabled)SetRectPoint(x,top,w,h,func);
 SetAlpha(alpha);SetColor(color);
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
void DrawUiRaisedButton(int x,int top,int w,int h,int fill,bool enabled,bool pressed,bool selected){
 UiControls::raised(x,top,w,h,fill,enabled,pressed||UiButtonPressed(x,top,w,h),selected);
}
//---- 금테 단추 틀 ----
//
//합성 전투의 단추(mergeGoldFrame)와 같은 모양이다: 그림자 → 갈색 테 → 밝은 금 → 진한 금 → 안쪽 갈색 선 → 속(위가 밝고
//아래가 어두운 그라데이션) → 윗변 하이라이트. 모든 DrawUiButton 의 기본 틀이다. 다른 틀은 UiButtonStyle::frame 으로만 넘긴다.
void DrawUiGoldFrame(int x,int top,int w,int h,bool enabled,int fill){
 DrawUiRaisedButton(x,top,w,h,fill,enabled);
}
//---- 팝업 판 ----
//
//이어 하기 창과 같은 판: 바깥 그림자, 테두리(edge), 속(fill), 윗변 밝은 선, 아랫변 안쪽 어두운 선.
//아랫변의 어두운 선은 테두리 **안쪽**에 둔다 - 전에는 테두리 위에 그려져서 아래 경계선이 안 보였다.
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
void DrawUiButton(int x,int top,int w,int h,const char* text,int func,bool on,bool enabled,const UiButtonStyle& style){
 const float zoom=std::max(UiMinimumTextZoom(),style.zoom*DX/640.f);
 const int pad=std::max(8,(int)(12*DX/640.f));
 const auto lines=UiControls::lines(text,w-2*pad,zoom);
 const int needed=std::max((int)(48*DX/640.f),(int)(lines.size()*UiTextLineHeight(zoom))+pad);
 if(h<needed){top+=(needed-h)/2;h=needed;}
 UiControls::frame(x,top,w,h,func,on,enabled,style);
 const int down=enabled&&UiButtonPressed(x,top,w,h)?RaisedButton::press(h,RetroUi::Pixel(DX)):0;
 UiControls::caption(text,x+pad,top-down,w-2*pad,h,style,enabled,zoom);
}
void DrawUiButtonIcon(int x,int top,int w,int h,int icon,const char* text,int func,bool on,bool enabled,const UiButtonStyle& style){
 const float s=DX/640.f,zoom=std::max(UiMinimumTextZoom(),style.zoom*s);
 const int pad=std::max(8,(int)(12*s)),size=(int)(style.iconSize*s),gap=(text&&text[0])?(int)(10*s):0;
 const int textRoom=std::max(1,w-2*pad-(style.stacked?0:size+gap));
 const auto lines=UiControls::lines(text,textRoom,zoom);
 const int captionHeight=(int)(lines.size()*UiTextLineHeight(zoom));
 const int needed=std::max((int)(48*s),captionHeight+pad+(style.stacked?size+gap:0));
 if(h<needed){top+=(needed-h)/2;h=needed;}
 UiControls::frame(x,top,w,h,func,on,enabled,style);
 const int down=enabled&&UiButtonPressed(x,top,w,h)?RaisedButton::press(h,RetroUi::Pixel(DX)):0;
 top-=down;
 if(style.stacked){
  const int groupHeight=size+gap+captionHeight,iconTop=top-(h-groupHeight)/2;
  if(style.icon)style.icon(x+(w-size)/2,iconTop,size);
  else DrawIcon(icon,x+(w-size)/2,iconTop,size/(float)ITEMICONSIZE,0x07101B,false,false,1.f);
  if(!lines.empty())UiControls::caption(text,x+pad,iconTop-size-gap,w-2*pad,captionHeight,style,enabled,zoom);
  return;
 }
 float textWidth=0;for(const auto& line:lines)textWidth=std::max(textWidth,UiControls::width(line)*zoom);
 const int captionWidth=(int)std::ceil(textWidth);
 const int group=size+gap+captionWidth,left=x+(w-group)/2,iconTop=top-(h-size)/2;
 if(style.icon)style.icon(left,iconTop,size);
 else DrawIcon(icon,left,iconTop,size/(float)ITEMICONSIZE,0x07101B,false,false,1.f);
 if(!lines.empty())UiControls::caption(text,left+size+gap,top,captionWidth,h,style,enabled,zoom);
}
void DrawUiButton(int x,int top,int w,int h,const char* text,int func,bool on,bool enabled){
 DrawUiButton(x,top,w,h,text,func,on,enabled,UiButtonStyle());
}
void DrawUiButtonIcon(int x,int top,int w,int h,int icon,const char* text,int func,bool on,bool enabled){
 DrawUiButtonIcon(x,top,w,h,icon,text,func,on,enabled,UiButtonStyle());
}
