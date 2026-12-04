// Included in ProgressionUi. Uses the real four-row, 4..8-column battle shape.
int gridPreviewLevel=1;
constexpr int GridOfferHeight=622;
void gridPreview(int owned,int target,int x,int top,int width,int height){
 DrawFormationGridPreview(4+target,x,top,width,height);
}
void gridOffer(int x,int top,int w){
 const int level=ProgressionGridLevel(),cw=(w-12)/2;
 text(u8"동료와 장비를 함께 배치하는 공간",x+w/2,top,w,.43f);
 for(int n=0;n<4;++n){
  const int left=x+(n%2)*(cw+12),upper=top-38-(n/2)*292;
  DrawRenewalPanel(left,upper,cw,280,0x172732,0x526B7B);
  // Merchandise decoration stays within the offer; price uses the shared button.
  MemRectFrameThick(left+4,upper-4,cw-8,272,0xB89851,2);
  for(int k=0;k<3;++k){const int px=left+cw/2+(k-1)*15,py=upper-48;MemRect(px-3,py,7,7,0xE6C56A);}
  const std::string caption=std::to_string(20+4*n)+u8"칸";
  text(caption.c_str(),left+cw/2,upper-12,cw-12,.64f);
  gridPreview(n,n+1,left+12,upper-68,cw-24,126);
  UiAction::Button b;b.command=command(150+n);b.fill=RaisedButton::Yellow;
  if(n<level)b.text=u8"확장 완료";
  else if(n==3)b.text=price(IAP_GRID_32);
  else {b.content=UiAction::IconText;b.resource=UiAction::GemResource;b.amount=Progression::gridCost(n);
   b.primary.tag=UiAction::GemResource;b.primary.paint=[](int px,int py,int size,int r){DrawUiCurrencyArtwork((UiAction::Resource)r,px,py,size);};}
  const int buttonWidth=std::min(cw-20,UiAction::Sizing::PriceMaxWidth);
  DrawUiActionButton(left+(cw-buttonWidth)/2,upper-220,buttonWidth,48,b);
 }
}
void gridExpansionView(int x,int top,int w,int bottom){
 const int level=ProgressionGridLevel(),target=std::max(1,std::min(4,gridPreviewLevel));
 text(u8"편성 공간",DX/2,top-24,w-220,.75f);
 const int upper=top-100;
 const std::string capacity=std::to_string(target<=level?16+4*target:12+4*target)+u8"칸 → "+std::to_string(16+4*target)+u8"칸";
 text(target<=level?u8"이미 확장한 공간입니다":capacity.c_str(),DX/2,upper,w-32,.70f);
 gridPreview(target-1,target,x+32,upper-68,w-64,168);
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
