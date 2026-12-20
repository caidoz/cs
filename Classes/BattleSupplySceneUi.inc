// Keep the native castle/actor world above the preparation controls. The lower
// grid and owned catalogue share source pixels and independent scroll offsets.
float boardPanX=0,boardPanY=0,stockPan=0,gesturePanX=0,gesturePanY=0;
float dragX=0,dragY=0;
float grabX=.5f,grabY=.5f;
int dragTurns=0;
float worldLift=0;
int gesture=0,dragInventory=-1,dragBoard=-1;
std::chrono::steady_clock::time_point pressedAt;
struct StockCard {int inventory;Block block;Box box;};
std::vector<StockCard> stockCards;
void resetView(){boardPanX=boardPanY=stockPan=worldLift=0;gesture=0;dragInventory=dragBoard=-1;stockCards.clear();}
struct SupplyLayout {Layout world,grid;Box boardView,stock;int stockRows;};
SupplyLayout sceneLayout(bool advance=false){
    SupplyLayout view;const bool wasActive=active;const Shape priorShape=run.shape;
    active=true;run.shape=formation.shape;view.world=layout();run.shape=priorShape;active=wasActive;
    view.grid=view.world;
    const float s=view.world.scale;const int cell=view.grid.cell;
    // Same bottom-up reservation as LoadoutMenuTop/GetStageSceneGroundY:
    // warehouse first, then the unchanged board, then the whole battle world.
    // The 3 native 64px rows reserve the old warehouse's 4 x 48px height.
    const int bottom=(int)(64*s),stockHeight=3*cell+(int)(20*s);
    view.stock={(int)(16*s),bottom+stockHeight,DX-(int)(32*s),stockHeight};
    const int boardBottom=view.stock.y+(int)(40*s);
    const int lift=std::max(0,boardBottom-(view.grid.board.y-view.grid.board.h));
    if(advance)worldLift=BattleMenuLayout::Approach(worldLift,(float)lift);
    const int shownLift=(int)std::round(worldLift);
    view.world.ground+=shownLift;view.world.arenaBottom+=shownLift;view.world.board.y+=shownLift;
    view.grid=view.world;
    const int displayCols=AdaptiveUi::uprightGrid()?formation.shape.height:formation.shape.width;
    const int displayRows=AdaptiveUi::uprightGrid()?formation.shape.width:formation.shape.height;
    view.boardView={(int)(16*s),view.grid.board.y,DX-(int)(32*s),displayRows*cell};
    boardPanX=std::max(0.f,std::min(boardPanX,(float)std::max(0,displayCols*cell-view.boardView.w)));
    boardPanY=std::max(0.f,std::min(boardPanY,(float)std::max(0,displayRows*cell-view.boardView.h)));
    const int left=displayCols*cell<=view.boardView.w?(DX-displayCols*cell)/2:view.boardView.x-(int)boardPanX;
    view.grid.board={left,view.boardView.y+(int)boardPanY,displayCols*cell,displayRows*cell};
    view.stockRows=3;
    return view;
}
struct StockBand {int star,x,columns;};
std::vector<StockBand> stockBands;
int stockContentWidth=0;
EquipmentFootprint::Shape stockShape(const Block& b){const auto shape=Footprint(b);return AdaptiveUi::uprightGrid()?EquipmentFootprint::turn(shape,false):shape;}
void stockLayout(const SupplyLayout& l){
    stockCards.clear();stockBands.clear();
    const int cell=l.grid.cell,rows=l.stockRows,gap=(int)(16*l.world.scale);int bandX=0;
    struct CatalogShape {int n,x,y;Block b;};std::vector<CatalogShape> placed;
    for(int star=1;star<=6;++star){
        bool owned=false;for(int n:candidates){Block b;if(itemBlock(n,b,true)&&b.level==star){owned=true;break;}}
        if(!owned)continue;
        std::vector<std::vector<bool>> occupied(rows,std::vector<bool>(4,false));int columns=4;
        for(int n:candidates){Block b;if(!itemBlock(n,b,true)||b.level!=star)continue;
            // Catalogue rotations are authored quarter turns, never stretching.
            auto shape=stockShape(b);
            if(shape.h>rows&&shape.w<=rows){SetTurns(b,1);shape=stockShape(b);}
            if(shape.h>rows)continue;
            bool found=false;
            for(int x=0;!found;++x){
                if(x+shape.w>columns){columns=x+shape.w;for(auto& row:occupied)row.resize(columns,false);}
                for(int y=0;y+shape.h<=rows;++y){bool fits=true;
                    for(int dy=0;dy<shape.h;++dy)for(int dx=0;dx<shape.w;++dx)if(EquipmentFootprint::at(shape,dx,dy)&&occupied[y+dy][x+dx])fits=false;
                    if(!fits)continue;
                    for(int dy=0;dy<shape.h;++dy)for(int dx=0;dx<shape.w;++dx)if(EquipmentFootprint::at(shape,dx,dy))occupied[y+dy][x+dx]=true;
                    placed.push_back({n,bandX+x*cell,y,b});found=true;break;
                }
            }
        }
        stockBands.push_back({star,bandX,columns});bandX+=columns*cell+gap;
    }
    if(stockBands.empty()){stockBands.push_back({1,0,4});bandX=4*cell+gap;}
    stockContentWidth=bandX-gap;
    stockPan=std::max(0.f,std::min(stockPan,(float)std::max(0,stockContentWidth-l.stock.w)));
    for(const auto& p:placed){const auto shape=stockShape(p.b);Box b={l.stock.x+p.x-(int)stockPan,l.stock.y-(int)(20*l.world.scale)-p.y*cell,shape.w*cell,shape.h*cell};stockCards.push_back({p.n,p.b,b});}
}
void previewWorld(const Layout& l){
    const OBJECT saved=hero;const Run savedRun=run;const Stats savedStats=stats;
    const bool wasActive=active,oldPending=openingWeaponPending;
    const int oldHeroSortie=heroSortieAge,oldPartySortie=partySortieAge;
    const float oldEntry=entryElapsed,oldIntro=introElapsed,oldEvent=startEventElapsed;
    int best[GearCount]={};long long bestPower[GearCount]={};
    run=formation;active=true;openingWeaponPending=false;heroSortieAge=partySortieAge=-1;
    entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;
    for(int g=0;g<GearCount;++g){hero.equip[costumeSlots[g]]=ITEM();hero.equip[costumeSlots[g]].type=EMPTY;hero.equipImg[costumeSlots[g]]=0;}
    previewCrew.clear();
    for(const auto& b:formation.board){
        if(b.family<Roles){if(std::find(previewCrew.begin(),previewCrew.end(),b.crew)==previewCrew.end())previewCrew.push_back(b.crew);continue;}
        if(b.weaponHero)continue;const int g=b.family-Sword;if(g<0||g>=GearCount||b.level<best[g]||(b.level==best[g]&&b.ownedPower<bestPower[g]))continue;
        best[g]=b.level;bestPower[g]=b.ownedPower;hero.equip[costumeSlots[g]]=blockGearItem(b);hero.equipImg[costumeSlots[g]]=0;
    }
    refreshHeroVitals();run.lives=run.maxLives;
    preview=true;drawWorld(l,true);
    drawPortraitStats({(int)(24*l.scale),l.arenaBottom,DX/2-(int)(32*l.scale),l.plateH},run.preview(stats),currentGuard(),run.lives,run.maxLives);
    preview=false;hero=saved;run=savedRun;stats=savedStats;active=wasActive;
    openingWeaponPending=oldPending;heroSortieAge=oldHeroSortie;partySortieAge=oldPartySortie;
    entryElapsed=oldEntry;introElapsed=oldIntro;startEventElapsed=oldEvent;
    drawPortraitTopbar();
}
void draw(){
    if(!open)return;
    ResetRectPoint();targets.clear();SetAlpha(32);SetColor(0);
    const auto l=sceneLayout(true);const float s=l.world.scale;const int cell=l.grid.cell;
    ticks+=1;previewWorld(l.world);
    // Keep the existing battle world, stat bars and grid. Only replace its reel
    // and action-button area with the horizontally scrolling owned warehouse.
    const int top=l.stock.y+(int)(32*s);
    DrawUiPanel(0,top,DX,top,0x0D1923,0x3D5664);
    char text[200];std::snprintf(text,sizeof(text),u8"보급력 %d / %d",used(),BattleSupply::allowance(robin.lv));
    label(text,DX/4,top-(int)(5*s),.61f);
    label(u8"보유품 ↔ · 비용 = ★",DX*3/4,top-(int)(5*s),.61f);
    const auto oldShape=run.shape;const float oldEntry=entryElapsed;run.shape=formation.shape;entryElapsed=MergeCastleTransition::Duration;
    SetSectionClip(l.boardView.x,l.boardView.y,l.boardView.w,l.boardView.h,false);
    for(int y=0;y<formation.shape.height;++y)for(int x=0;x<formation.shape.width;++x)panel(gridBox(x,y,1,1,l.grid),0x1C303E,0x46606D);
    for(int i=0;i<(int)formation.board.size();++i){const Box b=cardBox(formation.board[i],l.grid);drawBlock(formation.board[i],b,false,&formation);if(i==selected)MemRectFrame(b.x,b.y,b.w,b.h,0xFFE189);}
    UnSectionClip(false);
    stockLayout(l);SetSectionClip(l.stock.x,l.stock.y,l.stock.w,l.stock.h,false);
    for(const auto& band:stockBands){
        const int x=l.stock.x+band.x-(int)stockPan;
        if(x+band.columns*cell<=l.stock.x||x>=l.stock.x+l.stock.w)continue;
        std::snprintf(text,sizeof(text),u8"★%d 보관함",band.star);label(text,x+band.columns*cell/2,l.stock.y,.62f,0xF7D47E);
        DrawUiPanel(x,l.stock.y-(int)(20*s),band.columns*cell,l.stockRows*cell,0x152B36,0xA48E59);
        const int first=std::max(0,(l.stock.x-x)/cell),last=std::min(band.columns,(l.stock.x+l.stock.w-x+cell-1)/cell);
        for(int y=0;y<l.stockRows;++y)for(int col=first;col<last;++col)panel({x+col*cell,l.stock.y-(int)(20*s)-y*cell,cell,cell},0x152B36,0x354E5C);
    }
    for(const auto& card:stockCards){
        if(card.box.x+card.box.w<=l.stock.x||card.box.x>=l.stock.x+l.stock.w||card.box.y<=l.stock.y-l.stock.h||card.box.y-card.box.h>=l.stock.y)continue;
        drawBlock(card.block,card.box,!available(card.inventory),&formation);
        if(!available(card.inventory)){SetAlpha(20);MemRect(card.box.x,card.box.y,card.box.w,card.box.h,0x061019);SetAlpha(32);}
    }
    UnSectionClip(false);
    if(!stockCards.empty()){
        const int track=l.stock.w,thumb=std::min(track,std::max(cell/2,track*track/std::max(track,stockContentWidth)));
        const int offset=stockContentWidth>track?(int)(stockPan*(track-thumb)/(stockContentWidth-track)):0;
        MemRect(l.stock.x,l.stock.y-l.stock.h+3,track,2,0x354E5C);
        MemRect(l.stock.x+offset,l.stock.y-l.stock.h+3,thumb,2,0xD9BD78);
    }
    run.shape=oldShape;entryElapsed=oldEntry;
    if(gesture==3){Block b;if(dragBoard>=0)b=formation.board[dragBoard];else if(itemBlock(dragInventory,b))SetTurns(b,dragTurns);else b.family=-1;
        if(b.family>=0){const float before=entryElapsed;entryElapsed=MergeCastleTransition::Duration;const auto shape=stockShape(b);
            const float gx=AdaptiveUi::uprightGrid()?grabY:grabX,gy=AdaptiveUi::uprightGrid()?Wide(b)-grabX:grabY;
            drawBlock(b,{(int)(dragX-gx*cell),(int)(dragY+gy*cell),shape.w*cell,shape.h*cell},true,&formation);entryElapsed=before;}}
    if(!notice.empty())DrawUiTextBox(notice.c_str(),16*s,top+58*s,DX-32*s,48*s,0xFFE2A2,.6f*s);
    ui(1,{8*(int)s,(int)(56*s),(int)(96*s),(int)(48*s)},u8"취소");
    ui(7,{(int)(112*s),(int)(56*s),(int)(96*s),(int)(48*s)},u8"회전",selected>=0);
    ui(8,{(int)(216*s),(int)(56*s),(int)(96*s),(int)(48*s)},u8"내리기",selected>=0&&sources[selected]>=0);
    ui(2,{DX-(int)(184*s),(int)(56*s),(int)(176*s),(int)(48*s)},u8"전투 시작",validate(),UiAction::PopupAction);
}
bool stockHit(const StockCard& card,float x,float y){
    if(!card.box.has(x,y))return false;const auto shape=stockShape(card.block);const int dx=(int)((x-card.box.x)/(card.box.w/(float)shape.w)),dy=(int)((card.box.y-y)/(card.box.h/(float)shape.h));
    return EquipmentFootprint::at(shape,dx,dy);
}
bool drop(int inventory,int board,float x,float y){
    const auto l=sceneLayout();if(!l.boardView.has(x,y)){if(board>=0&&l.stock.has(x,y)&&sources[board]>=0){selected=board;action(8);return true;}return false;}
    const auto p=CombatGridProjection::logical(AdaptiveUi::uprightGrid(),formation.shape.width,(x-l.grid.board.x)/l.grid.cell,(l.grid.board.y-y)/l.grid.cellH);
    Block b;if(board>=0)b=formation.board[board];else{
        if(!available(inventory)||!itemBlock(inventory,b)){reject(u8"이미 실었거나 사용할 수 없는 보유품입니다.");return false;}
        if(used()+BattleSupply::cost(b.level)>BattleSupply::allowance(robin.lv)){reject(u8"보급력이 부족합니다.");return false;}
        SetTurns(b,dragTurns);
    }
    b.x=(int)std::floor(p.x-grabX+.5f);b.y=(int)std::floor(p.y-grabY+.5f);
    if(!formation.fits(b,board)){reject(u8"그 위치에는 놓을 공간이 없습니다.");return false;}
    if(board>=0){formation.board[board]=b;selected=board;}
    else {formation.board.push_back(b);sources.push_back(inventory);selected=(int)sources.size()-1;}
    notice.clear();PlayMusic(M_BUTTON);return true;
}
bool touch(int phase,int id,float x,float y){
    if(!open)return false;const auto l=sceneLayout();
    if(phase==0){
        if(pointer>=0)return true;pointer=id;pressed=-1;downX=dragX=x;downY=dragY=y;gesture=0;dragInventory=dragBoard=-1;pressedAt=std::chrono::steady_clock::now();
        for(const auto& t:targets)if(t.box.has(x,y))pressed=t.command;
        if(pressed>=0)return true;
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
        const float held=std::chrono::duration<float>(std::chrono::steady_clock::now()-pressedAt).count();
        if(gesture==1){
            if(dragInventory>=0&&((dy>slack&&dy>std::abs(dx))||(held>.22f&&std::abs(dx)+std::abs(dy)>slack)))gesture=3;
            else if(std::abs(dx)>slack&&std::abs(dx)>=std::abs(dy))gesture=4; // Latch horizontal scrolling until release.
        }
        if(gesture==2&&dragBoard>=0&&std::abs(dx)+std::abs(dy)>slack)gesture=3;
        if(gesture==4){stockPan=gesturePanX-dx;sceneLayout();}
        if(gesture==2&&dragBoard<0){boardPanX=gesturePanX-dx;boardPanY=gesturePanY+dy;sceneLayout();}
        return true;
    }
    if(phase==2||phase==3){
        const int command=pressed,mode=gesture,n=dragInventory,b=dragBoard;pointer=pressed=-1;gesture=0;dragInventory=dragBoard=-1;
        if(phase==3)return true;
        if(command>=0&&std::abs(dx)<slack&&std::abs(dy)<slack){for(const auto& t:targets)if(t.command==command&&t.box.has(x,y)){action(command);break;}return true;}
        if(mode==3){drop(n,b,x,y);return true;}
        if(std::abs(dx)<slack&&std::abs(dy)<slack){
            if(mode==1&&n>=0)add(n);
            else if(mode==2&&b>=0)selected=b;
        }
    }
    return true;
}
