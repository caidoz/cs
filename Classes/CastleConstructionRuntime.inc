// Included after the castle menu helpers. The saved job is the receipt for a
// charge: completion only spends a temporary validation wallet, never real gold.
bool CastleConstructionBusy(){return CastleConstruction::busy(robin.castleConstruction);}
namespace {
bool CastleConstructionStart(int kind,int c,int part,int level,int price){
 if(CastleConstructionBusy()||price<=0||robin.gold<price)return false;
 if(c!=robin.castle)return false;
 if(kind==CastleConstruction::Expansion){if(!CastleRepair::healthy(robin.castleRepair))return false;}
 else if(CastleRepair::damaged(robin.castleRepair,part)||!CastleUpgradeMaterialsReady(c,part,level)||
  (kind==CastleConstruction::Room?CastleMenuModel::ActualRoomLevel(robin.castleProgress,c,part):CastleMenuModel::TurretLevel(robin.castleProgress,c))!=level)return false;
 auto copy=robin.castleProgress;long long wallet=robin.gold;
 const bool valid=kind==CastleConstruction::Expansion?CastleMenuModel::Advance(copy,c,wallet,robin.mergeStageCleared):
  kind==CastleConstruction::Room?CastleMenuModel::UpgradeActualRoom(copy,c,part,wallet):CastleMenuModel::Upgrade(copy,c,3,false,wallet);
 if(!valid||robin.gold-wallet!=price)return false;
 const int duration=CastleConstruction::quotedSeconds(kind,c,level,robin.castleProgress);
 if(!CastleConstruction::start(robin.castleConstruction,kind,c,part,level,price,MC_knlCurrentTimeStamp(),duration))return false;
 robin.gold-=price;
 if(kind!=CastleConstruction::Expansion)CastleSpendUpgradeMaterials(c,part,level);
 CastleSaveChanges();NetCheckpoint();Funnel::Mark(Funnel::ConstructionStart);return true;
}
}
void CastleConstructionUpdate(){
 auto& job=robin.castleConstruction;
 if(job.version&&(!CastleConstruction::valid(job)||(job.kind==CastleConstruction::Room&&job.part>=CastleMenuModel::ActualRoomCount(job.castle)))){job=CastleConstruction::State();return;}
 // A completed room benefits ongoing battles immediately. Whole-castle changes
 // wait for the safe lobby reveal so a live battle cannot change its roster/map.
 if(CastleConstructionBusy()&&!job.committed&&job.kind!=CastleConstruction::Expansion&&MC_knlCurrentTimeStamp()>=job.until)
  CastleConstructionCommit();
}
bool CastleConstructionCommit(){
 auto& job=robin.castleConstruction;
 if(!CastleConstructionBusy())return false;
 if(job.committed)return true;
 if(MC_knlCurrentTimeStamp()<job.until||robin.castle!=job.castle)return false;
 const auto oldIncome=CastleIncomePerHour(),oldCap=CastleIncomeCap();const int oldEnergy=CastleEnergyRecoverySeconds();
 // A later balance patch may change prices. Honour the paid receipt without
 // requiring the historical price to equal today's quote or charging again.
 auto copy=robin.castleProgress;long long wallet=job.kind==CastleConstruction::Expansion?CastleMenuModel::GoldPrice(job.castle+1):
  job.kind==CastleConstruction::Room?CastleMenuModel::ActualRoomCost(job.castle,job.level):CastleMenuModel::UpgradeCost(job.castle,job.level,false);
 const bool valid=job.kind==CastleConstruction::Expansion?CastleMenuModel::Advance(copy,job.castle,wallet,robin.mergeStageCleared):
  job.kind==CastleConstruction::Room?CastleMenuModel::ActualRoomLevel(copy,job.castle,job.part)==job.level&&CastleMenuModel::UpgradeActualRoom(copy,job.castle,job.part,wallet):
  CastleMenuModel::TurretLevel(copy,job.castle)==job.level&&CastleMenuModel::Upgrade(copy,job.castle,3,false,wallet);
 if(!valid||wallet!=0)return false;
 robin.castleProgress=copy;job.committed=1;robin.castle=CastleMenuModel::Current(copy);
 castleBrowse=robin.castle;gMobileCastleVisual=robin.castle;
 const int kind=job.kind==CastleConstruction::Expansion?AccountUpgrade::CastleExpansion:job.kind==CastleConstruction::Turret?AccountUpgrade::CastleTurret:AccountUpgrade::CastleRoom;
 AccountUpgradeAward(kind,1,job.kind==CastleConstruction::Expansion?robin.castle:job.level+1,u8"성 업그레이드 완료",job.kind==CastleConstruction::Expansion?u8"새로운 성 증축 완료":u8"시설의 능력이 강화되었습니다");
 CastleProductionRebase(oldIncome,oldEnergy,oldCap);CastleSaveChanges();NetCheckpoint();Funnel::Mark(Funnel::ConstructionComplete);if(job.kind==CastleConstruction::Expansion)Funnel::Mark(Funnel::CastleExpanded);return true;
}
void CastleConstructionAcknowledge(){
 if(!CastleConstructionBusy()||!robin.castleConstruction.committed)return;
 robin.castleConstruction=CastleConstruction::State();UiAttentionInvalidate();SaveGame();NetCheckpoint();
}
const char* CastleConstructionLabel(){
 static char label[192];label[0]=0;if(!CastleConstructionBusy())return label;
 const auto& j=robin.castleConstruction;
 const char* name=j.kind==CastleConstruction::Expansion?PortraitCastleArt::Names[j.castle+1]:
  j.kind==CastleConstruction::Turret?CastleFacilities::TurretName(j.castle):CastleRoomGrowth::Room(j.castle,j.part).name;
 const long long left=CastleConstruction::remaining(j,MC_knlCurrentTimeStamp());
 if(j.committed)snprintf(label,sizeof(label),u8"%s · 완공!",name);
 else if(!left)snprintf(label,sizeof(label),u8"%s · 완공 공개 대기",name);
 else snprintf(label,sizeof(label),u8"%s · 공사 %02lld:%02lld:%02lld",name,left/3600,left/60%60,left%60);
 return label;
}
void CastleConstructionDrawStatus(int x,int top,int width){
 if(!CastleConstructionBusy())return;
 const auto& j=robin.castleConstruction;
 MemRect(x,top,width,42,0x10222D);MemRectFrame(x,top,width,42,0x627884);
 CastleLabel(CastleConstructionLabel(),x+width/2,top-7,width-16,.58f*DX/640.f);
 const float progress=j.committed?1.f:1.f-(float)CastleConstruction::remaining(j,MC_knlCurrentTimeStamp())/(j.until-j.started);
 MemRect(x+5,top-34,width-10,4,0x263742);MemRect(x+5,top-34,(width-10)*progress,4,0xF2C94B);
}
