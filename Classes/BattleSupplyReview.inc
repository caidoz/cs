bool BattleSupplyNativeReview(const char* path){
#ifdef GAMEDEBUG
    if(!getenv("CS_BATTLE_SUPPLY_REVIEW"))return false;
    const char* account=getenv("CS_QA_ACCOUNT_PATH");
    if(!account||std::string(account).find("output/")==std::string::npos)return true;
    static int tick=0,wait=0,phase=0,small=-1,large=-1,medium=-1,spare=-1,twoStar=-1,lastPoint=-1,fillPoint=-1,starShot=1,basicUsed=0;
    static bool pending=false,done=false;
    static long long energy=0,gold=0,entry=0;
    static std::string assets;
    static std::vector<Block> expected,overflow;
    const auto trace=[&](const char* text){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<text<<'\n';};
    const auto check=[&](bool ok,const char* text){trace((std::string(ok?"PASS ":"FAIL ")+text).c_str());if(!ok)done=true;return ok;};
    const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;if(!ok)done=true;},std::string(path)+name+".png");};
    const auto tap=[&](int command){Box b={};bool found=false;for(const auto& t:SupplyScene::targets)if(t.command==command){b=t.box;found=true;break;}if(!check(found,"native supply action target exists"))return;MergeTutorial::tapBox(b);};
    const auto load=[&](int inventory=-1){
        if(inventory<0)inventory=small;
        const auto l=SupplyScene::sceneLayout();Box from={};bool found=false;
        for(const auto& card:SupplyScene::stockCards)if(card.inventory==inventory){from=card.box;found=true;break;}
        if(!check(found&&SupplyScene::available(inventory),"owned grid card is available for drag"))return;
        Block b;SupplyScene::itemBlock(inventory,b);
        for(int y=0;y<SupplyScene::formation.shape.height;++y)for(int x=0;x<SupplyScene::formation.shape.width;++x){
            b.x=x;b.y=y;if(!SupplyScene::formation.fits(b))continue;
            const Box to=SupplyScene::cardBox(b,l.grid);
            if(!l.boardView.has(to.x+l.grid.cell/2,to.y-l.grid.cellH/2))continue;
            MergeTutorial::dragBox(from,to);return;
        }
        check(false,"owned card has a visible legal drop cell");
    };
    const auto place=[&](int inventory){
        Block b;if(!SupplyScene::itemBlock(inventory,b))return;
        const auto l=SupplyScene::sceneLayout();SupplyScene::grabX=SupplyScene::grabY=0;SupplyScene::dragTurns=0;
        for(int y=0;y<SupplyScene::formation.shape.height;++y)for(int x=0;x<SupplyScene::formation.shape.width;++x){
            b.x=x;b.y=y;if(!SupplyScene::formation.fits(b))continue;
            const Box to=SupplyScene::cardBox(b,l.grid);
            if(l.boardView.has(to.x+1,to.y-1)){SupplyScene::drop(inventory,-1,to.x+1,to.y-1);return;}
        }
    };
    const auto deniedDrag=[&](bool overlap){
        const auto l=SupplyScene::sceneLayout();Box from={},to={};bool found=false,seat=false;
        for(const auto& card:SupplyScene::stockCards)if(card.inventory==fillPoint){from=card.box;found=true;break;}
        Block b;SupplyScene::itemBlock(fillPoint,b);
        if(overlap&&!SupplyScene::formation.board.empty()){b.x=SupplyScene::formation.board.front().x;b.y=SupplyScene::formation.board.front().y;to=SupplyScene::cardBox(b,l.grid);seat=true;}
        else for(int y=0;y<SupplyScene::formation.shape.height&&!seat;++y)for(int x=0;x<SupplyScene::formation.shape.width&&!seat;++x){b.x=x;b.y=y;const auto box=SupplyScene::cardBox(b,l.grid);if(SupplyScene::formation.fits(b)&&l.boardView.has(box.x+box.w/2,box.y-box.h/2)){to=box;seat=true;}}
        if(!check(found&&seat&&SupplyScene::available(fillPoint),"owned rejection fixture has an actual visible source and release seat"))return;
        const auto before=SupplyScene::formation.encode();const int supply=SupplyScene::used(),sounds=GameSfxRequestCount();
        MergeTutorial::dragBox(from,to);
        check(SupplyScene::formation.encode()==before&&SupplyScene::used()==supply&&SupplyScene::rejectedDropVisible()&&SupplyScene::rejectedDropOnGrid,"rejected Core drop retains formation and supply and marks the actual release cells");
        check(GameSfxRequestCount()==sounds+1,"rejected Core drop requests exactly one existing denial sound");
    };
    if(done||pending)return true;
    if(supplyDeparture)return true;
    if(SupplyScene::open&&SupplyScene::entryArriving())return true;
    if(wait>0){--wait;return true;}
    ++tick;
    if(phase==0){
        NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;robin.railStory=RailStoryModel::Complete;robin.heroUnlockSeen=6;robin.mergeStageCleared=1;
        CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
        titleLobbyClock=lobbyUiEntryClock=-1;resumePromptChecked=true;entryChoiceOpen=false;review=false;StartupEventPopup::account=gNetUserId;StartupEventPopup::prepared=true;
        // Visual fixture mirrors the supplied eight-column battle screenshot.
        // Production capacity continues to come only from owned expansions.
        if(getenv("CS_WAREHOUSE_SCENE_CAPTURE")){robin.progression[0]=3;robin.progressionOwned[6]=0;}
        GetItem(ITEM_ARMOR,1,0,0,1,false);small=itemObj;
        for(int d=0;d<itemStartCnt[ITEM_ARMOR+1]-itemStartCnt[ITEM_ARMOR];++d)if(GetItemStar(ITEM_ARMOR,d,0)==3){GetItem(ITEM_ARMOR,1,d,0,1,false);medium=itemObj;break;}
        for(int d=0;d<itemStartCnt[ITEM_ARMOR+1]-itemStartCnt[ITEM_ARMOR];++d)if(GetItemStar(ITEM_ARMOR,d,0)==6){GetItem(ITEM_ARMOR,1,d,0,1,false);large=itemObj;break;}
        GetItem(ITEM_ARMOR,1,0,0,1,false);spare=itemObj;
        for(int d=0;d<itemStartCnt[ITEM_ARMOR+1]-itemStartCnt[ITEM_ARMOR];++d)if(GetItemStar(ITEM_ARMOR,d,0)==2){GetItem(ITEM_ARMOR,1,d,0,1,false);twoStar=itemObj;break;}
        GetItem(ITEM_HELM,1,0,0,1,false);lastPoint=itemObj;
        GetItem(ITEM_GUNTLET,1,0,0,1,false);fillPoint=itemObj;
        robin.inven[small].cooldown=2; // Duplicate identity, explicitly stronger representative.
        if(getenv("CS_WAREHOUSE_FOOTER_CAPTURE"))for(int star:{2,4,5})for(int d=0;d<itemStartCnt[ITEM_ARMOR+1]-itemStartCnt[ITEM_ARMOR];++d)if(GetItemStar(ITEM_ARMOR,d,0)==star){GetItem(ITEM_ARMOR,1,d,0,1,false);break;}
        GetItem(ITEM_CREW,1,CREW_UNCLE,0,1,false);
        robin.progression[CrewPreset::StateIndex]=CrewPreset::set(0,0,CREW_UNCLE);
        if(getenv("CS_WAREHOUSE_SIZE_CAPTURE")){
            GrantHeroFragments(DIANA,100,false);
            GetItem(ITEM_GUN,1,13,0,1,false);robin.charData[DIANA].equip[EQUIP_WEAPON]=robin.inven[itemObj];
            GetItem(ITEM_CREW,1,CREW_SEASOLDIER,0,1,false);
            GetItem(ITEM_CREW,1,CREW_ELFBOY,0,1,false);
        }
        if(getenv("CS_GUN_NEIGHBOR_CAPTURE"))for(int d=10;d<=15;++d)GetItem(ITEM_GUN,1,d,0,1,false);
        if(getenv("CS_SMALL_BODY_LAYOUT_REVIEW")){
            GetItem(ITEM_ARMLET,1,1,0,1,false);
            GetItem(ITEM_HELM,1,0,0,1,false);GetItem(ITEM_GREAVES,1,0,0,1,false);
            GetItem(ITEM_ARMOR,1,6,0,1,false);
        }
        EarlyProgressionEnsure();robin.earlyProgression.seconds=EarlyProgression::FreeSeconds;
        robin.heart=20;SetPlayerHero(ROBIN);configure();assets=QAAccountSnapshot();energy=robin.heart;gold=robin.gold;
        check(small>=0&&large>=0,"isolated fixture owns low and six-star equipment");
        phase=1;wait=60;return true;
    }
    if(phase==1){
        entry=EarlyBattleEntryCost();
        robin.heart=entry-1;MergeTutorial::tapBox(lobbyStart(layout()));
        check(entry>0&&!SupplyScene::open&&!active&&!entryChoiceOpen&&robin.heart==entry-1,"lobby start rejects insufficient energy without opening preparation or charging");
        robin.heart=energy;MergeTutorial::tapBox(lobbyStart(layout()));
        check(SupplyScene::open&&SupplyScene::admitted&&!active&&!entryChoiceOpen&&robin.heart==energy-entry,"lobby button charges once and opens grid preparation without the old hero popup");
        Run paid;paid.roster=&roster;
        check(paid.decode(robin.mergeRouletteRun)&&!paid.choosing&&!paid.lost&&robin.earlyProgression.lastEntryCost==entry,"paid preparation is recoverable through the existing ordinary run journal");
        assets=QAAccountSnapshot();
        basicUsed=SupplyScene::used();int expectedBasics=0;
        for(const auto* cards:{&SupplyScene::formation.board,&SupplyScene::formation.tray})for(const auto& card:*cards)expectedBasics+=card.level;
        check(basicUsed>0&&basicUsed==expectedBasics,"protected starting cards count toward the supply total before warehouse loading");
        if(getenv("CS_WAREHOUSE_SIZE_CAPTURE")){
            for(int n:SupplyScene::candidates)if(robin.inven[n].type==ITEM_CREW&&(robin.inven[n].detail==CREW_SEASOLDIER||robin.inven[n].detail==CREW_ELFBOY))place(n);
            SupplyScene::notice.clear();
        }
        phase=2;wait=15;return true;
    }
    if(phase==2){
        if(SupplyScene::stockCards.empty()){trace("OBS waiting for the first actual warehouse layout frame");wait=3;return true;}
        {
            const auto before=SupplyScene::formation.encode();const int supply=SupplyScene::used();
            bool tapped=false;
            for(const auto& card:SupplyScene::stockCards)if(card.inventory==small){
                MergeTutorial::tapBox(card.box);tapped=true;break;
            }
            check(tapped&&SupplyScene::formation.encode()==before&&SupplyScene::used()==supply,"ordinary warehouse tap preserves board and supply; drag is required");
            SupplyScene::add(small);
            check(SupplyScene::formation.encode()==before&&SupplyScene::used()==supply,"legacy warehouse action cannot auto-place ordinary equipment");
        }
        if(getenv("CS_SUPPLY_DRAG_ONLY_REVIEW")){
            const auto before=SupplyScene::formation.encode();const int supply=SupplyScene::used();
            const auto l=SupplyScene::sceneLayout();Box from={};
            for(const auto& card:SupplyScene::stockCards)if(card.inventory==small){from=card.box;break;}
            const float x=from.x+from.w/2.f,y=from.y-from.h/2.f;
            MergeRouletteTouch(0,987,x,y);MergeRouletteTouch(1,987,x,y+32);MergeRouletteTouch(3,987,x,y+32);
            check(SupplyScene::formation.encode()==before&&SupplyScene::used()==supply,"cancelled ordinary drag preserves formation and supply");
            load(small);
            check(SupplyScene::chosen(small)==1&&SupplyScene::used()==supply+1,"actual Core drag places ordinary equipment and charges its supply once");
            check(assets==QAAccountSnapshot(),"tap cancellation and drag preserve owned account assets");
            if(getenv("CS_SUPPLY_REJECT_REVIEW")){deniedDrag(true);capture("denied-overlap");phase=610;wait=30;return true;}
            capture("drag-only-ordinary-placement");trace("DONE battle supply native review");done=true;return true;
        }
        const auto catalogLayout=SupplyScene::sceneLayout();
        check(catalogLayout.stock.x==16*DX/640&&catalogLayout.stock.w==DX-32*DX/640,"warehouse uses the full phone width with sixteen-pixel margins");
        int duplicates=0;for(int n:SupplyScene::candidates)if(robin.inven[n].type==ITEM_ARMOR&&robin.inven[n].detail==0){++duplicates;check(n==small,"duplicate equipment selects the highest enhancement instance");}
        check(duplicates==1,"one warehouse representative per equipment identity");
        int equipment=0,missing=0;bool complete=true;
        for(const auto& card:SupplyScene::catalogue)if(card.block.family>=Sword){++equipment;missing+=!card.acquired;if(card.inventory<0)complete=complete&&card.block.geometryExplicit;}
        check(equipment==225&&missing>0&&complete,"all 225 native equipment designs include unavailable undiscovered entries with authored geometry");
        if(getenv("CS_SMALL_BODY_LAYOUT_REVIEW")){
            int small=0,big=0;bool bracelet=false;
            for(const auto& card:SupplyScene::catalogue)if(card.block.family>=Sword&&card.item.type>=3){const auto shape=Footprint(card.block);small+=shape.w==1&&shape.h==1;big+=shape.w==1&&shape.h==2;if(card.item.type==ITEM_ARMLET&&card.item.detail==1)bracelet=shape.w==1&&shape.h==1&&card.acquired;}
            check(small==111&&big==9&&bracelet,"native warehouse has 111 single-cell designs, nine large armors and the acquired single-cell bracelet");
        }
        bool locked=true;for(const auto& card:SupplyScene::catalogue)if(!card.acquired)locked=locked&&card.inventory<0&&!SupplyScene::available(card.inventory);
        check(locked,"undiscovered catalogue entries cannot be loaded");
        bool compact=true;int oldPagedWidth=0;const int gap=16*DX/640;
        for(const auto& band:SupplyScene::stockBands){
            std::vector<bool> occupied(band.columns,false);int right=0;
            for(const auto& card:SupplyScene::stockCards)if(card.block.level==band.star){
                const auto shape=SupplyScene::stockShape(card.block);
                const int x=(card.box.x-catalogLayout.stock.x+(int)SupplyScene::stockPan-band.x)/catalogLayout.grid.cell;
                right=std::max(right,x+shape.w);
                for(int dx=0;dx<shape.w;++dx)for(int y=0;y<shape.h;++y)if(EquipmentFootprint::at(shape,dx,y)&&x+dx>=0&&x+dx<band.columns)occupied[x+dx]=true;
            }
            const bool tight=right==band.columns&&std::find(occupied.begin(),occupied.end(),false)==occupied.end();
            if(!tight){char info[180];std::snprintf(info,sizeof(info),"OBS stock star=%d columns=%d right=%d pan=%.2f empty=%d",band.star,band.columns,right,SupplyScene::stockPan,(int)std::count(occupied.begin(),occupied.end(),false));trace(info);}
            compact=compact&&tight;
            const int pageColumns=catalogLayout.stock.w/catalogLayout.grid.cell;
            oldPagedWidth+=((band.columns+pageColumns-1)/pageColumns)*(pageColumns*catalogLayout.grid.cell+gap);
        }
        if(!compact||SupplyScene::stockContentWidth>=oldPagedWidth-gap){char info[180];std::snprintf(info,sizeof(info),"OBS stock bands=%d cards=%d width=%d padded=%d",(int)SupplyScene::stockBands.size(),(int)SupplyScene::stockCards.size(),SupplyScene::stockContentWidth,oldPagedWidth-gap);trace(info);}
        check(compact&&SupplyScene::stockContentWidth<oldPagedWidth-gap,"rarity strips have no fully empty columns or viewport-sized page padding");
        {
            const auto l=SupplyScene::sceneLayout();const int builds=SupplyScene::stockLayoutBuilds;
            const float pan=SupplyScene::stockPan;const int x=SupplyScene::stockCards.front().box.x;
            SupplyScene::stockPan=pan+16;SupplyScene::stockLayout(l);
            bool translated=SupplyScene::stockCards.front().box.x==x-16;
            SupplyScene::stockPan=pan;SupplyScene::stockLayout(l);
            for(int i=0;i<20;++i)SupplyScene::stockLayout(l);
            check(translated&&SupplyScene::stockLayoutBuilds==builds,"scroll and idle frames reuse packed card positions without rebuilding the catalogue");
            const auto before=SupplyScene::formation.encode();const int used=SupplyScene::used();
            const auto first=SupplyScene::stockCards.front().box;const float fx=first.x+first.w/2.f,fy=first.y-first.h/2.f;
            MergeRouletteTouch(0,986,fx,fy);SupplyScene::pressedAt-=std::chrono::milliseconds(300);
            MergeRouletteTouch(1,986,fx-120,fy);const bool horizontal=SupplyScene::gesture==4;
            MergeRouletteTouch(2,986,fx-120,fy);const float released=SupplyScene::stockPan;
            SupplyScene::advanceStockScroll(l,1.f/60);
            check(horizontal&&SupplyScene::stockPan>released&&SupplyScene::formation.encode()==before&&SupplyScene::used()==used,"held horizontal swipe remains scrolling and glides after release without loading a card");
            const float maxPan=(float)std::max(0,SupplyScene::stockContentWidth-l.stock.w),middle=maxPan*.5f;
            const auto sample=[&](int fps){SupplyScene::stockPan=middle;SupplyScene::stockVelocity=900;for(int i=0;i<fps/2;++i)SupplyScene::advanceStockScroll(l,1.f/fps);return SupplyScene::stockPan;};
            const float at30=sample(30),at120=sample(120);
            check(at30>middle&&std::abs(at30-at120)<1,"scroll deceleration travels equally at thirty and one hundred twenty frames per second");
            SupplyScene::stockPan=maxPan-1;SupplyScene::stockVelocity=1000;SupplyScene::advanceStockScroll(l,.05f);
            bool bounded=SupplyScene::stockPan==maxPan&&SupplyScene::stockVelocity==0;
            SupplyScene::stockPan=1;SupplyScene::stockVelocity=-1000;SupplyScene::advanceStockScroll(l,.05f);
            bounded=bounded&&SupplyScene::stockPan==0&&SupplyScene::stockVelocity==0;
            check(bounded,"scroll momentum stops at both catalogue edges");
            SupplyScene::stockPan=pan;SupplyScene::stockVelocity=0;SupplyScene::stockLayout(l);
        }
        for(int i=0;i<(int)SupplyScene::sources.size();++i)if(SupplyScene::sources[i]<0){
            const auto before=SupplyScene::formation.encode();const auto sources=SupplyScene::sources;const int used=SupplyScene::used();
            const auto l=SupplyScene::sceneLayout();
            MergeTutorial::dragBox(SupplyScene::cardBox(SupplyScene::formation.board[i],l.grid),{l.stock.x+l.stock.w/2,l.stock.y-24,l.grid.cell,l.grid.cellH});
            check(SupplyScene::formation.encode()==before&&SupplyScene::sources==sources&&SupplyScene::used()==used&&SupplyScene::notice==u8"기본 장비와 동료는 창고로 되돌릴 수 없습니다.","native protected-card return preserves formation and supply and shows the rejection log");break;
        }
        if(getenv("CS_WAREHOUSE_FOOTER_CAPTURE")){
            const auto l=SupplyScene::sceneLayout();const auto thumb=SupplyScene::scrollThumb(l),track=SupplyScene::scrollTrack(l),guide=SupplyScene::guideBox(l);
            int count[7]={};for(const auto& band:SupplyScene::stockBands)if(band.first)++count[band.star];bool once=true;for(int star=1;star<=6;++star)once=once&&count[star]==1;
            check(once,"one progressive chest and adjacent star header per rarity");
            check(UiWrappedTextHeight(SupplyScene::GuideText,guide.w-(int)(24*l.world.scale),UiTextSizeZoom(PixelTextStyle::Small))<=guide.h,"shared tutorial footer instruction fits one readable line");
            check(track.y-track.h>guide.y&&thumb.w<track.w,"scrollbar has visible travel above guide without covering cards");
            const auto hit=SupplyScene::scrollHit(l);
            MergeTutorial::dragBox({thumb.x+thumb.w/2-3,hit.y-3,6,8},{track.x+track.w-8,hit.y-3,6,8});
            phase=190;wait=8;return true;
        }
        if(getenv("CS_WAREHOUSE_SCENE_CAPTURE")){
            if(getenv("CS_GUN_NEIGHBOR_CAPTURE")){
                capture("gun-neighbors");trace("DONE warehouse scene capture");done=true;return true;
            }
            capture(getenv("CS_WAREHOUSE_SIZE_CAPTURE")?"warehouse-card-sizes":"warehouse-scene");trace("DONE warehouse scene capture");done=true;return true;
        }
        const auto shown=SupplyScene::sceneLayout();const bool priorActive=active;const Shape priorShape=run.shape;active=true;run.shape=SupplyScene::formation.shape;const auto base=layout();active=priorActive;run.shape=priorShape;
        const int lift=shown.world.ground-base.ground;
        check(!monsterDrawn&&drawnBattleHeroZoom>0&&lift>=0&&shown.world.arenaBottom-base.arenaBottom==lift&&shown.grid.board.y-base.board.y==lift&&shown.stock.y<=shown.grid.board.y-shown.grid.board.h&&shown.stock.w>=shown.grid.board.w&&shown.stock.h==shown.grid.board.h,"preparation hides enemies while retaining hero scale, native board dimensions and one world translation");
        capture("01-supply-board");phase=3;wait=8;return true;
    }
    if(phase==190){
        check(SupplyScene::stockPan>0&&SupplyScene::used()==basicUsed&&QAAccountSnapshot()==assets,"Core scrollbar drag moves stock without loading or consuming cards");
        const auto l=SupplyScene::sceneLayout();const auto thumb=SupplyScene::scrollThumb(l),hit=SupplyScene::scrollHit(l);
        MergeTutorial::dragBox({thumb.x+thumb.w/2-3,hit.y-3,6,8},{l.stock.x,hit.y-3,6,8});phase=191;wait=8;return true;
    }
    if(phase==191){check(SupplyScene::stockPan==0,"Core scrollbar drag returns to first rarity");phase=192;wait=8;return true;}
    if(phase==192){
        char name[48];snprintf(name,sizeof(name),"warehouse-star-%d",starShot);capture(name);phase=193;wait=8;return true;
    }
    if(phase==193){
        if(++starShot>6){trace("DONE warehouse footer review");done=true;return true;}
        for(const auto& band:SupplyScene::stockBands)if(band.first&&band.star==starShot){SupplyScene::stockPan=(float)band.x;break;}
        phase=192;wait=8;return true;
    }
    if(phase==3){phase=4;wait=8;return true;}
    if(phase==4){capture("02-owned-supplies");
        const auto l=SupplyScene::sceneLayout();MergeTutorial::dragBox({l.stock.x+l.stock.w-40,l.stock.y-2,16,12},{l.stock.x+16,l.stock.y-2,16,12});
        phase=400;wait=8;return true;
    }
    if(phase==400){
        const auto l=SupplyScene::sceneLayout();bool high=false;for(const auto& card:SupplyScene::stockCards)if(card.block.level==6&&card.box.x>=l.stock.x&&card.box.x<l.stock.x+l.stock.w)high=true;
        if(!high&&SupplyScene::stockPan+l.stock.w<SupplyScene::stockContentWidth){
            MergeTutorial::dragBox({l.stock.x+l.stock.w-40,l.stock.y-2,16,12},{l.stock.x+16,l.stock.y-2,16,12});wait=8;return true;
        }
        check((SupplyScene::stockPan>0||SupplyScene::stockContentWidth<=l.stock.w)&&SupplyScene::used()==basicUsed&&high,"Core horizontal scrolling or fitting catalogue exposes six-star owned grid without loading cards");
        capture("05-six-star-inventory");phase=401;wait=8;return true;
    }
    if(phase==401){const auto l=SupplyScene::sceneLayout();if(SupplyScene::stockPan>0){MergeTutorial::dragBox({l.stock.x+16,l.stock.y-2,16,12},{l.stock.x+l.stock.w-40,l.stock.y-2,16,12});wait=8;return true;}phase=40;wait=8;return true;}
    if(phase==40){load();phase=5;wait=8;return true;}
    if(phase==5){
        const int star=GetItemStar(robin.inven[small].type,robin.inven[small].detail,robin.inven[small].grade);
        check(SupplyScene::used()==basicUsed+star&&SupplyScene::chosen(small)==1,"owned card adds its stars to the protected starting supply cost");
        bool gray=false;for(const auto& card:SupplyScene::stockCards)if(card.inventory==small)gray=SupplyScene::stockGray(card);
        check(gray,"loaded equipment is grayscale in the warehouse catalogue");
        const auto prepared=SupplyScene::formation;const auto selectedSources=SupplyScene::sources;const int selectedCard=SupplyScene::selected;
        place(spare);
        if(SupplyScene::used()==3)place(fillPoint);
        check(SupplyScene::used()==4&&BattleSupply::allowance(robin.lv)==5,"reproduce four of five supply points used");
        const auto beforeTwo=SupplyScene::formation.encode();place(twoStar);
        check(SupplyScene::formation.encode()==beforeTwo&&SupplyScene::notice==u8"필요 보급력 2 · 남은 보급력 1","two-star rejection explains required two versus remaining one without changing formation");
        load(lastPoint);
        check(SupplyScene::used()==5&&SupplyScene::chosen(lastPoint)==1,"Core drag loads one-star gear into the last remaining supply point");
        check(SupplyScene::used()+6>BattleSupply::allowance(robin.lv),"six-star card exceeds the remaining level-one five-point allowance");
        const auto old=SupplyScene::formation.encode();place(large);
        check(SupplyScene::formation.encode()==old,"over-budget addition preserves every card");
        SupplyScene::formation=prepared;SupplyScene::sources=selectedSources;SupplyScene::selected=selectedCard;SupplyScene::notice.clear();
        phase=6;wait=8;return true;
    }
    if(phase==6){phase=7;wait=8;return true;}
    if(phase==7){
        bool removed=true;for(const auto& target:SupplyScene::targets)if(target.command==7||target.command==8)removed=false;
        check(SupplyScene::selected>=0&&removed,"prepared board has no rotate or unload buttons");
        capture("03-loaded-supply-board");phase=70;wait=8;return true;
    }
    if(phase==70){
        const auto l=SupplyScene::sceneLayout();
        const auto from=SupplyScene::cardBox(SupplyScene::formation.board[SupplyScene::selected],l.grid);
        MergeTutorial::dragBox(from,{l.stock.x+l.stock.w/2,l.stock.y-24,l.grid.cell,l.grid.cellH});
        phase=8;wait=8;return true;
    }
    if(phase==8){check(SupplyScene::used()==basicUsed&&SupplyScene::chosen(small)==0,"unloading restores only the added cost and preserves protected starting supply");
        bool color=false;for(const auto& card:SupplyScene::stockCards)if(card.inventory==small)color=!SupplyScene::stockGray(card);
        check(color,"returning additional equipment restores its catalogue color");tap(1);phase=9;wait=8;return true;}
    if(phase==9){
        check(!SupplyScene::open&&!active&&robin.heart==energy-entry&&robin.gold==gold&&QAAccountSnapshot()==assets,"closing preparation preserves the paid sortie and all remaining assets");
        MergeTutorial::tapBox(lobbyStart(layout()));
        check(SupplyScene::open&&!entryChoiceOpen&&robin.heart==energy-entry,"reopening the same preparation never charges admission twice");
        phase=10;wait=8;return true;
    }
    if(phase==10){phase=11;wait=8;return true;}
    if(phase==11){load();phase=12;wait=8;return true;}
    if(phase==12){
        expected=SupplyScene::formation.board;overflow=SupplyScene::formation.tray;tap(2);
        phase=13;wait=20;return true;
    }
    if(phase==13){
        if(!active){if(tick>1200){check(false,"supply confirmation starts battle");}return true;}
        if(entering()||supplyCombatAge>=0)return true;
        bool same=run.board.size()==expected.size()&&run.tray.size()==overflow.size();
        for(int i=0;same&&i<(int)expected.size();++i){const auto& a=expected[i];const auto& b=run.board[i];same=a.family==b.family&&a.crew==b.crew&&a.ownedId==b.ownedId&&a.x==b.x&&a.y==b.y&&QuarterTurns(a)==QuarterTurns(b);}
        check(same&&introElapsed<0&&!hasReelSymbols&&!run.spinPending&&run.spins==SpinLimit&&run.battleEnergy==Run::BattleEnergyMax,"confirmed formation starts with no automatic roulette or extra cards");
        check(robin.heart==energy-entry,"grid confirmation starts the paid sortie without a second energy debit");
        Run restored;check(restored.decode(robin.mergeRouletteRun)&&restored.board.size()==expected.size(),"prepared formation persists in the ordinary run journal");
        check(!CastleTutorialLive()||gCastleTutorialStep==CastleTutorial::Spin,"live tutorial preparation continues into the manual roulette lesson");
        capture("04-prepared-monster-battle");phase=14;wait=10;return true;
    }
    if(phase==610){
        place(spare);if(SupplyScene::used()<5)place(lastPoint);
        if(!check(SupplyScene::used()==BattleSupply::allowance(robin.lv),"rejection fixture naturally fills its five supply points"))return true;
        deniedDrag(false);capture("denied-supply");phase=620;return true;
    }
    if(phase==620){
        if(SupplyScene::rejectedDropVisible())return true;
        check(assets==QAAccountSnapshot(),"denial outline expires on elapsed time without changing account assets");
        capture("denied-expired");trace("DONE battle supply native review");done=true;return true;
    }
    trace("DONE battle supply native review");done=true;
    return true;
#else
    (void)path;return false;
#endif
}
