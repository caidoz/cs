// Equip genuinely owned upgrades for every hero slot through rendered Core targets.
// GetEquipValue is the same comparison used by the product's stronger-gear dot.
static bool earnedLoadoutTour(){
 static int phase=0,slot=0,index=-1,hold=0,scrolls=0,changes=0,entryWait=0,hero=0,selectedHero=-1,originalHero=-1;static long long identity=0,energy=0,stamp=0;static std::string before;
 if(stepVisibleDrag())return false;
 if(hold-->0)return false;hold=18;
 const auto check=[](bool ok,const char* pass,const char* fail){trace(ok?pass:fail);return ok;};
 const auto withoutEnergy=[](){std::string value=QAAccountSnapshot();size_t begin=value.find(',');begin=value.find(',',begin+1);const size_t end=value.find(',',begin+1);value.replace(begin+1,end-begin-1,"natural-energy");return value;};
 const auto unchanged=[&](){const long long now=MC_knlCurrentTimeStamp(),ticks=stamp>0&&now>=stamp?(now-stamp)/CastleEnergyRecoverySeconds():0;
  const long long expected=energy<GetInitHeart()?Min((long long)GetInitHeart(),energy+GetHeartAmount()*ticks):energy;
  return withoutEnergy()==before&&robin.heart==expected;};
 if(phase==0){
  if(CastleConstructionPresentationActive()){
   if(CastleCompletionScene::age>=19&&tap(1900000300))trace("OBS earned loadout acknowledged actual elapsed construction through Core input");
   return false;
  }
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}
  if(popUpCnt&&tap(TOUCH_FUNC_POPUP_CLOSE))return false;
  Box entry;if(!RailStory::find(TOUCH_FUNC_COLLECTIONS,&entry)){
   if(entryWait++==0){char line[200];snprintf(line,sizeof(line),"OBS loadout waits for real entry draw=%d menu=%d popups=%d title=%.2f departure=%.2f active=%d",drawHandle,curMenu,popUpCnt,titleLobbyClock,lobbyDepartureAge,active);trace(line);capture("qa-loadout-entry-wait");}
   if(entryWait>180){trace("FAIL full loadout inventory entry absent after real readiness wait");capture("qa-loadout-entry-blocked");return true;}
   return false;
  }
  originalHero=curHero;before=withoutEnergy();energy=robin.heart;stamp=robin.heartTimeStamp;
  if(getenv("CS_QA_LOOT_OWNER_AUDIT")){
   ITEM rewards[GACHA_MAX_REWARD_CARD];memcpy(rewards,boxCardItem[0],sizeof(rewards));const int count=boxCardItemCnt[0];const bool lucky=gachaLuckyBox;
   int owned=0,encounter=0;bool valid=true;for(int h=0;h<3;++h)if(IsGetHero(h))owned|=1<<h;
   for(int tier=0;tier<6;++tier){int offered=0;double total=0;for(const auto& c:ShopBoxCandidates(tier)){total+=c.chance;if(c.type>=ITEM_SWORD&&c.type<=ITEM_BOOTS){offered|=1<<(c.type%3);valid&=IsGetHero(c.type%3);}}valid&=offered==owned&&std::abs(total-100.)<.001;}
   for(int n=0;n<512;++n){valid&=GenerateEncounterBoxReward(BOX_REWARD0,0,0);for(int c=0;c<boxCardItemCnt[0];++c){const auto& it=boxCardItem[0][c];if(it.type>=ITEM_SWORD&&it.type<=ITEM_BOOTS){encounter|=1<<(it.type%3);valid&=IsGetHero(it.type%3);}}}
   memcpy(boxCardItem[0],rewards,sizeof(rewards));boxCardItemCnt[0]=count;gachaLuckyBox=lucky;
   if(!check(valid&&encounter==owned&&unchanged(),"PASS shop and encounter gear covers every owned hero without grants","FAIL owned hero loot coverage or assets"))return true;
  }
  if(!check(tap(TOUCH_FUNC_COLLECTIONS),"PASS Core opens earned full loadout inventory","FAIL full loadout inventory entry absent"))return true;
  phase=1;return false;
 }
 if(phase==1){
  while(hero<TOTALCHAR&&!IsGetHero(hero))++hero;
  if(hero>=TOTALCHAR){
   check(unchanged(),"PASS all earned loadout changes preserve wallet and every owned instance","FAIL loadout changes account ownership");
   char line[160];snprintf(line,sizeof(line),"OBS actual full loadout equipped_changes=%d hero=%d",changes,ao[PLAYER].type);trace(line);
   capture("qa-earned-full-loadout");phase=7;return false;
  }
  if(selectedHero!=hero){
   if(!check(tap(TOUCH_FUNC_SELECT_HERO+hero),"PASS Core selects owned hero for earned equipment","FAIL owned hero equipment selector absent"))return true;
   phase=6;return false;
  }
  if(slot>=TOTALEQUIP){char name[64];snprintf(name,sizeof(name),"qa-earned-hero-%d",hero);capture(name);char line[160];snprintf(line,sizeof(line),"PASS earned equipment inspected hero=%d changes_total=%d",hero,changes);trace(line);++hero;slot=0;return false;}
  index=-1;const ITEM& worn=ao[PLAYER].equip[slot];
  for(int n=0;n<GetMaxInven();++n){auto& it=robin.inven[n];if(it.type==EMPTY||!IsEquipItemType(it.type)||it.count<=0||it.lv<=0||itemEquipSlot[it.type]!=slot||!EquipCheck(&ao[PLAYER],&it))continue;
   if(worn.type!=EMPTY&&GetEquipValue(&it)<=GetEquipValue(const_cast<ITEM*>(&worn)))continue;
   if(index<0||GetEquipValue(&it)>GetEquipValue(&robin.inven[index]))index=n;
  }
  if(index<0){++slot;return false;}
  identity=robin.inven[index].id;scrolls=0;phase=2;return false;
 }
 if(phase==6){
  Box selector;
  if(!check(curHero==hero&&ao[PLAYER].type==hero&&curMenu==MENU_COLLECTIONS&&menuDepth==0&&RailStory::find(TOUCH_FUNC_SELECT_HERO+hero,&selector)&&unchanged(),"PASS selected equipment hero and assets match","FAIL equipment hero selection or assets"))return true;
  selectedHero=hero;phase=1;return false;
 }
 if(phase==7){
  if(curHero!=originalHero&&!check(tap(TOUCH_FUNC_SELECT_HERO+originalHero),"PASS Core restores original inspected hero","FAIL original hero selector absent"))return true;
  phase=8;return false;
 }
 if(phase==8){
  if(!check(curHero==originalHero&&ao[PLAYER].type==originalHero&&unchanged(),"PASS all owned heroes inspected with original hero and assets preserved","FAIL final hero or assets changed"))return true;
  trace("PASS actual earned full loadout completes");return true;
 }
 if(phase==2||phase==3){
  if(phase==2&&scY[MENU_COLLECTIONS]<=0)phase=3;
  Box box;
  if(phase==3&&RailStory::find(TOUCH_FUNC_ITEMDETAIL+index,&box)){
   if(!check(tap(TOUCH_FUNC_ITEMDETAIL+index),"PASS Core opens owned slot upgrade detail","FAIL earned loadout detail target"))return true;
   phase=4;return false;
  }
  if(++scrolls>100){trace("FAIL owned slot upgrade cannot be reached through visible inventory scrolling");return true;}
  bool found=false;for(int n=touchIndex-1;n>=0;--n)if(touchRect[n][4]>=TOUCH_FUNC_ITEMDETAIL&&touchRect[n][4]<TOUCH_FUNC_ITEMDETAIL+INVENTORY_COMMAND_RANGE){
   const Box b={touchRect[n][0],touchRect[n][1],touchRect[n][2],touchRect[n][3]};
   if(b.y-b.h/2>DY*.60f)continue;
   queueVisibleDrag(b,{b.x,b.y+(phase==2?120:-100)*DX/640,b.w,b.h});found=true;break;
  }
  if(!found){trace("FAIL inventory has no visible card to scroll for slot upgrade");return true;}return false;
 }
 if(phase==4){
  if(menuDepth!=1||menuItem!=index||!unchanged()){char line[220];snprintf(line,sizeof(line),"OBS full loadout detail depth=%d selected=%d expected=%d slot=%d id=%lld assets_equal=%d",menuDepth,menuItem,index,slot,identity,unchanged());trace(line);std::ofstream a(std::string(directory)+"loadout-before.txt"),b(std::string(directory)+"loadout-current.txt");a<<before;b<<withoutEnergy();}
  if(!check(menuDepth==1&&menuItem==index&&unchanged(),"PASS inspecting slot upgrade preserves exact account assets","FAIL slot detail opens wrong item or changes assets"))return true;
  char name[64];snprintf(name,sizeof(name),"qa-earned-hero-%d-slot-%02d",hero,slot);capture(name);
  if(!check(tap(TOUCH_FUNC_EQUIP_INVENTORY+index),"PASS Core equips actual earned slot upgrade","FAIL slot equip input absent"))return true;
  phase=5;return false;
 }
 if(phase==5){
  if(!check(ao[PLAYER].equip[slot].type!=EMPTY&&ao[PLAYER].equip[slot].id==identity&&unchanged(),"PASS actual slot equip retains owned identity quantity and wallet","FAIL slot equip loses identity quantity or wallet"))return true;
  ++changes;++slot;
  if(menuDepth)tap(TOUCH_FUNC_CLOSEALERT);
  phase=1;return false;
 }
 return false;
}
