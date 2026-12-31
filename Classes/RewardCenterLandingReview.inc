static bool rewardCenterLandingReview(){
#ifdef GAMEDEBUG
 if(!review||!getenv("CS_REWARD_LANDING_REVIEW"))return false;
 static int sample=0,phase=0,hold=0;static bool oldSe=true;static std::string assets;
 const int counts[]={2,6,2,6,2,6};
 const auto check=[](bool ok,const char* label){reviewTrace((std::string(ok?"PASS ":"FAIL ")+label).c_str());return ok;};
 if(sample>=6||reviewCapturePending)return true;
 if(phase==0){
  if(entering())return true;
  if(sample==0){oldSe=option.se;assets=QAAccountSnapshot();}
  option.se=sample!=4;introElapsed=startEventElapsed=-1;animation=0;run.choosing=false;run.attacking=false;
  waveTransition.begin();waveTransition.age=MergeCombat::WaveTransition::DefeatFrames;
  std::vector<RewardPopup::Entry> list;
  RewardPopup::Entry e;e.type=ITEM_GOLD;e.count=160;list.push_back(e);
  for(int i=1;i<counts[sample];++i){RewardPopup::Entry gear;gear.type=ITEM_GUNTLET;gear.detail=0;gear.lv=1;list.push_back(gear);}
  RewardPopup::drawButton=rewardButton;
  if(sample==2||sample==3)RewardPopup::showCollection(u8"수령 보상",list,u8"확인");
  else RewardPopup::show(u8"전리품",list,u8"확인",DX*.85f,layout().ground+40*DX/640.f);
  char line[100];snprintf(line,sizeof(line),"OBS reward sample=%d count=%d collection=%d sound=%d",sample,counts[sample],sample==2||sample==3,option.se?1:0);reviewTrace(line);
  phase=1;return true;
 }
 if(phase==1){
  if(!RewardPopup::chestOpened&&RewardPopup::ticks()>=RewardPopup::ChestReadyFrame){const int y=(int)(GachaChestBaseY()+112*DX/640.f);RewardPopup::touch(DX/2,y,0,977);RewardPopup::touch(DX/2,y,2,977);return true;}
  if(sample==5&&RewardPopup::ticks()>=RewardPopup::CardStart+2&&!RewardPopup::ready())RewardPopup::finishReveal();
  if(RewardPopup::waitingForNext()){RewardPopup::touch(DX/2,DY/2,0,977);RewardPopup::touch(DX/2,DY/2,2,977);return true;}
  if(!RewardPopup::ready())return true;
  const RewardReveal::Layout l(DX,DY,counts[sample]);
  const float left=l.left(0,counts[sample],DX),last=l.left(counts[sample]-1,counts[sample],DX)+l.w;
  if(counts[sample]<=l.columns)check(std::abs((left+last)*.5f-DX*.5f)<.01f,"single reward row is centered as a group");
  else check(std::abs(l.left(l.columns,counts[sample],DX)-left)<.01f,"overflow reward starts below the first column");
  check(QAAccountSnapshot()==assets,"reward presentation preserves all owned assets");
  char name[80];snprintf(name,sizeof(name),"reward-%d-%s",sample,counts[sample]==2?"centered-two":"left-overflow-six");reviewCapture(name);phase=2;hold=0;return true;
 }
 if(phase==2){
  if(++hold<12)return true; // Repainting an arrived card must not replay its cue.
  const int x=RewardPopup::bx+RewardPopup::bw/2,y=RewardPopup::by-RewardPopup::bh/2;
  RewardPopup::touch(x,y,0,978);RewardPopup::touch(x,y,2,978);
  check(!RewardPopup::open(),"existing reward confirmation closes the summary");
  if(++sample==6){option.se=oldSe;check(QAAccountSnapshot()==assets,"all layout and audio samples preserve ownership");reviewTrace("DONE reward center and landing review");}
  phase=0;
 }
 return true;
#else
 return false;
#endif
}
