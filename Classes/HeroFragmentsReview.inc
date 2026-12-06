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
