// Included in ProgressionUi. Uses the real four-row, 4..8-column battle shape.
int gridPreviewLevel=1;
constexpr int GridOfferHeight=312;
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
 const int level=ProgressionGridLevel(),cw=(w-16)/3;
 text(u8"동료와 장비를 함께 배치하는 공간",x+w/2,top,w,.43f);
 for(int n=0;n<3;++n){
  const int left=x+n*(cw+8),upper=top-38;
  DrawRenewalPanel(left,upper,cw,204,0x172732,0x526B7B);
  const std::string caption=std::to_string(20+4*n)+u8"칸";
  text(caption.c_str(),left+cw/2,upper-12,cw-12,.64f);
  gridPreview(n,n+1,left+8,upper-54,cw-16,70);
  UiAction::Button b;b.command=command(150+n);b.fill=RaisedButton::Yellow;
  if(n<level)b.text=u8"확장 완료";
  else {b.content=UiAction::IconText;b.resource=UiAction::GemResource;b.amount=Progression::gridCost(n);
   b.primary.tag=UiAction::GemResource;b.primary.paint=[](int px,int py,int size,int r){DrawUiCurrencyArtwork((UiAction::Resource)r,px,py,size);};}
  DrawUiActionButton(left+8,upper-148,cw-16,40,b);
 }
 button(u8"최종 편성 공간 · 32칸 보기 >",x,top-254,w,153);
}
void gridExpansionView(int x,int top,int w,int bottom){
 const int level=ProgressionGridLevel(),target=std::max(1,std::min(4,gridPreviewLevel));
 text(u8"편성 공간",DX/2,top-24,w-220,.75f);
 const int upper=top-100;
 const std::string capacity=std::to_string(target<=level?16+4*target:12+4*target)+u8"칸 → "+std::to_string(16+4*target)+u8"칸";
 text(target<=level?u8"이미 확장한 공간입니다":capacity.c_str(),DX/2,upper,w-32,.70f);
 gridPreview(target-1,target,x+32,upper-68,w-64,168);
 text(u8"동료와 장비를 놓을 공간이 4칸 늘어납니다",DX/2,upper-258,w-32,.47f);
 text(u8"계정에 영구 적용",DX/2,upper-298,w-32,.43f);
 const bool next=target==level+1,can=next&&!IsStageRealtime()&&!StageRunPersistentEquipment(0)&&!IapIsBusy()
  &&(level<3?robin.coin>=Progression::gridCost(level):IapCanPurchase(IAP_GRID_32));
 UiAction::Button action;action.command=command(100+target-1);action.fill=RaisedButton::Yellow;action.enabled=can;
 action.title=u8"공간 확장";
 if(target<=level)action.text=u8"확장 완료";
 else if(!next)action.text=u8"이전 단계 확장 필요";
 else if(level==3)action.text=price(IAP_GRID_32);
 else {action.content=UiAction::IconText;action.resource=UiAction::GemResource;action.amount=Progression::gridCost(level);
  action.primary.tag=UiAction::GemResource;action.primary.paint=[](int px,int py,int size,int r){DrawUiCurrencyArtwork((UiAction::Resource)r,px,py,size);};}
 DrawUiActionButton(DX/2-112,bottom+92,224,48,action);
}
