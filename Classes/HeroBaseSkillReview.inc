// Temporary native-stat fixtures; no acquisition or persistent account writes.
static bool heroBaseSkillReview(){
 if(!review||!getenv("CS_HERO_BASE_SKILL_REVIEW"))return false;
 static bool done=false;if(done)return true;done=true;
 const auto check=[](bool ok,const char* label){reviewTrace((std::string(ok?"PASS ":"FAIL ")+label).c_str());};
 const auto originalActor=ao[PLAYER];const int originalHero=curHero,originalArmor=extraArmor,originalVersion=robin.heroFragmentVersion;
 CHARDATA original[3];std::memcpy(original,robin.charData,sizeof(original));int fragments[3];std::memcpy(fragments,robin.heroFragments,sizeof(fragments));
 const auto account=QAAccountSnapshot();const auto originalRun=run;const auto originalStats=stats;const bool held=holdVitals;const auto oldHero=hero;
 for(int h=0;h<3;++h)robin.heroFragments[h]=100;robin.heroFragmentVersion=1;
 std::ofstream csv(std::string(getenv("CS_MERGE_REVIEW_PATH"))+"hero-base.csv");csv<<"hero,level,detail,weapon_value,native_attack,entry_attack,detail_damage,skill_bps\n";
 for(int h=0;h<3;++h)for(int detail:{0,5}){
  long long previous=0;
  for(int level:{1,2,5}){
   robin.charData[h].exps=level==1?0:(int)NextExp(level-1);
   ITEM weapon={};weapon.type=ITEM_SWORD+h;weapon.detail=detail;weapon.grade=GRADE_NORMAL;weapon.lv=1;weapon.count=1;weapon.value=MakeItemValue(weapon.type,detail,weapon.grade,weapon.lv);
   for(auto& option:weapon.option)option[0]=EMPTYINT;for(auto& socket:weapon.socket)socket=EMPTYINT;
   robin.charData[h].equip[EQUIP_WEAPON]=weapon;SetPlayerHero(h);configure();
   HeroGrowthStatsQuote quote;check(QuoteHeroGrowthStats(h,&quote),"native hero quote available for acquired fixture hero");
   check(stats.weapon==std::max(1LL,std::min(quote.attack,100000000LL)),"entry weapon quote includes native hero stats and growth exactly once");
   check(!previous||quote.attack>previous,"same weapon gains real attack from hero training");previous=quote.attack;
   for(int member=1;member<3;++member)if(member!=h){HeroGrowthStatsQuote party;QuoteHeroGrowthStats(member,&party);check(stats.partyAttack[member-1]==std::max(1LL,std::min(party.attack,100000000LL)),"party weapon uses full native hero attack without another growth multiplier");}
   const auto percent=MergeRouletteDetailCrewPercentBps(CREW_GRANDFA,1);const auto damage=MergeRouletteDetailCrewDamage(CREW_GRANDFA,1,true);
   check(MergeRouletteDetailCrewPower(CREW_GRANDFA,1)==HeroCallBalance::damage(quote.attack,percent),"reference skill quote includes current hero stats before its percentage");
   check(damage>0,"current-hero skill preview remains actionable");
   csv<<h<<','<<level<<','<<detail<<','<<weapon.value<<','<<quote.attack<<','<<stats.weapon<<','<<damage<<','<<percent<<'\n';
  }
 }
 std::memcpy(robin.charData,original,sizeof(original));std::memcpy(robin.heroFragments,fragments,sizeof(fragments));robin.heroFragmentVersion=originalVersion;curHero=originalHero;ao[PLAYER]=originalActor;extraArmor=originalArmor;run=originalRun;stats=originalStats;hero=oldHero;holdVitals=held;
 check(account==QAAccountSnapshot(),"native stat audit restores account fragments equipment and growth");
 reviewTrace("DONE hero base skill review");return true;
}
