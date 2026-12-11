// QA overlay only. Prepared board cases use existing physical ownership.
// OBJECT::nickname is a std::string; its Debug proxy address is not game state.

#if defined(_WIN32) && defined(_DEBUG)
    if(std::getenv("CS_QA_MERGE_POWER_REGRESSION")&&active&&!siegeActive&&!gearTableOverride&&!run.field.active){
        static bool checked=false;
        if(!checked){
            checked=true;const auto check=[](const char* text){const char* dest=std::getenv("CS_CASTLE_REVIEW_PATH");if(dest){std::ofstream log(std::string(dest)+"merge-power-regression.log",std::ios::app);log<<text<<"\n";}};const Run keepRun=run;const Stats keepStats=stats;const OBJECT keepHero=hero;
            const bool keepActive=active,keepSiege=siegeActive;const float keepIntro=introElapsed;
            std::vector<unsigned char> inventoryBefore(sizeof(robin));std::memcpy(inventoryBefore.data(),&robin,sizeof(robin));
            const OBJECT worldBefore=ao[PLAYER];const int armorBefore=extraArmor;
            ITEM weak=wornEquip[EQUIP_WEAPON];
            for(int n=0;n<GetMaxInven();++n){const ITEM& it=robin.inven[n];
                if(it.type==ITEM_SWORD+hero.type&&it.count>0&&it.id&&it.value<weak.value)weak=it;
            }
            introElapsed=-1;
            const auto quote=[&](int tier,bool physical,bool enabled=true,bool field=false,bool foreign=false,int gloveTier=0){
                run=keepRun;run.board.clear();run.field.active=field;hero=keepHero;stats=keepStats;
                for(int g=0;g<GearCount;++g)hero.equip[costumeSlots[g]]=wornEquip[costumeSlots[g]];
                if(tier){Block b;b.family=Sword;b.level=tier;b.x=0;b.y=0;if(physical){b.ownedId=weak.id;b.ownedDetail=weak.detail;b.ownedGrade=weak.grade;b.ownedPower=GetEquipPower(&weak,std::max(1,(int)weak.lv));}run.board.push_back(b);hero.equip[EQUIP_WEAPON]=physical?weak:treeEquipment[0][tier-1];}
                if(gloveTier){Block glove;glove.family=Gloves;glove.level=gloveTier;glove.x=1;glove.y=0;run.board.push_back(glove);hero.equip[EQUIP_GLOVE]=treeEquipment[Gloves-Sword][gloveTier-1];}
                active=enabled;gearTableOverride=foreign?&treeEquipment[0][0]:nullptr;refreshHeroVitals();gearTableOverride=nullptr;
                return hero.ps[PS_DMG];
            };
            const auto base=quote(0,false),virtual2=quote(2,false),owned2=quote(2,true),owned3=quote(3,true),removed=quote(0,false);
            check(weak.id&&owned2>=virtual2&&owned2>=base&&owned3>=owned2?"PASS native owned weak merge retains current tier attack budget":"FAIL native owned weak merge attack budget");
            check(removed==base&&removed<=owned3?"PASS native removing battle gear returns to worn attack without retained tier":"FAIL native discarded battle tier retained");
            long long matrix[6][7]={};bool monotone=true;
            for(int sword=1;sword<=6;++sword)for(int glove=0;glove<=6;++glove){matrix[sword-1][glove]=quote(sword,true,true,false,false,glove);if(sword>1)monotone=monotone&&matrix[sword-1][glove]>=matrix[sword-2][glove];if(glove>0)monotone=monotone&&matrix[sword-1][glove]>=matrix[sword-1][glove-1];}
            check(monotone?"PASS native six sword by seven glove tier progression is monotone on actual weak owned gear":"FAIL native joint weapon glove tier progression");
            const auto disabled=quote(2,true,false),field=quote(2,true,true,true),foreign=quote(2,true,true,false,true);
            check(disabled==field&&field==foreign?"PASS native inactive field and foreign gear bypass normal attack floor":"FAIL native attack floor scope");
            run=keepRun;stats=keepStats;hero=keepHero;active=keepActive;siegeActive=keepSiege;introElapsed=keepIntro;
            {char detail[300];std::size_t inv=0,world=0;while(inv<sizeof(robin)&&inventoryBefore[inv]==reinterpret_cast<const unsigned char*>(&robin)[inv])++inv;while(world<sizeof(OBJECT)&&reinterpret_cast<const unsigned char*>(&worldBefore)[world]==reinterpret_cast<const unsigned char*>(&ao[PLAYER])[world])++world;snprintf(detail,sizeof(detail),"OBS purity inventory=%d raw_object_representation_equal=%d armor=%d/%d inventory_first_offset=%u raw_object_first_offset=%u object_bytes=%u",inv==sizeof(robin),world==sizeof(OBJECT),armorBefore,extraArmor,(unsigned)inv,(unsigned)world,(unsigned)sizeof(OBJECT));check(detail);}
            /* OBJECT contains std::string: compare its value, never its distinct Debug container proxy pointer. */
            check(!std::memcmp(inventoryBefore.data(),&robin,sizeof(robin))&&(!std::memcmp(&worldBefore,&ao[PLAYER],offsetof(OBJECT,nickname))&&worldBefore.nickname==ao[PLAYER].nickname&&!std::memcmp(reinterpret_cast<const unsigned char*>(&worldBefore)+offsetof(OBJECT,nickname)+sizeof(worldBefore.nickname),reinterpret_cast<const unsigned char*>(&ao[PLAYER])+offsetof(OBJECT,nickname)+sizeof(worldBefore.nickname),sizeof(OBJECT)-offsetof(OBJECT,nickname)-sizeof(worldBefore.nickname)))&&armorBefore==extraArmor?"PASS native attack quotes preserve wallet inventory physical items and player world":"FAIL native attack quote mutation");
        }
    }
#endif
