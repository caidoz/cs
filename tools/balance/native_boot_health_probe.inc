// Diagnostic QA overlay only: current owned boots, no grants or game changes.
#if defined(_WIN32) && defined(_DEBUG)
    if(std::getenv("CS_QA_MERGE_POWER_REGRESSION")&&active&&!siegeActive&&!gearTableOverride&&!run.field.active){
        static bool bootHealthChecked=false;
        if(!bootHealthChecked){
            bootHealthChecked=true;
            const Run keepRun=run;const Stats keepStats=stats;const OBJECT keepHero=hero;
            const float keepIntro=introElapsed;
            const bool keepActive=active;const OBJECT worldBefore=ao[PLAYER];const int armorBefore=extraArmor;
            std::vector<unsigned char> inventoryBefore(sizeof(robin));std::memcpy(inventoryBefore.data(),&robin,sizeof(robin));
            ITEM weak=wornEquip[EQUIP_BOOTS];
            for(int n=0;n<GetMaxInven();++n){ITEM it=robin.inven[n];
                if(it.type==ownedGearTypes[Boots-Sword]+hero.type&&it.count>0&&it.id&&
                   GetEquipPower(&it,std::max(1,(int)it.lv))<GetEquipPower(&weak,std::max(1,(int)weak.lv)))weak=it;
            }
            introElapsed=-1;
            const auto quoteBoot=[&](int tier,bool physical,bool enabled=true,bool field=false,bool foreign=false){
                run=keepRun;run.board.clear();run.field.active=field;hero=keepHero;stats=keepStats;
                for(int g=0;g<GearCount;++g)hero.equip[costumeSlots[g]]=wornEquip[costumeSlots[g]];
                if(tier){Block b;b.family=Boots;b.level=tier;b.x=b.y=0;
                    if(physical){b.ownedId=weak.id;b.ownedDetail=weak.detail;b.ownedGrade=weak.grade;b.ownedPower=GetEquipPower(&weak,std::max(1,(int)weak.lv));}
                    run.board.push_back(b);hero.equip[EQUIP_BOOTS]=physical?weak:treeEquipment[Boots-Sword][tier-1];
                }
                active=enabled;gearTableOverride=foreign?&treeEquipment[0][0]:nullptr;
                refreshHeroVitals();gearTableOverride=nullptr;active=keepActive;return hero.ps[PS_HP];
            };
            const long long base=quoteBoot(0,false);
            const char* dest=std::getenv("CS_CASTLE_REVIEW_PATH");
            if(dest){std::ofstream log(std::string(dest)+"boot-health-regression.log",std::ios::app);
                log<<"OBS owned boots id="<<weak.id<<" baseline_hp="<<base<<"\n";
                bool monotone=true;long long previousPhysical=base,previousVirtual=base;
                for(int tier=1;tier<=6;++tier){const long long physical=quoteBoot(tier,true),virt=quoteBoot(tier,false);
                    log<<"OBS boots tier="<<tier<<" physical_hp="<<physical<<" virtual_hp="<<virt<<"\n";
                    monotone=monotone&&physical>=previousPhysical&&virt>=previousVirtual;
                    previousPhysical=physical;previousVirtual=virt;
                }
                log<<(monotone?"PASS":"FAIL")<<" native owned and virtual boots retain worn health and monotone tiers\n";
                log<<(quoteBoot(0,false)==base?"PASS":"FAIL")<<" native removing boots restores exactly the current worn health\n";
                const long long disabled=quoteBoot(2,true,false),field=quoteBoot(2,true,true,true),foreign=quoteBoot(2,true,true,false,true);
                log<<(disabled==field&&field==foreign?"PASS":"FAIL")<<" native inactive field and foreign gear bypass the normal health floor\n";
                quoteBoot(2,true);run.lives=run.maxLives/3;run.guard=run.guardMax/4;
                const long double hpRatio=run.lives/(long double)run.maxLives,shieldRatio=run.guard/(long double)run.guardMax;
                run.board[0].level=4;run.board[0].ownedId=0;
                hero.equip[EQUIP_BOOTS]=treeEquipment[Boots-Sword][3];refreshHeroVitals();
                const bool ratios=std::llabs(run.lives-(long long)std::llround(run.maxLives*hpRatio))<=1&&std::llabs(run.guard-(long long)std::llround(run.guardMax*shieldRatio))<=1;
                run.lives=0;run.board.clear();hero.equip[EQUIP_BOOTS]=wornEquip[EQUIP_BOOTS];refreshHeroVitals();
                log<<(ratios&&run.lives==0?"PASS":"FAIL")<<" native boot health changes preserve damaged HP shield ratios and never revive\n";
            }
            run=keepRun;stats=keepStats;hero=keepHero;introElapsed=keepIntro;active=keepActive;
            if(dest){std::ofstream log(std::string(dest)+"boot-health-regression.log",std::ios::app);
                const bool worldEqual=!std::memcmp(&worldBefore,&ao[PLAYER],offsetof(OBJECT,nickname))&&worldBefore.nickname==ao[PLAYER].nickname&&!std::memcmp(reinterpret_cast<const unsigned char*>(&worldBefore)+offsetof(OBJECT,nickname)+sizeof(worldBefore.nickname),reinterpret_cast<const unsigned char*>(&ao[PLAYER])+offsetof(OBJECT,nickname)+sizeof(worldBefore.nickname),sizeof(OBJECT)-offsetof(OBJECT,nickname)-sizeof(worldBefore.nickname));
                log<<(!std::memcmp(inventoryBefore.data(),&robin,sizeof(robin))&&worldEqual&&armorBefore==extraArmor?"PASS":"FAIL")<<" native health quotes preserve wallet physical gear and player world\n";
            }
        }
    }
#endif
