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
// Explicit recruitment/build support, checkpointed with the next story phase by
// the caller. Never append these gifts to the monster chest or replay a grant
// when an existing account has already passed the corresponding phase.
bool RailStoryGrantGuidedSupplies(bool recruitment,std::vector<RewardPopup::Entry>& rewards){
 if(robin.railStory!=(recruitment?RailStoryModel::AfterBattle:RailStoryModel::Castle))return false;
 if(!robin.railStoryDeferredSupplies)return true; // Old receipt already included every support gift.
 auto before=std::unique_ptr<ROBINDATA>(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 std::vector<RewardPopup::Entry> gifts;
 const auto grant=[&](int type,int detail,long long count){if(count<=0)return true;if(!GetItem(type,1,detail,0,count,false))return false;RewardPopup::Entry e;e.type=type;e.detail=detail;e.lv=1;e.count=count;gifts.push_back(e);return true;};
 bool ok=true;
 if(recruitment){
 const int recruits[]={CREW_UNCLE,CREW_GRANDFA,CREW_ADELKNIGHT};
 for(int crew:recruits){
  bool owned=false;for(int i=0;i<GetMaxInven();++i){const auto& item=robin.inven[i];if(item.type==ITEM_CREW&&item.detail==crew&&item.count>0){owned=true;break;}}
  if(ok&&!owned)ok=grant(ITEM_CREW,crew,1);
 }
 }else{
 const int level=CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0);
 if(level<std::max(1,robin.railStoryRoomLevel)&&level<5){for(int m=0;m<2&&ok;++m){const auto need=CastleUpgradeMaterial(robin.castle,0,level,m);ok=grant(need.type,need.detail,std::max(0,need.count-GetItemCount(need.type,need.detail,0)));}
  ok=ok&&grant(ITEM_GOLD,0,std::max(0LL,(long long)CastleMenuModel::ActualRoomCost(robin.castle,level)-robin.gold));}
 }
 if(!ok){robin=*before;InventoryRestoreOverflow(overflow);return false;}
 rewards.insert(rewards.end(),gifts.begin(),gifts.end());return true;
}
