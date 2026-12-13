bool HeroFragmentGrowthNativeReview(){
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const int hero=curHero;
 HeroFragmentsEnsure();for(int h=0;h<3;++h){robin.heroFragments[h]=h?0:100;robin.charData[h].exps=0;}
 SetPlayerHero(ROBIN);robin.gold=0;
 bool ok=HeroGrowthLevel(ROBIN)==1&&!CanUpgradeHero(ROBIN)&&!UpgradeHeroFragments(ROBIN);
 GrantHeroFragments(ROBIN,2,false);ok=ok&&!CanUpgradeHero(ROBIN);robin.gold=250;
 const long long hp=ao[PLAYER].ps[PS_HP],attack=ao[PLAYER].ps[PS_DMG];
 HeroGrowthStatsQuote quote;const auto balance=robin.gold;const auto owned=HeroFragmentCount(ROBIN);const int experience=ao[PLAYER].exps;
 ok=ok&&QuoteHeroGrowthStats(ROBIN,&quote)&&quote.attack==attack&&quote.health==hp&&robin.gold==balance&&HeroFragmentCount(ROBIN)==owned&&ao[PLAYER].exps==experience&&ao[PLAYER].ps[PS_DMG]==attack;
 ok=ok&&UpgradeHeroFragments(ROBIN)&&HeroGrowthLevel(ROBIN)==2&&robin.heroFragments[ROBIN]==100&&robin.gold==0&&IsGetHero(ROBIN);
 ok=ok&&ao[PLAYER].ps[PS_HP]>hp&&ao[PLAYER].ps[PS_DMG]>attack&&ao[PLAYER].ps[PS_DMG]==quote.nextAttack&&ao[PLAYER].ps[PS_HP]==quote.nextHealth&&!UpgradeHeroFragments(ROBIN);
 const int code=robin.charData[ROBIN].exps;LoadHeroObjAt(PLAYER,ROBIN);LoadHeroObjAt(PLAYER,ROBIN);
 ok=ok&&HeroGrowthLevel(ROBIN)==2&&robin.charData[ROBIN].exps==code&&NetCastleRepairRoundtripSelfTest()&&HeroGrowthLevel(ROBIN)==2&&HeroGrowthAvailableFragments(ROBIN)==0;
 // Funded QA entitlement only: reach each tier via real fragment upgrades, then claim once.
 const int view=ProgressionActiveView();robin.progressionOwned[3]=1;robin.progression[Progression::HeroClaims]=0;ProgressionOpen(3);
 const auto gems=robin.coin;ProgressionTouch(TOUCH_FUNC_PROGRESSION+91);ok=ok&&robin.coin==gems&&robin.progression[Progression::HeroClaims]==0;
 GrantHeroFragments(ROBIN,200,false);robin.gold=2000000;
 for(int lv=2;lv<30;++lv){ok=ok&&UpgradeHeroFragments(ROBIN);const int level=HeroGrowthLevel(ROBIN);
  if(level==10||level==20||level==30){const int tier=level/10;const auto reward=Progression::heroReward(tier);const auto beforeGold=robin.gold,beforeGems=robin.coin;
   ProgressionTouch(TOUCH_FUNC_PROGRESSION+90+tier);ok=ok&&robin.gold==beforeGold+reward.gold&&robin.coin==beforeGems+reward.gems;
   const auto paid=robin.coin;ProgressionTouch(TOUCH_FUNC_PROGRESSION+90+tier);ok=ok&&robin.coin==paid;
  }
 }
 ProgressionOpen(view);
 GrantHeroFragments(DIANA,99,false);ok=ok&&!CanUpgradeHero(DIANA)&&!IsGetHero(DIANA);
 GrantHeroFragments(DIANA,1,false);ok=ok&&IsGetHero(DIANA)&&!CanUpgradeHero(DIANA);
 GrantHeroFragments(DIANA,2,false);robin.gold=250;ok=ok&&UpgradeHeroFragments(DIANA)&&HeroGrowthLevel(DIANA)==2&&IsGetHero(DIANA)&&HeroFragmentCount(DIANA)==100;
 const int selected=curHero;const auto captainAttack=ao[PLAYER].ps[PS_DMG];HeroGrowthStatsQuote other;
 ok=ok&&QuoteHeroGrowthStats(DIANA,&other)&&curHero==selected&&ao[PLAYER].ps[PS_DMG]==captainAttack;
 SetPlayerHero(DIANA);ok=ok&&other.attack==ao[PLAYER].ps[PS_DMG]&&other.health==ao[PLAYER].ps[PS_HP];SetPlayerHero(selected);
 const int day=Progression::day(MC_knlCurrentTimeStamp());robin.earlyProgression.regionClears=0;
 const int before=HeroFragmentCount(ROBIN);int received=0;
 for(int n=0;n<3;++n){int bonus=0;const int target=GrantRegionClearHeroFragments(&bonus);received+=bonus;ok=ok&&target==MAXX&&bonus==2;}
 int fourth=99;ok=ok&&received==6&&HeroFragmentCount(ROBIN)==before+6&&GrantRegionClearHeroFragments(&fourth)==-1&&fourth==0;
 (void)day;GrantHeroFragments(MAXX,100,false);
 ok=ok&&SetHeroFragmentTrainingTarget(MAXX)&&HeroFragmentRewardTarget()==MAXX&&NetCastleRepairRoundtripSelfTest()&&robin.progression[Progression::HeroTrainingTarget]==MAXX;
 ok=ok&&SetHeroFragmentTrainingTarget(ROBIN)&&HeroFragmentRewardTarget()==ROBIN;
 for(int h=0;h<3;++h){robin.charData[h].exps=(int)NextExp(98);robin.heroFragments[h]=1000;}
 const auto wallet=robin.gold;const int count=HeroFragmentCount(ROBIN);
 ok=ok&&HeroFragmentRewardTarget()==-1&&!UpgradeHeroFragments(ROBIN)&&robin.gold==wallet&&HeroFragmentCount(ROBIN)==count;
 robin=*saved;SetPlayerHero(hero);SaveGame();return ok;
}
bool HeroFragmentsNativeReview(){
 const int savedLevel=robin.lv,savedVersion=robin.heroFragmentVersion,savedSeen=robin.heroUnlockSeen;
 int saved[3];memcpy(saved,robin.heroFragments,sizeof(saved));
 robin.lv=1;robin.heroFragmentVersion=0;memset(robin.heroFragments,0,sizeof(robin.heroFragments));
 bool ok=IsGetHero(ROBIN)&&!IsGetHero(DIANA)&&!IsGetHero(MAXX);
 ok=ok&&GrantHeroFragments(DIANA,99,false)&&HeroFragmentCount(DIANA)==99&&!IsGetHero(DIANA);
 robin.lv=100;ok=ok&&!IsGetHero(DIANA)&&!IsGetHero(MAXX); // Levels cannot unlock after migration.
 ok=ok&&!GrantHeroFragments(-1,5,false)&&!GrantHeroFragments(DIANA,-1,false)&&!GrantHeroFragments(3,5,false);
 ok=ok&&GrantHeroFragments(DIANA,1,false)&&IsGetHero(DIANA)&&HeroFragmentCount(DIANA)==100;
 ok=ok&&GrantHeroFragments(MAXX,37,false)&&HeroFragmentCount(MAXX)==37&&!IsGetHero(MAXX);
 robin.heroUnlockSeen=1<<DIANA;
 ok=ok&&NetCastleRepairRoundtripSelfTest()&&robin.heroUnlockSeen==(1<<DIANA)&&IsGetHero(DIANA)&&HeroFragmentCount(MAXX)==37;
 robin.heroFragmentVersion=0;memset(robin.heroFragments,0,sizeof(robin.heroFragments));
 ok=ok&&IsGetHero(DIANA)&&IsGetHero(MAXX); // Preserve already-unlocked legacy heroes.
 robin.lv=savedLevel;robin.heroFragmentVersion=savedVersion;robin.heroUnlockSeen=savedSeen;memcpy(robin.heroFragments,saved,sizeof(saved));
 return ok;
}
