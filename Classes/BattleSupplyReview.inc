bool BattleSupplyNativeReview(const char* path){
#ifdef GAMEDEBUG
    if(!getenv("CS_BATTLE_SUPPLY_REVIEW"))return false;
    const char* account=getenv("CS_QA_ACCOUNT_PATH");
    if(!account||std::string(account).find("output/")==std::string::npos)return true;
    static int tick=0,wait=0,phase=0,small=-1,large=-1;
    static bool pending=false,done=false;
    static long long energy=0,gold=0,entry=0;
    static std::string assets;
    static std::vector<Block> expected,overflow;
    const auto trace=[&](const char* text){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<text<<'\n';};
    const auto check=[&](bool ok,const char* text){trace((std::string(ok?"PASS ":"FAIL ")+text).c_str());if(!ok)done=true;return ok;};
    const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;if(!ok)done=true;},std::string(path)+name+".png");};
    const auto tap=[&](int command){Box b={};bool found=false;for(const auto& t:SupplyScene::targets)if(t.command==command){b=t.box;found=true;break;}if(!check(found,"native supply action target exists"))return;MergeTutorial::tapBox(b);};
    const auto load=[&](){
        const auto l=SupplyScene::sceneLayout();Box from={};bool found=false;
        for(const auto& card:SupplyScene::stockCards)if(card.inventory==small){from=card.box;found=true;break;}
        if(!check(found&&SupplyScene::available(small),"owned grid card is available for drag"))return;
        Block b;SupplyScene::itemBlock(small,b);
        for(int y=0;y<SupplyScene::formation.shape.height;++y)for(int x=0;x<SupplyScene::formation.shape.width;++x){
            b.x=x;b.y=y;if(!SupplyScene::formation.fits(b))continue;
            const Box to=SupplyScene::cardBox(b,l.grid);
            if(!l.boardView.has(to.x+l.grid.cell/2,to.y-l.grid.cellH/2))continue;
            MergeTutorial::dragBox(from,to);return;
        }
        check(false,"owned card has a visible legal drop cell");
    };
    if(done||pending)return true;
    if(wait>0){--wait;return true;}
    ++tick;
    if(phase==0){
        NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;robin.railStory=RailStoryModel::Battle;
        CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::Depart,0);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
        titleLobbyClock=-1;resumePromptChecked=true;
        GetItem(ITEM_ARMOR,1,0,0,1,false);small=itemObj;
        for(int d=0;d<itemStartCnt[ITEM_ARMOR+1]-itemStartCnt[ITEM_ARMOR];++d)if(GetItemStar(ITEM_ARMOR,d,0)==3){GetItem(ITEM_ARMOR,1,d,0,1,false);break;}
        for(int d=0;d<itemStartCnt[ITEM_ARMOR+1]-itemStartCnt[ITEM_ARMOR];++d)if(GetItemStar(ITEM_ARMOR,d,0)==6){GetItem(ITEM_ARMOR,1,d,0,1,false);large=itemObj;break;}
        GetItem(ITEM_CREW,1,CREW_UNCLE,0,1,false);
        robin.progression[CrewPreset::StateIndex]=CrewPreset::set(0,0,CREW_UNCLE);
        robin.heart=20;SetPlayerHero(ROBIN);configure();assets=QAAccountSnapshot();energy=robin.heart;gold=robin.gold;
        check(small>=0&&large>=0,"isolated fixture owns low and six-star equipment");
        phase=1;wait=20;return true;
    }
    if(phase==1){
        check(MergeRouletteContinueNormalSortie()&&SupplyScene::open&&!active&&robin.heart==energy,"preparation precedes battle and never charges entry");
        phase=2;wait=15;return true;
    }
    if(phase==2){
        const auto shown=SupplyScene::sceneLayout();const bool priorActive=active;const Shape priorShape=run.shape;active=true;run.shape=SupplyScene::formation.shape;const auto base=layout();active=priorActive;run.shape=priorShape;
        const int lift=shown.world.ground-base.ground;
        check(!monsterDrawn&&drawnBattleHeroZoom>0&&lift>=0&&shown.world.arenaBottom-base.arenaBottom==lift&&shown.grid.board.y-base.board.y==lift&&shown.stock.y<shown.grid.board.y-shown.grid.board.h,"native battle world bars and full board share one upward translation above warehouse");
        capture("01-supply-board");phase=3;wait=8;return true;
    }
    if(phase==3){phase=4;wait=8;return true;}
    if(phase==4){capture("02-owned-supplies");
        const auto l=SupplyScene::sceneLayout();MergeTutorial::dragBox({l.stock.x+l.stock.w-40,l.stock.y-2,16,12},{l.stock.x+16,l.stock.y-2,16,12});
        phase=400;wait=8;return true;
    }
    if(phase==400){
        const auto l=SupplyScene::sceneLayout();bool high=false;for(const auto& card:SupplyScene::stockCards)if(card.block.level==6&&card.box.x>=l.stock.x&&card.box.x<l.stock.x+l.stock.w)high=true;
        check(SupplyScene::stockPan>0&&SupplyScene::used()==0&&high,"Core horizontal scrolling reaches six-star owned grid without loading cards");
        capture("05-six-star-inventory");phase=401;wait=8;return true;
    }
    if(phase==401){const auto l=SupplyScene::sceneLayout();MergeTutorial::dragBox({l.stock.x+16,l.stock.y-2,16,12},{l.stock.x+l.stock.w-40,l.stock.y-2,16,12});phase=40;wait=8;return true;}
    if(phase==40){load();phase=5;wait=8;return true;}
    if(phase==5){
        const int star=GetItemStar(robin.inven[small].type,robin.inven[small].detail,robin.inven[small].grade);
        check(SupplyScene::used()==star&&SupplyScene::chosen(small)==1,"owned card costs its stars rather than its occupied cells");
        check(SupplyScene::used()<BattleSupply::cost(6)+SupplyScene::used()&&SupplyScene::used()+6>BattleSupply::allowance(robin.lv),"six-star card exceeds remaining supply budget");
        const auto old=SupplyScene::formation.encode();SupplyScene::add(large);
        check(SupplyScene::formation.encode()==old,"over-budget addition preserves every card");
        phase=6;wait=8;return true;
    }
    if(phase==6){tap(7);phase=7;wait=8;return true;}
    if(phase==7){
        check(SupplyScene::selected>=0&&QuarterTurns(SupplyScene::formation.board[SupplyScene::selected])!=0,"Core rotation changes synchronized card geometry");
        capture("03-loaded-supply-board");phase=70;wait=8;return true;
    }
    if(phase==70){tap(8);phase=8;wait=8;return true;}
    if(phase==8){check(SupplyScene::used()==0&&SupplyScene::chosen(small)==0,"unloading restores allowance without consuming inventory");tap(1);phase=9;wait=8;return true;}
    if(phase==9){
        check(!SupplyScene::open&&!active&&robin.heart==energy&&robin.gold==gold&&QAAccountSnapshot()==assets,"cancel preserves wallet equipment companions and receipts");
        MergeRouletteContinueNormalSortie();phase=10;wait=8;return true;
    }
    if(phase==10){phase=11;wait=8;return true;}
    if(phase==11){load();phase=12;wait=8;return true;}
    if(phase==12){
        expected=SupplyScene::formation.board;overflow=SupplyScene::formation.tray;entry=EarlyBattleEntryCost();tap(2);
        phase=13;wait=20;return true;
    }
    if(phase==13){
        if(!active){if(tick>1200){check(false,"supply confirmation starts battle");}return true;}
        if(entering())return true;
        bool same=run.board.size()==expected.size()&&run.tray.size()==overflow.size();
        for(int i=0;same&&i<(int)expected.size();++i){const auto& a=expected[i];const auto& b=run.board[i];same=a.family==b.family&&a.crew==b.crew&&a.ownedId==b.ownedId&&a.x==b.x&&a.y==b.y&&QuarterTurns(a)==QuarterTurns(b);}
        check(same&&introElapsed<0&&!hasReelSymbols&&!run.spinPending&&run.spins==SpinLimit&&run.battleEnergy==Run::BattleEnergyMax,"confirmed formation starts with no automatic roulette or extra cards");
        check(robin.heart==energy-entry,"confirmed sortie charges the exact entry quote once");
        Run restored;check(restored.decode(robin.mergeRouletteRun)&&restored.board.size()==expected.size(),"prepared formation persists in the ordinary run journal");
        check(gCastleTutorialStep==CastleTutorial::Spin,"preparation continues into the manual roulette tutorial");
        capture("04-prepared-monster-battle");phase=14;wait=10;return true;
    }
    trace("DONE battle supply native review");done=true;
    return true;
#else
    (void)path;return false;
#endif
}
