// Resource-only debug boundaries in a fork; purchases, cancellations and sales
// still use actual Core pointers. No equipment or progression is injected.
static std::vector<unsigned long long> boundaryInventory(bool keepOnly=false){
 std::vector<unsigned long long> out;for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type!=EMPTY&&(!keepOnly||!EquipmentCanSell(n)))out.push_back(EquipmentSalvageFingerprint(&robin.inven[n]));std::sort(out.begin(),out.end());return out;
}
static bool economicBoundariesTour(){
 static int phase=0,hold=0,attempts=0,purchases=0;static long long earned=0,quote=0,quantity=0,beforePurchase=0;
 static std::vector<unsigned long long> before,kept;
 if(hold>0){--hold;return false;}hold=24;
 const auto check=[](bool ok,const char* yes,const char* no){trace(ok?yes:no);return ok;};
 const auto setGold=[](long long value){GetItem(ITEM_GOLD,0,0,0,value-robin.gold,false);char out[128];snprintf(out,sizeof(out),"DEBUG boundary gold=%lld; equipment and timers unchanged",robin.gold);trace(out);};
 const auto navigate=[&](int command){if(tap(command)){attempts=0;return true;}if(popUpCnt&&tap(TOUCH_FUNC_POPUP_CLOSE)&&++attempts<10)return false;trace("FAIL boundary navigation absent");return false;};
 const auto hitDisabledPurchase=[](){const float s=DX/640.f;const auto p=RetroUi::Dialog(DX,DY);tapBox({DX/2-10,(int)(p.top-457.5f*s)+10,20,20});};
 const auto hitDisabledSale=[](){int x,y,w,h;UiDialogButtonRect(0,2,&x,&y,&w,&h);tapBox({x,y,w,h});};
 if(phase==0){
#if defined(_WIN32) && defined(_DEBUG)
  const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("/output/rail-story/")==std::string::npos||std::string(path).find("debug-boundary-account-")==std::string::npos){trace("FAIL boundary debug requires an isolated fork");return true;}
#else
  trace("FAIL resource boundary debug unavailable outside Windows Debug");return true;
#endif
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}earned=robin.gold;before=boundaryInventory();setGold(0);phase=1;return false;
 }
 if(phase==1){if(navigate(TOUCH_FUNC_SHOP))phase=2;return false;}
 if(phase==2){if(!check(tap(TOUCH_FUNC_SHOP_BUYBOX1),"PASS unaffordable bronze details remain inspectable","FAIL unaffordable bronze details absent"))return true;phase=3;return false;}
 if(phase==3||phase==5){Box b;const long long expected=phase==3?0:ShopTreasure::Price(0)-1;
  if(!check(!RailStory::find(TOUCH_FUNC_SHOP_IAP_CONFIRM,&b)&&robin.gold==expected,"PASS insufficient gold removes enabled purchase input","FAIL insufficient gold enables purchase"))return true;
  capture(phase==3?"qa-gold-zero-disabled":"qa-gold-one-short-disabled");hitDisabledPurchase();++phase;return false;}
 if(phase==4){if(!check(robin.gold==0&&boundaryInventory()==before&&!RewardPopup::open(),"PASS zero-gold purchase tap preserves every item and currency","FAIL zero-gold purchase mutates assets"))return true;setGold(ShopTreasure::Price(0)-1);phase=5;return false;}
 if(phase==6){if(!check(robin.gold==ShopTreasure::Price(0)-1&&boundaryInventory()==before&&!RewardPopup::open(),"PASS one-gold-short tap preserves every item and currency","FAIL insufficient purchase mutates assets"))return true;tap(TOUCH_FUNC_SHOP_IAP_CANCEL);setGold(GOLD_MAX);phase=24;return false;}
 if(phase==7){if(purchases>0)setGold(earned);if(!tap(TOUCH_FUNC_SHOP_BUYBOX1)){if(navigate(TOUCH_FUNC_SHOP))hold=48;return false;}beforePurchase=robin.gold;phase=8;return false;}
 if(phase==8){if(!check(tap(TOUCH_FUNC_SHOP_IAP_CONFIRM),"PASS real purchase obtains sale-boundary equipment","FAIL funded boundary purchase absent"))return true;phase=9;return false;}
 if(phase==9){if(!RewardPopup::open()){trace("FAIL boundary purchase has no reward scene");return true;}long long gold=0;for(const auto& e:RewardPopup::entries)if(e.type==ITEM_GOLD)gold+=e.count;
  if(!check(robin.gold==beforePurchase-ShopTreasure::Price(0)+gold,"PASS boundary setup purchase spends exact real price","FAIL setup purchase quote"))return true;earned+=robin.gold-beforePurchase;++purchases;phase=10;return false;}
 if(phase==10){if(RewardPopup::open()){if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});else if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});else if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});return false;}
  if(!EquipmentSaleQuote()){if(purchases>=8){trace("FAIL no real sellable gear obtained within eight paid purchases");return true;}phase=7;return false;}phase=11;return false;}
 if(phase==11){if(navigate(TOUCH_FUNC_COLLECTIONS))phase=12;return false;}
 if(phase==12){quote=EquipmentSaleQuote(&quantity);before=boundaryInventory();kept=boundaryInventory(true);setGold(GOLD_MAX);if(!check(tap(TOUCH_FUNC_EQUIPTAB_SELL),"PASS capped wallet sale preview opens","FAIL capped sale preview"))return true;phase=13;return false;}
 if(phase==13||phase==16){Box b;if(!check(!RailStory::find(TOUCH_ALERT_ITEMSELL,&b),"PASS sale beyond wallet cap has no enabled confirmation","FAIL overflowing sale enabled"))return true;capture(phase==13?"qa-sale-at-gold-cap":"qa-sale-one-over-cap");hitDisabledSale();++phase;return false;}
 if(phase==14||phase==17){const long long expected=phase==14?GOLD_MAX:GOLD_MAX-quote+1;
  if(!check(robin.gold==expected&&boundaryInventory()==before,"PASS disabled sale tap preserves full item data and gold","FAIL capped sale consumed gear or gold"))return true;
  if(!check(tap(TOUCH_ALERT_NO),"PASS capped sale cancels through Core","FAIL capped sale cancel"))return true;
  setGold(phase==14?GOLD_MAX-quote+1:GOLD_MAX-quote);phase=phase==14?15:18;return false;}
 if(phase==15||phase==18){if(!tap(TOUCH_FUNC_EQUIPTAB_SELL)){trace("FAIL wallet boundary sale entry");return true;}phase=phase==15?16:19;return false;}
 if(phase==19){Box b;if(!check(RailStory::find(TOUCH_ALERT_ITEMSELL,&b)&&EquipmentSaleQuote()==quote,"PASS sale fitting cap exactly remains enabled","FAIL exact-cap sale disabled or requoted"))return true;capture("qa-sale-fits-cap-exactly");phase=20;return false;}
 if(phase==20){if(!check(tap(TOUCH_ALERT_ITEMSELL),"PASS exact-cap sale confirms through Core","FAIL exact-cap sale confirmation"))return true;phase=21;return false;}
 if(phase==21){if(!check(robin.gold==GOLD_MAX&&EquipmentSaleQuote()==0&&boundaryInventory()==kept,"PASS exact-cap sale pays once and preserves every excluded item","FAIL exact-cap sale overflows or removes unrelated gear"))return true;
  char out[180];snprintf(out,sizeof(out),"OBS exact-cap sale quantity=%lld gold=%lld resulting_wallet=%lld",quantity,quote,robin.gold);trace(out);before=boundaryInventory();tap(TOUCH_FUNC_EQUIPTAB_SELL);phase=22;return false;}
 if(phase==22){Box b;if(!check(!RailStory::find(TOUCH_ALERT_ITEMSELL,&b)&&EquipmentSaleQuote()==0,"PASS empty sale quote cannot be confirmed again","FAIL empty sale enables repeat grant"))return true;capture("qa-sale-empty-disabled");hitDisabledSale();phase=23;return false;}
 if(phase==23){if(!check(robin.gold==GOLD_MAX&&boundaryInventory()==before,"PASS empty-sale tap cannot repeat payout","FAIL empty-sale duplicate payout"))return true;tap(TOUCH_ALERT_NO);setGold(earned+quote);trace("PASS debug boundary gold restored to real purchase and sale total");capture("qa-boundaries-finished");trace("PASS actual economic boundary tour completes");return true;}
 if(phase==24){if(!check(tap(TOUCH_FUNC_SHOP_BUYBOX1),"PASS full-wallet chest preview remains inspectable","FAIL full-wallet chest preview"))return true;phase=25;return false;}
 if(phase==25||phase==27){Box b;if(!check(!RailStory::find(TOUCH_FUNC_SHOP_IAP_CONFIRM,&b),"PASS insufficient reward headroom disables purchase before rolling","FAIL capped chest purchase remains enabled"))return true;capture(phase==25?"qa-purchase-full-wallet":"qa-purchase-one-over-headroom");hitDisabledPurchase();++phase;return false;}
 if(phase==26||phase==28){const long long headroom=ShopTreasure::LootFor(0).goldMax-ShopTreasure::Price(0),expected=phase==26?GOLD_MAX:GOLD_MAX-headroom+1;
  if(!check(robin.gold==expected&&boundaryInventory()==before&&!RewardPopup::open(),"PASS capped purchase tap never charges or grants items","FAIL capped chest mutates assets"))return true;
  setGold(phase==26?GOLD_MAX-headroom+1:GOLD_MAX-headroom);phase=phase==26?27:29;return false;}
 if(phase==29){Box b;if(!check(RailStory::find(TOUCH_FUNC_SHOP_IAP_CONFIRM,&b),"PASS exactly sufficient reward headroom enables purchase","FAIL exact reward headroom blocked"))return true;capture("qa-purchase-exact-headroom");beforePurchase=robin.gold;phase=8;return false;}
 return false;
}
