// Four permanent deck products. Capacity/art use the same live BattleShape.
constexpr int GridProductHeight=270,GridOfferHeight=GridProductHeight*2+12;
void gridProduct(int target,int x,int top,int w){
 const bool owned=ProgressionGridLevel()>=target;
 MenuUi::panel(x,top,w,GridProductHeight,MenuUi::Surface,owned?MenuUi::Gold:MenuUi::Edge);
 char title[128];snprintf(title,sizeof(title),GameLocalization::text(u8"전투 덱 · %d칸"),AccountBattleGridCapacity(target));
 MenuUi::label(title,x+10,top-14,w-20,32,24,MenuUi::Light,true);
 DrawBattleGridProductArtwork(target,x+8,top-48,w-16,148);
 UiAction::Button action;action.command=command(99+target);action.fill=RaisedButton::Yellow;action.sizeRole=UiAction::PriceSize;action.widthRole=UiAction::MediumWidth;
 action.fontPixels=UiAction::Sizing::StandardFont;
 const bool available=!IsStageRealtime()&&!StageRunPersistentEquipment(0)&&!IapIsBusy();
 if(owned){action.text=u8"구매 완료";action.enabled=false;}
 else if(target==4){action.text=price(IAP_GRID_32);action.enabled=available&&IapCanPurchase(IAP_GRID_32);}
 else {
  action.content=UiAction::IconText;action.resource=UiAction::GemResource;action.amount=Progression::gridCost(target-1);
  action.primary.tag=UiAction::GemResource;action.primary.paint=[](int px,int py,int size,int r){DrawUiCurrencyArtwork((UiAction::Resource)r,px,py,size);};
  action.enabled=available&&robin.coin>=action.amount;
 }
 DrawUiActionButton(x+12,top-GridProductHeight+60,w-24,48,action);
}
void gridOffer(int x,int top,int w){
 const int cardW=(w-12)/2;
 for(int target=1;target<=4;++target)gridProduct(target,x+(target-1)%2*(cardW+12),top-(target-1)/2*(GridProductHeight+12),cardW);
}
