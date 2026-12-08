namespace EquipmentV2 {
static RetroUi::Rect MergeList(){
 const auto r=RetroUi::Dialog(DX,DY);const float s=DX/640.f;
 const int bottom=r.top-r.h,footer=bottom+(int)(68*s),cost=footer+(int)(76*s);
 const int top=r.top-(int)(116*s),low=cost+(int)(36*s);
 return {r.x+(int)(20*s),top,r.w-(int)(40*s),std::max(1,top-low)};
}
static void MergeCard(const ITEM& item,int x,int top,int width){
 DrawItemCard(item.type,item.detail,item.grade,std::max(1,(int)item.lv),1,false,x,top,0,width/240.f,false,0,0,0,0,true);
 if(item.cooldown>0){const auto label="+"+std::to_string(item.cooldown);DrawUiOutlinedText(label.c_str(),x,top-(int)(332*width/240.f)+20,width,20,14);}
}
static void DrawMergeModal(){
 ResetRectPoint();ScreenDarken(SCREENDARKEN);
 const auto r=RetroUi::Dialog(DX,DY),close=RetroUi::Close(r,DX),list=MergeList();const float s=DX/640.f;
 DrawUiPopupFrame(r.x,r.top,r.w,r.h);
 DrawUiOutlinedText(u8"일괄 합성",r.x+(int)(64*s),r.top-(int)(20*s),r.w-(int)(128*s),(int)(34*s),PixelTextStyle::Large,0xFFF0C9);
 DrawUiButton(close.x,close.top,close.w,close.h,"X",1900000300);
 char title[128];snprintf(title,sizeof(title),mergePlan.ready?u8"합성 %d회 · 중간 결과 재사용":mergePlan.steps.empty()?u8"같은 카드 수량을 확인해 주세요":u8"합성 %d회 예상 · 재화 부족",(int)mergePlan.steps.size());
 DrawUiOutlinedText(title,r.x+(int)(20*s),r.top-(int)(65*s),r.w-(int)(40*s),(int)(26*s),PixelTextStyle::Medium);
 const int rowHeight=(int)(110*s);mergeLimit=std::max(0,(int)mergePlan.steps.size()*rowHeight-list.h);mergeScroll=std::max(0,std::min(mergeLimit,mergeScroll));
 SetSectionClip(list.x,list.top,list.w,list.h,false);
 for(int row=0;row<(int)mergePlan.steps.size();++row){const int y=list.top-row*rowHeight+mergeScroll;if(y-rowHeight>=list.top||y<=list.top-list.h)continue;
  const auto& step=mergePlan.steps[row];const int n=(int)step.inputs.size(),gap=(int)(6*s),resultW=(int)(64*s),resultX=list.x+list.w-resultW-(int)(12*s);
  const int areaLeft=list.x+(int)(36*s),areaW=resultX-(int)(42*s)-areaLeft;
  const int sourceW=std::min((int)(64*s),(areaW-gap*(n-1))/std::max(1,n));
  const int sourceX=areaLeft+(areaW-sourceW*n-gap*(n-1))/2;
  const auto number=std::to_string(row+1);DrawUiOutlinedText(number.c_str(),list.x,y-(int)(36*s),(int)(28*s),(int)(24*s),16,0x94ADB6);
  for(int i=0;i<n;++i)MergeCard(step.inputs[i],sourceX+i*(sourceW+gap),y-(int)(4*s),sourceW);
  DrawUiOutlinedText(">",resultX-(int)(36*s),y-(int)(35*s),(int)(28*s),(int)(28*s),24,0xFFE299);
  MergeCard(step.output,resultX,y-(int)(4*s),resultW);
 }
 UnSectionClip(false);
 if(mergePlan.steps.empty())DrawUiTextBox(u8"합성할 카드가 없습니다.\n동일한 장비를 더 모아 주세요.",list.x,list.top,list.w,list.h,0xAAC1C2,s);
 if(mergeLimit>0){const int h=std::max((int)(24*s),list.h*list.h/((int)mergePlan.steps.size()*rowHeight));MemRect(list.x+list.w-3,list.top-mergeScroll*(list.h-h)/mergeLimit,3,h,0xA9C0CA);}
 const int footer=r.top-r.h+(int)(68*s),costTop=footer+(int)(76*s);
 DrawUiOutlinedText(mergeChanged?u8"보유 상태 변경 · 비용을 다시 확인하세요":u8"해머 강화 유지 · 필요 재화",list.x,costTop+(int)(25*s),list.w,(int)(22*s),16,0xAEC4CB);
 DrawRenewalPanel(list.x,costTop,list.w,(int)(60*s),0x182D38,0x526B7B);
 int count=1;for(int m=0;m<3;++m)count+=mergePlan.materials[m]>0;const int slot=list.w/count;
 for(int cell=0,m=-1;cell<count;++m){if(m>=0&&mergePlan.materials[m]<=0)continue;
  const int size=(int)(34*s),type=m==2?ITEM_ESSENCE:ITEM_IRON,detail=m==0?5:m==1?6:18;
  const long long need=m<0?mergePlan.gold:mergePlan.materials[m],owned=m<0?robin.gold:GetItemCount(type,detail,0);
  const auto amount=UiAction::Sizing::amount(need);const int numberW=std::min(slot-size-(int)(18*s),std::max((int)(32*s),(int)(amount.size()*12*s)));
  const int x=list.x+cell*slot+(slot-size-(int)(4*s)-numberW)/2;
  if(m<0)DrawUiCurrencyIcon(UiAction::GoldResource,x,costTop-(int)(13*s),size);
  else {UiAction::Icon art;art.image=GetItemIcon(type,detail,0);DrawUiOutlinedIcon(art,x,costTop-(int)(13*s),size);}
  DrawUiOutlinedText(amount.c_str(),x+size+(int)(4*s),costTop-(int)(15*s),numberW,(int)(30*s),20,owned>=need?0xFFFFFF:0xFF9287);++cell;
 }
 UiAction::Button confirm;confirm.text=u8"합성 확정";confirm.command=1900000301;confirm.fill=0x72BB27;
 confirm.enabled=mergePlan.ready&&!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT);
 DrawUiActionButton(list.x,footer,list.w,(int)(48*s),confirm);
}
}
