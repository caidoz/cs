// This tour uses only the inventory earned by the ongoing QA account.
static bool equipmentTour(){
 static const int dwell=[](){const char* value=getenv("CS_QA_EQUIPMENT_HOLD_FRAMES");return value?std::max(0,std::min(1800,atoi(value))):0;}();
 static int listDwell=0,detailDwell=0;
 static int phase=0,hold=0,attempts=0,index=-1;static long long gold=0,quantity=0;static bool enhanceReady=false,equipped=false;static EquipmentMergePlan quote;
 static long long selectedId=0;
 if(dwell&&(phase==1||phase==3)){
  int& count=phase==1?listDwell:detailDwell;
  if(count<dwell){++count;if(count==dwell)trace((std::string("OBS isolated native equipment dwell completes screen=")+(phase==1?"list":"detail")+" frames="+std::to_string(count)).c_str());return false;}
 }
 if(selectedId)for(int i=0;i<GetMaxInven();++i)if(robin.inven[i].type!=EMPTY&&robin.inven[i].id==selectedId){index=i;break;}
 const auto stock=[](){long long total=0;for(int i=0;i<GetMaxInven();++i)if(robin.inven[i].type!=EMPTY)total+=std::max(0LL,(long long)robin.inven[i].count);return total;};
 if(hold>0){--hold;return false;}hold=24;
 const auto check=[](bool value,const char* pass,const char* fail){trace(value?pass:fail);return value;};
 if(phase==0){if(resumePromptOpen){trace("FAIL equipment tour must follow the completed saved sortie");return true;}if(!tap(TOUCH_FUNC_COLLECTIONS)){
  char state[256];snprintf(state,sizeof(state),"OBS equipment entry draw=%d menu=%d popups=%d dock=%d entry=%.2f title=%.2f departure=%.2f tutorial=%d targets=%d",drawHandle,curMenu,popUpCnt,MergeRouletteLobbyDockVisible(),lobbyUiEntryClock,titleLobbyClock,lobbyDepartureAge,gTutorialTouchFunc,touchIndex);trace(state);
  for(int i=0;i<touchIndex;++i){snprintf(state,sizeof(state),"OBS input command=%d rect=%d,%d,%d,%d",touchRect[i][4],touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]);trace(state);}
  capture("loss-equipment-entry");trace("FAIL equipment entry missing in actual lobby");return true;
 }++phase;return false;}
 if(phase==1){
  int ownedCrew=0,ownedGear=0;for(int i=0;i<GetMaxInven();++i)if(robin.inven[i].type!=EMPTY&&robin.inven[i].count>0){if(robin.inven[i].type==ITEM_CREW)++ownedCrew;else if(IsEquipItemType(robin.inven[i].type))++ownedGear;}char ledger[120];snprintf(ledger,sizeof(ledger),"OBS actual inventory owned_crew=%d owned_equipment=%d",ownedCrew,ownedGear);trace(ledger);
  if(!check(curMenu==MENU_COLLECTIONS&&popUpCnt>0,"PASS actual equipment dock opens owned inventory","FAIL equipment dock did not open"))return true;
  if(getenv("CS_QA_CAPTURE_MENUS"))capture("qa-equipment-list");
  for(int i=0;i<GetMaxInven();++i){const auto& it=robin.inven[i];if(it.type==ITEM_SWORD&&it.count>0&&(index<0||it.value>robin.inven[index].value))index=i;}
  if(index<0){trace("FAIL real starter weapon absent from owned equipment");return true;}selectedId=robin.inven[index].id;++phase;return false;
 }
 if(phase==2){
  Box item;if(!RailStory::find(TOUCH_FUNC_ITEMDETAIL+index,&item)){
   if(++attempts>16){trace("FAIL owned sword unreachable by real inventory scrolling");return true;}
   for(int i=0;i<touchIndex;++i)if(touchRect[i][4]>=TOUCH_FUNC_ITEMDETAIL&&touchRect[i][4]<TOUCH_FUNC_ITEMDETAIL+INVENTORY_COMMAND_RANGE&&touchRect[i][1]<DY/2){const Box b={touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]};MergeTutorial::dragBox(b,{b.x,b.y-100*DX/640,b.w,b.h});break;}return false;
  }
  gold=robin.gold;quantity=stock();tap(TOUCH_FUNC_ITEMDETAIL+index);++phase;return false;
 }
 if(phase==3){if(!check(menuDepth==1&&menuItem==index&&robin.gold==gold&&stock()==quantity,"PASS actual equipment details inspect without spending","FAIL equipment details mutate or target wrong item"))return true;capture("qa-equipment-details");++phase;return false;}
 if(phase==4){
  equipped=ao[PLAYER].equip[EQUIP_WEAPON].id==robin.inven[index].id;
  if(!equipped)tap(TOUCH_FUNC_EQUIP_INVENTORY+index);++phase;return false;
 }
 if(phase==5){
  if(!check(ao[PLAYER].equip[EQUIP_WEAPON].id==robin.inven[index].id&&robin.gold==gold,"PASS actual earned weapon equips without currency charge","FAIL actual equipment equip"))return true;
  if(menuDepth==0){tap(TOUCH_FUNC_ITEMDETAIL+index);return false;}
  enhanceReady=EquipmentEnhanceReady(&robin.inven[index]);char line[200];snprintf(line,sizeof(line),"OBS enhance owned_gold=%lld hammer=%lld hammer_cost=%lld gold_cost=%lld affordable=%d",robin.gold,robin.hammer,EquipmentEnhanceCost(&robin.inven[index]),EquipmentEnhanceGold(&robin.inven[index]),enhanceReady);trace(line);
  if(!enhanceReady){Box enabled;check(!RailStory::find(TOUCH_FUNC_ITEM_UPGRADE,&enabled),"PASS unaffordable enhancement has no enabled input","FAIL unaffordable enhancement accepts input");}
  ++phase;return false;
 }
 if(phase==6){
  Box button;if(!check(RailStory::find(EquipmentUnequipCommand,&button),"PASS worn equipment exposes an actual unequip action","FAIL equipped item has no unequip action"))return true;
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core){trace("FAIL Core unavailable");return true;}
  cocos2d::Touch input;input.setTouchInfo(994,button.x+button.w/2,DY-button.y+button.h/2);core->onTouchBegan(&input,nullptr);
  check(ao[PLAYER].equip[EQUIP_WEAPON].type!=EMPTY,"PASS unequip pointer down does not mutate equipment","FAIL unequip happens on pointer down");core->onTouchEnded(&input,nullptr);phase=12;return false;
 }
 if(phase==12){if(!check(ao[PLAYER].equip[EQUIP_WEAPON].type==EMPTY&&stock()==quantity&&robin.gold==gold,"PASS actual unequip clears worn copy without losing owned item or gold","FAIL unequip loses inventory or leaves stale worn state"))return true;capture("qa-actual-unequip");tap(TOUCH_FUNC_EQUIP_INVENTORY+index);phase=13;return false;}
 if(phase==13){if(!check(ao[PLAYER].equip[EQUIP_WEAPON].id==robin.inven[index].id&&stock()==quantity&&robin.gold==gold,"PASS actual re-equip restores same item without duplication","FAIL re-equip after removal"))return true;tap(TOUCH_FUNC_CLOSEALERT);phase=7;return false;}
 if(phase==7){
  if(!check(menuDepth==0,"PASS equipment detail X closes back to inventory","FAIL equipment close"))return true;
  quote=BuildEquipmentMergePlan();gold=robin.gold;quantity=stock();tap(TOUCH_FUNC_EQUIPTAB_MERGE);++phase;return false;
 }
 if(phase==8){
  Box close;if(!check(RailStory::find(1900000300,&close)&&robin.gold==gold&&stock()==quantity,"PASS batch merge opens real quote without spending","FAIL merge preview spends or missing popup"))return true;
  char line[180];snprintf(line,sizeof(line),"OBS actual merge recipes=%d gold=%lld materials=%d/%d/%d ready=%d",(int)quote.steps.size(),quote.gold,quote.materials[0],quote.materials[1],quote.materials[2],quote.ready);trace(line);capture("qa-actual-merge-quote");
  tap(1900000300);++phase;return false;
 }
 if(phase==9){
  Box button;if(!check(!RailStory::find(1900000300,&button)&&robin.gold==gold&&stock()==quantity,"PASS merge X cancels without spending or consuming cards","FAIL merge cancellation mutates inventory or stays open"))return true;
  if(!check(!RailStory::find(TOUCH_FUNC_EQUIPTAB_SELL,&button)&&!RailStory::find(TOUCH_ALERT_ITEMSELL,&button),"PASS permanent inventory exposes no sale or sale confirmation input","FAIL retired equipment sale action is visible"))return true;
  if(getenv("CS_QA_EXECUTE_MERGE")){phase=15;return false;}trace("PASS real earned equipment tour completes");return true;
 }
 static std::vector<ITEM> expectedMerge;static int materialBefore[3]={};static std::vector<std::pair<int,unsigned long long>> unownedBefore;
 if(phase==15){quote=BuildEquipmentMergePlan();if(!quote.ready){trace("OBS actual owned equipment has no affordable merge; no resources injected");trace("PASS real earned equipment tour completes");return true;}
  gold=robin.gold;expectedMerge.resize(GetMaxInven());for(int n=0;n<GetMaxInven();++n)expectedMerge[n]=robin.inven[n];
  unownedBefore.clear();for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type!=EMPTY&&robin.inven[n].count<=0)unownedBefore.push_back({n,EquipmentSalvageFingerprint(&robin.inven[n])});
  for(const auto& op:quote.steps){expectedMerge[op.indices[0]]=op.output;for(int k=1;k<(int)op.indices.size();++k)expectedMerge[op.indices[k]].type=EMPTY;}
  materialBefore[0]=GetItemCount(ITEM_IRON,5,0);materialBefore[1]=GetItemCount(ITEM_IRON,6,0);materialBefore[2]=GetItemCount(ITEM_ESSENCE,18,0);
  tap(TOUCH_FUNC_EQUIPTAB_MERGE);phase=16;return false;
 }
 if(phase==16){if(!check(robin.gold==gold&&tap(1900000301),"PASS real merge confirmation receives Core release","FAIL actual merge confirmation absent"))return true;phase=17;return false;}
 if(phase==17){bool ok=robin.gold==gold-quote.gold;const int after[]={GetItemCount(ITEM_IRON,5,0),GetItemCount(ITEM_IRON,6,0),GetItemCount(ITEM_ESSENCE,18,0)};for(int m=0;m<3;++m)ok=ok&&materialBefore[m]-after[m]==quote.materials[m];
  int expectedCount=0,actualCount=0;for(int n=0;n<(int)expectedMerge.size();++n){const auto& e=expectedMerge[n];if(e.type==EMPTY||!IsEquipItemType(e.type)||e.count<=0)continue;++expectedCount;const auto& actual=robin.inven[n];ok=ok&&actual.type==e.type&&actual.id>0&&actual.detail==e.detail&&actual.grade==e.grade&&actual.lv==e.lv&&actual.cooldown==e.cooldown&&actual.count==e.count;}
  for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type!=EMPTY&&IsEquipItemType(robin.inven[n].type)&&robin.inven[n].count>0)++actualCount;
  for(const auto& entry:unownedBefore)ok=ok&&EquipmentSalvageFingerprint(&robin.inven[entry.first])==entry.second;
  char audit[160];snprintf(audit,sizeof(audit),"OBS merge ownership expected=%d actual=%d preserved_zero_rows=%d gold_delta=%lld quote=%lld",expectedCount,actualCount,(int)unownedBefore.size(),gold-robin.gold,quote.gold);trace(audit);
  ok=ok&&expectedCount==actualCount;check(ok,"PASS earned inventory merge matches quoted costs and complete sequential outputs","FAIL real merge differs from quote or consumes unrelated gear");capture("qa-earned-merge-complete");trace("PASS real earned equipment tour completes");return true;
 }
 return false;
}
