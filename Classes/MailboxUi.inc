namespace Mailbox {
static const int Open=1900000800,Close=1900000801,Refresh=1900000802,Back=1900000803,Claim=1900000804,Retry=1900000805,Row=1900000820;
static int finger=-1,pressed=-1;static float startX=0,startY=0,lastY=0,scroll=0,maxScroll=0;static bool moved=false;
void envelope(int x,int top,int n,int){
 const int c=baseColor?baseColor:0xE5E8CE;const int p=std::max(1,n/12);
 MemRect(x+p,top-n/4,n-2*p,n/2,c);MemRect(x+2*p,top-n/4-p,n-4*p,p,0x6D7F88);
 for(int i=0;i<5;++i){MemRect(x+(i+1)*p,top-n/4-(i+1)*p,p,p,0x6D7F88);MemRect(x+n-(i+2)*p,top-n/4-(i+1)*p,p,p,0x6D7F88);}
}
void drawHeader(int x,int top,int size){UiAction::Button b;b.surface=UiAction::Secondary;b.sizeRole=UiAction::ToolSize;b.content=UiAction::IconText;b.command=Open;b.primary.paint=envelope;b.claimable=claimable();DrawUiActionButton(x,top,size,size,b);if(unread())DrawUiRedDot(x+size-4*DX/640.f,top-4*DX/640.f);}
void text(const std::string& value,int x,int top,int width,int height,float size=.68f){SetFontColor(COLOR_WHITE);FittedTextStrSolid(value.c_str(),x,top,width,height,size*DX/640.f,CENTER);}
std::string date(long long value){if(!value)return u8"종료 시간은 추후 안내";time_t stamp=(time_t)value;struct tm t=*localtime(&stamp);char b[40];std::snprintf(b,sizeof(b),"%04d.%02d.%02d %02d:%02d",t.tm_year+1900,t.tm_mon+1,t.tm_mday,t.tm_hour,t.tm_min);return b;}
std::vector<std::string> wrap(const std::string& value,int columns){
 std::vector<std::string> lines;std::string line;int cells=0;
 for(size_t i=0;i<value.size();){const unsigned char c=value[i];const int n=c<128?1:(c<224?2:(c<240?3:4));if(c=='\n'){lines.push_back(line);line.clear();cells=0;++i;continue;}if(cells+(n>1?2:1)>columns&&c!='.'&&c!=','&&c!='!'&&c!='?'){lines.push_back(line);line.clear();cells=0;}line.append(value,i,std::min((size_t)n,value.size()-i));cells+=n>1?2:1;i+=n;}
 if(!line.empty())lines.push_back(line);return lines;
}
void action(int command,const char* label,int x,int top,int width,int height,bool enabled=true,bool confirm=false){UiAction::Button b;b.content=UiAction::Text;b.text=label;b.command=command;b.enabled=enabled;b.surface=confirm?UiAction::Raised:UiAction::Secondary;b.fill=confirm?0x76BC2B:0x43505B;DrawUiActionButton(x,top,width,height,b);}
void draw(){
 if(!modal())return;
 gTutorialTouchFunc=TUTORIAL_TOUCH_FREE;
 const float s=DX/640.f;MemRect(0,DY,DX,DY,0x101820);ResetRectPoint();
 if(!maintenance()&&!reveal.empty()){
  std::vector<RewardPopup::Entry> entries;for(const auto& g:reveal){RewardPopup::Entry e;e.type=g.kind=="heart"?ITEM_HEART:g.kind=="hammer"?ITEM_HAMMER:ITEM_GOLD;e.count=g.amount;if(g.kind=="coin")e.currency=UiAction::GemResource;entries.push_back(e);}reveal.clear();RewardPopup::onClose=nullptr;RewardPopup::showCollection(u8"우편 보상",entries,u8"확인");
 }
 if(!maintenance()&&RewardPopup::open()){RewardPopup::draw();return;}
 if(!maintenance())MergeRouletteLobbyTopbarDraw();
 const auto r=RetroUi::Dialog(DX,DY);const int bottom=r.top-r.h;
 DrawUiPopupFrame(r.x,r.top,r.w,r.h);const int cx=DX/2,w=r.w-48*s;
 if(maintenance()){
  text(service.title.empty()?u8"서버 점검 중":service.title,cx,r.top-26*s,w,36*s,.95f);
  text(u8"보다 안정적인 서비스를 위해 점검하고 있습니다.",cx,r.top-90*s,w,30*s,.62f);
  const auto lines=wrap(service.message,46);const int bodyTop=r.top-148*s,bodyBottom=bottom+256*s;maxScroll=std::max(0,(int)(lines.size()*32*s)-(bodyTop-bodyBottom));scroll=std::max(0.f,std::min(scroll,maxScroll));int y=bodyTop+(int)scroll;for(const auto& line:lines){if(y<=bodyTop&&y-28*s>=bodyBottom)text(line,cx,y,w,28*s,.64f);y-=32*s;}
  text(u8"점검 시작  "+date(service.starts),cx,bottom+218*s,w,28*s,.64f);
  text(u8"종료 예정  "+date(service.ends),cx,bottom+178*s,w,28*s,.64f);
  text(u8"진행 상황은 보존됩니다. 종료 후 다시 연결합니다.",cx,bottom+128*s,w,28*s,.58f);
  action(Retry,u8"접속 상태 확인",r.x+32*s,bottom+84*s,r.w-64*s,48*s,!statusBusy(),true);return;
 }
 text(u8"우편함",cx,r.top-22*s,w,36*s,.95f);
 const auto close=RetroUi::Close(r,DX);UiAction::Button x;x.surface=UiAction::PopupClose;x.command=Close;x.enabled=!claimPending();DrawUiActionButton(close.x,close.top,close.w,close.h,x);
 if(selected<0||selected>=(int)letters.size()){
  selected=-1;text(u8"점검·이벤트 보상은 기한 안에 수령해 주세요.",cx,r.top-74*s,w,28*s,.60f);
  const int top=r.top-116*s,limit=bottom+154*s,rowH=84*s,visible=std::max(1,(top-limit)/rowH);
  maxScroll=std::max(0,(int)letters.size()*rowH-visible*rowH);scroll=std::max(0.f,std::min(scroll,maxScroll));
  if(letters.empty())text(loaded?u8"도착한 우편이 없습니다.":u8"우편을 불러오는 중입니다.",cx,(r.top+bottom)/2,w,40*s,.75f);
  for(int i=0;i<(int)letters.size();++i){const int y=top-i*rowH+(int)scroll;if(y>top||y-rowH<limit)continue;const auto& l=letters[i];
   DrawRenewalPanel(r.x+24*s,y,r.w-48*s,76*s,0x1A2A33,0x52636B);
   text(l.title,cx-44*s,y-12*s,r.w-160*s,26*s,.65f);
   text((l.claimed?u8"수령 완료 · ":l.read?u8"미수령 · ":u8"새 우편 · ")+date(l.expires),cx-44*s,y-44*s,r.w-160*s,22*s,.49f);
   action(Row+i,u8"열기",r.x+r.w-112*s,y-20*s,80*s,32*s,!working);
  }
  if(maxScroll>0){MemRect(r.x+r.w-16*s,top,3*s,top-limit,0x34434A);const float k=(top-limit)/(float)(letters.size()*rowH);MemRect(r.x+r.w-16*s,top-scroll*k,3*s,(top-limit)*k,0xAAB9BF);}
  action(Refresh,working?u8"불러오는 중":u8"새로고침",r.x+32*s,bottom+84*s,r.w-64*s,48*s,!working);
 }else{
  const auto& l=letters[selected];text(l.title,cx,r.top-76*s,w,28*s,.70f);
  text(l.sender+u8"  ·  기한 "+date(l.expires),cx,r.top-112*s,w,24*s,.52f);
  const int top=r.top-156*s,limit=bottom+264*s;const auto lines=wrap(l.body,46);const int lineH=28*s;
  maxScroll=std::max(0,(int)lines.size()*lineH-(top-limit));scroll=std::max(0.f,std::min(scroll,maxScroll));
  for(int i=0;i<(int)lines.size();++i){int y=top-i*lineH+(int)scroll;if(y<=top&&y-lineH>=limit)text(lines[i],cx,y,w,lineH,.62f);}
  const int tile=94*s,gap=12*s,total=l.rewards.size()*tile+std::max(0,(int)l.rewards.size()-1)*gap;int left=(DX-total)/2;
  for(const auto& g:l.rewards){const int type=g.kind=="heart"?ITEM_HEART:g.kind=="hammer"?ITEM_HAMMER:ITEM_GOLD;DrawRewardIconCard(type,0,0,g.amount,left,bottom+242*s,tile,110*s,false,g.kind=="coin"?UiAction::GemResource:UiAction::NoResource);left+=tile+gap;}
  action(Back,u8"목록",r.x+32*s,bottom+84*s,128*s,48*s,!working);
  const bool available=!l.claimed&&l.expires>now();action(Claim,l.claimed?u8"수령 완료":l.expires<=now()?u8"기한 만료":working?u8"처리 중":u8"보상 수령",r.x+176*s,bottom+84*s,r.w-208*s,48*s,available&&!working,true);
 }
 if(!notice.empty())text(notice,cx,bottom+124*s,w,30*s,.49f);
 if(service.enabled&&now()<service.starts)text(u8"점검 예정  "+date(service.starts),cx,bottom+12*s,w,24*s,.49f);
}
bool touch(int phase,int id,float x,float y){
 if(opened&&!maintenance()&&RewardPopup::open())return RewardPopup::touch(x,y,phase,id);
 const bool isModal=modal();int hit=-1;
 for(int i=0;i<touchIndex;++i){const int command=touchRect[i][4];if(command<Open||command>=Row+200)continue;if(!isModal&&command!=Open)continue;if(isModal&&command==Open)continue;
  if(x>=touchRect[i][0]&&x<=touchRect[i][0]+touchRect[i][2]&&y<=touchRect[i][1]&&y>=touchRect[i][1]-touchRect[i][3])hit=command;
 }
 if(!isModal&&(drawHandle!=MD_LOBBY||RailStoryActive()||CastleConstructionPresentationActive()||popUpCnt||RewardPopup::open()))return false;
 if(phase==0){if(finger>=0)return isModal;if(hit<0&&!isModal)return false;finger=id;pressed=hit;startX=x;startY=lastY=y;moved=false;return true;}
 if(id!=finger)return isModal;
 if(phase==1){moved|=std::abs(x-startX)>10*DX/640.f||std::abs(y-startY)>10*DX/640.f;if(moved&&isModal)scroll=std::max(0.f,std::min(maxScroll,scroll+y-lastY));lastY=y;return true;}
 if(phase==2||phase==3){const int command=pressed;const bool invoke=phase==2&&!moved&&hit==command;finger=pressed=-1;if(!invoke)return true;
  if(command==Retry){retryStatus();return true;}
  if(maintenance())return true;
  if(command==Open){scroll=0;open();}
  else if(command==Close&&!claimPending()){opened=false;selected=-1;PlayMusic(M_CLOSEWINDOW);}
  else if(!working){if(command==Refresh){refresh();PlayMusic(M_SELECT);}else if(command==Back){selected=-1;scroll=0;PlayMusic(M_CLOSEWINDOW);}else if(command==Claim)claim(selected);else if(command>=Row){read(command-Row);scroll=0;PlayMusic(M_SELECT);}}
  return true;
 }
 return isModal;
}
}
