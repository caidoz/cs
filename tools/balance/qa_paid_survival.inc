// Included exclusively by the separate paid-survival QA overlay.
// Assumed entitlements are fixtures, never store receipts or production grants.
bool QAPaidDestroyRoom(int part);
static void QAPaidTrace(const std::string& line){RailStoryReview::trace(line.c_str());}
bool QAPaidScenarioFrame(){
 if(!getenv("CS_QA_PAID_SURVIVAL"))return false;
 if(!QANativeClock::state().running)return false;
 static bool done=false,exposed=false;static int hold=0,claims=0;
 if(done)return true;
 if(robin.railStory!=RailStoryModel::Complete)return false;
 if(!NetLoginUsesLocalData())std::abort();
 const std::string path=getenv("CS_QA_ACCOUNT_PATH")?getenv("CS_QA_ACCOUNT_PATH"):"";
 if(path.find("/f2p-native-paid-")==std::string::npos)std::abort();
 if(QAF2PCommonModal())return true;
 if(hold-->0)return true;hold=30;
 if(getenv("CS_QA_PAID_SETUP")){
  // Catalog assumptions, only once in this isolated fresh account.
  const int season=SeasonPass::id(MC_knlCurrentTimeStamp());
  const bool basicOnly=getenv("CS_QA_PAID_STARTER_GROWTH_ONLY")!=nullptr;
  if(!basicOnly)for(int p=0;p<3;++p)robin.progressionOwned[p]=season;
  if(getenv("CS_QA_PAID_STARTER")&&!robin.progression[29]){robin.coin+=2000;robin.heart+=300;robin.progression[29]=1;}
  if(getenv("CS_QA_PAID_GROWTH"))robin.progressionOwned[3]=1;
  // The requested top expansion assumes the three prerequisite gem purchases.
  // Their 26,000-gem cost is recorded as external scenario spend, never wallet income.
  if(!basicOnly){robin.progression[Progression::Grid]=3;robin.progressionOwned[6]=1;}
  SaveGame();NetCheckpoint();QAPaidTrace(basicOnly?"FIXTURE assumed starter and captain growth packs only; no passes or grid expansion; no store receipt fabricated":"FIXTURE assumed paid catalog entitlements; maximum36 cells; prerequisite26000 gems externally financed; no store receipt fabricated");
  QAPaidTrace("DONE rail story review");QANativeClock::freeze();done=true;return true;
 }
 CastleRepairUpdate();
 if(!exposed){
  exposed=true;const int attacks=getenv("CS_QA_PAID_DAMAGE_COUNT")?atoi(getenv("CS_QA_PAID_DAMAGE_COUNT")):0;
  for(int n=0;n<attacks;++n){
   int chosen=-1;long long worst=-1;
   const int rooms=CastleMenuModel::ActualRoomCount(robin.castle);
   for(int r=0;r<rooms;++r){const int lv=CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,r);if(lv<=0||robin.castleRepair.damage[r])continue;
    auto copy=robin.castleRepair;copy.damage[r]=100;const int cost=CastleRepair::price(copy,r,lv);if(cost>worst){chosen=r;worst=cost;}}
   if(chosen<0){QAPaidTrace("OBS incoming destruction has no healthy built room candidate");break;}
   const auto old=robin.gold;const long long loot=std::min(robin.gold/10,1500LL*(robin.castle+1));
   if(!QAPaidDestroyRoom(chosen)){QAPaidTrace("FAIL server-equivalent room destruction rejected");QANativeClock::freeze();done=true;return true;}
   robin.gold-=loot;SaveGame();NetCheckpoint();
   QAPaidTrace("OBS assumed incoming defeat room="+std::to_string(chosen)+" damage=100 loot="+std::to_string(loot)+" gold_before="+std::to_string(old));
  }
 }
 // Real repair transaction; never shorten its deadline or invent gold.
 if(!CastleRepairBusy())for(int r=0;r<CastleRepair::Parts;++r)if(robin.castleRepair.damage[r]){
  const auto gold=robin.gold;
  if(CastleStartRepair(r))QAPaidTrace("OBS actual repair started room="+std::to_string(r)+" debit="+std::to_string(gold-robin.gold)+" until="+std::to_string(robin.castleRepair.until[r]));
  else QAPaidTrace("OBS repair gold gate room="+std::to_string(r)+" gold="+std::to_string(robin.gold));
  break;
 }
 // Use the existing claim transaction, including eligibility, claim bits,
 // native reward reveal and checkpoint. Direct navigation is QA-only.
 for(int p=0;p<3;++p)for(int t=0;t<Progression::Tiers;++t)
  if(Progression::canClaim(SeasonPass::progress(robin.progression,p,MC_knlCurrentTimeStamp()),robin.progression[Progression::PaidClaims+p],p,t,SeasonPass::owned(robin.progressionOwned[p],MC_knlCurrentTimeStamp()))){
   ProgressionOpen(p);const int before=robin.progression[Progression::PaidClaims+p];ProgressionTouch(TOUCH_FUNC_PROGRESSION+60+t);
   if(robin.progression[Progression::PaidClaims+p]==before){QAPaidTrace("FAIL eligible premium claim made no receipt");QANativeClock::freeze();done=true;return true;}
   ++claims;QAPaidTrace("OBS actual premium reward transaction pass="+std::to_string(p)+" tier="+std::to_string(t));return true;
  }
 const int levels[]={1,10,20,30};
 for(int t=0;t<4;++t)if(robin.progressionOwned[3]&&HeroGrowthLevel(ROBIN)>=levels[t]&&!(robin.progression[Progression::HeroClaims]&(1<<t))){
  ProgressionOpen(3);ProgressionTouch(TOUCH_FUNC_PROGRESSION+90+t);QAPaidTrace("OBS actual captain growth package claim tier="+std::to_string(t));return true;
 }
 SaveGame();NetSuspend();QAPaidTrace("PASS paid scenario maintenance completed claims="+std::to_string(claims));QAPaidTrace("DONE rail story review");QANativeClock::freeze();done=true;return true;
}
