// Native visual fixtures only; rewards are not granted to inventory.
bool rewardRevealReview(){
 const char* demoCount=std::getenv("CS_REWARD_REVEAL_DEMO");
 if(!review||(!std::getenv("CS_REWARD_REVEAL_REVIEW")&&!demoCount))return false;
 static int sample=0,phase=0;static bool capturedFirstFlight=false,capturedRibbon=false,capturedDeal=false,skipped=false,capturedDrop=false,capturedOpen=false,capturedRare=false;
 if(sample>=4)return true;
 if(reviewCapturePending)return true;
 const int counts[4]={1,3,12,30};const int n=demoCount?std::max(1,std::min(30,std::atoi(demoCount))):counts[sample];
 const auto capture=[&](const char* state){char name[80];snprintf(name,sizeof(name),"reward-%02d-%s",n,state);reviewCapture(name);};
 if(phase==0){
  if(entering())return true;
  if(sample==0){
   std::vector<RewardPopup::Entry> totals;
   RewardPopup::Entry gold;gold.type=ITEM_GOLD;gold.count=10;totals.push_back(gold);gold.count=25;totals.push_back(gold);
   RewardPopup::Entry gear;gear.type=ITEM_SWORD;totals.push_back(gear);totals.push_back(gear);
   RewardPopup::Entry crew;crew.type=ITEM_CREW;crew.count=2;totals.push_back(crew);crew.count=3;totals.push_back(crew);
   RewardPopup::showCollection(u8"집계 검증",totals,u8"확인");
   const bool correct=RewardPopup::entries.size()==4&&RewardPopup::entries[0].count==35&&RewardPopup::entries[1].count==1&&RewardPopup::entries[2].count==1&&RewardPopup::entries[3].count==5;
   reviewTrace(correct?"PASS summary aggregates gold and crew but preserves individual gear":"FAIL reward aggregation");
   RewardPopup::onClose=nullptr;RewardPopup::closeNow();
  }
  cocos2d::Director::getInstance()->setDisplayStats(false);
  introElapsed=-1;animation=0;run.choosing=false;
  waveTransition.begin();waveTransition.age=MergeCombat::WaveTransition::DefeatFrames;
  std::vector<RewardPopup::Entry> rewards;
  const int types[7]={ITEM_SWORD,ITEM_HELM,ITEM_ARMOR,ITEM_GUNTLET,ITEM_PANTS,ITEM_BOOTS,ITEM_CREW};
  bool mixed[6]={};
  for(int i=0;i<n;++i){RewardPopup::Entry e;e.lv=1;e.count=1;
   if(i==0||i%13==0){e.type=ITEM_GOLD;e.count=10*(i+1);}
   else {const int wanted=(i-1)%6+1;e.type=types[(i-1)%7];bool found=false;
    for(int pass=0;pass<2&&!found;++pass){if(pass)e.type=ITEM_CREW;
     for(int d=0;d<itemStartCnt[e.type+1]-itemStartCnt[e.type];++d)if(GetItemStar(e.type,d,0)==wanted){e.detail=d;found=true;break;}
    }
    if(found)mixed[wanted-1]=true;
   }if(n==3&&i==0){e.type=ITEM_CREW;e.detail=0;e.count=1;}rewards.push_back(e);
  }
  if(std::getenv("CS_REWARD_GEAR_PREVIEW_REVIEW")){
   rewards.clear();RewardPopup::Entry gold;gold.type=ITEM_GOLD;gold.count=160;rewards.push_back(gold);
   const int details[5]={1,10,15,22,34};
   for(int k=0;k<5;++k){RewardPopup::Entry e;e.type=ITEM_SWORD;e.detail=details[k];e.lv=0;e.enhancement=k;rewards.push_back(e);}
  }
  RewardPopup::drawButton=rewardButton;RewardPopup::show(u8"보상",rewards,u8"확인",DX*.85f,layout().ground+40*DX/640.f);
  if(n==30){bool all=true;for(bool present:mixed)all=all&&present;reviewTrace(all?"PASS sample mixes all six native star tiers":"FAIL missing star tiers");}
  RewardReveal::Layout l(DX,DY,n),one(DX,DY,1);
  reviewTrace(l.zoom==one.zoom&&l.w==one.w&&l.h==one.h?"PASS fixed card size independent of count":"FAIL count-dependent scale");
  if(n==30)reviewTrace((DY>1000?l.maximum==0:l.maximum>0)?"PASS height-dependent scrolling":"FAIL responsive scrolling");
  capturedFirstFlight=capturedRibbon=capturedDeal=skipped=capturedDrop=capturedOpen=capturedRare=false;phase=1;return true;
 }
 if(demoCount){
  // Interactive preview: leave reveal/skip/scroll/confirm to the user.
  // Reopen after confirmation so the same sample can be watched repeatedly.
  waveTransition.age=MergeCombat::WaveTransition::DefeatFrames;
  if(!RewardPopup::open())phase=0;
  return true;
 }
 if(phase==1){
  if(n==12&&!capturedRare&&RewardPopup::chestOpened&&RewardPopup::ticks()>=RewardPopup::cardFlipEnd(5)+8){
   capturedRare=true;capture("rare-reveal");
   reviewTrace(RewardPopup::valuable(RewardPopup::entries[5])&&RewardPopup::revealed[5]?"PASS one chest tap automatically reaches rare face reveal":"FAIL rare automatic reveal");return true;
  }
  if(!RewardPopup::chestOpened&&RewardPopup::ticks()>=RewardPopup::ChestReadyFrame){const int y=(int)(GachaChestBaseY()+112*DX/640.f);RewardPopup::touch(DX/2,y,0,97);RewardPopup::touch(DX/2,y,2,97);return true;}
  if(n==3&&!capturedFirstFlight&&RewardPopup::ticks()>=RewardPopup::CardStart+3){
   capturedFirstFlight=true;capture("first-flight");
   reviewTrace(!RewardPopup::cards.empty()&&RewardPopup::cards[0].image&&sprite[CARDBACK_IMG]&&RewardPopup::cards[0].image->getTexture()==sprite[CARDBACK_IMG]->getTexture()?"PASS native card back is visible before the face turn":"FAIL premature front face");
   bool sequential=true;for(size_t k=1;k<RewardPopup::starts.size();++k)sequential=sequential&&RewardPopup::starts[k]-RewardPopup::starts[k-1]>=RewardPopup::BackFrames+RewardPopup::FlipFrames;
   reviewTrace(sequential?"PASS cards turn one at a time":"FAIL overlapping face turns");return true;
  }
  if(n==1&&!capturedDrop&&RewardPopup::ticks()>=12){capturedDrop=true;capture("chest-drop");return true;}
  if(n==1&&!capturedOpen&&RewardPopup::ticks()>=RewardPopup::OpenFrame+4){
   capturedOpen=true;capture("chest-open");
   reviewTrace(RewardPopup::sourceX==DX*.85f&&RewardPopup::ticks()<RewardPopup::CardStart?"PASS chest launches from enemy and opens before cards":"FAIL chest reveal order");return true;
  }
  if(!capturedRibbon&&RewardPopup::ticks()>=RewardPopup::summaryStart()+10){capturedRibbon=true;capture("ribbon");return true;}
  if(!capturedDeal&&RewardPopup::ticks()>=RewardPopup::CardStart+15){capturedDeal=true;capture("dealing");return true;}
  if(n==3&&!skipped&&RewardPopup::ticks()>=RewardPopup::CardStart+40){
   skipped=true;const int x=RewardPopup::bx+RewardPopup::bw/2,y=RewardPopup::by-RewardPopup::bh/2;
   RewardPopup::touch(x,y,0,93);RewardPopup::touch(x,y,2,93);
   reviewTrace(RewardPopup::open()&&RewardPopup::ready()?"PASS skip reveals without dismissing rewards":"FAIL reveal skip");return true;
  }
  if(!RewardPopup::ready())return true;
  const float s=DX/640.f;
  reviewTrace(RewardPopup::bw==(int)(304*s)&&RewardPopup::bh==(int)(72*s)&&RewardPopup::bx==(DX-RewardPopup::bw)/2&&RewardPopup::by-RewardPopup::bh==(int)(18*s)?"PASS reward confirm uses centered 304x72 bounds":"FAIL reward confirm size");
  reviewTrace(RewardPopup::manualScroll||RewardPopup::scroll==0?"PASS summary begins at complete first row":"FAIL summary clips first row");
  capture("complete");phase=2;return true;
 }
 if(phase==2){
  const RewardReveal::Layout l(DX,DY,n);
  if(l.maximum>0){
   RewardPopup::touch(DX*.5f,(l.top+l.bottom)*.5f,0,91);
   RewardPopup::touch(DX*.5f,(l.top+l.bottom)*.5f-2000,1,91);
   RewardPopup::touch(DX*.5f,(l.top+l.bottom)*.5f-2000,2,91);
   reviewTrace(RewardPopup::scroll==0?"PASS drag returns to first row":"FAIL reward scroll top");
   capture("scroll-top");
  }
  phase=3;return true;
 }
 if(phase==3){
  const int x=RewardPopup::bx+12,y=RewardPopup::by-RewardPopup::bh/2;
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){reviewTrace("FAIL reward Core pointer unavailable");return true;}
  cocos2d::Touch touch;const auto p=cocos2d::Director::getInstance()->convertToUI({(float)x,(float)y});touch.setTouchInfo(992,p.x,p.y);
  core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);
  reviewTrace(!RewardPopup::open()?"PASS confirm closes revealed rewards":"FAIL confirm");
  if(++sample==4){reviewTrace("DONE reward reveal review");return true;}
  phase=0;return true;
 }
 return true;
}
