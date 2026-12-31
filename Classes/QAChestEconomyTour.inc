// Purchase/open/sell through real Core input; existing gear must be protected.
static bool chestEconomyTour(){
 static int phase=0,hold=0,round=0,attempts=0;static long long initial=0,before=0,rewardGold=0,saleGold=0,afterReveal=0;
 static std::set<int> oldIds;
 static bool quoteCaptured=false;
 if(hold>0){--hold;return false;}hold=24;
 const auto quote=[](){return EquipmentSaleQuote();};
 const auto check=[](bool ok,const char* pass,const char* fail){trace(ok?pass:fail);return ok;};
 if(phase==0){if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}if(!check(quote()==0,"PASS baseline has no sellable old equipment","FAIL economy tour would sell preexisting equipment"))return true;
  const auto pool=ShopBoxCandidates(0);double weights=0,resale=0;for(const auto& c:pool){ITEM it={};it.type=c.type;it.detail=c.detail;it.grade=GRADE_NORMAL;it.lv=1;weights+=c.weight;resale+=c.weight*EquipmentSaleUnitGold(&it);}
  const auto& rule=ShopTreasure::LootFor(0);const double expected=(rule.cardsMin+rule.cardsMax)*.5*resale/weights+rule.goldRate*.01*(rule.goldMin+rule.goldMax)*.5;
  char audit[160];snprintf(audit,sizeof(audit),"OBS runtime bronze expected gold and resale=%.3f price=%lld",expected,ShopTreasure::Price(0));trace(audit);
  if(!check(weights>0&&expected<ShopTreasure::Price(0),"PASS runtime loot tickets have negative expected currency profit","FAIL runtime loot tickets still create expected currency profit"))return true;
  initial=robin.gold;phase=1;return false;}
 if(phase==1){if(!tap(TOUCH_FUNC_SHOP)){if(popUpCnt&&tap(TOUCH_FUNC_POPUP_CLOSE)&&++attempts<10)return false;trace("FAIL shop navigation absent");return true;}attempts=0;trace("PASS actual shop navigation");phase=2;return false;}
 if(phase==2){if(getenv("CS_QA_DEBUG_CAP_BUYS")){
#if defined(_WIN32) && defined(_DEBUG)
   const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("/output/rail-story/")==std::string::npos||std::string(path).find("debug-boundary-account-")==std::string::npos){trace("FAIL cap probe requires an isolated debug fork");return true;}
   GetItem(ITEM_GOLD,0,0,0,GOLD_MAX-robin.gold,false);trace("DEBUG cap probe sets gold to GOLD_MAX before purchase; no inventory injection");
#else
   trace("FAIL cap debug unavailable outside Windows Debug");return true;
#endif
  }before=robin.gold;oldIds.clear();for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type!=EMPTY&&robin.inven[n].id>0)oldIds.insert(robin.inven[n].id);
  if(!check(tap(TOUCH_FUNC_SHOP_BUYBOX1),"PASS actual paid bronze preview opens","FAIL paid bronze input absent"))return true;phase=3;return false;}
 if(phase==3){if(!check(robin.gold==before&&tap(TOUCH_FUNC_SHOP_IAP_CONFIRM),"PASS bronze preview is free and purchase confirms through Core","FAIL bronze preview or confirmation"))return true;phase=4;return false;}
 if(phase==4){if(!RewardPopup::open()){trace("FAIL paid chest reward popup absent");return true;}rewardGold=0;int gear=0;for(const auto& e:RewardPopup::entries){if(e.type==ITEM_GOLD)rewardGold+=e.count;if(IsEquipItemType(e.type))gear+=e.count;}
  const long long price=ShopTreasure::Price(0);if(robin.gold!=before-price+rewardGold){char out[220];snprintf(out,sizeof(out),"OBS chest wallet mismatch before=%lld price=%lld announced_gold=%lld expected=%lld actual=%lld",before,price,rewardGold,before-price+rewardGold,robin.gold);trace(out);capture("qa-cap-chest-reward-mismatch");trace("FAIL chest economic transaction mismatch");return true;}trace("PASS purchase debit and committed gold reward match exactly");
  { // Every purchase audit must verify ownership, not just the gold delta.
   std::map<std::pair<int,int>,long long> expected,actual;
   for(const auto& e:RewardPopup::entries)if(IsEquipItemType(e.type))expected[{e.type,e.detail}]+=e.count;
   for(int n=0;n<GetMaxInven();++n){const ITEM& it=robin.inven[n];if(it.type!=EMPTY&&IsEquipItemType(it.type)&&!oldIds.count(it.id))actual[{it.type,it.detail}]+=it.count;}
   if(expected!=actual){for(const auto& e:expected){char out[180];snprintf(out,sizeof(out),"OBS reward quantity type=%d detail=%d announced=%lld actual_new=%lld",e.first.first,e.first.second,e.second,actual[e.first]);trace(out);}capture("qa-paid-gear-quantity-mismatch");trace("FAIL paid equipment ownership quantity differs from reward cards");return true;}
   trace("PASS paid equipment quantities match complete reward cards");
  }
  char out[220];snprintf(out,sizeof(out),"OBS paid bronze round=%d price=%lld reward_gold=%lld gear=%d cards=%d gold_after_grant=%lld",round+1,price,rewardGold,gear,(int)RewardPopup::entries.size(),robin.gold);trace(out);capture("qa-paid-bronze-granted");afterReveal=robin.gold;phase=5;return false;}
 if(phase==5){if(RewardPopup::open()){if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});else if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});else if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});return false;}
  if(!check(robin.gold==afterReveal,"PASS chest reveal never grants again","FAIL chest reveal duplicates gold"))return true;
  if(!tap(TOUCH_FUNC_COLLECTIONS)){if(popUpCnt&&tap(TOUCH_FUNC_POPUP_CLOSE)&&++attempts<10)return false;trace("FAIL inventory navigation absent");return true;}attempts=0;trace("PASS actual inventory navigation");phase=6;return false;}
 if(phase==6){saleGold=quote();if(!check(tap(TOUCH_FUNC_EQUIPTAB_SELL),"PASS purchased gear sale preview opens","FAIL purchased gear sale input"))return true;quoteCaptured=false;phase=7;return false;}
 if(phase==7){if(!quoteCaptured){quoteCaptured=true;char name[80];snprintf(name,sizeof(name),"qa-bronze-sale-quote-%02d",round+1);capture(name);return false;}const int command=saleGold>0?TOUCH_ALERT_ITEMSELL:TOUCH_ALERT_NO;if(!check(robin.gold==afterReveal&&tap(command),"PASS purchased gear sale or empty-quote cancellation through Core","FAIL purchased gear sale confirmation"))return true;phase=8;return false;}
 if(phase==8){if(!check(robin.gold==afterReveal+saleGold&&quote()==0,"PASS sale pays exact quote once","FAIL chest resale payout"))return true;
  for(int id:oldIds){bool found=false;for(int n=0;n<GetMaxInven();++n)found|=robin.inven[n].type!=EMPTY&&robin.inven[n].id==id;if(!found){trace("FAIL chest cycle removed a preexisting item");return true;}}
  char out[220];snprintf(out,sizeof(out),"OBS chest resale round=%d sale_gold=%lld round_net=%lld cumulative_net=%lld",round+1,saleGold,robin.gold-before,robin.gold-initial);trace(out);capture("qa-paid-bronze-resale");
  if(++round<5){phase=1;return false;}trace(robin.gold>initial?"OBS confirmed repeatable positive gold purchase-resale loop":"OBS sampled purchase-resale loop has no positive net");trace("PASS actual chest purchase and sale tour completes");return true;}
 return false;
}
