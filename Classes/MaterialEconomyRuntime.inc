int MaterialFamilyType(int family){const int types[]={ITEM_IRON,ITEM_LEATHER,ITEM_CLOTH,ITEM_WOOD};return types[Max(0,Min(3,family))];}
static UpgradeMaterial UpgradeStack(const MaterialEconomy::Stack& s){return {MaterialFamilyType(s.family),s.detail,s.count};}
static MaterialEconomy::Quote EquipmentMaterialQuote(const ITEM* it){
 if(EquipmentEnhanceCost(it)<0)return {};return MaterialEconomy::equipment(itemEquipSlot[it->type],it->type%3,GetItemStar(it->type,it->detail,it->grade),it->cooldown);
}
long long EquipmentEnhanceGold(const ITEM* it){return EquipmentMaterialQuote(it).gold;}
UpgradeMaterial EquipmentEnhanceMaterial(const ITEM* it,int which){return UpgradeStack(EquipmentMaterialQuote(it).materials[which==1?1:0]);}
bool EquipmentEnhanceReady(const ITEM* it){
 const auto hammer=EquipmentEnhanceCost(it);if(!it||it->lv<=0||hammer<0||robin.hammer<hammer||robin.gold<EquipmentEnhanceGold(it))return false;
 for(int m=0;m<2;++m){const auto need=EquipmentEnhanceMaterial(it,m);if(GetItemCount(need.type,need.detail,0)<need.count)return false;}
 return true;
}
UpgradeMaterial CastleUpgradeMaterial(int c,int part,int level,int which){
 if(c<0||c>=CastleMenuModel::VisualCount||part<0||(part!=CastleRepair::Turret&&part>=CastleRoomGrowth::Count(c)))return {ITEM_IRON,0,0};
 const bool turret=part==CastleRepair::Turret;const int effect=turret?CastleRoomGrowth::TurretDamage:CastleRoomGrowth::Room(c,part).effect;
 return UpgradeStack(MaterialEconomy::castle(c,level,effect,turret).materials[which==1?1:0]);
}
bool CastleUpgradeMaterialsReady(int c,int part,int level){
 for(int m=0;m<2;++m){const auto need=CastleUpgradeMaterial(c,part,level,m);if(GetItemCount(need.type,need.detail,0)<need.count)return false;}return true;
}
void CastleSpendUpgradeMaterials(int c,int part,int level){for(int m=0;m<2;++m){const auto need=CastleUpgradeMaterial(c,part,level,m);ConsumeMergeMaterial(need.type,need.detail,need.count);}}
int CastleMaterialIncomeNow(ITEM* rewards,int capacity){
 const auto now=MC_knlCurrentTimeStamp();const long long begin=robin.castleRepair.materialIncomeTs>0?robin.castleRepair.materialIncomeTs:robin.castleIncomeTs;
 const int ticks=begin>0?MaterialEconomy::ticks(now-begin):0;if(!ticks)return 0;
 int count=0;for(int f=0;f<4&&count<capacity;++f){const auto s=MaterialEconomy::production(f,ticks);ITEM it={};it.type=MaterialFamilyType(f);it.detail=s.detail;it.lv=1;it.count=s.count;rewards[count++]=it;}return count;
}
