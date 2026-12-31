// Isolated native transaction tests. Called only by explicit review tooling.
bool CastleConstructionTransactionReview(){
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const int browse=castleBrowse;bool ok=true;
 for(int c=0;c<19;++c)for(int kind=1;kind<=3;++kind){
  if(kind==3&&c==18)continue;
  auto check=[&](bool result,const char* phase){if(!result){const char* path=getenv("CS_CASTLE_REVIEW_PATH");if(path){FILE* f=fopen((std::string(path)+"diagnostics.log").c_str(),"a");if(f){fprintf(f,"castle=%d kind=%d phase=%s gold=%lld job=%d/%d/%d castleNow=%d\n",c,kind,phase,robin.gold,robin.castleConstruction.version,robin.castleConstruction.kind,robin.castleConstruction.committed,robin.castle);fclose(f);}}}ok=ok&&result;};
  robin.castle=c;castleBrowse=c;castleModal=0;robin.castleProgress={};auto& p=robin.castleProgress;p.version=4;p.owned=(1u<<(c+1))-1;
  robin.castleRepair={};robin.castleConstruction={};robin.gold=100000000;
  for(int f=0;f<4;++f)GetItem(MaterialFamilyType(f),1,0,0,10000,false);
  if(kind==3){for(int r=0;r<CastleMenuModel::ActualRoomCount(c);++r)CastleMenuModel::ActualRoomSlot(p,r)=5;CastleMenuModel::Turret(p,c)=5;}
  const int part=kind==2?24:0,price=kind==3?CastleMenuModel::GoldPrice(c+1):kind==2?CastleMenuModel::UpgradeCost(c,0,false):CastleMenuModel::ActualRoomCost(c,0);
  const auto gold=robin.gold;const auto before=p;
  check(CastleConstructionStart(kind,c,part,0,price)&&robin.gold==gold-price&&memcmp(&p,&before,sizeof(p))==0,"start");
  const auto charged=robin.gold;
  check(!CastleConstructionStart(kind,c,part,0,price)&&!CastleConstructionCommit()&&robin.gold==charged,"duplicate");
  check(NetCastleRepairRoundtripSelfTest()&&CastleConstructionBusy()&&!robin.castleConstruction.committed,"roundtrip-pending");
  auto& job=robin.castleConstruction;job.until=MC_knlCurrentTimeStamp();job.started=job.until-CastleConstruction::seconds(kind,c,0);
  // Isolate the charge assertion from the existing passive-income rebase.
  robin.castleIncomeTs=MC_knlCurrentTimeStamp()+60;
  check(CastleConstructionCommit()&&CastleConstructionCommit()&&robin.gold==charged&&job.committed,"commit");
  check(kind==3?robin.castle==c+1:kind==2?CastleMenuModel::TurretLevel(p,c)==1:CastleMenuModel::ActualRoomLevel(p,c,0)==1,"level");
  check(NetCastleRepairRoundtripSelfTest()&&job.committed,"roundtrip-committed");
  CastleConstructionAcknowledge();ok=ok&&!CastleConstructionBusy();
 }
 robin=*saved;castleBrowse=browse;castleModal=0;gMobileCastleVisual=robin.castle;return ok;
}
bool CastleConstructionReviewPrepare(int kind,int c,bool committed,int part){
 robin.castle=c;castleBrowse=c;castleModal=0;robin.castleProgress={};auto& p=robin.castleProgress;p.version=4;p.owned=(1u<<(c+1))-1;
 robin.castleRepair={};robin.castleConstruction={};robin.gold=100000000;
 if(kind==CastleConstruction::Expansion){for(int r=0;r<CastleMenuModel::ActualRoomCount(c);++r)CastleMenuModel::ActualRoomSlot(p,r)=5;CastleMenuModel::Turret(p,c)=5;}
 for(int f=0;f<4;++f)GetItem(MaterialFamilyType(f),1,0,0,1000,false);
 if(kind==CastleConstruction::Turret)part=CastleRepair::Turret;
 const int price=kind==CastleConstruction::Expansion?CastleMenuModel::GoldPrice(c+1):kind==CastleConstruction::Turret?CastleMenuModel::UpgradeCost(c,0,false):CastleMenuModel::ActualRoomCost(c,0);
 const bool started=CastleConstructionStart(kind,c,part,0,price);
 auto& job=robin.castleConstruction;job.until=MC_knlCurrentTimeStamp()+(committed?0:kind==3?10:0);job.started=job.until-CastleConstruction::seconds(kind,c,0);
 // Isolated fixture: observe a real wall-clock deadline while its menu stays
 // open. This does not alter normal authored construction durations.
 const bool menuDeadline=getenv("CS_FACILITY_MENU_COMPLETION_REVIEW")&&!committed;
 if(menuDeadline){job.started=MC_knlCurrentTimeStamp();job.until=job.started+3600;}
 else if(committed||kind!=3)CastleConstructionCommit();
 return started&&CastleConstructionBusy();
}
