// Included in ProgressionUi. Uses the real four-row, 4..8-column battle shape.
int gridPreviewLevel=1;
constexpr int GridOfferHeight=214;
void gridPreview(int owned,int target,int x,int top,int width,int height){
 DrawFormationGridPreview(5+target,x,top,width,height);
}
void gridOffer(int x,int top,int w){
 const int level=ProgressionGridLevel(),target=std::min(4,level+1),left=x+218;
 DrawRenewalPanel(x,top,w,GridOfferHeight,0x0F1C25,0x526B7B);
 if(target==4)DrawIapProductArtwork(IAP_GRID_32,x+40,top-24,148);
 else gridPreview(level,target,x+18,top-32,176,132);
 text(u8"전투 진형 확장",left+(w-236)/2,top-18,w-236,.62f);
 char caption[160];snprintf(caption,sizeof(caption),GameLocalization::text(u8"진형 %d칸 → %d칸"),20+4*level,20+4*target);
 text(level==4?u8"확장 완료":caption,left+(w-236)/2,top-62,w-236,.43f);
 text(u8"계정에 영구 적용",left+(w-236)/2,top-98,w-236,.43f);
 UiAction::Button b;b.surface=UiAction::Secondary;b.text=u8"확장 보기";b.command=command(149+target);
 DrawUiActionButton(left,top-146,w-236,44,b);
}
void gridExpansionView(int x,int top,int w,int bottom){
 const int level=ProgressionGridLevel(),target=std::max(1,std::min(4,gridPreviewLevel));
 text(u8"전투 진형 확장",DX/2,top-24,w-220,.75f);
 const int upper=top-100;
 char capacity[160];snprintf(capacity,sizeof(capacity),GameLocalization::text(u8"진형 %d칸 → %d칸"),target<=level?20+4*target:16+4*target,20+4*target);
 text(target<=level?u8"이미 확장한 공간입니다":capacity,DX/2,upper,w-32,.70f);
 gridPreview(target-1,target,x+32,upper-48,w-64,132);
 text(u8"계정에 영구 적용",DX/2,upper-198,w-32,.43f);
 const int gap=8,cw=(w-32-4*gap)/5;
 for(int step=0;step<=4;++step){
  const int left=x+16+step*(cw+gap),stageTop=upper-246;
  DrawRenewalPanel(left,stageTop,cw,142,0x0F1C25,step==target?0xE6C56A:0x526B7B);
  char caption[80];snprintf(caption,sizeof(caption),GameLocalization::text(u8"진형 %d칸"),20+4*step);
  text(caption,left+cw/2,stageTop-8,cw-8,.43f);
  gridPreview(step,step,left+6,stageTop-44,cw-12,54);
  UiAction::Button stage;stage.surface=UiAction::SelectionTab;stage.selected=step==target;stage.enabled=step>0;
  stage.command=step?command(139+step):0;stage.text=step<=level?u8"진형 단계 완료":step==level+1?u8"진형 다음 단계":u8"진형 예정 단계";
  DrawUiActionButton(left+4,stageTop-106,cw-8,30,stage);
 }
 const bool next=target==level+1,can=next&&!IsStageRealtime()&&!StageRunPersistentEquipment(0)&&!IapIsBusy()
  &&(level<3?robin.coin>=Progression::gridCost(level):IapCanPurchase(IAP_GRID_32));
 UiAction::Button action;action.command=command(100+target-1);action.fill=RaisedButton::Yellow;action.enabled=can;
 action.title=u8"전투 진형 확장";
 if(target<=level)action.text=u8"확장 완료";
 else if(!next)action.text=u8"이전 단계 확장 필요";
 else if(level==3)action.text=price(IAP_GRID_32);
 else {action.content=UiAction::IconText;action.resource=UiAction::GemResource;action.amount=Progression::gridCost(level);
  action.primary.tag=UiAction::GemResource;action.primary.paint=[](int px,int py,int size,int r){DrawUiCurrencyArtwork((UiAction::Resource)r,px,py,size);};}
 DrawUiActionButton(DX/2-112,bottom+92,224,48,action);
}
