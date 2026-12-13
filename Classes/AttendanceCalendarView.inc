// Included inside ProgressionUi. A sequential 30-claim track, not a civil calendar.
int attendanceStampDay=0,attendanceStampFrame=-1000;
bool attendanceAutoScroll=true;
void attendanceView(int x,int top,int w,int bottom){
 const long long now=MC_knlCurrentTimeStamp();
 const int active=AttendanceCalendar::current(robin.progression,now),count=AttendanceCalendar::completed(robin.progression);
 const bool claimed=robin.progression[Progression::AttendanceDay]==Progression::day(now);
 char line[120];text(u8"30일 출석",DX/2,top-24,w-220,.7f);
 std::snprintf(line,sizeof(line),"%d / 30",count);text(line,DX/2,top-80,w-32,.55f,0xFFE284);
 text(claimed?u8"오늘의 출석 보상을 받았습니다":u8"오늘의 보상 칸을 터치해서 받으세요",DX/2,top-128,w-32,.46f,claimed?0x80D7A7:0xB4CCD2);
 const int gap=6,columns=5,cw=(w-32-gap*4)/columns,left=x+(w-cw*columns-gap*4)/2;
 const int gridTop=top-180,fragmentHero=HeroFragmentRewardTarget();
 int rowTop[6],rowHeight[6],content=0;
 for(int row=0;row<6;++row){
  bool extra=false;for(int col=0;col<5;++col)extra|=fragmentHero>=0&&AttendanceCalendar::reward(row*5+col+1,30).heroFragments>0;
  rowTop[row]=content;rowHeight[row]=extra?226:126;content+=rowHeight[row]+gap;
 }
 const int visible=std::max(1,gridTop-bottom-82);content-=gap;
 scT[MENU_SHOP]=std::max(0,content-visible);
 if(attendanceAutoScroll){const int row=(active-1)/5;scY[MENU_SHOP]=std::max(0,rowTop[row]+rowHeight[row]-visible);attendanceAutoScroll=false;}
 scY[MENU_SHOP]=std::max(0,std::min(scY[MENU_SHOP],scT[MENU_SHOP]));
 SetSectionClip(x+10,gridTop+3,w-20,visible+3,false);
 for(int date=1;date<=30;++date){
  const int col=(date-1)%5,row=(date-1)/5,ch=rowHeight[row];
  const int lx=left+col*(cw+gap),ty=gridTop-rowTop[row]+scY[MENU_SHOP];
  const bool done=date<=count;
  const bool today=date==active,ready=AttendanceCalendar::canClaim(robin.progression,now,date);
  const bool special=date%7==0||date==30;
  DrawPixelPanel(lx,ty,cw,ch,done?0x20372F:special?0x302C23:0x1B2D3B,today?0xFFE284:done?0x568B75:special?0x998553:0x526B7B);
  if(today)MemRectFrameThick(lx,ty,cw,ch,0xFFE284,3);
  const auto number=std::to_string(date);DrawUiOutlinedText(number.c_str(),lx+5,ty-4,26,20,16);
  if(today)DrawUiOutlinedText(u8"오늘",lx+cw-37,ty-4,34,20,13,0xFFE284);
  const auto r=AttendanceCalendar::reward(date,30);
  const int oldAlpha=m_lgrpAlpha;if(done)SetAlpha(14);
  const int iconX=lx+(cw-94)/2;
  rewardChip(r.gold?0:r.gems?1:2,r.gold?r.gold:r.gems?r.gems:r.energy,iconX,ty-26,94,94);
  if(fragmentHero>=0&&r.heroFragments>0)DrawHeroFragmentRewardCard(fragmentHero,r.heroFragments,iconX,ty-126,94,94,false);
  SetAlpha(oldAlpha);
  if(done){
   const int age=frame-attendanceStampFrame;
   const int inset=date==attendanceStampDay&&age>=0&&age<18?(18-age)/3:0;
   const int stampTop=ty-62;
   MemRect(lx+3-inset,stampTop+inset,cw-6+2*inset,25+2*inset,0x286C4B);
   MemRectFrameThick(lx+3-inset,stampTop+inset,cw-6+2*inset,25+2*inset,0x7BD7A1,2);
   DrawUiOutlinedText(u8"획득 완료",lx+3,stampTop,cw-6,25,14);
  }else if(ready&&ty<=gridTop+3&&ty-ch>=gridTop-visible)SetRectPoint(lx,ty,cw,ch,command(160+date-1));
  DrawUiRedDot(lx+cw-8,ty-8,ready);
 }
 UnSectionClip(false);
 text(claimed?u8"오늘 출석 완료! 내일 다시 만나요":u8"하루 한 칸 · 빠진 날에도 다음 보상부터",DX/2,bottom+52,w-28,.38f,claimed?0x80D7A7:0xB4CCD2);
 text(u8"30일차 수령 다음 날 새 출석 시작",DX/2,bottom+25,w-28,.38f,0xFFE284);
}
