// First chest: ordinary gold + one ordinary drop + the tutorial glove.
bool RailStoryGrantSupplies(std::vector<RewardPopup::Entry>& rewards){
 if(robin.railStory!=RailStoryModel::Battle||robin.railStoryGear)return true;
 auto before=std::unique_ptr<ROBINDATA>(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();std::vector<RewardPopup::Entry> gifts;
 const auto grant=[&](int type,int detail,long long count){if(count<=0)return true;if(!GetItem(type,1,detail,0,count,false))return false;RewardPopup::Entry e;e.type=type;e.detail=detail;e.lv=1;e.count=count;gifts.push_back(e);return true;};
 bool ok=grant(ITEM_GUNTLET+curHero,0,1);const long long gear=ok&&itemObj>=0?robin.inven[itemObj].id:0;
 if(!ok||!gear){robin=*before;InventoryRestoreOverflow(overflow);return false;}
 robin.railStoryGear=gear;robin.railStoryDeferredSupplies=true;
 const int level=CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0);
 robin.railStoryRoomLevel=std::min(5,level+1);rewards.insert(rewards.end(),gifts.begin(),gifts.end());return true;
}
// New construction materials belong to the terminal boss chest.
// Lobby calls only settle an older, already-earned pending clear receipt.
bool RailStoryGrantGuidedSupplies(bool recruitment,std::vector<RewardPopup::Entry>& rewards,bool bossClear=false){
 if(bossClear?robin.railStory!=RailStoryModel::Battle:robin.railStory!=RailStoryModel::AfterBattle&&robin.railStory!=RailStoryModel::Castle)return false;
 const bool recruit=(bossClear||(recruitment&&CrewFeatureUnlocked()))&&!(gCastleTutorialHints&CastleTutorial::HintCrewReward);
 if(!robin.railStoryDeferredSupplies&&!recruit)return true;
 auto before=std::unique_ptr<ROBINDATA>(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 std::vector<RewardPopup::Entry> gifts;
 const auto grant=[&](int type,int detail,long long count){if(count<=0)return true;if(!GetItem(type,1,detail,0,count,false))return false;RewardPopup::Entry e;e.type=type;e.detail=detail;e.lv=1;e.count=count;gifts.push_back(e);return true;};
 bool ok=true;
 if(recruit){
 const int recruits[]={bossClear?CREW_GRANDFA:CREW_UNCLE}; // The boss's teaching companion joins through its earned clear receipt.
 for(int crew:recruits){
  bool owned=false;for(int i=0;i<GetMaxInven();++i){const auto& item=robin.inven[i];if(item.type==ITEM_CREW&&item.detail==crew&&item.count>0){owned=true;break;}}
  if(ok&&!owned)ok=grant(ITEM_CREW,crew,1);
 }
 }
 if(robin.railStoryDeferredSupplies){
 const int level=CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0);
 if(level<std::max(1,robin.railStoryRoomLevel)&&level<5){for(int m=0;m<2&&ok;++m){const auto need=CastleUpgradeMaterial(robin.castle,0,level,m);ok=grant(need.type,need.detail,std::max(0,need.count-GetItemCount(need.type,need.detail,0)));}
  ok=ok&&grant(ITEM_GOLD,0,std::max(0LL,(long long)CastleMenuModel::ActualRoomCost(robin.castle,level)-robin.gold));}
 }
 if(!ok){robin=*before;InventoryRestoreOverflow(overflow);return false;}
 if(recruit)gCastleTutorialHints|=CastleTutorial::HintCrewReward;
 robin.railStoryDeferredSupplies=false;
 rewards.insert(rewards.end(),gifts.begin(),gifts.end());return true;
}
