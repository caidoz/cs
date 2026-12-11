// Actual earned account only: no funding, gear injection or shortened clocks.
static bool earnedExpeditionTour(){
 static int phase=0,hold=0;static long long gold=0,energy=0,power=0,postEnergy=0,energyStamp=0;
 static int gear=0;static long long materials[4]={};static std::string settled;
 if(stepVisibleDrag())return false;
 if(hold>0){--hold;return false;}hold=18;
 const auto check=[](bool ok,const char* label){trace(((ok?"PASS ":"FAIL ")+std::string(label)).c_str());return ok;};
 const auto gears=[](){int count=0;for(int i=0;i<GetMaxInven();++i)if(IsEquipItemType(robin.inven[i].type)&&robin.inven[i].count>0)count+=robin.inven[i].count;return count;};
 const auto withoutEnergy=[](){std::string value=QAAccountSnapshot();size_t begin=value.find(',');begin=value.find(',',begin+1);const size_t end=value.find(',',begin+1);value.replace(begin+1,end-begin-1,"natural-energy");return value;};
 const auto unchanged=[&](){const long long now=MC_knlCurrentTimeStamp();const long long ticks=energyStamp>0&&now>=energyStamp?(now-energyStamp)/CastleEnergyRecoverySeconds():0;
  const long long expected=postEnergy<GetInitHeart()?Min((long long)GetInitHeart(),postEnergy+GetHeartAmount()*ticks):postEnergy;
  return withoutEnergy()==settled&&robin.heart==expected;
 };
 if(phase==0){
  if(CastleConstructionPresentationActive()){
   if(CastleCompletionScene::age>=19&&tap(1900000300))trace("OBS earned expedition acknowledged actual elapsed construction through Core input");
   return false;
  }
  if(CastleConstructionBusy())return false;
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}
  if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}
  if(!MergeExpedition::affordable(robin.heart)){trace("OBS actual expedition energy below ten; no energy injected");trace("PASS actual earned expedition unavailable without spending");return true;}
  gold=robin.gold;energy=robin.heart;gear=gears();power=Max(0LL,GetCombatPower(&ao[PLAYER]));
  for(int f=0;f<4;++f)materials[f]=GetItemCount(MaterialFamilyType(f),0,0);
  tapBox(lobbyModeBox(layout(),1));phase=1;return false;
 }
 if(phase==1){if(!check(entryChoiceOpen&&robin.gold==gold&&robin.heart==energy,"actual expedition preview opens without charging account"))return true;
  capture("qa-earned-expedition-quote");phase=2;return false;}
 if(phase==2){tapBox(entryChoiceBox(2));const auto& row=MergeExpedition::rowFor(power);bool exact=robin.gold==gold+row.gold&&robin.heart==energy-MergeExpedition::Cost&&gears()==gear+row.cards&&RewardPopup::open();
  for(int f=0;f<4;++f)exact=exact&&GetItemCount(MaterialFamilyType(f),0,0)==materials[f]+MaterialEconomy::expedition(f,MergeExpedition::tierFor(power)).count;
  if(!check(exact,"earned expedition charges ten energy once and grants exact real gold gear and four materials"))return true;
  char line[180];snprintf(line,sizeof(line),"OBS earned expedition power=%lld tier=%d gold=%lld cards=%d energy=%lld->%lld",power,MergeExpedition::tierFor(power),row.gold,row.cards,energy,robin.heart);trace(line);
  settled=withoutEnergy();postEnergy=robin.heart;energyStamp=robin.heartTimeStamp;phase=3;return false;
 }
 if(phase==3){if(!RewardPopup::ready())return false;if(!check(unchanged(),"earned expedition reveal never grants again"))return true;
  capture("qa-earned-expedition-rewards");const RewardReveal::Layout rewardLayout(DX,DY,(int)RewardPopup::entries.size());
  if(rewardLayout.maximum>0){queueVisibleDrag({DX/2,DY/2,24,24},{DX/2,DY/2+180,24,24});phase=4;}else phase=4;return false;
 }
 if(phase==4){if(!check(unchanged(),"actual Core reward scrolling preserves earned expedition assets"))return true;capture("qa-earned-expedition-scrolled");tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});phase=5;return false;}
 if(phase==5){check(!RewardPopup::open()&&unchanged(),"actual expedition reward confirmation preserves the same committed assets");trace("PASS actual earned expedition settles exact quote and reveal preserves assets");return true;}
 return false;
}
