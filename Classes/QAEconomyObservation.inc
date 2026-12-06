static bool economyObservationTour(){
 static int phase=0,hold=0;
 if(phase==0){const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("debug-economy-observer")==std::string::npos){trace("FAIL economy observation requires isolated account");return true;}
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;phase=1;hold=60;return false;}
 if(hold-->0)return false;
 if(phase==1){
  const auto now=MC_knlCurrentTimeStamp();const auto wallet=robin.gold;const auto income=CastleIncomeNow();ITEM materials[4];const int count=CastleMaterialIncomeNow(materials,4);
  std::ofstream out(std::string(directory)+"economy.json");
  out<<"{\"now\":"<<now<<",\"wallet\":"<<wallet<<",\"income_clock\":"<<robin.castleIncomeTs<<",\"material_clock\":"<<robin.castleRepair.materialIncomeTs<<",\"hourly\":"<<CastleIncomePerHour()<<",\"capacity\":"<<CastleIncomeCap()<<",\"carry\":"<<robin.castleGoldCarry<<",\"collectable\":"<<income<<",\"energy\":"<<robin.heart<<",\"energy_cap\":"<<GetInitHeart()<<",\"materials\":[";
  for(int i=0;i<count;++i){if(i)out<<',';out<<materials[i].count;}out<<"]}";out.close();
  trace(wallet==robin.gold?"PASS economic observation grants nothing to wallet":"FAIL preview changes wallet");
  SaveGame();NetCheckpoint();capture("qa-observed-lobby");phase=2;return false;
 }
 if(phase==2){trace("PASS real-time economy observation");return true;}return false;
}
