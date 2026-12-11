// QA overlay only: missing physical reference and unequipped support copies.
// No item is granted; the temporarily blank support slot is restored in-frame.

#if defined(_WIN32) && defined(_DEBUG)
    if(active&&!siegeActive&&!gearTableOverride&&std::getenv("CS_QA_GEAR_FALLBACK_REGRESSION")){
        static bool once=false;
        if(!once){
            once=true;std::vector<unsigned char> wallet(sizeof(robin));std::memcpy(wallet.data(),&robin,sizeof(robin));
            const int beforeCalls=qaGearFallbackMakeCalls;Block missing;missing.family=Sword;missing.level=3;
            missing.ownedId=3999999999999999999LL;missing.ownedPower=15;missing.ownedDetail=2;missing.ownedGrade=0;missing.ownedW=1;missing.ownedH=2;
            const ITEM first=blockGearItem(missing);bool stable=true;
            for(int n=0;n<31;++n){ITEM next=blockGearItem(missing);stable=stable&&!std::memcmp(&first,&next,sizeof(ITEM));}
            const ITEM held=robin.charData[DIANA].equip[EQUIP_WEAPON];robin.charData[DIANA].equip[EQUIP_WEAPON].type=EMPTY;
            Block support;support.family=Sword;support.weaponHero=DIANA;const ITEM bare=blockGearItem(support);bool supportStable=true;
            for(int n=0;n<31;++n){ITEM next=blockGearItem(support);supportStable=supportStable&&!std::memcmp(&bare,&next,sizeof(ITEM));}
            robin.charData[DIANA].equip[EQUIP_WEAPON]=held;
            const char* path=std::getenv("CS_CASTLE_REVIEW_PATH");if(path){
                std::ofstream log(std::string(path)+"gear-fallback-regression.log",std::ios::app);
                log<<"OBS source_loot_factory_calls="<<(qaGearFallbackMakeCalls-beforeCalls)<<" missing_item_stable="<<stable<<" unequipped_support_stable="<<supportStable<<"\n";
                log<<(qaGearFallbackMakeCalls==beforeCalls&&stable&&supportStable?"PASS virtual gear fallback is deterministic and never calls loot RNG factory":"FAIL virtual gear fallback calls loot RNG factory or changes copied metadata")<<"\n";
                log<<(!std::memcmp(wallet.data(),&robin,sizeof(robin))?"PASS fallback probe preserves all account ownership and wallet bytes":"FAIL fallback probe changes ownership")<<"\n";
                log<<(first.id==missing.ownedId&&first.value==missing.ownedPower&&first.detail==missing.ownedDetail&&first.grade==missing.ownedGrade?"PASS missing physical reference preserves saved identity and power":"FAIL missing physical reference metadata")<<"\n";
            }
        }
    }
#endif
