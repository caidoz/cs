// Keep the native castle/actor world above the preparation controls. The lower
// grid and owned catalogue share source pixels and independent scroll offsets.
int tutorialRevealed=-1;
float boardPanX=0,boardPanY=0,stockPan=0,gesturePanX=0,gesturePanY=0;
float dragX=0,dragY=0;
float grabX=.5f,grabY=.5f,scrollThumbGrab=0;
float stockVelocity=0,stockLastX=0;
std::chrono::steady_clock::time_point stockMovedAt;
bool stockLayoutValid=false;
int stockLayoutBuilds=0,stockLayoutCell=0,stockLayoutRows=0,stockLayoutPan=0;
bool stockLayoutUpright=false;
Box stockLayoutBox={};
int dragTurns=0;
Block rejectedDrop;
bool rejectedDropOnGrid=false;
Box rejectedDropPoint={};
std::chrono::steady_clock::time_point rejectedDropUntil;
bool rejectedDropVisible(){return std::chrono::steady_clock::now()<rejectedDropUntil;}
float worldLift=0;
float entryClock=MergeCastleTransition::Duration;
unsigned long long entryFrame=~0ULL;
bool entryArriving(){return entryClock<MergeCastleTransition::Duration;}
void beginEntry(){entryClock=MergeCastleTransition::CoverEnd;entryFrame=~0ULL;}
void advanceEntry(){
    const auto frame=cocos2d::Director::getInstance()->getTotalFrames();
    if(entryFrame==frame)return;entryFrame=frame;
    if(!entryArriving()||(review&&reviewCapturePending))return;
    const float before=entryClock;
    entryClock=std::min(MergeCastleTransition::Duration,entryClock+std::min(.05f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime())));
    int count=0;for(int y=0;y<formation.shape.height;++y)for(int x=0;x<formation.shape.width;++x)count+=formation.shape.contains(x,y);
    for(int i=0;i<count;++i){const float land=MergeCastleTransition::TileLand(i,count);if(before<land&&entryClock>=land)PlayMusic(M_DOWN);}
}
int gesture=0,dragInventory=-1,dragBoard=-1;
std::chrono::steady_clock::time_point pressedAt;
struct StockCard {int inventory;Block block;Box box;ITEM item;bool acquired;};
std::vector<StockCard> stockCards;
std::vector<StockCard> catalogue;
void rebuildCatalogue(){
    stockLayoutValid=false;
    catalogue.clear();
    const auto owned=[](int type,int detail){for(int n:candidates)if(robin.inven[n].type==type&&robin.inven[n].detail==detail)return n;return -1;};
    for(int h=0;h<3;++h)for(int g=0;g<GearCount;++g){
        const int type=ownedGearTypes[g]+h,count=itemStartCnt[type+1]-itemStartCnt[type];
        for(int d=0;d<count;++d){
            const int n=owned(type,d);Block b;ITEM item;
            if(n>=0){item=robin.inven[n];if(!itemBlock(n,b,true))continue;}
            else {item=battleGearCopy(type,d,GRADE_NORMAL,0);b.family=Sword+g;b.level=GetItemStar(type,d,0);b.ownedDetail=d;
                MergeBoardGearShape(&item,&b.visualW,&b.visualH,&b.cells);b.geometryExplicit=true;}
            if(tutorialStock&&type==ITEM_GUNTLET&&d==0){
                Block lesson;tutorialBlock(TutorialGear,lesson);
                catalogue.push_back({TutorialGear,lesson,{},blockGearItem(lesson),true});
            }else if(b.level>=1&&b.level<=6)catalogue.push_back({n,b,{},item,n>=0||robin.equipGet[itemStartCnt[type]+d]});
        }
    }
    for(int c=0;CrewFeatureUnlocked()&&c<64;++c){const int n=owned(ITEM_CREW,c);Block b;
        b.crew=c;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);
        const bool seen=((uint32_t)robin.progression[Progression::CrewSeen+c/32]>>(c%32))&1u;
        catalogue.push_back({n,b,{},battleGearCopy(ITEM_CREW,c,0,0),n>=0||seen});
    }
}
void resetView(){tutorialRevealed=-1;boardPanX=boardPanY=stockPan=worldLift=stockVelocity=0;gesture=0;dragInventory=dragBoard=-1;rejectedDropUntil={};stockCards.clear();warehouseHero=0;rebuildCatalogue();}
void selectWarehouseHero(int h){if(h==0||IsGetHero(h)){warehouseHero=h;stockPan=stockVelocity=0;notice.clear();}}
struct SupplyLayout {Layout world,grid;Box boardView,stock;int stockRows;};
int footerInset(){return AdaptiveUi::portraitBottomInset(DX,DY)+(int)(8*DX/640.f);}
SupplyLayout sceneLayout(bool advance=false,bool settle=false){
    SupplyLayout view;const bool wasActive=active;const Shape priorShape=run.shape;
    active=true;run.shape=formation.shape;view.world=layout();run.shape=priorShape;active=wasActive;
    view.grid=view.world;
    const float s=view.world.scale;const int cell=view.world.cell;
    // Same bottom-up reservation as LoadoutMenuTop/GetStageSceneGroundY:
    // warehouse first, then the unchanged board, then the whole battle world.
    // Use the roulette battle board's native cells and fixed artwork zoom.
    const int displayCols=AdaptiveUi::uprightGrid()?formation.shape.height:formation.shape.width;
    const int displayRows=AdaptiveUi::uprightGrid()?formation.shape.width:formation.shape.height;
    const int bottom=footerInset()+(int)(112*s),stockHeight=displayRows*cell;
    view.stock={(int)(16*s),bottom+stockHeight,DX-(int)(32*s),stockHeight};
    const int boardBottom=view.stock.y+(int)(40*s);
    const int lift=std::max(0,boardBottom-(view.grid.board.y-displayRows*cell));
    if(settle)worldLift=(float)lift;
    else if(advance)worldLift=BattleMenuLayout::Approach(worldLift,(float)lift);
    const int shownLift=(int)std::round(worldLift);
    view.world.ground+=shownLift;view.world.arenaBottom+=shownLift;view.world.board.y+=shownLift;
    view.grid=view.world;view.grid.cell=view.grid.cellH=cell;
    view.boardView={(int)(16*s),view.grid.board.y,DX-(int)(32*s),displayRows*cell};
    boardPanX=std::max(0.f,std::min(boardPanX,(float)std::max(0,displayCols*cell-view.boardView.w)));
    boardPanY=std::max(0.f,std::min(boardPanY,(float)std::max(0,displayRows*cell-view.boardView.h)));
    const int left=displayCols*cell<=view.boardView.w?(DX-displayCols*cell)/2:view.boardView.x-(int)boardPanX;
    view.grid.board={left,view.boardView.y+(int)boardPanY,displayCols*cell,displayRows*cell};
    view.stockRows=displayRows;
    return view;
}
struct StockBand {int star,x,columns;bool first;};
std::vector<StockBand> stockBands;
int stockContentWidth=0;
EquipmentFootprint::Shape stockShape(const Block& b){const auto shape=Footprint(b);return AdaptiveUi::uprightGrid()?EquipmentFootprint::turn(shape,false):shape;}
void stockLayout(const SupplyLayout& l){
    const auto remember=[&](){stockLayoutValid=true;stockLayoutCell=l.grid.cell;stockLayoutRows=l.stockRows;stockLayoutUpright=AdaptiveUi::uprightGrid();stockLayoutBox=l.stock;stockLayoutPan=(int)stockPan;};
    if(stockLayoutValid&&stockLayoutCell==l.grid.cell&&stockLayoutRows==l.stockRows&&stockLayoutBox.w==l.stock.w&&stockLayoutUpright==AdaptiveUi::uprightGrid()){
        stockPan=std::max(0.f,std::min(stockPan,(float)std::max(0,stockContentWidth-l.stock.w)));
        const int dx=l.stock.x-stockLayoutBox.x+stockLayoutPan-(int)stockPan,dy=l.stock.y-stockLayoutBox.y;
        if(dx||dy)for(auto& card:stockCards){card.box.x+=dx;card.box.y+=dy;}
        remember();return;
    }
    ++stockLayoutBuilds;
    stockCards.clear();stockBands.clear();
    const int cell=l.grid.cell,rows=l.stockRows,columns=l.stock.w/cell,gap=(int)(16*l.world.scale);int bandX=0;
    struct CatalogShape {StockCard card;int x,y;};std::vector<CatalogShape> placed;
    for(int star=1;star<=6;++star){
        std::vector<std::vector<bool>> occupied(rows);int usedColumns=0;
        for(auto card:catalogue){Block b=card.block;if(b.level!=star)continue;
            // Catalogue rotations are authored quarter turns, never stretching.
            auto shape=stockShape(b);
            if(shape.h>rows&&shape.w<=rows){SetTurns(b,1);shape=stockShape(b);}
            if(shape.h>rows)continue;
            bool found=false;
            // Pack one continuous strip per rarity; viewport/page boundaries
            // never reserve empty columns or split a large item's free space.
            for(int x=0;!found;++x){
                for(int y=0;y+shape.h<=rows;++y){bool fits=true;
                    for(int dy=0;dy<shape.h;++dy)for(int dx=0;dx<shape.w;++dx)if(EquipmentFootprint::at(shape,dx,dy)&&x+dx<usedColumns&&occupied[y+dy][x+dx])fits=false;
                    if(!fits)continue;
                    usedColumns=std::max(usedColumns,x+shape.w);for(auto& row:occupied)row.resize(usedColumns,false);
                    for(int dy=0;dy<shape.h;++dy)for(int dx=0;dx<shape.w;++dx)if(EquipmentFootprint::at(shape,dx,dy))occupied[y+dy][x+dx]=true;
                    card.block=b;placed.push_back({card,bandX+x*cell,y});found=true;break;
                }
            }
        }
        if(usedColumns){stockBands.push_back({star,bandX,usedColumns,true});bandX+=usedColumns*cell+gap;}
    }
    if(stockBands.empty()){stockBands.push_back({1,0,columns,true});bandX=columns*cell+gap;}
    stockContentWidth=bandX-gap;
    stockPan=std::max(0.f,std::min(stockPan,(float)std::max(0,stockContentWidth-l.stock.w)));
    for(auto& p:placed){const auto shape=stockShape(p.card.block);p.card.box={l.stock.x+p.x-(int)stockPan,l.stock.y-p.y*cell,shape.w*cell,shape.h*cell};stockCards.push_back(p.card);}
    remember();
}
bool tutorialFocus(Box& from,Box& to){
    if(entryArriving())return false;
    const int next=tutorialNext();if(next<0)return false;
    const auto l=sceneLayout();stockLayout(l);Block b;if(!tutorialBlock(next,b))return false;
    bool found=false;for(const auto& card:stockCards)if(card.inventory==next){from=card.box;SetTurns(b,QuarterTurns(card.block));found=true;break;}
    if(!found)return false;
    if(tutorialRevealed!=next){
        tutorialRevealed=next;
        stockPan=std::max(0.f,std::min((float)std::max(0,stockContentWidth-l.stock.w),stockPan+from.x-l.stock.x));
        stockLayout(l);for(const auto& card:stockCards)if(card.inventory==next){from=card.box;break;}
    }
    for(int y=0;y<formation.shape.height;++y)for(int x=0;x<formation.shape.width;++x){
        b.x=x;b.y=y;if(!formation.fits(b))continue;to=cardBox(b,l.grid);
        if(l.boardView.has(to.x+to.w/2,to.y-to.h/2))return true;
    }
    return false;
}
void advanceStockScroll(const SupplyLayout& l,float dt){
    if(pointer>=0||std::abs(stockVelocity)<8*l.world.scale){if(pointer<0)stockVelocity=0;return;}
    dt=std::max(0.f,std::min(.05f,dt));
    const float maxPan=(float)std::max(0,stockContentWidth-l.stock.w);
    const float next=stockPan+stockVelocity*(1-std::exp(-7.f*dt))/7.f;
    stockPan=std::max(0.f,std::min(maxPan,next));stockVelocity*=std::exp(-7.f*dt);
    if(next<0||next>maxPan)stockVelocity=0;
}
bool stockGray(const StockCard& card){if(tutorialStock&&(card.inventory==TutorialGear||card.inventory==TutorialCrew))return tutorialLoaded(card.inventory);return !card.acquired||(card.inventory>=0&&(chosen(card.inventory)>0||basic(robin.inven[card.inventory])));}
void drawCatalogueCard(const StockCard& card){
    const bool gray=stockGray(card);
    if(card.inventory>=0&&!gray){drawBlock(card.block,card.box,false,&formation);return;}
    const auto& b=card.block;const auto& box=card.box;const auto shape=stockShape(b);
    const int savedGray=grayScale;grayScale=gray?32:0;
    const int border=gray?0x77818B:gridRankColor(b.level);
    const int ox=clipX,oy=clipY,oright=clipX2,obottom=clipY2;
    for(int y=0;y<shape.h;++y)for(int x=0;x<shape.w;++x)if(EquipmentFootprint::at(shape,x,y)){
        clipX=std::max(ox,box.x+box.w*x/shape.w);clipX2=std::min(oright,box.x+box.w*(x+1)/shape.w);
        clipY=std::min(oy,box.y-box.h*y/shape.h);clipY2=std::max(obottom,box.y-box.h*(y+1)/shape.h);
        DrawIllustratedCardFrame(box.x,box.y,box.w,box.h,b.level,false,card.item.type,b.level-1,border);
    }
    clipX=ox;clipY=oy;clipX2=oright;clipY2=obottom;
    grayScale=gray?32:0;
    Box art=inset(box,std::max(1,(int)(4*DX/640.f)));
    if(b.family>=Sword)boardGearArtwork(card.item,art,.96f,0,QuarterTurns(b));
    else {art.y+=12*DX/640;crewArt(b.crew,art,.90f,6*DX/640,-1,RIGHT,NativeArtworkScale::crewCard(DX/640.f));}
    grayScale=savedGray;
    footprintOutline(b,box,border,std::max(2,(int)(2*DX/640.f)));
    portraitRankBadge(b.level,box,b.level);
}
Box scrollTrack(const SupplyLayout& l){return {l.stock.x,l.stock.y-l.stock.h-(int)(l.world.scale),l.stock.w,std::max(6,(int)(6*l.world.scale))};}
Box scrollThumb(const SupplyLayout& l){
 const auto track=scrollTrack(l);const int maxPan=std::max(0,stockContentWidth-track.w);
 const int width=maxPan?std::min(track.w,std::max((int)(40*l.world.scale),track.w*track.w/stockContentWidth)):track.w;
 return {track.x+(maxPan?(int)(stockPan*(track.w-width)/maxPan):0),track.y,width,track.h};
}
Box scrollHit(const SupplyLayout& l){const auto track=scrollTrack(l);return {track.x,l.stock.y-l.stock.h,track.w,(int)(18*l.world.scale)};}
void scrollTo(const SupplyLayout& l,float x){
 const auto track=scrollTrack(l),thumb=scrollThumb(l);const int maxPan=std::max(0,stockContentWidth-track.w);
 stockPan=track.w>thumb.w?std::max(0.f,std::min((float)maxPan,(x-scrollThumbGrab-track.x)*maxPan/(track.w-thumb.w))):0;
}
const char* const GuideText=u8"창고에서 전투 덱으로 장비와 동료를 옮기세요.";
Box guideBox(const SupplyLayout& l){const float s=l.world.scale;return {(int)(16*s),footerInset()+(int)(96*s),DX-(int)(32*s),(int)(40*s)};}
void previewWorld(const Layout& l){
    const OBJECT saved=hero;const Run savedRun=run;const Stats savedStats=stats;
    const bool wasActive=active,oldPending=openingWeaponPending;
    const int oldHeroSortie=heroSortieAge,oldPartySortie=partySortieAge;
    const float oldEntry=entryElapsed,oldIntro=introElapsed,oldEvent=startEventElapsed;
    int best[GearCount]={};long long bestPower[GearCount]={};
    run=admitted?savedRun:formation;run.board=formation.board;run.tray=formation.tray;run.shape=formation.shape;
    // Preparation is a quiet equipment preview, never a paused attack pose.
    run.attacking=false;
    active=true;openingWeaponPending=false;heroSortieAge=partySortieAge=-1;
    if(!admitted){run.configureMonster(run.encounterNpc(run.wave));run.enemyHp=run.enemyMax=waveHp(run.stage,run.wave);}
    entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;
    for(int g=0;g<GearCount;++g){hero.equip[costumeSlots[g]]=ITEM();hero.equip[costumeSlots[g]].type=EMPTY;hero.equipImg[costumeSlots[g]]=0;}
    previewCrew.clear();
    for(const auto& b:formation.board){
        if(b.family<Roles){if(std::find(previewCrew.begin(),previewCrew.end(),b.crew)==previewCrew.end())previewCrew.push_back(b.crew);continue;}
        if(b.weaponHero)continue;const int g=b.family-Sword;if(g<0||g>=GearCount||b.level<best[g]||(b.level==best[g]&&b.ownedPower<bestPower[g]))continue;
        best[g]=b.level;bestPower[g]=b.ownedPower;hero.equip[costumeSlots[g]]=blockGearItem(b);hero.equipImg[costumeSlots[g]]=0;
    }
    refreshHeroVitals();run.lives=run.maxLives;
    run.setCastleHealth(SiegeVitals::profile(stats.heroHealth,stats.heroArmor,(int)robin.castle,CastleTeamBonus(2)).castle);
    preview=true;drawWorld(l,true);
    const int statSlide=(int)((1-MergeCastleTransition::BoardEnter(entryClock))*DX*.5f);
    drawPortraitStats({(int)(24*l.scale)-statSlide,l.arenaBottom,DX/2-(int)(32*l.scale),l.plateH},run.preview(stats),currentGuard(),run.lives,run.maxLives);
    drawBattleHeaderBackdrop(l);drawWaveHeader(l);
    preview=false;hero=saved;run=savedRun;stats=savedStats;active=wasActive;
    openingWeaponPending=oldPending;heroSortieAge=oldHeroSortie;partySortieAge=oldPartySortie;
    entryElapsed=oldEntry;introElapsed=oldIntro;startEventElapsed=oldEvent;
}
void drawGunNeighbors(){
    UnSectionClip(false);
                SetAlpha(32);SetColor(0);MemRect(0,DY,DX,DY,0x0D1923);
                label(u8"총 크기 비교 · 같은 배율",DX/2,DY-20,.8f);
                const float previous=entryElapsed;entryElapsed=MergeCastleTransition::Duration;
                for(int d=10;d<=15;++d){
                    Block b;bool found=false;for(int n:SupplyScene::candidates)if(robin.inven[n].type==ITEM_GUN&&robin.inven[n].detail==d&&SupplyScene::itemBlock(n,b,true)){found=true;break;}
                    if(!found)continue;
                    const auto shape=Footprint(b);const int sx=(d-10)%3*212,sy=DY-100-(d-10)/3*350;
                    const Box box={sx+(212-shape.w*64)/2,sy,shape.w*64,shape.h*64};
                    portraitSkin(0,{box.x-8,box.y+8,box.w+16,box.h+16});
                    for(int y=0;y<shape.h;++y)for(int x=0;x<shape.w;++x)portraitTile(inset({box.x+x*64,box.y-y*64,64,64},2),0);
                    drawBlock(b,box,false,&SupplyScene::formation);
                    for(int y=0;y<=shape.h;++y)MemRect(box.x-12,box.y-y*64,8,2,0xFFD447);
                    const auto bounds=WeaponCardBounds::Artwork[35+d];
                    const float height=(bounds.bottom-bounds.top)*NativeArtworkScale::gearFor(35+d);
                    char caption[120];std::snprintf(caption,sizeof(caption),"ID %02d   %dx%d",d+1,shape.w,shape.h);label(caption,sx+106,sy+38,.65f);
                    std::snprintf(caption,sizeof(caption),"%.1f px / %.2f cells",height,height/64);label(caption,sx+106,sy-220,.57f);
                }
                entryElapsed=previous;
}
void draw(){
    if(!open)return;
    ResetRectPoint();targets.clear();SetAlpha(32);SetColor(0);
    if(getenv("CS_GUN_NEIGHBOR_CAPTURE")&&getenv("CS_BATTLE_SUPPLY_REVIEW")){drawGunNeighbors();return;}
    advanceEntry();
    auto l=sceneLayout(true);const float s=l.world.scale;const int cell=l.grid.cell;
    const int controlsDrop=(int)((1-MergeCastleTransition::ControlsEnter(entryClock-MergeCastleTransition::CoverEnd))*(l.stock.y+48*s));
    l.stock.y-=controlsDrop;
    advanceStockScroll(l,cocos2d::Director::getInstance()->getDeltaTime());
    ticks+=1;previewWorld(l.world);
    const int pad=(int)(8*s),top=footerInset()+(int)(48*s)-controlsDrop;
    const Box warehouse={l.stock.x-pad,l.stock.y+pad,l.stock.w+2*pad,l.stock.h+2*pad};
    // Both surfaces keep identical grid geometry; stock has a neutral grey skin.
    int capacity=0;for(int y=0;y<formation.shape.height;++y)for(int x=0;x<formation.shape.width;++x)capacity+=formation.shape.contains(x,y);
    if(entryClock>=MergeCastleTransition::TileLand(capacity-1,capacity))portraitSkin(0,{l.grid.board.x-pad,l.grid.board.y+pad,l.grid.board.w+2*pad,l.grid.board.h+2*pad});
    DrawUiPanel(warehouse.x,warehouse.y,warehouse.w,warehouse.h,0x363A40,0x7C838C,NeutralPanel);
    char text[200];
    std::snprintf(text,sizeof(text),u8"보급력 %d / %d",used(),BattleSupply::allowance(robin.lv));
    label(text,(int)(112*s),top,.61f);
    const auto oldShape=run.shape;const float oldEntry=entryElapsed;run.shape=formation.shape;entryElapsed=entryClock;
    if(!entryArriving())SetSectionClip(l.boardView.x,l.boardView.y,l.boardView.w,l.boardView.h,false);
    int ordinal=0;
    for(int y=0;y<formation.shape.height;++y)for(int x=0;x<formation.shape.width;++x){
        if(!formation.shape.contains(x,y))continue;
        Box tile=gridBox(x,y,1,1,l.grid);float angle=0;
        if(gridArrivalPose(tile,angle,l.grid,ordinal++,capacity,entryClock))portraitTile(inset(tile,std::max(1,(int)(2*s))),angle);
    }
    for(int i=0;i<(int)formation.board.size();++i){const float age=entryClock-gridCardLand(formation,formation.board[i]);if(entryArriving()&&age<0)continue;const Box b=entryArriving()?gridCardPop(cardBox(formation.board[i],l.grid),age):cardBox(formation.board[i],l.grid);drawBlock(formation.board[i],b,false,&formation);if(i==selected)MemRectFrame(b.x,b.y,b.w,b.h,0xFFE189);}
    if(rejectedDropVisible()&&rejectedDropOnGrid){
        const auto shape=Footprint(rejectedDrop);
        for(int y=0;y<shape.h;++y)for(int x=0;x<shape.w;++x)if(EquipmentFootprint::at(shape,x,y)){
            const auto cell=inset(gridBox(rejectedDrop.x+x,rejectedDrop.y+y,1,1,l.grid),std::max(1,(int)(2*s)));
            MemRectFrameThick(cell.x,cell.y,cell.w,cell.h,0xFF3D43,std::max(2,(int)(3*s)));
        }
    }
    UnSectionClip(false);
    stockLayout(l);SetSectionClip(l.stock.x,l.stock.y+(int)(36*s),l.stock.w,l.stock.h+(int)(36*s),false);
    for(int bandIndex=0;bandIndex<(int)stockBands.size();++bandIndex){
        const auto& band=stockBands[bandIndex];if(!band.first)continue;
        int end=stockContentWidth;for(int next=bandIndex+1;next<(int)stockBands.size();++next)if(stockBands[next].first){end=stockBands[next].x-(int)(16*s);break;}
        const int startX=l.stock.x+band.x-(int)stockPan,endX=l.stock.x+end-(int)stockPan;
        if(endX<=l.stock.x||startX>=l.stock.x+l.stock.w)continue;
        const int left=std::min(std::max(l.stock.x+(int)(6*s),startX+(int)(6*s)),endX-(int)(92*s));
        DrawChestAtlasFrame(ChestImageId(BOX_PAID0+band.star-1),false,left,l.stock.y+(int)(34*s),false,32*s/512.f);
        DrawIcon(ICON_STAR,left+38*s,l.stock.y+28*s,22*s/(float)ITEMICONSIZE,COLOR_WHITE,false,false,true);
        std::snprintf(text,sizeof(text),"%d",band.star);label(text,left+(int)(74*s),l.stock.y+(int)(28*s),.62f,0xF7D47E);
    }
    UnSectionClip(false);
    SetSectionClip(l.stock.x,l.stock.y,l.stock.w,l.stock.h,false);
    for(const auto& band:stockBands){
        const int x=l.stock.x+band.x-(int)stockPan;
        const int first=std::max(0,(l.stock.x-x)/cell),last=std::min(band.columns,(l.stock.x+l.stock.w-x+cell-1)/cell);
        for(int y=0;y<l.stockRows;++y)for(int col=first;col<last;++col)
            portraitTile(inset({x+col*cell,l.stock.y-y*cell,cell,cell},std::max(1,(int)(2*s))),0,true);
    }
    for(const auto& card:stockCards){
        if(card.box.x+card.box.w<=l.stock.x||card.box.x>=l.stock.x+l.stock.w||card.box.y<=l.stock.y-l.stock.h||card.box.y-card.box.h>=l.stock.y)continue;
        drawCatalogueCard(card);
        if(card.acquired&&!available(card.inventory)){SetAlpha(12);MemRect(card.box.x,card.box.y,card.box.w,card.box.h,0x061019);SetAlpha(32);}
    }
    UnSectionClip(false);
    const auto track=scrollTrack(l),thumb=scrollThumb(l);
    MemRect(track.x,track.y,track.w,track.h,0x515760);
    MemRect(thumb.x,thumb.y,thumb.w,thumb.h,0xBEC4CD);
    run.shape=oldShape;entryElapsed=oldEntry;
    if(gesture==3){Block b;if(dragBoard>=0)b=formation.board[dragBoard];else if(itemBlock(dragInventory,b))SetTurns(b,dragTurns);else b.family=-1;
        if(b.family>=0){const float before=entryElapsed;entryElapsed=MergeCastleTransition::Duration;const auto shape=stockShape(b);
            const float gx=AdaptiveUi::uprightGrid()?grabY:grabX,gy=AdaptiveUi::uprightGrid()?Wide(b)-grabX:grabY;
            drawBlock(b,{(int)(dragX-gx*cell),(int)(dragY+gy*cell),shape.w*cell,shape.h*cell},true,&formation);entryElapsed=before;}}
    if(rejectedDropVisible()&&!rejectedDropOnGrid)MemRectFrameThick(rejectedDropPoint.x,rejectedDropPoint.y,rejectedDropPoint.w,rejectedDropPoint.h,0xFF3D43,std::max(2,(int)(3*s)));
    auto guide=guideBox(l);guide.y-=controlsDrop;
    const char* instruction=tutorialNext()==TutorialGear?u8"장갑을 위쪽 전투 덱으로 끌어 올리세요.":tutorialNext()==TutorialCrew?u8"동료도 위쪽 전투 덱으로 끌어 올리세요.":CastleTutorialLive()?u8"기본 편성을 확인하고 「세팅 완료」를 누르세요.":GuideText;
    DrawTutorialGuideLine(notice.empty()?instruction:notice.c_str(),guide.x,guide.y,guide.w,guide.h);
    ui(1,l.world.exit,"II");
    ui(2,{DX-(int)(200*s),footerInset()+(int)(52*s)-controlsDrop,(int)(176*s),(int)(48*s)},u8"세팅 완료",validate(),UiAction::PopupAction);
    if(entryArriving())targets.clear();
}
bool stockHit(const StockCard& card,float x,float y){
    if(!card.box.has(x,y))return false;const auto shape=stockShape(card.block);const int dx=(int)((x-card.box.x)/(card.box.w/(float)shape.w)),dy=(int)((card.box.y-y)/(card.box.h/(float)shape.h));
    return EquipmentFootprint::at(shape,dx,dy);
}
bool tryDrop(int inventory,int board,float x,float y){
    if(board<0&&tutorialNext()>=0&&inventory!=tutorialNext()){reject(u8"안내 중인 기본 보급 카드를 먼저 올려 주세요.");return false;}
    const auto l=sceneLayout();if(!l.boardView.has(x,y)){
        if(board>=0&&l.stock.has(x,y)){const bool removable=sources[board]>=0;selected=board;action(8);return removable;}
        reject(u8"창고 또는 전투 덱 안에 놓아 주세요.");return false;
    }
    const auto p=CombatGridProjection::logical(AdaptiveUi::uprightGrid(),formation.shape.width,(x-l.grid.board.x)/l.grid.cell,(l.grid.board.y-y)/l.grid.cellH);
    Block b;if(board>=0)b=formation.board[board];else{
        if(!available(inventory)||!itemBlock(inventory,b)){reject(u8"이미 실었거나 사용할 수 없는 보유품입니다.");return false;}
        if(used()+BattleSupply::cost(b.level)>BattleSupply::allowance(robin.lv)){rejectSupply(b);return false;}
        SetTurns(b,dragTurns);
    }
    b.x=(int)std::floor(p.x-grabX+.5f);b.y=(int)std::floor(p.y-grabY+.5f);
    if(!formation.fits(b,board)){reject(u8"그 위치에는 놓을 공간이 없습니다.");return false;}
    if(board>=0){formation.board[board]=b;selected=board;}
    else {formation.board.push_back(b);sources.push_back(tutorialStock?tutorialSource(inventory):inventory);selected=(int)sources.size()-1;}
    notice.clear();PlayMusic(M_BUTTON);return true;
}
bool drop(int inventory,int board,float x,float y){
    if(tryDrop(inventory,board,x,y)){rejectedDropUntil={};return true;}
    const auto l=sceneLayout();Block b;bool known=false;
    if(board>=0&&board<(int)formation.board.size()){b=formation.board[board];known=true;}
    else if(itemBlock(inventory,b)){SetTurns(b,dragTurns);known=true;}
    rejectedDropOnGrid=known&&l.boardView.has(x,y);
    if(rejectedDropOnGrid){
        const auto p=CombatGridProjection::logical(AdaptiveUi::uprightGrid(),formation.shape.width,(x-l.grid.board.x)/l.grid.cell,(l.grid.board.y-y)/l.grid.cellH);
        b.x=(int)std::floor(p.x-grabX+.5f);b.y=(int)std::floor(p.y-grabY+.5f);rejectedDrop=b;
    }else{const int size=std::max(24,(int)(32*l.world.scale));rejectedDropPoint={(int)x-size/2,(int)y+size/2,size,size};}
    // tryDrop owns the existing M_ERROR / sfx-ui-denied cue. Drawing the
    // transient outline never replays sound or changes placement/supply.
    rejectedDropUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(650);
    return false;
}
bool touch(int phase,int id,float x,float y){
    if(!open)return false;
    if(supplyDeparture||entryArriving())return true;
    const auto l=sceneLayout();
    if(phase==0){
        if(pointer>=0)return true;pointer=id;pressed=-1;downX=dragX=x;downY=dragY=y;gesture=0;dragInventory=dragBoard=-1;pressedAt=std::chrono::steady_clock::now();
        stockVelocity=0;stockLastX=x;stockMovedAt=pressedAt;stockLayout(l);
        for(const auto& t:targets)if(t.box.has(x,y))pressed=t.command;
        if(pressed>=0)return true;
        if(stockContentWidth>l.stock.w&&scrollHit(l).has(x,y)){
            const auto thumb=scrollThumb(l);scrollThumbGrab=x>=thumb.x&&x<=thumb.x+thumb.w?x-thumb.x:thumb.w*.5f;
            gesture=5;scrollTo(l,x);return true;
        }
        if(l.stock.has(x,y)){gesturePanX=stockPan;for(const auto& card:stockCards)if(stockHit(card,x,y)){
            dragInventory=card.inventory;dragTurns=QuarterTurns(card.block);
            const auto p=CombatGridProjection::logical(AdaptiveUi::uprightGrid(),Wide(card.block),(x-card.box.x)/l.grid.cell,(card.box.y-y)/l.grid.cellH);grabX=p.x;grabY=p.y;break;
        }gesture=1;}
        else if(l.boardView.has(x,y)){
            const auto p=CombatGridProjection::logical(AdaptiveUi::uprightGrid(),formation.shape.width,(x-l.grid.board.x)/l.grid.cell,(l.grid.board.y-y)/l.grid.cellH);
            dragBoard=formation.at((int)std::floor(p.x),(int)std::floor(p.y));gesture=2;gesturePanX=boardPanX;gesturePanY=boardPanY;
            if(dragBoard>=0){grabX=p.x-formation.board[dragBoard].x;grabY=p.y-formation.board[dragBoard].y;}
        }
        return true;
    }
    if(id!=pointer)return true;
    const float dx=x-downX,dy=y-downY,slack=8*DX/640.f;dragX=x;dragY=y;
    if(phase==1){
        if(gesture==5){scrollTo(l,x);return true;}
        const float held=std::chrono::duration<float>(std::chrono::steady_clock::now()-pressedAt).count();
        if(gesture==1){
            if(std::abs(dx)>slack&&std::abs(dx)>=std::abs(dy))gesture=4;
            else if(dragInventory>=0&&((dy>slack&&dy>std::abs(dx))||(held>.22f&&std::abs(dx)+std::abs(dy)>slack)))gesture=3;
        }
        if(gesture==2&&dragBoard>=0&&std::abs(dx)+std::abs(dy)>slack)gesture=3;
        if(gesture==4){
            const auto now=std::chrono::steady_clock::now();
            const float elapsed=std::max(.001f,std::chrono::duration<float>(now-stockMovedAt).count());
            const float speed=(stockLastX-x)/elapsed,cap=3200*DX/640.f;
            stockVelocity=std::max(-cap,std::min(cap,stockVelocity*.35f+speed*.65f));
            stockLastX=x;stockMovedAt=now;stockPan=gesturePanX-dx;stockLayout(l);
        }
        if(gesture==2&&dragBoard<0){boardPanX=gesturePanX-dx;boardPanY=gesturePanY+dy;sceneLayout();}
        return true;
    }
    if(phase==2||phase==3){
        const int command=pressed,mode=gesture,n=dragInventory,b=dragBoard;pointer=pressed=-1;gesture=0;dragInventory=dragBoard=-1;
        if(phase==3){stockVelocity=0;return true;}
        if(command>=0&&std::abs(dx)<slack&&std::abs(dy)<slack){for(const auto& t:targets)if(t.command==command&&t.box.has(x,y)){action(command);break;}return true;}
        if(mode==5){scrollTo(l,x);return true;}
        if(mode==4){
            stockPan=gesturePanX-dx;stockLayout(l);
            if(std::chrono::duration<float>(std::chrono::steady_clock::now()-stockMovedAt).count()>.12f)stockVelocity=0;
            return true;
        }
        if(mode==3){drop(n,b,x,y);return true;}
        if(std::abs(dx)<slack&&std::abs(dy)<slack){
            if(mode==1&&n>=0)add(n);
            else if(mode==2&&b>=0)selected=b;
        }
    }
    return true;
}
