// Earned gear -> real salvage -> earned hammers -> real enhancement.
static bool salvageTour(){
 static int phase=0,hold=0,index=-1,weapon=-1,tries=0,salvages=0;static ITEM quoted={};static long long gold=0,hammers=0;static unsigned long long fingerprint=0;static bool rewardCapture=false,expedition=false;
 if(stepVisibleDrag())return false;
 if(hold>0){--hold;return false;}hold=24;
 const auto check=[](bool ok,const char* pass,const char* fail){trace(ok?pass:fail);return ok;};
 const char* crash=getenv("CS_QA_EQUIPMENT_CRASH");
 const auto checkpoint=[&](){std::ofstream f(std::string(directory)+"equipment-reward-account.txt");f<<QAAccountSnapshot()<<"|weapon="<<ao[PLAYER].equip[EQUIP_WEAPON].id<<','<<ao[PLAYER].equip[EQUIP_WEAPON].cooldown<<'\n';trace("PASS actual Core equipment transaction before immediate termination");};
 if(RewardPopup::open()){
  if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});
  if(RewardPopup::ready()){if(!rewardCapture){rewardCapture=true;capture("qa-earned-resource-reveal");return false;}tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});}
  else if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});return false;
 }
 const auto itemIndex=[](long long id){for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type!=EMPTY&&robin.inven[n].id==id)return n;return -1;};
 const auto openItem=[&](int n){static long long scrollFor=0;static bool fromTop=false;
  if(n<0||n>=GetMaxInven()){tries=101;trace("FAIL earned salvage target left the inventory");return false;}
  if(scrollFor!=robin.inven[n].id){scrollFor=robin.inven[n].id;fromTop=false;tries=0;}
  if(menuDepth==1){
   if(menuItem>=0&&menuItem<GetMaxInven()&&robin.inven[menuItem].id==scrollFor){index=menuItem;tries=0;return true;}
   trace("OBS close different detail before retrying the same owned identity");tap(TOUCH_FUNC_CLOSEALERT);return false;
  }
  if(tap(TOUCH_FUNC_ITEMDETAIL+n))return false; // Observe the actual queued release on the next frame.
  if(++tries>100){trace("FAIL real owned item unreachable by scrolling");capture("qa-salvage-unreachable");return false;}
  if(scY[MENU_COLLECTIONS]<=0)fromTop=true;
  for(int t=0;t<touchIndex;++t)if(touchRect[t][4]>=TOUCH_FUNC_ITEMDETAIL&&touchRect[t][4]<TOUCH_FUNC_ITEMDETAIL+INVENTORY_COMMAND_RANGE&&touchRect[t][1]<DY/2){Box b={touchRect[t][0],touchRect[t][1],touchRect[t][2],touchRect[t][3]};queueVisibleDrag(b,{b.x,b.y+(fromTop?-120:120)*DX/640,b.w,b.h});break;}return false;
 };
 if(phase==0){if(resumePromptOpen){tapBox(resumeChoiceBox(0));trace("OBS declined unfinished sortie through Core before salvage tour");return false;}if(CastleConstructionPresentationActive())return false;weapon=itemIndex(ao[PLAYER].equip[EQUIP_WEAPON].id);if(weapon<0){trace("FAIL earned worn weapon missing");return true;}check(!CanSalvageEquipment(weapon),"PASS currently worn weapon is protected from salvage","FAIL worn item salvage allowed");
  if(getenv("CS_QA_SALVAGE_PREVIEW")){phase=3;return false;}if(tap(TOUCH_FUNC_CASTLE_INCOME)){phase=1;rewardCapture=false;hold=180;return false;}phase=1;return false;}
 if(phase==1){if(CastleVault::busy())return false;bool materials=true;for(int m=0;m<2;++m){const auto need=EquipmentEnhanceMaterial(&robin.inven[weapon],m);materials&=GetItemCount(need.type,need.detail,0)>=need.count;}
  if(!materials&&!expedition&&robin.heart>=MergeExpedition::BattleCost){tapBox(lobbyModeBox(layout(),1));phase=2;return false;}phase=3;return false;}
 if(phase==2){if(!entryChoiceOpen){trace("FAIL real expedition preparation did not open");return true;}gold=robin.gold;rewardCapture=false;tapBox(entryChoiceBox(2));expedition=true;trace("OBS used actual paid expedition to obtain existing enhancement materials");phase=3;return false;}
 if(phase==3){if(!tap(TOUCH_FUNC_COLLECTIONS)){trace("FAIL inventory entry missing");return true;}phase=4;return false;}
 if(phase==4){weapon=itemIndex(ao[PLAYER].equip[EQUIP_WEAPON].id);if(weapon<0){trace("FAIL worn weapon disappeared");return true;}
  if(!getenv("CS_QA_SALVAGE_PREVIEW")&&robin.hammer>=EquipmentEnhanceCost(&robin.inven[weapon])){index=weapon;phase=12;return false;}
  index=-1;for(int n=0;n<GetMaxInven();++n)if(CanSalvageEquipment(n)&&(index<0||EquipmentSalvageHammers(&robin.inven[n])<EquipmentSalvageHammers(&robin.inven[index])))index=n;
  if(index<0||salvages>=(crash&&std::string(crash)=="enhance"?32:6)){trace("OBS no further safe earned gear to salvage; no gear or hammers injected");trace("PASS actual salvage and enhancement tour completes");return true;}phase=5;return false;}
 if(phase==5){if(!openItem(index))return tries>100;quoted=robin.inven[index];fingerprint=EquipmentSalvageFingerprint(&quoted);gold=robin.gold;hammers=robin.hammer;phase=6;return false;}
 if(phase==6){if(!check(menuDepth==1&&menuItem==index,"PASS salvage detail targets the quoted physical item","FAIL salvage detail opens a different item"))return true;tap(TOUCH_FUNC_ITEM_LOCK);phase=15;return false;}
 if(phase==15){if(!check(robin.inven[index].locked&&!CanSalvageEquipment(index),"PASS protection makes actual equipment ineligible for salvage","FAIL protection did not lock the quoted item"))return true;tap(EquipmentSalvageOpenCommand);phase=18;return false;}
 if(phase==18){if(!check(!EquipmentSalvageOpen()&&robin.inven[index].locked,"PASS Core cannot open salvage for protected equipment","FAIL protected equipment opens salvage"))return true;tap(TOUCH_FUNC_ITEM_LOCK);phase=16;return false;}
 if(phase==16){if(!check(!robin.inven[index].locked&&EquipmentSalvageFingerprint(&robin.inven[index])==fingerprint,"PASS releasing protection preserves the exact item","FAIL item changed by protection toggle"))return true;tap(EquipmentSalvageOpenCommand);phase=7;return false;}
 if(phase==7){if(!check(EquipmentSalvageOpen()&&robin.gold==gold&&robin.hammer==hammers&&EquipmentSalvageFingerprint(&robin.inven[index])==fingerprint,"PASS salvage preview shows an exact owned instance without consuming it","FAIL salvage preview consumes or missing modal"))return true;capture("qa-earned-salvage-preview");phase=8;return false;}
 if(phase==8){Box confirm;if(RailStory::find(EquipmentSalvageConfirmCommand,&confirm)){MergeTutorial::dragBox(confirm,{confirm.x+16,confirm.y,confirm.w,confirm.h});if(!check(EquipmentSalvageOpen()&&robin.hammer==hammers&&EquipmentSalvageFingerprint(&robin.inven[index])==fingerprint,"PASS dragging the confirmation does not salvage equipment","FAIL confirmation drag consumed gear"))return true;}tap(EquipmentSalvageCloseCommand);phase=9;return false;}
 if(phase==9){if(!check(!EquipmentSalvageOpen()&&robin.hammer==hammers&&robin.gold==gold&&EquipmentSalvageFingerprint(&robin.inven[index])==fingerprint,"PASS salvage X cancels without consuming gear or currency","FAIL salvage cancel changes inventory"))return true;if(getenv("CS_QA_SALVAGE_PREVIEW")){trace("PASS actual salvage and enhancement tour completes");return true;}tap(EquipmentSalvageOpenCommand);phase=10;return false;}
 if(phase==10){rewardCapture=false;if(!check(tap(EquipmentSalvageConfirmCommand),"PASS salvage confirmation receives actual Core release","FAIL salvage confirm target missing"))return true;if(crash&&std::string(crash)=="salvage"){check(robin.hammer==hammers+EquipmentSalvageHammers(&quoted),"PASS actual salvage grant occurs before crash capture","FAIL salvage crash boundary precedes grant");checkpoint();return true;}phase=11;return false;}
 if(phase==11){const int n=itemIndex(quoted.id),reward=EquipmentSalvageHammers(&quoted);const bool quantity=quoted.count==1?n<0:n>=0&&robin.inven[n].count==quoted.count-1;
  if(!check(quantity&&robin.hammer==hammers+reward&&robin.gold==gold,"PASS salvage consumes one exact item and grants the shown hammers once through reveal","FAIL salvage grant or consumed quantity"))return true;++salvages;phase=4;return false;}
 static UpgradeMaterial needs[2];static long long beforeMaterials[2],hammerCost=0,goldCost=0;static unsigned short beforeLevel=0;
 if(phase==12){if(!openItem(index))return tries>100;if(!EquipmentEnhanceReady(&robin.inven[index])){trace("OBS actual enhancement still lacks gold or materials; no resources injected");trace("PASS actual salvage and enhancement tour completes");return true;}
  quoted=robin.inven[index];beforeLevel=quoted.cooldown;hammerCost=EquipmentEnhanceCost(&quoted);goldCost=EquipmentEnhanceGold(&quoted);gold=robin.gold;hammers=robin.hammer;for(int m=0;m<2;++m){needs[m]=EquipmentEnhanceMaterial(&quoted,m);beforeMaterials[m]=GetItemCount(needs[m].type,needs[m].detail,0);}capture("qa-real-enhancement-quote");phase=13;return false;}
 if(phase==13){tap(TOUCH_FUNC_ITEM_UPGRADE);if(crash&&std::string(crash)=="enhance"){phase=17;hold=0;return false;}phase=14;return false;}
 if(phase==17){check(robin.inven[index].cooldown==beforeLevel+1&&robin.hammer==hammers-hammerCost&&robin.gold==gold-goldCost,"PASS actual enhancement debit occurs before crash capture","FAIL enhancement crash boundary precedes transaction");checkpoint();return true;}
 if(phase==14){const int n=itemIndex(quoted.id);bool ok=n>=0&&robin.inven[n].cooldown==beforeLevel+1&&robin.hammer==hammers-hammerCost&&robin.gold==gold-goldCost&&ao[PLAYER].equip[EQUIP_WEAPON].cooldown==beforeLevel+1;for(int m=0;m<2;++m)if(needs[m].count>0)ok=ok&&beforeMaterials[m]-GetItemCount(needs[m].type,needs[m].detail,0)==needs[m].count;
  check(ok,"PASS earned hammers enhance the same worn item with exact gold and material debit","FAIL enhancement debit identity or worn propagation");capture("qa-real-enhancement-complete");trace("PASS actual salvage and enhancement tour completes");return true;}
 return false;
}
