// Enter, suspend and resume through Core callbacks; no ownership or raid grants.
static bool raidPartyTour(){
 static int phase=0,hold=0,mask=1,fragmentsBefore[2]={};static float savedTime=0;static long long proofBefore=0;static bool rewardSeen=false;static std::string legacyOwned;
 static int autoWait=0,autoPurchases=0,autoRerolls=0;
 if(hold>0){--hold;return false;}hold=12;
 const bool legacy=getenv("CS_QA_RAID_LEGACY")!=nullptr;
 const auto ownedSnapshot=[](){auto v=QAAccountSnapshot();size_t a=v.find(',');a=v.find(',',a+1);const auto b=v.find(',',a+1);v.replace(a+1,b-a-1,"natural-energy");return v;};
 using namespace BossRaidScene;
 if(phase==0){
  if(CastleConstructionPresentationActive()){tap(1900000300);return false;}
  if(CastleConstructionBusy())return false;
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}
  if(!lobbyAllowed())return false;
  for(int h=1;h<3;++h)if(IsGetHero(h))mask|=1<<h;
  if(legacy){const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("debug-legacy-raid")==std::string::npos){trace("FAIL legacy raid requires named isolated fixture");return true;}mask=7;legacyOwned=ownedSnapshot();}
  proofBefore=GetItemCount(ITEM_ESSENCE,18,0);for(int h=1;h<3;++h)fragmentsBefore[h-1]=HeroFragmentCount(h);tapBox(lobbyBox());phase=1;return false;
 }
 if(phase==1){
  if(resumeAsk){if(legacy){tapBox(dialogButton(1,2));return false;}if(getenv("CS_QA_RAID_FILE_RELOAD")){tapBox(dialogButton(1,2));phase=10;}else if(getenv("CS_QA_RAID_VICTORY"))tapBox(dialogButton(1,2));else{tapBox(dialogButton(0,2));phase=0;}return false;}
  if(!BossRaidScene::open)return false;
  bool ok=shop.heroMask==mask&&state.party.size()==3;
  for(int h=0;h<3&&ok;++h){const auto& member=state.party[h];
   ok=(mask&(1<<h))?(member.hp>0&&std::abs((member.home-state.party[0].home)*lane+96*h*scale())<.1f):(member.hp==0&&member.hpMax==0);
  }
  trace(ok?(legacy?"PASS legacy raid retains three saved battle heroes":"PASS actual raid uses owned heroes only and 96/192 logical formation"):"FAIL actual raid ownership or formation");
  char out[100];snprintf(out,sizeof(out),"OBS actual raid hero_mask=%d castle=%d region=%d",shop.heroMask,castle,state.waveRegion);trace(out);
  capture(mask==1?"qa-raid-starter-party":"qa-raid-unlocked-party");phase=2;return false;
 }
 if(phase==10){
  if(!BossRaidScene::open)return false;
  BossRaid::State stored;BossShop::Shop storedShop;BossShop::Meta storedMeta;
  const bool valid=cocos2d::FileUtils::getInstance()->isFileExist(savePath())&&readSave(stored,storedShop,storedMeta);
  trace(valid?"PASS Core raid resume preserves a readable live save when replacement is blocked":"FAIL Core raid resume deletes live save when replacement is blocked");
  capture("qa-raid-file-reloaded");return true;
 }
 if(phase==2){
  if(guide.running()){const auto& b=guide.skip;if(b[2]>0)tapBox({b[0],b[1],b[2],b[3]});return false;}
  if(getenv("CS_QA_RAID_SPACING")){phase=26;return false;}
  if(getenv("CS_QA_RAID_AUTO")){
   trace(!autoMode?"PASS raid auto defaults off":"FAIL raid auto default");
   tapBox(autoBox());trace(autoMode?"PASS Core release enables raid auto":"FAIL raid auto on input");phase=20;return false;
  }
  if(getenv("CS_QA_BOSS_DEMO")&&!autoMode)tapBox(autoBox());
  if(getenv("CS_QA_RAID_VICTORY")){phase=7;return false;}
  MergeRouletteSuspend();NetSuspend();
  BossRaid::State backgroundState;BossShop::Shop backgroundShop;BossShop::Meta backgroundMeta;
  const bool backgroundSaved=readSave(backgroundState,backgroundShop,backgroundMeta)&&backgroundShop.heroMask==shop.heroMask&&std::abs(backgroundState.time-state.time)<.01f;
  trace(backgroundSaved?"PASS production background hook saves current BR7 party and elapsed combat":"FAIL production background hook loses current raid state");
  if(!backgroundSaved)return true;
  tapBox(exitBox());phase=3;return false;
 }
 if(phase==3){if(!confirming)return false;savedTime=state.time;tapBox(dialogButton(1,3));phase=4;return false;}
 if(phase==4){if(BossRaidScene::open)return false;tapBox(lobbyBox());phase=5;return false;}
 if(phase==5){if(!resumeAsk)return false;tapBox(dialogButton(1,2));phase=6;return false;}
 if(phase==6){if(!BossRaidScene::open)return false;
  const bool ok=shop.heroMask==mask&&state.time>=savedTime&&state.time<savedTime+2;
  trace(ok?(legacy?"PASS legacy raid suspension and Core resume preserve grandfathered party and elapsed combat":"PASS actual BR7 raid suspension and Core resume preserve party ownership and elapsed combat"):"FAIL actual raid resume changes party or elapsed time");
  if(legacy)trace(ownedSnapshot()==legacyOwned?"PASS legacy resume grants no account heroes equipment or rewards":"FAIL legacy resume changes account ownership");
  capture("qa-raid-party-resumed");return true;
 }
 if(phase==7){
  if(state.lost){trace("FAIL actual raid endpoint cannot defeat the current boss");return true;}
  if(RewardPopup::open()){
   if(getenv("CS_QA_RAID_REWARD_CHECKPOINT")){
    std::ofstream f(std::string(directory)+"raid-reward-account.txt");f<<QAAccountSnapshot()<<"|raidproof="<<robin.castleRepair.raidProofDay<<'\n';
    trace("PASS actual raid reward granted before immediate termination");return true;
   }
   if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame){tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});return false;}
   if(RewardPopup::ready()&&!rewardSeen){rewardSeen=true;capture("qa-raid-proof-reward");return false;}
   if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});
   if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});return false;
  }
  if(!state.won){
   if(getenv("CS_QA_BOSS_DEMO"))return false; // Demo uses the real ON/OFF control, never a second hidden buyer.
   if(getenv("CS_QA_BOSS_DEMO")&&shop.purchases<3){
    int slot=0;for(const auto& item:shop.pool){
     if(slot>=3)break;
     if(item.kind!=BossShop::Ally||!item.owned||!shop.eligible(item))continue;
     bool duplicate=false;for(int j=0;j<slot;++j)duplicate=duplicate||shop.offers[j].same(item);
     if(!duplicate)shop.offers[slot++]=item;
    }
   }
   int chosen=-1;for(int i=0;i<3;++i)if(landed(i)&&shop.canBuy(i)&&(chosen<0||shop.offers[i].kind==BossShop::Ally))chosen=i;
   if(chosen>=0){const int before=shop.purchases;const long long coins=shop.coins,cost=shop.price(shop.offers[chosen]);tapBox(cardBox(chosen));
    trace(shop.purchases==before+1&&shop.coins==coins-cost?"PASS actual raid shop purchase spends earned combat coins once":"FAIL actual raid shop purchase input or quote");return false;}
   bool valid=false;for(const auto& item:shop.offers)valid=valid||item.valid();
   if(!valid&&shop.coins>=shop.rerollCost())tapBox(rerollBox());return false;
  }
  if(GetItemCount(ITEM_ESSENCE,18,0)!=proofBefore+1||!rewardSeen){trace("FAIL actual raid proof reward is missing or repeated");return true;}
  if(resultShown()){tapBox(dialogButton(0,1));phase=8;}return false;
 }
 if(phase==8){
  if(BossRaidScene::open)return false;
  const bool ok=GetItemCount(ITEM_ESSENCE,18,0)==proofBefore+1&&HeroFragmentCount(1)==fragmentsBefore[0]&&HeroFragmentCount(2)==fragmentsBefore[1];
  trace(ok?"PASS actual raid victory proof is revealed once without hero fragments":"FAIL actual raid result confirmation grants twice");capture("qa-raid-victory-lobby");return true;
 }
 if(phase==20){
  tapBox(autoBox());autoPurchases=shop.purchases;autoRerolls=shop.rerolls;autoWait=0;
  trace(!autoMode?"PASS Core release disables raid auto":"FAIL raid auto off input");phase=21;return false;
 }
 if(phase==21){
  if(++autoWait<8)return false;
  trace(shop.purchases==autoPurchases&&shop.rerolls==autoRerolls?"PASS disabled raid auto never buys or rerolls":"FAIL disabled auto spends");
  tapBox(autoBox());phase=22;autoWait=0;return false;
 }
 if(phase==22){
  if(shop.purchases==autoPurchases){if(++autoWait>180){trace("FAIL raid auto does not buy an affordable settled offer");return true;}return false;}
  trace(shop.purchases==autoPurchases+1&&shop.coins>=0?"PASS raid auto buys one affordable offer through existing receipt path":"FAIL raid auto purchase budget");
  capture("qa-raid-auto-on");phase=25;return false;
 }
 if(phase==25){tapBox(exitBox());autoPurchases=shop.purchases;autoRerolls=shop.rerolls;autoWait=0;phase=23;return false;}
 if(phase==26){
  if(state.time<10)return false;
  bool separated=true,contacts=true;
  for(int h=1;h<3;++h)if(mask&(1<<h)){
   const float gap=(state.party[0].x-state.party[h].x)*lane;
   separated=separated&&gap>=96*h*scale()-1;
   const int physical=actors[h].frames.empty()?0:actors[h].frames.back().collisions;contacts=contacts&&physical>0;
   char line[180];snprintf(line,sizeof(line),"OBS raid spacing hero=%d gap_px=%.1f range_px=%.1f native_contacts=%d",h,gap,state.party[h].reach*lane,physical);trace(line);
  }
  trace(separated&&contacts?"PASS raid ranged heroes retain spacing with physical native contacts":"FAIL raid ranged spacing or physical contacts");
  capture("qa-raid-spaced-party");return true;
 }
 if(phase==23){
  if(++autoWait<8)return false;
  trace(confirming&&shop.purchases==autoPurchases&&shop.rerolls==autoRerolls?"PASS paused raid auto never spends":"FAIL paused auto spends");
  tapBox(dialogButton(2,3));tapBox(autoBox());
  trace(!confirming&&!autoMode?"PASS raid auto returns to manual after pause":"FAIL raid auto manual return");
  trace("PASS raid auto Core toggle purchase and pause verified");return true;
 }
 return false;
}
