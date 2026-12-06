// Included inside ProgressionUi. Calendar reward tiles are interactive content cards.
int attendanceStampDay=0,attendanceStampFrame=-1000;
bool attendanceAutoScroll=true;
void attendanceView(int x,int top,int w,int bottom){
 const long long now=MC_knlCurrentTimeStamp();const auto c=AttendanceCalendar::month(now);
 const bool claimed=robin.progression[Progression::AttendanceDay]==Progression::day(now);
 char line[120];text(u8"월간 출석",DX/2,top-24,w-220,.7f);
 std::snprintf(line,sizeof(line),u8"%d년 %d월",c.year,c.month);text(line,DX/2,top-80,w-32,.85f,0xFFE284);
 text(claimed?u8"오늘의 출석 보상을 받았습니다":u8"오늘의 보상 칸을 터치해서 받으세요",DX/2,top-128,w-32,.46f,claimed?0x80D7A7:0xB4CCD2);
 const int gap=5,cw=(w-32-gap*6)/7,left=x+(w-cw*7-gap*6)/2;
 const int rows=(c.firstWeekday+c.days+6)/7;
 const int ch=std::max(76,std::min(108,(top-bottom-284-gap*(rows-1))/rows));
 const int gridTop=top-202;
 const char* weekdays[]={"weekday.sun","weekday.mon","weekday.tue","weekday.wed","weekday.thu","weekday.fri","weekday.sat"};
 for(int col=0;col<7;++col)text(weekdays[col],left+col*(cw+gap)+cw/2,gridTop+29,cw,.44f,col==0?0xE39B94:col==6?0x8FC4E1:0xD7E1E6);
 const int visible=std::max(1,gridTop-bottom-82),content=rows*(ch+gap)-gap;
 scT[MENU_SHOP]=std::max(0,content-visible);
 if(attendanceAutoScroll){scY[MENU_SHOP]=std::max(0,((c.firstWeekday+c.date-1)/7+1)*(ch+gap)-visible);attendanceAutoScroll=false;}
 scY[MENU_SHOP]=std::max(0,std::min(scY[MENU_SHOP],scT[MENU_SHOP]));
 SetSectionClip(x+10,gridTop+3,w-20,visible+3,false);
 for(int date=1;date<=c.days;++date){
  const int pos=c.firstWeekday+date-1,col=pos%7,row=pos/7;
  const int lx=left+col*(cw+gap),ty=gridTop-row*(ch+gap)+scY[MENU_SHOP];
  const bool done=robin.progression[AttendanceCalendar::MonthState]==c.key&&((uint32_t)robin.progression[Progression::AttendanceClaims]&AttendanceCalendar::bit(date))!=0;
  const bool today=date==c.date,ready=AttendanceCalendar::canClaim(robin.progression,now,date);
  const bool special=date%7==0||date==c.days;
  DrawPixelPanel(lx,ty,cw,ch,done?0x20372F:special?0x302C23:0x1B2D3B,today?0xFFE284:done?0x568B75:special?0x998553:0x526B7B);
  if(today)MemRectFrameThick(lx,ty,cw,ch,0xFFE284,3);
  const auto number=std::to_string(date);DrawUiOutlinedText(number.c_str(),lx+5,ty-4,26,20,16);
  if(today)DrawUiOutlinedText(u8"오늘",lx+cw-37,ty-4,34,20,13,0xFFE284);
  const auto r=AttendanceCalendar::reward(date,c.days);
  const int oldAlpha=m_lgrpAlpha;if(done||date<c.date)SetAlpha(done?14:20);
  const int fragmentHero=r.heroFragments>0?HeroFragmentRewardTarget():-1;
  if(fragmentHero>=0){rewardChip(r.gold?0:r.gems?1:2,r.gold?r.gold:r.gems?r.gems:r.energy,lx+3,ty-23,(cw-6)/2,ch-26);DrawHeroFragmentRewardCard(fragmentHero,r.heroFragments,lx+cw/2,ty-23,cw/2-3,ch-26,false);}
  else rewardChip(r.gold?0:r.gems?1:2,r.gold?r.gold:r.gems?r.gems:r.energy,lx+3,ty-23,cw-6,ch-26);SetAlpha(oldAlpha);
  if(done){
   const int age=frame-attendanceStampFrame;
   const int inset=date==attendanceStampDay&&age>=0&&age<18?(18-age)/3:0;
   const int stampTop=ty-ch/2+12;
   MemRect(lx+3-inset,stampTop+inset,cw-6+2*inset,25+2*inset,0x286C4B);
   MemRectFrameThick(lx+3-inset,stampTop+inset,cw-6+2*inset,25+2*inset,0x7BD7A1,2);
   DrawUiOutlinedText(u8"획득 완료",lx+3,stampTop,cw-6,25,14);
  }else if(ready&&ty<=gridTop+3&&ty-ch>=gridTop-visible)SetRectPoint(lx,ty,cw,ch,command(160+date-1));
  DrawUiRedDot(lx+cw-8,ty-8,ready);
 }
 UnSectionClip(false);
 text(claimed?u8"오늘 출석 완료! 내일 다시 만나요":u8"하루 1회 · KST 00시 초기화 · 지난 날짜 수령 불가",DX/2,bottom+52,w-28,.38f,claimed?0x80D7A7:0xB4CCD2);
 text(HeroFragmentRewardTarget()>=0?u8"7일마다 조각 5개 · 월말 다이아 300 + 조각 10개":u8"매월 새 달력 · 마지막 날 다이아 300",DX/2,bottom+25,w-28,.38f,0xFFE284);
}
