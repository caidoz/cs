// Shared title/in-game maintenance view; state remains server-owned in Mailbox.
std::string maintenanceDate(long long value){
 if(!value)return u8"추후 안내";
 time_t stamp=(time_t)(value+9*3600);struct tm t=*gmtime(&stamp);char b[48];
 std::snprintf(b,sizeof(b),"%04d.%02d.%02d %02d:%02d",t.tm_year+1900,t.tm_mon+1,t.tm_mday,t.tm_hour,t.tm_min);return b;
}
void drawMaintenance(const RetroUi::Rect& r){
 const float s=DX/640.f;const int cx=DX/2,w=r.w-48*s,bottom=r.top-r.h;
 auto copy=[&](const std::string& value,int top,int height,PixelTextStyle::Size size){DrawUiTextBox(value.c_str(),r.x+24*s,top,w,height,0xFFFFFF,UiTextSizeZoom(size));};
 DrawRenewalPanel(cx-90*s,r.top-24*s,180*s,34*s,0x253644,0x596C7B);
 DrawUiTextBox(u8"서버 점검 안내",cx-90*s,r.top-24*s,180*s,34*s,0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Small));
 copy(service.title.empty()?u8"서버 점검 중입니다":service.title,r.top-78*s,54*s,PixelTextStyle::Large);
 copy(u8"더 안정적인 모험을 준비하고 있습니다.",r.top-146*s,36*s,PixelTextStyle::Medium);
 const std::string message=service.message.empty()?u8"잠시만 기다려 주세요.\n점검이 끝나면 다시 접속할 수 있습니다.":service.message;
 // Prefer word boundaries; keep explicit server paragraphs and split only
 // exceptionally long words through the existing UTF-8-safe wrapper.
 std::vector<std::string> lines;std::istringstream paragraphs(message);std::string paragraph;
 auto cells=[](const std::string& value){int n=0;for(unsigned char c:value)if((c&0xC0)!=0x80)n+=c<128?1:2;return n;};
 while(std::getline(paragraphs,paragraph)){
  std::istringstream words(paragraph);std::string word,line;
  while(words>>word){if(!line.empty()&&cells(line+" "+word)>38){lines.push_back(line);line.clear();}
   if(cells(word)>38){if(!line.empty()){lines.push_back(line);line.clear();}const auto pieces=wrap(word,38);for(size_t i=0;i+1<pieces.size();++i)lines.push_back(pieces[i]);if(!pieces.empty())line=pieces.back();}
   else line+=line.empty()?word:" "+word;
  }lines.push_back(line);
 }
 const int top=r.top-206*s,limit=bottom+286*s,lineH=34*s;
 maxScroll=std::max(0,(int)lines.size()*lineH-(top-limit));scroll=std::max(0.f,std::min(scroll,maxScroll));
 for(int i=0;i<(int)lines.size();++i){const int y=top-i*lineH+(int)scroll;if(y<=top&&y-lineH>=limit)copy(lines[i],y,lineH,PixelTextStyle::Medium);}
 if(maxScroll>0){MemRect(r.x+r.w-16*s,top,3*s,top-limit,0x34434A);const float k=(top-limit)/(float)(lines.size()*lineH);MemRect(r.x+r.w-16*s,top-scroll*k,3*s,(top-limit)*k,0xAAB9BF);}
 DrawRenewalPanel(r.x+24*s,bottom+268*s,w,118*s,0x182633,0x435766);
 copy(u8"점검 일정 · 한국 시간 (KST)",bottom+260*s,28*s,PixelTextStyle::Small);
 copy(u8"시작  "+maintenanceDate(service.starts),bottom+222*s,28*s,PixelTextStyle::Small);
 copy(u8"종료 예정  "+maintenanceDate(service.ends),bottom+184*s,28*s,PixelTextStyle::Small);
 copy(u8"점검 상황에 따라 종료 시간이 바뀔 수 있습니다.",bottom+136*s,32*s,PixelTextStyle::Small);
 action(Retry,statusBusy()?u8"접속 확인 중…":u8"접속 상태 확인",r.x+32*s,bottom+84*s,r.w-64*s,48*s,!statusBusy(),true);
}
