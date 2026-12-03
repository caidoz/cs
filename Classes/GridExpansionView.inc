// Included in ProgressionUi. Uses the real four-row, 4..8-column battle shape.
int gridPreviewLevel=1;
constexpr int GridOfferHeight=152;
void gridPreview(int owned,int target,int x,int top,int width,int height){
 const int gap=3,cell=std::max(4,std::min((width-7*gap)/8,(height-3*gap)/4));
 const int left=x+(width-(8*cell+7*gap))/2,upper=top-(height-(4*cell+3*gap))/2;
 for(int row=0;row<4;++row)for(int col=0;col<8;++col){
  const bool unlocked=col<4+owned,added=!unlocked&&col<4+target;
  const int px=left+col*(cell+gap),py=upper-row*(cell+gap),inset=std::max(2,cell/6);
  DrawRenewalPanel(px,py,cell,cell,added?0x5B4C24:unlocked?0x294551:0x111B23,added?0xD5B36C:unlocked?0x65808B:0x263742);
  // Content cells need readable ownership/expansion colours, unlike quiet panels.
  MemRect(px+inset,py-inset,cell-2*inset,cell-2*inset,added?0xD4AA4A:unlocked?0x426C79:0x0D1822);
 }
}
void gridOffer(int x,int top,int w){
 const int level=ProgressionGridLevel(),next=std::min(4,level+1);
 DrawRenewalPanel(x,top,w,GridOfferHeight,0x172732,0x526B7B);
 gridPreview(level,next,x+12,top-42,160,88);
 text(u8"전투 진형 확장",x+172+(w-188)/2,top-18,w-188,.65f);
 char line[96];std::snprintf(line,sizeof(line),level==4?u8"32칸 · 확장 완료":u8"%d칸 > %d칸",16+4*level,16+4*next);
 text(line,x+280,top-60,200,.60f);
 text(u8"계정 영구 적용",x+280,top-98,200,.42f);
 button(level==4?u8"진형 보기 >":u8"확장 정보 >",x+w-176,top-92,160,16);
}
void gridExpansionView(int x,int top,int w,int bottom){
 const int level=ProgressionGridLevel(),target=std::max(1,std::min(4,gridPreviewLevel));
 text(u8"전투 진형 확장",DX/2,top-24,w-220,.75f);
 char line[128];std::snprintf(line,sizeof(line),u8"현재 %d칸 · 한 단계마다 4칸 · 계정 영구 적용",16+4*level);
 text(line,DX/2,top-62,w-24,.44f);
 const int previewTop=top-96;
 DrawRenewalPanel(x+16,previewTop,w-32,160,0x14232F,0x526B7B);
 const int previous=target<=level?target:target-1;
 gridPreview(previous,target,x+28,previewTop-18,252,124);
 std::snprintf(line,sizeof(line),target<=level?u8"%d칸 · 확장 완료":u8"%d칸 > %d칸",16+4*previous,16+4*target);
 text(line,x+w-144,previewTop-18,238,.60f);
 const char* legend[]={u8"기존 배치 영역",u8"이번 단계 +4칸",u8"다음 확장 영역"};
 const int fills[]={0x294551,0x5B4C24,0x111B23},edges[]={0x65808B,0xD5B36C,0x263742};
 for(int n=0;n<3;++n){const int lx=x+w-250,ly=previewTop-58-n*26;DrawRenewalPanel(lx,ly,16,16,fills[n],edges[n]);MemRect(lx+3,ly-3,10,10,n==0?0x426C79:n==1?0xD4AA4A:0x0D1822);text(legend[n],x+w-126,previewTop-56-n*26,208,.40f);}
 for(int n=0;n<4;++n){
  const int ty=top-272-n*72;const bool selected=target==n+1,done=n<level;
  DrawRenewalPanel(x+16,ty,w-32,64,0x172732,selected?0xD5B36C:0x526B7B);
  std::snprintf(line,sizeof(line),u8"%d단계 · %d칸",n+1,20+4*n);text(line,x+112,ty-10,180,.56f);
  text(done?u8"확장 완료":n==level?u8"다음 확장 · +4칸":u8"이전 단계 확장 필요",x+144,ty-37,244,.35f);
  if(n<3){DrawUiCurrencyIcon(UiAction::GemResource,x+w-210,ty-17,28);DrawUiOutlinedText(UiAction::Sizing::amount(Progression::gridCost(n)).c_str(),x+w-174,ty-13,134,36,26);}
  else DrawUiOutlinedText(price(IAP_GRID_32),x+w-218,ty-13,178,36,25);
  SetRectPoint(x+16,ty,w-32,64,command(140+n));
 }
 const bool next=target==level+1,can=next&&!IsStageRealtime()&&!StageRunPersistentEquipment(0)&&!IapIsBusy()
  &&(level<3?robin.coin>=Progression::gridCost(level):IapCanPurchase(IAP_GRID_32));
 UiAction::Button action;action.command=command(100+target-1);action.fill=RaisedButton::Yellow;action.enabled=can;
 const std::string title=std::to_string(16+4*target)+u8"칸으로 확장";action.title=title.c_str();
 if(target<=level)action.text=u8"확장 완료";
 else if(!next)action.text=u8"이전 단계 필요";
 else if(level==3)action.text=price(IAP_GRID_32);
 else {action.content=UiAction::IconText;action.resource=UiAction::GemResource;action.amount=Progression::gridCost(level);
  action.primary.tag=UiAction::GemResource;action.primary.paint=[](int px,int py,int size,int resource){DrawUiCurrencyArtwork((UiAction::Resource)resource,px,py,size);};}
 DrawUiActionButton(DX/2-100,bottom+84,200,48,action);
 text(u8"성 업그레이드와 무관 · 구매한 칸은 영구 유지",DX/2,bottom+42,w-24,.37f);
}
