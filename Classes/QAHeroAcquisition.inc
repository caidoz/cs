// Isolated threshold fixture; configured fragments come from a Core chest claim.
static bool heroAcquisitionTour(){
 static int phase=0,hold=0,hero=1;static std::string settled;
 if(hold-->0)return false;hold=12;
 const auto check=[](bool ok,const char* name,const char* failure=nullptr){trace(((ok?"PASS ":"FAIL ")+std::string(!ok&&failure?failure:name)).c_str());return ok;};
 const bool reload=getenv("CS_QA_HERO_FLOW_RELOAD")!=nullptr;
 if(phase==0){
  const char* account=getenv("CS_QA_ACCOUNT_PATH");if(!account||std::string(account).find("/output/rail-story/")==std::string::npos||std::string(account).find("debug-hero-")==std::string::npos){trace("FAIL acquisition QA requires an isolated named hero account");return true;}
  hero=atoi(getenv("CS_QA_HERO_ACQUISITION"));if(hero<1||hero>2){trace("FAIL invalid acquisition hero");return true;}
  if(!reload){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
   GrantHeroFragments(hero,99,false);GrantHeroFragments(3-hero,100,false);robin.heroUnlockSeen=1<<(3-hero);SaveGame();NetCheckpoint();
   trace("FIXTURE named test account starts at 99 fragments; other hero already acquired and acknowledged");
  }
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;
  if(reload){std::ifstream f(std::string(directory)+"hero-account.txt");std::getline(f,settled);phase=20;hold=120;}else phase=1;
  return false;
 }
 if(phase==1){if(tap(TOUCH_FUNC_COLLECTIONS))phase=2;return false;}
 if(phase==2){if(tap(TOUCH_FUNC_SELECT_HERO+hero))phase=3;return false;}
 if(phase==3){Box close;if(!RailStory::find(1900001100,&close))return false;
  check(!IsGetHero(hero)&&HeroFragmentCount(hero)==99&&curHero==ROBIN,"locked hero shows route guide without unlocking or selecting it");capture("hero-fragment-routes");phase=31;return false;}
 if(phase==31){tap(1900001100);phase=4;return false;}
 if(phase==4){if(tap(TOUCH_FUNC_POPUP_CLOSE))phase=5;return false;}
 if(phase==5){if(tap(TOUCH_FUNC_SHOP))phase=6;return false;}
 if(phase==6){if(tap(TOUCH_FUNC_SHOP_MAIN_TAB))phase=7;return false;}
 if(phase==7){if(!check(tap(TOUCH_FUNC_PROGRESSION+120),"Core claims actual daily free chest","daily free chest target absent"))return true;phase=8;return false;}
 if(phase==8){const int grant=HeroFragmentPacing::dailyChest(hero);if(!check(IsGetHero(hero)&&HeroFragmentCount(hero)==99+grant&&!ProgressionHasClaimable(8),"daily chest grants configured fragments and automatically unlocks hero","fragment source or automatic unlock mismatch"))return true;char observation[160];snprintf(observation,sizeof(observation),"OBS hero acquisition hero=%d before=99 grant=%d after=%d",hero,grant,HeroFragmentCount(hero));trace(observation);settled=QAAccountSnapshot();phase=9;return false;}
 if(phase==9){
  if(RewardPopup::open()){if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});else if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});else if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});return false;}
  if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}phase=10;return false;
 }
 if(phase==10){if(!HeroUnlockPresentation::open()||HeroUnlockPresentation::age<110)return false;
  check(HeroUnlockPresentation::hero==hero&&QAAccountSnapshot()==settled,"NEW HERO celebration presents the acquired hero without granting again");capture("new-hero-fireworks");phase=11;return false;}
 if(phase==11){if(tap(HeroUnlockPresentation::Confirm))phase=12;return false;}
 if(phase==12){if(!check(curMenu==MENU_COLLECTIONS&&curHero==hero&&ao[PLAYER].type==hero&&(robin.heroUnlockSeen&(1<<hero))&&QAAccountSnapshot()==settled,"Core confirmation opens acquired hero equipment menu and preserves all granted assets","hero menu handoff or account assets mismatch"))return true;
  capture("acquired-hero-menu");std::ofstream f(std::string(directory)+"hero-account.txt");f<<settled;phase=14;return false;}
 if(phase==14){tap(TOUCH_FUNC_POPUP_CLOSE);phase=13;hold=120;return false;}
 if(phase==13){check(!HeroUnlockPresentation::open()&&QAAccountSnapshot()==settled,"returning to lobby never replays acknowledged hero or duplicates fragments");trace("PASS complete hero acquisition flow");return true;}
 if(phase==20){check(!HeroUnlockPresentation::open()&&robin.heroUnlockSeen==6&&HeroFragmentCount(hero)==99+HeroFragmentPacing::dailyChest(hero)&&QAAccountSnapshot()==settled&&!ProgressionHasClaimable(8),"cold restart preserves fragments acknowledgement and consumed daily chest");trace("PASS cold hero acquisition flow");return true;}
 return false;
}
