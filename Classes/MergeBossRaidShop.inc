// 보스 습격의 3칸 룰렛 상점 화면, 성의 자리, 중간 저장. 규칙은 BossRaidShop.h.
// Included inside namespace BossRaidScene (MergeBossRaid.inc).
//
//전투는 멈추지 않는다. 아래 3칸에 동료·장비가 서고, 하나를 사면 곧바로 다시 돈다.
//산 동료는 성의 자리에 앉고, 장비는 히어로에게 걸쳐진다.
BossShop::Shop shop;
struct Seat {float x=0,foot=0;};
std::vector<Seat> seats;          //앉는 순서대로. 방마다 고르게 찬다.
float saveClock=0,reelAge=10;
//보유 리스트의 스크롤.
float listScroll=0,listGoal=-1,listStart=0,listDownY=0;int listFinger=-1;bool listDragged=false;
//떨어지는 동전.
struct Coin {float x=0,y=0,vx=0,vy=0,floor=0,age=0,start=0,fromX=0,fromY=0;double value=0;bool flying=false,done=false;};
std::vector<Coin> coins;
float goldPulse=0,productionClock=0;int coinArrivals=0,coinSoundClock=0;unsigned coinSerial=0;
enum {CoinLimit=60};
//보유 리스트의 차례와, 막 켜진 칸의 연출.
struct ListEntry {BossShop::Item item;bool active;int seat;};
std::vector<ListEntry> listCache;long long listStamp=-1;bool listPrimed=false;
std::vector<long long> listLit;
std::map<long long,std::pair<float,float>> listPos;
std::map<long long,float> listWake;
void showInList(long long key);
void advanceList(float step);
void advanceCoins(float step);
int promptFinger=-1,promptPressed=-1;
enum {SeatMinimum=16,SeatLimit=24};
const int gearItemTypes[BossShop::PartCount]={ITEM_SWORD,ITEM_ARMOR,ITEM_GREAVES,ITEM_HELM,ITEM_GUNTLET,ITEM_KILT,ITEM_NECK,ITEM_RING};
//몸 부위 여섯은 히어로 라인마다 종류가 다르다(검·총·부메랑 …). 장신구는 셋이 같이 쓴다.
int gearItemType(int slot){
    const int part=BossShop::partOf(slot),who=BossShop::wearer(slot);
    return gearItemTypes[part]+(who>=0?who:0);
}

//---- 성의 자리 ----
constexpr float CrewScale=.8f;   //성 안의 동료는 히어로보다 20% 작다
//
//정해진 자리는 성의 방이다. 동료의 크기는 성이나 화면에 따라 달라지지 않으며, 방이 좁아도 줄이지 않고
//간격을 좁혀 겹쳐 앉는다. 큰 성에서 화면 위로 넘어간 방은 화면을 오르내려 보여 준다.
void buildSeats(){
    const float s=scale()*storeOverviewScale();
    struct Room {float x,top,w,h;int cols,rows,used;};
    std::vector<Room> rooms,all;
    const float k=hull.w/(2.f*std::max(1,PortraitCastleArt::Sizes[castle].w));
    Layout l=layout();l.ground=ground;
    raidCastleView=true;const Box gun=castleCannonBox(l);raidCastleView=false;
    for(int i=CastleInteriorParts::Begin(castle);i<CastleInteriorParts::End(castle);++i){
        const auto& p=CastleInteriorParts::Parts[i];
        if(p.structure)continue;
        Room r={hull.x+p.x*k,hull.y-p.y*k,p.w*k,p.h*k,1,1,0};
        const float x0=std::max(r.x,2*s);r.w-=x0-r.x;r.x=x0;
        if(r.w<26*s)continue;
        all.push_back(r);
        //포신에 가리는 쪽은 비운다.
        if(r.top>gun.y-gun.h&&r.top-r.h<gun.y&&r.x+r.w>gun.x){r.w=gun.x-r.x;if(r.w<40*s)continue;}
        rooms.push_back(r);
    }
    seats.clear();
    struct Packing {float step;int rows;float rowHeight;};
    static const Packing packings[]={{34,2,34},{28,2,30},{22,2,28},{22,3,22},{18,3,20},{14,4,16}};
    float slot=34*s;
    const auto pack=[&]{
        for(const Packing& p:packings){
            slot=p.step*s;int total=0;
            for(auto& r:rooms){r.rows=std::max(1,std::min(p.rows,(int)(r.h/(p.rowHeight*s))));r.cols=std::max(1,(int)((r.w-8*s)/slot));total+=r.cols*r.rows;}
            if(total>=SeatLimit)return total;
        }
        int total=0;for(const auto& r:rooms)total+=r.cols*r.rows;return total;
    };
    //포를 피해서는 자리가 모자라면 포 뒤의 방도 쓴다.
    if(rooms.empty()||pack()<SeatMinimum){rooms=all;if(rooms.empty())return;pack();}
    for(int guard=0;guard<SeatMinimum;++guard){
        int total=0;for(const auto& r:rooms)total+=r.cols*r.rows;if(total>=SeatMinimum)break;
        Room* best=nullptr;float area=-1;
        for(auto& r:rooms){const float available=r.w*r.h/(r.cols*r.rows+1.f);if(available>area){area=available;best=&r;}}
        if(!best)break;
        if(best->w/best->cols>=best->h/best->rows)++best->cols;else ++best->rows;
    }
    while((int)seats.size()<SeatLimit){
        Room* best=nullptr;float fill=2;
        for(auto& r:rooms){const int cap=r.cols*r.rows;if(r.used>=cap)continue;
            const float f=(r.used+.5f)/cap;if(f<fill){fill=f;best=&r;}}
        if(!best)break;
        const Room& r=*best;
        const int row=best->used/r.cols,at=best->used%r.cols;++best->used;
        //한 줄 안에서는 가운데부터 앉는다.
        const int middle=(r.cols-1)/2,col=at%2?middle+(at+1)/2:middle-at/2;
        const float usable=std::max(slot,r.w-8*s),pitch=usable/r.cols,rise=std::min(20*s,r.h*.6f/std::max(1,r.rows));
        Seat seat;
        seat.x=r.x+4*s+pitch*(col+.5f)+(row%2?pitch*.22f:-pitch*.04f);
        seat.foot=r.top-r.h+r.h*.05f+5*s+row*rise;
        seats.push_back(seat);
    }
}
Member seatedMember(int index,int crew){
    Member m;m.crew=crew;
    if(seats.empty())return m;
    const Seat& seat=seats[index%(int)seats.size()];
    m.npc=crewData[crew*CREWDATASIZE+CREWDATA_TYPE];m.cmf=enemyData[m.npc*ENEMYDATASIZE+ENEMYDATA_CMF];
    if(cmfLoaded[m.cmf]!=m.cmf)CmfRead(m.cmf,m.cmf);
    const auto* stand=cmfMotionImgSize[m.cmf]+crewPos[m.npc*5]*4;
    m.zoom=actorZoom()*CrewScale;
    m.x=seat.x;m.foot=seat.foot;m.height=std::max(1,(int)stand[3])*m.zoom;
    armMember(m);
    return m;
}
void syncMembers(){
    members.clear();
    for(int i=0;i<(int)shop.team.size();++i)members.push_back(seatedMember(i,shop.team[i].id));
}
//산 장비는 그 히어로에게 걸쳐 보인다. 장신구는 그림이 몸에 붙지 않는다.
void applyHeroGear(){
    for(int slot=0;slot<BossShop::NeckSlot;++slot){
        const BossShop::Item& item=shop.gear[slot];
        if(!item.valid())continue;
        const int who=BossShop::wearer(slot),part=BossShop::partOf(slot);
        ITEM worn={};MakeItem(&worn,item.id/1000,1,GRADE_NORMAL,item.id%1000,0);
        actors[who].body.equip[costumeSlots[part]]=worn;actors[who].caster.equip[costumeSlots[part]]=worn;
    }
}

//---- 살 수 있는 것: 보유분과, 겹칠 때 대신 나올 미획득 ----
std::vector<BossShop::Item> buildPool(){
    std::vector<BossShop::Item> out;
    std::vector<LobbyCamp::Owned> owned=portraitCampOwned();
    if(review&&std::getenv("CS_RAID_REVIEW")){
        owned.clear();const char* value=std::getenv("CS_RAID_CREW");
        const int n=std::max(0,std::min(64,value?std::atoi(value):12));
        for(int i=0;i<n;++i){const int id=(i*5)%64;owned.push_back({id,MergeTrees::Star(id),1});}
    }
    for(int c=0;c<64;++c){
        const int npc=crewData[c*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
        if(cmf<0||cmf>=MAXCMF)continue;
        BossShop::Item item;item.kind=BossShop::Ally;item.id=c;item.star=std::max(1,std::min(6,MergeTrees::Star(c)));item.owned=false;
        for(const auto& q:owned)if(q.id==c&&q.level>0){item.owned=true;item.level=std::max(item.level,(int)q.level);}
        if(const AllyBalance::Profile* profile=AllyBalance::Get(c)){item.percent=profile->attackPercent;item.intervalMs=profile->attackMs;}
        out.push_back(item);
    }
    for(int slot=0;slot<BossShop::SlotCount;++slot){
        const int type=gearItemType(slot),who=BossShop::wearer(slot);
        const int count=std::min(1000,(int)itemStartCnt[type+1]-(int)itemStartCnt[type]);
        for(int detail=0;detail<count;++detail){
            BossShop::Item item;item.kind=BossShop::Gear;item.id=type*1000+detail;item.slot=slot;
            item.star=std::max(1,std::min(6,GetItemStar(type,detail,GRADE_NORMAL)));item.owned=false;
            for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type==type&&robin.inven[n].detail==detail&&(robin.inven[n].lv>0||robin.inven[n].count>0))item.owned=true;
            for(const ITEM& worn:wornEquip)if(worn.type==type&&worn.detail==detail)item.owned=true;
            //다른 히어로가 끼고 있는 것도 보유분이다.
            if(who>=0)for(const ITEM& worn:robin.charData[who].equip)if(worn.type==type&&worn.detail==detail)item.owned=true;
            out.push_back(item);
        }
    }
    return out;
}

//---- 중간 저장 ----
std::string savePath(){
    const char* reviewPath=review?std::getenv("CS_MERGE_REVIEW_PATH"):nullptr;
    const auto deadline=robin.bossInvasion.value[BossInvasion::Deadline];
    const std::string suffix=deadline>0?"boss_raid_"+std::to_string(gNetUserId)+"_"+std::to_string(deadline)+".sav":"boss_raid.sav";
    return (reviewPath?std::string(reviewPath):cocos2d::FileUtils::getInstance()->getWritablePath())+suffix;
}
//다른 검증 실행은 저장 파일을 건드리지 않는다.
bool saveAllowed(){return !review||std::getenv("CS_RAID_REVIEW")||std::getenv("CS_RAID_SWARM_REVIEW");}
bool publishSave(const std::string& temp,const std::string& path){
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
    // FileUtilsWin32::renameFile unlinks the live file before MoveFile. A
    // sharing violation on the temporary file must not erase the previous run.
    const auto wide=[](const std::string& value){
        const int count=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,value.c_str(),(int)value.size(),nullptr,0);
        std::wstring result(count>0?count:0,L'\0');
        if(count>0)MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,value.c_str(),(int)value.size(),&result[0],count);
        return result;
    };
    const auto from=wide(temp),to=wide(path);
    return !from.empty()&&!to.empty()&&MoveFileExW(from.c_str(),to.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
    return cocos2d::FileUtils::getInstance()->renameFile(temp,path);
#endif
}
void writeSave(){
    saveClock=0;
    if(!open||state.over()||!saveAllowed())return;
    invasionSnapshot();
    BossShop::Meta meta;meta.castle=castle;meta.region=state.waveRegion;meta.hero=curHero;
    auto* files=cocos2d::FileUtils::getInstance();
    const std::string path=savePath(),temp=path+".tmp";
    if(files->writeStringToFile(BossShop::save(state,shop,meta),temp)){
        const bool published=publishSave(temp,path);savePending=published||savePending;
        if(!published)CCLOG("Boss raid: save publication failed; previous run retained");
    }
}
void clearSave(){
    savePending=false;saveClock=0;
    if(!saveAllowed())return;
    auto* files=cocos2d::FileUtils::getInstance();
    if(files->isFileExist(savePath()))files->removeFile(savePath());
}
bool readSave(BossRaid::State& saved,BossShop::Shop& savedShop,BossShop::Meta& meta){
    if(!saveAllowed())return false;
    auto* files=cocos2d::FileUtils::getInstance();
    if(!files->isFileExist(savePath()))return false;
    return BossShop::load(files->getStringFromFile(savePath()),saved,savedShop,meta)&&meta.castle>=0&&meta.castle<=18&&meta.hero>=0&&meta.hero<=2;
}

void checkSave(){
    if(resumeChecked)return;
    resumeChecked=true;
    BossRaid::State saved;BossShop::Shop savedShop;BossShop::Meta meta;
    savePending=readSave(saved,savedShop,meta);resumeAsk=savePending&&!invasionLive();
}

//---- 이름과 설명 ----
const char* itemName(const BossShop::Item& item){
    if(item.kind==BossShop::Ally)return textId[TEXT_MONSTERNAME_START+crewData[item.id*CREWDATASIZE+CREWDATA_TYPE]];
    return textId[TEXT_ITEMNAME_START+GetItemName(item.id/1000,item.id%1000,GRADE_NORMAL)];
}
std::string itemEffect(const BossShop::Item& item){
    namespace C=BossRaidShopRules;
    char text[64];const int i=BossShop::starIndex(item.star);
    if(item.kind==BossShop::Ally){
        std::snprintf(text,sizeof(text),u8"%s · %.1f초",MergeTrees::RoleName[std::max(0,std::min(3,MergeTrees::Role(item.id)))],item.intervalMs/1000.f);
        if(BattleStrategy::healer(item.id))std::snprintf(text,sizeof(text),u8"성/영웅 회복 · %.1f초",item.intervalMs/1000.f);
        else if(BattleStrategy::shielder(item.id))std::snprintf(text,sizeof(text),u8"성 피해 경감 +%d%%",2+item.star);
        else if(BattleStrategy::engineer(item.id))std::snprintf(text,sizeof(text),u8"대포 +%d%% · 최고 하나",BattleStrategy::engineeringPct(item.star));
        else if(BattleStrategy::dotCrew(item.id))std::snprintf(text,sizeof(text),u8"직격 70%% + 지속 3회");
        else if(BattleStrategy::areaCrew(item.id))std::snprintf(text,sizeof(text),u8"화면 내 적 전체 %d%%",STRAT_RAID_AREA_PCT);
        return text;
    }
    const int part=BossShop::partOf(item.slot),who=BossShop::wearer(item.slot);
    const char* name=who>=0?HeroDisplayName(who):"";
    //투구·하체는 성에 주는 몫이라 세 사람 몫을 3 으로 나눈 값을 보여 준다.
    switch(part){
    case BossShop::Weapon:std::snprintf(text,sizeof(text),u8"%s 공격 +%d%%",name,C::WeaponPct[i]);break;
    case BossShop::Armor:std::snprintf(text,sizeof(text),u8"%s 체력 +%d%%",name,C::ArmorPct[i]);break;
    case BossShop::Boots:std::snprintf(text,sizeof(text),u8"%s 코인 +%d%%",name,C::BootsPct[i]);break;
    case BossShop::Helm:std::snprintf(text,sizeof(text),u8"성 +%d%% 수리",C::HelmPct[i]/BossShop::Heroes);break;
    case BossShop::Gloves:std::snprintf(text,sizeof(text),u8"%s 공속 +%d%%",name,C::GlovePct[i]);break;
    case BossShop::Pants:std::snprintf(text,sizeof(text),u8"보스 피해 -%d%%",C::PantsPct[i]/BossShop::Heroes);break;
    case BossShop::Neck:std::snprintf(text,sizeof(text),u8"동료 피해 +%d%%",C::NeckPct[i]);break;
    default:std::snprintf(text,sizeof(text),u8"코인 +%d%%",C::RingPct[i]);break;
    }
    return text;
}

//---- 아래 화면: 위부터 보유 리스트 · 구매 칸 · 룰렛 · 골드 칸 ----
//
//룰렛은 기본 전투와 같은 크기다. 릴이 서면 결과가 날아올라 바로 위의 구매 칸에 선다.
//그 위의 리스트는 지금까지 산 장비·동료가 쿨타임을 돌리는 아이콘이고 위아래로 민다.
//맨 아래는 동전이 날아드는 골드 칸과 다시 돌리기다. 전투는 그동안에도 흐른다.
int shopTop(){return ground-(int)(96*scale());}
Box goldBox(){const float s=scale();return {(DX-(int)(592*s))/2,(int)(62*s)+AdaptiveUi::portraitBottomInset(DX,DY),(int)(270*s),(int)(54*s)};}
Box rerollBox(){const float s=scale();const Box g=goldBox();return {g.x+g.w+(int)(10*s),g.y,(int)(592*s)-g.w-(int)(10*s),g.h};}
Box shopSlot(){const float s=scale();const auto p=PortraitGame::battle(DX,DY);return {(DX-p.slotWidth)/2,(int)(66*s)+p.slotHeight+AdaptiveUi::portraitBottomInset(DX,DY),p.slotWidth,p.slotHeight};}
Box offerWindow(int i){return slotWindow(shopSlot(),i);}
//구매 칸: 몸은 왼쪽, 이름과 효과는 오른쪽, 값은 아래.
Box cardBox(int i){
    const float s=scale();const int w=(int)(168*s),gap=(int)(8*s),h=(int)(98*s);
    return {(DX-(3*w+2*gap))/2+i*(w+gap),shopSlot().y+(int)(6*s)+h,w,h};
}
Box priceBox(int i){const float s=scale();const Box c=cardBox(i);return {c.x+(int)(4*s),c.y-c.h+(int)(35*s),c.w-(int)(8*s),UiAction::Sizing::px(UiAction::Sizing::MinHeight,s)};}
//발판 위에 선 것이 차지하는 자리.
Box artBox(int i){const float s=scale();const Box c=cardBox(i);return {c.x+(int)(3*s),c.y-(int)(3*s),(int)(62*s),c.h-(int)(39*s)};}
//릴이 선 뒤: 돌며 날아가기 → 모로 서기 → 앞면 펼치기.
const float FlipWait=.04f,FlipSpin=.26f,FlipClose=.08f,FlipOpen=.11f;
float reelStop(int i){return .45f+.17f*i;}
float landTime(int i){return reelStop(i)+FlipWait+FlipSpin+FlipClose+FlipOpen;}
bool landed(int i){return reelAge>=landTime(i);}
bool buyOffer(int i){
    if(!landed(i)||state.over()||!shop.offers[i].valid())return false;
    if(!shop.canBuy(i)){message=u8"코인이 모자랍니다.";messageTime=1.2f;PlayMusic(M_ERROR);return false;}
    const BossShop::Item item=shop.offers[i];int seat=-1;
    if(!shop.buy(i,state,&seat))return false;
    if(seat>=0){
        const Member m=seatedMember(seat,item.id);
        if(seat<(int)members.size())members[seat]=m;else members.push_back(m);
        cuteHitBurst(m.x,m.foot+m.height*.5f,0xFFE08A,.55f,ImpactKind::Blast);
    }else{
        applyHeroGear();
        const int who=std::max(0,BossShop::wearer(item.slot));
        cuteHitBurst((float)screenX(state.party[who].x),ground+40*scale(),0xFFE08A,1.1f,ImpactKind::Blast);
    }
    message=std::string(itemName(item))+(seat>=0?u8" 합류!":u8" 장착!");messageTime=1.1f;
    showInList(item.key());
    PlayMusic(M_POWERUP);reelAge=0;writeSave();
    return true;
}
void rerollOffers(){
    if(!landed(2)||state.over())return;
    if(!shop.reroll(state)){message=u8"코인이 모자랍니다.";messageTime=1.2f;PlayMusic(M_ERROR);return;}
    PlayMusic(M_ROULETTEUP);reelAge=0;writeSave();
}
// Only the three visible settled offers and the current party are considered.
int autoChoice(){
    int best=-1;double bestValue=-1;
    for(int i=0;i<3;++i){
        if(!landed(i)||!shop.canBuy(i))continue;
        const auto& item=shop.offers[i];double value=0;
        if(item.kind==BossShop::Ally){
            value=shop.tacticalValue(item,state);
            if(shop.full()){const int old=shop.weakest();if(old>=0){value-=shop.tacticalValue(shop.team[old],state);}}
            value=std::max(.01,value)/std::max(1.,shop.heroDps());
        }else{
            const int part=BossShop::partOf(item.slot),who=BossShop::wearer(item.slot);
            const bool fallen=who>=0&&who<(int)state.party.size()&&state.party[who].hp<=0;
            const bool danger=state.castle<state.castleMax*.35;
            const int stars=item.star-shop.gearStar(item.slot);
            value=stars*(part==BossShop::Armor&&fallen?4.:part==BossShop::Helm||part==BossShop::Pants?(danger?1.2:.30):part==BossShop::Neck?.65:part==BossShop::Ring||part==BossShop::Boots?.50:part==BossShop::Weapon||part==BossShop::Gloves?.45:.25);
        }
        value/=std::max(1LL,shop.price(item));
        if(value>bestValue){bestValue=value;best=i;}
    }
    return best;
}
bool autoShouldReroll(){
    for(const auto& item:shop.offers)if(item.valid()&&shop.eligible(item))return false; // Save for an unaffordable upgrade.
    long long cheapest=0;
    for(const auto& item:shop.pool)if(shop.eligible(item)){const auto cost=shop.price(item);if(!cheapest||cost<cheapest)cheapest=cost;}
    return cheapest>0&&shop.coins>=shop.rerollCost()+cheapest;
}
//전투 시간에 맞춰 톱니를 돌리고, 릴이 설 때마다 소리를 낸다.
void advanceReels(float step){
    advanceCoins(step);
    advanceList(step);
    if(listGoal>=0){listScroll+=(listGoal-listScroll)*std::min(1.f,step*9);if(std::abs(listGoal-listScroll)<1){listScroll=listGoal;listGoal=-1;}}
    const float before=reelAge;reelAge+=step;
    if(before<reelStop(2))gearAngle=std::fmod(gearAngle+720.f*step*(1.f-before/reelStop(2)*.7f),360.f);
    for(int i=0;i<3;++i){
        if(!shop.offers[i].valid())continue;
        if(before<reelStop(i)&&reelAge>=reelStop(i))PlayMusic(!shop.offers[i].owned||shop.offers[i].star>=4?M_ITEM:M_RELOAD);
        const float flip=reelStop(i)+FlipWait+FlipSpin;
        if(before<flip&&reelAge>=flip)PlayMusic(M_CARDSPLIT);
    }
}
//릴 안의 그림. 기본 전투의 릴과 같은 크기다.
void drawSymbol(const BossShop::Item& item,const Box& w){
    if(item.kind==BossShop::Ally){icon(MergeTrees::Role(item.id),w,1.f,true,item.star,item.id);return;}
    const int size=(int)(std::min(w.w-2,w.h-7)*1.05f);
    DrawIcon(GetItemIcon(item.id/1000,item.id%1000,GRADE_NORMAL),w.x+(w.w-size)/2,w.y-(w.h-size)/2,size/(float)ITEMICONSIZE,false,false,false,true);
}
int idleMotion(int crew){
    const int npc=crewData[crew*CREWDATASIZE+CREWDATA_TYPE];
    return GetNpcNeutralMotion(npc,ticks+crew*10);
}
//발판 위(또는 날아가는 중)의 몸. 크기는 기본 전투의 판에 선 크기다. 동료는 숨 쉬며 서고 장비는 살짝 떠 있다.
void drawObject(const BossShop::Item& item,const Box& art,bool idle){
    const float s=scale();
    if(item.kind==BossShop::Ally){
        crewArt(item.id,art,1.f,0,idle?idleMotion(item.id):-1,RIGHT);
        return;
    }
    const int size=std::min((int)(40*s),std::min(art.w,art.h)),bob=idle?(int)(std::sin(ticks*.09f+item.id)*3*s):0;
    if(idle)cardGround(art);
    DrawIcon(GetItemIcon(item.id/1000,item.id%1000,GRADE_NORMAL),art.x+(art.w-size)/2,art.y-(art.h-size)/2+(int)(2*s)+bob,
        size/(float)ITEMICONSIZE,false,false,false,true);
}
void drawPlate(const Box& art,int color){
    const float s=scale();const int w=art.w*3/4,x=art.x+(art.w-w)/2,top=art.y-art.h+(int)(5*s);
    bevel({x,top,w,(int)(5*s)},color,(int)(2*s));
}
//선 카드의 앞면. drop 은 붙은 직후 살짝 튀는 몫이다.
void drawCardFace(int i,int drop){
    const float s=scale();const BossShop::Item& item=shop.offers[i];
    Box card=cardBox(i),art=artBox(i),price=priceBox(i);
    card.y+=drop;art.y+=drop;price.y+=drop;
    const int tint=gridRankColor(item.star);
    const bool buy=shop.canBuy(i);
    bevel(card,tint,(int)(7*s));bevel(inset(card,std::max(2,(int)(3*s))),0x14222E,(int)(5*s));
    SetAlpha(8);mergeRect(art.x,art.y,art.w,art.h,tint);SetAlpha(32);
    drawPlate(art,tint);
    Box standing=art;standing.h-=(int)(3*s);   //발이 발판 윗면에 닿는다
    drawObject(item,standing,true);
    portraitRankBadge(item.star,{art.x,art.y,(int)(37*s),(int)(23*s)},item.star);   //몸을 가리지 않게 왼쪽 위
    if(!item.owned)MemRectFrameThick(card.x,card.y,card.w,card.h,(ticks/8)%2?0xFFE88A:0xFFB72E,std::max(2,(int)(3*s)));
    //못 사는 칸은 누르기 전에 티가 난다.
    if(!buy){
        SetAlpha(6);mergeRect(card.x+(int)(3*s),card.y-(int)(3*s),card.w-(int)(6*s),card.h-(int)(6*s),0xFF3B30);SetAlpha(32);
        MemRectFrameThick(card.x,card.y,card.w,card.h,0xC0392B,std::max(1,(int)(2*s)));
    }
    const int left=art.x+art.w+(int)(2*s),room=card.x+card.w-(int)(5*s)-left,cx=left+room/2;
    buttonBoxText(itemName(item),cx,card.y-(int)(9*s),room,item.owned?0xFFF4DC:0xFFE27A);
    SetFontColor(0x9FD8F0);FittedTextStrSolid(itemEffect(item).c_str(),cx,card.y-(int)(35*s),room,(int)(18*s),.68f*s,CENTER,true);
    UiAction::Button buyButton;buyButton.content=UiAction::IconText;buyButton.fill=RaisedButton::Green;buyButton.enabled=buy;buyButton.resource=UiAction::GoldResource;buyButton.amount=shop.price(item);
    buyButton.primary.paint=[](int x,int top,int n,int){portraitGlyph(6,{x,top,n,n});};
    char priceText[32];std::snprintf(priceText,sizeof(priceText),"%lld",(long long)shop.price(item));buyButton.text=priceText;
    DrawUiActionButton(price.x,price.y,price.w,price.h,buyButton);
    //미획득 표는 칸 윗변에 걸친 작은 딱지다.
    if(!item.owned){
        const Box tag={card.x+card.w-(int)(52*s),card.y+(int)(7*s),(int)(46*s),(int)(15*s)};
        bevel(tag,0xFFC63A,(int)(3*s));
        SetFontColor(0x2A1A05);FittedTextStrSolid(u8"미획득",tag.x+tag.w/2,tag.y-(int)(1*s),tag.w-(int)(4*s),(int)(13*s),.5f*s,CENTER,false);
    }
}
//카드가 붙기 전에는 아무것도 깔지 않는다.
void drawCard(int i){
    if(!landed(i))return;
    const float s=scale();const Box card=cardBox(i);
    if(!shop.offers[i].valid()){label(u8"매진",card.x+card.w/2,card.y-(int)(40*s),.5f,0x9FB0BC);return;}
    const float age=reelAge-landTime(i);
    //착: 눌렸다가 살짝 튀어 자리를 잡고, 흰 번쩍임과 테두리 물결이 퍼진다.
    const int drop=age<.18f?(int)(std::sin(age/.18f*3.14159265f)*(age<.09f?-4:4)*s):0;
    drawCardFace(i,drop);
    if(age<.12f){SetAlpha((int)(22*(1.f-age/.12f)));mergeRect(card.x,card.y+drop,card.w,card.h,0xFFFFFF);SetAlpha(32);}
    if(age<.24f){
        const int grow=(int)(age/.24f*12*s);
        SetAlpha((int)(32*(1.f-age/.24f)));
        MemRectFrameThick(card.x-grow,card.y+grow,card.w+grow*2,card.h+grow*2,0xFFF0B0,std::max(2,(int)(3*s)));
        SetAlpha(32);
    }
}
void drawReels(){
    const float s=scale();const Box slot=shopSlot();
    drawSlotFrame(slot);
    for(int i=0;i<3;++i){
        const Box w=offerWindow(i);const BossShop::Item& item=shop.offers[i];
        const float stop=reelStop(i);
        SetSectionClip(w.x,w.y,w.w,w.h,false);
        if(reelAge<stop){
            //장비 그림이 흘러가다 결과 칸에서 선다.
            const float phase=reelAge/stop,ease=1.f-std::pow(1.f-phase,3.f);
            const int pitch=w.h,turns=6+3*i;
            const float distance=turns*pitch*ease+std::sin(phase*3.14159265f)*(1.f-phase)*14*s;
            const int offset=(int)std::fmod(distance,(float)pitch),turn=(int)(distance/pitch);
            for(int j=-1;j<=1;++j){
                const int k=turn+j;Box rolling=w;rolling.y+=j*pitch-offset;
                SetSectionClip(w.x,w.y,w.w,w.h,false);
                if(k==turns&&item.valid()){drawSymbol(item,rolling);continue;}
                const int type=gearItemType((std::max(0,k)*7+i)%BossShop::SlotCount);
                const int count=std::max(1,(int)itemStartCnt[type+1]-(int)itemStartCnt[type]);
                const int size=(int)(std::min(w.w-2,w.h-7)*1.05f);
                DrawIcon(GetItemIcon(type,(std::max(0,k)*5+i*2)%count,GRADE_NORMAL),rolling.x+(w.w-size)/2,rolling.y-(w.h-size)/2,size/(float)ITEMICONSIZE,false,false,false,true);
            }
        }else if(item.valid()){
            Box bounce=w;const float age=reelAge-stop;
            if(age<.22f)bounce.y+=(int)(std::sin(age/.22f*3.14159265f)*5*s);
            drawSymbol(item,bounce);
        }
        UnSectionClip(false);
    }
    slotRim(slot);
}
//---- 뒤집혀 붙는 카드 ----
//
//릴이 서면 뒷면 카드가 칸에서 튀어나와 한 바퀴 돌며 구매 칸 위로 날아가고, 모로 섰다가 앞면으로
//펼쳐지며 착 붙는다. 뒷면 그림은 뽑기의 카드 뒷면(cardBack) 일곱 장이다.
void cardBackFrame(int frame,bool mirror,float cx,float cy,float height){
    static const int rects[7][4]={{0,2,239,329},{244,2,198,328},{497,3,167,327},{745,2,151,329},{39,333,117,332},{304,332,81,332},{579,344,34,306}};
    const int img=CARDBACK_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
    const int* r=rects[std::max(0,std::min(6,frame))];
    const float k=height/329.f;
    DrawImageScale(r[2],r[3],r[0],r[1],(int)(cx-r[2]*k*.5f),(int)(cy+r[3]*k*.5f),mirror,0,0,0,0,k,k,sprite[img],img);
}
void drawCardFace(int i,int drop);
void drawFlips(){
    const float s=scale();
    for(int i=0;i<3;++i){
        const BossShop::Item& item=shop.offers[i];
        const float t=reelAge-reelStop(i)-FlipWait;
        if(!item.valid()||t<0||landed(i))continue;
        const Box from=offerWindow(i),to=cardBox(i);
        const float fx=from.x+from.w*.5f,fy=from.y-from.h*.5f,tx=to.x+to.w*.5f,ty=to.y-to.h*.5f;
        const float lift=14*s;
        if(t<FlipSpin){
            //한 바퀴 돌며 날아간다.
            const float p=t/FlipSpin,ease=1.f-std::pow(1.f-p,3.f);
            const float cx=fx+(tx-fx)*ease,cy=fy+(ty+lift-fy)*ease+std::sin(p*3.14159265f)*34*s;
            const int step=std::min(12,(int)(p*13)),frame=step<=6?step:12-step;
            for(int k=1;k<=3;++k){
                const int size=std::max(1,(int)((6-k)*s));
                SetAlpha(24/k);mergeRect((int)(cx-(tx-fx)*.06f*k)-size/2,(int)(cy-(ty+lift-fy)*.09f*k),size,size,0xFFE79A);
            }
            SetAlpha(32);
            cardBackFrame(frame,step>6,cx,cy,from.h+(to.h*1.14f-from.h)*ease);
        }else if(t<FlipSpin+FlipClose){
            //뒷면이 모로 선다.
            const float p=(t-FlipSpin)/FlipClose;
            cardBackFrame((int)(p*6.99f),false,tx,ty+lift,to.h*1.14f);
        }else{
            //앞면이 가운데부터 펼쳐지며 내려와 붙는다.
            const float p=std::min(1.f,(t-FlipSpin-FlipClose)/FlipOpen),ease=p*p;
            const int w=std::max((int)(8*s),(int)(to.w*(.12f+.88f*std::sin(p*1.5708f))*(1.1f-.1f*ease)));
            const int h=(int)(to.h*(1.1f-.1f*ease));
            const int cx=(int)tx,cy=(int)(ty+lift*(1.f-ease));
            const Box face={cx-w/2,cy+h/2,w,h};
            bevel(face,gridRankColor(item.star),(int)(7*s));bevel(inset(face,std::max(2,(int)(3*s))),0x14222E,(int)(5*s));
            if(w>to.w*.55f){
                Box art=artBox(i);art.x=cx-art.w/2;art.y=cy+art.h/2;
                drawObject(item,art,false);
            }
        }
    }
}
//남은 몫(remain)을 12시에서 시계 방향으로 걷히는 어두운 부채꼴로 덮고, 경계에 바늘을 긋는다.
void cooldownSweep(const Box& b,float remain){
    if(remain<=0)return;
    const float s=scale(),turn=6.2831853f,from=(1.f-std::min(1.f,remain))*turn;
    const int step=std::max(2,(int)(3*s)),cx=b.x+b.w/2,cy=b.y-b.h/2,bottom=b.y-b.h,right=b.x+b.w;
    {
        SolidRects batch;SetAlpha(12);   //덮어도 누구인지는 보여야 한다
        for(int y=b.y;y>bottom;y-=step){
            const int tall=std::min(step,y-bottom);int begin=-1;
            for(int x=b.x;;x+=step){
                bool dark=false;
                if(x<right){float a=std::atan2((float)(x+step/2-cx),(float)(y-tall/2-cy));if(a<0)a+=turn;dark=a>=from;}
                if(dark&&begin<0)begin=x;
                if(!dark&&begin>=0){mergeRect(begin,y,std::min(x,right)-begin,tall,0x02060A);begin=-1;}
                if(x>=right)break;
            }
        }
    }
    SetAlpha(32);
    //바늘은 가장자리 쪽만 짧게. 가운데까지 그으면 몸에 든 막대로 보인다.
    const int reach=std::min(b.w,b.h)/2-(int)(2*s),dot=std::max(2,(int)(3*s));
    for(int r=reach*2/3;r<reach;r+=dot)mergeRect(cx+(int)(std::sin(from)*r)-dot/2,cy+(int)(std::cos(from)*r)+dot/2,dot,dot,0xFFF2B0);
}
//늘 작동하는 장비: 빛 한 점이 칸 둘레를 돈다.
void orbitSpark(const Box& b,float phase,int color){
    const float s=scale();const int size=std::max(3,(int)(5*s));
    for(int tail=0;tail<4;++tail){
        float t=phase-tail*.025f;t-=std::floor(t);
        float along=t*2.f*(b.w+b.h);int x,y;
        if(along<b.w){x=b.x+(int)along;y=b.y;}
        else if((along-=b.w)<b.h){x=b.x+b.w;y=b.y-(int)along;}
        else if((along-=b.h)<b.w){x=b.x+b.w-(int)along;y=b.y-b.h;}
        else{along-=b.w;x=b.x;y=b.y-b.h+(int)along;}
        SetAlpha(32-tail*7);mergeRect(x-size/2,y+size/2,size,size,tail?color:0xFFFFFF);
    }
    SetAlpha(32);
}
//---- 보유 리스트 ----
//
//살 수 있는 보유 장비·동료를 처음부터 모두 회색으로 깔아 둔다(동료 다음 장비, 낮은 별부터). 사면 색이
//들어오며 켜지고 앞쪽(산 차례)으로 당겨져 쿨타임이 돈다. 갈아 끼운 장비와 교대한 동료는 회색으로
//돌아간다. 이번 판에 써 보는 미획득은 산 뒤에만 앞쪽에 선다.
Box listBox(){const float s=scale();const int top=shopTop(),bottom=cardBox(0).y+(int)(8*s),w=(int)(620*s);return {(DX-w)/2,top,w,std::max(1,top-bottom)};}
enum {ListCols=8};
const float ActivateTime=.55f;
int listPitch(){return (int)(76*scale());}
//산 것이 바뀌었으면 차례를 다시 세운다.
void buildList(){
    long long stamp=shop.purchases*1000003LL+(long long)shop.pool.size()*31+(long long)shop.team.size();
    for(const auto& g:shop.gear)stamp=stamp*131+g.id+2;
    if(stamp==listStamp)return;
    listStamp=stamp;
    std::vector<ListEntry> active,waiting;
    for(int slot=0;slot<BossShop::SlotCount;++slot)if(shop.gear[slot].valid())active.push_back({shop.gear[slot],true,-1});
    for(int seat=0;seat<(int)shop.team.size();++seat)active.push_back({shop.team[seat],true,seat});
    const auto order=[](const ListEntry& e){const auto at=std::find(shop.bought.begin(),shop.bought.end(),e.item.key());return (int)(at-shop.bought.begin());};
    std::stable_sort(active.begin(),active.end(),[&](const ListEntry& a,const ListEntry& b){return order(a)<order(b);});
    for(const auto& item:shop.pool){
        if(!item.owned)continue;
        bool used=false;for(const auto& e:active)used=used||e.item.same(item);
        if(!used)waiting.push_back({item,false,-1});
    }
    std::stable_sort(waiting.begin(),waiting.end(),[](const ListEntry& a,const ListEntry& b){
        if(a.item.kind!=b.item.kind)return a.item.kind<b.item.kind;
        if(a.item.kind==BossShop::Gear&&a.item.slot!=b.item.slot)return a.item.slot<b.item.slot;
        return a.item.star!=b.item.star?a.item.star<b.item.star:a.item.id<b.item.id;});
    //새로 켜진 것은 색이 들어오는 연출을 건다. 처음 세울 때는 걸지 않는다.
    std::vector<long long> lit;
    for(const auto& e:active){
        lit.push_back(e.item.key());
        if(listPrimed&&std::find(listLit.begin(),listLit.end(),e.item.key())==listLit.end())listWake[e.item.key()]=0;
    }
    listLit=lit;listPrimed=!shop.pool.empty();
    listCache=active;listCache.insert(listCache.end(),waiting.begin(),waiting.end());
}
const std::vector<ListEntry>& listEntries(){buildList();return listCache;}
int listRows(){
    const int visible=std::max(1,(listBox().h+(int)(4*scale()))/listPitch()),n=(int)listEntries().size();
    return std::max(visible,(n+ListCols-1)/ListCols);
}
float listMax(){return std::max(0.f,(float)(listRows()*listPitch()-(int)(4*scale())-listBox().h));}
//리스트 안의 자리(스크롤 전): x 는 왼쪽 끝에서, y 는 위에서 아래로.
std::pair<float,float> listSpot(int index){
    const float s=scale();const int w=(int)(72*s),gap=(int)(4*s);
    return {(float)((index%ListCols)*(w+gap)),(float)((index/ListCols)*listPitch())};
}
Box listBoxAt(float x,float y){
    const float s=scale();const int w=(int)(72*s),gap=(int)(4*s),h=listPitch()-gap;
    const Box list=listBox();const int left=list.x+(list.w-(ListCols*w+(ListCols-1)*gap))/2;
    return {left+(int)x,list.y-(int)y+(int)listScroll,w,h};
}
Box listCell(int index){const auto at=listSpot(index);return listBoxAt(at.first,at.second);}
void showInList(long long key){
    const auto& items=listEntries();
    for(int i=0;i<(int)items.size();++i)if(items[i].item.key()==key){
        const float top=listSpot(i).second,tall=(float)(listPitch()-(int)(4*scale()));
        if(top<listScroll||top+tall>listScroll+listBox().h)listGoal=std::max(0.f,std::min(listMax(),top-(listBox().h-tall)*.5f));
    }
}
void advanceList(float step){
    const auto& items=listEntries();
    for(int i=0;i<(int)items.size();++i){
        const auto target=listSpot(i);
        auto found=listPos.find(items[i].item.key());
        if(found==listPos.end()){listPos[items[i].item.key()]=target;continue;}
        const float k=std::min(1.f,step*11);
        found->second.first+=(target.first-found->second.first)*k;found->second.second+=(target.second-found->second.second)*k;
    }
    for(auto it=listWake.begin();it!=listWake.end();){it->second+=step;if(it->second>ActivateTime)it=listWake.erase(it);else ++it;}
}
//칸 하나. lit 이면 색이 들어온 칸(쿨타임이 돈다), 아니면 회색이다.
void drawListFace(const ListEntry& entry,const Box& b,bool lit){
    const float s=scale();const Box list=listBox();
    const auto clip=[&](){SetSectionClip(list.x,list.y,list.w,list.h,false);};
    const BossShop::Item& item=entry.item;
    const int tint=lit?gridRankColor(item.star):0x4A545D;
    const Box in=inset(b,std::max(2,(int)(3*s)));
    clip();bevel(b,tint,(int)(6*s));bevel(inset(b,std::max(2,(int)(3*s))),lit?0x14222E:0x11171D,(int)(5*s));
    const int keepColor=baseColor;
    if(!lit){grayScale=32;SetColor(0xCFD4DB);}   //회색이어도 누구인지는 알아본다
    clip();
    if(item.kind==BossShop::Gear){
        drawObject(item,in,false);
        grayScale=0;SetColor(keepColor);
        if(lit){
            clip();
            const int who=BossShop::wearer(item.slot),part=BossShop::partOf(item.slot);
            if(who>=0&&who<(int)state.party.size()&&(part==BossShop::Weapon||part==BossShop::Gloves)){
                const BossRaid::Hero& h=state.party[who];
                cooldownSweep(in,h.hp<=0?1.f:std::max(0.f,h.timer/std::max(.1f,h.every)));
            }else orbitSpark(in,state.time*.45f+item.slot*.13f,0xFFE08A);
        }
    }else{
        const int seat=entry.seat;
        const bool working=lit&&seat>=0&&seat<(int)members.size()&&seat<(int)state.fighters.size()&&members[seat].crew==item.id;
        const int npc=crewData[item.id*CREWDATASIZE+CREWDATA_TYPE];
        int motion=working?idleMotion(item.id):crewPos[npc*5];
        if(working&&members[seat].swing>0&&!members[seat].attack.empty()){
            const Member& m=members[seat];
            motion=m.attack[std::min((int)m.attack.size()-1,(int)((1.f-m.swing/MemberSwingTime)*m.attack.size()))];
        }
        crewArt(item.id,in,1.f,(int)(3*s),motion,RIGHT);   //칸은 몸이 가득 차게
        grayScale=0;SetColor(keepColor);
        if(working){
            const Member& m=members[seat];const BossRaid::Fighter& f=state.fighters[seat];
            clip();cooldownSweep(in,m.swing>0?0.f:std::max(0.f,f.timer/f.interval));
            if(m.swing>0){clip();MemRectFrameThick(b.x,b.y,b.w,b.h,0xFFFFFF,std::max(2,(int)(3*s)));}
        }
    }
    clip();portraitRankBadge(item.star,b,lit?item.star:1);
}
void drawList(){
    const float s=scale();const Box list=listBox();
    listScroll=std::max(0.f,std::min(listMax(),listScroll));
    const auto& items=listEntries();
    const auto outside=[&](const Box& b){return b.y-b.h>=list.y||b.y<=list.y-list.h;};
    //빈 줄도 자리를 지켜 판이 찬다.
    for(int i=(int)items.size();i<listRows()*ListCols;++i){
        const Box b=listCell(i);if(outside(b))continue;
        SetSectionClip(list.x,list.y,list.w,list.h,false);
        SetAlpha(18);bevel(b,0x2C4152,(int)(6*s));bevel(inset(b,std::max(1,(int)(2*s))),0x0B141C,(int)(5*s));SetAlpha(32);
    }
    //막 켜져 앞으로 오는 칸은 맨 위에 그린다.
    for(int pass=0;pass<2;++pass)for(int i=0;i<(int)items.size();++i){
        const long long key=items[i].item.key();
        const auto wake=listWake.find(key);
        if((wake!=listWake.end())!=(pass==1))continue;
        const auto at=listPos.find(key);
        Box b=at==listPos.end()?listCell(i):listBoxAt(at->second.first,at->second.second);
        if(outside(b))continue;
        if(wake==listWake.end()){drawListFace(items[i],b,items[i].active);continue;}
        //색이 들어온다: 회색 위에 색을 겹쳐 올리고, 끝에 흰 테두리가 번쩍인다.
        const float t=wake->second/ActivateTime;
        drawListFace(items[i],b,false);
        SetAlpha(std::min(32,(int)(32*t*1.4f)));drawListFace(items[i],b,true);SetAlpha(32);
        const int grow=(int)(std::sin(t*3.14159265f)*5*s);
        SetSectionClip(list.x,list.y,list.w,list.h,false);
        SetAlpha((int)(32*(1.f-t)));MemRectFrameThick(b.x-grow,b.y+grow,b.w+grow*2,b.h+grow*2,0xFFF0B0,std::max(2,(int)(3*s)));SetAlpha(32);
    }
    UnSectionClip(false);
    if(listMax()>0){
        //더 있다는 표시.
        const int x=list.x+list.w-(int)(2*s),w=std::max(2,(int)(4*s));
        const int tall=std::max((int)(24*s),(int)(list.h*(float)list.h/(list.h+listMax())));
        mergeRect(x,list.y,w,list.h,0x1C2A36);
        mergeRect(x,list.y-(int)((list.h-tall)*listScroll/listMax()),w,tall,0xE8C76C);
    }
}
//리스트 터치: 끌면 밀고, 눌렀다 떼면 무엇인지 알려 준다.
bool listTouch(int phase,int id,float x,float y){
    if(phase==0){
        if(listFinger>=0||!listBox().has(x,y))return false;
        listFinger=id;listDownY=y;listStart=listScroll;listDragged=false;listGoal=-1;return true;
    }
    if(id!=listFinger)return false;
    if(std::abs(y-listDownY)>8*scale())listDragged=true;
    if(listDragged)listScroll=std::max(0.f,std::min(listMax(),listStart+(y-listDownY)));
    if(phase==1)return true;
    listFinger=-1;
    if(phase==2&&!listDragged){
        const auto& items=listEntries();
        for(int i=0;i<(int)items.size();++i)if(listCell(i).has(x,y)){
            message=std::string(itemName(items[i].item))+u8" · "+itemEffect(items[i].item);messageTime=1.6f;PlayMusic(M_BUTTON);break;
        }
    }
    return true;
}
//---- 떨어지는 동전 ----
//
//맞힐 때마다 동전이 튀어 땅에 떨어졌다가 아래 골드 칸으로 날아간다. 코인은 맞힌 순간 이미 벌었고,
//골드 칸의 숫자는 동전이 닿을 때 오른다.
const float CoinFlight=.5f;
double flyingValue(){double sum=0;for(const auto& c:coins)sum+=c.value;return sum;}
long long shownCoins(){return std::max(0LL,shop.coins-(invasionLive()?0LL:(long long)flyingValue()));}
void dropCoins(float x,float y,double value,int count){
    if(value<=0)return;
    count=std::min(count,CoinLimit-(int)coins.size());
    if(count<=0)return;   //화면에 가득하면 숫자만 오른다
    const float s=scale();
    for(int i=0;i<count;++i){
        const unsigned r=(unsigned)(++coinSerial)*2654435761u>>8;
        Coin c;
        c.x=x+((int)(r%25)-12)*s;c.y=y;c.vx=((int)(r/7%220)-110)*s;c.vy=(150+(int)(r/11%150))*s;
        c.floor=floorY()+(r/13%10)*s;c.start=invasionLive()?.42f+std::min(i,12)*.012f+(r/17%8)*.01f:.42f+i*.05f+(r/17%8)*.02f;c.value=value/count;
        coins.push_back(c);
    }
}
void advanceCoins(float step){
    goldPulse=std::max(0.f,goldPulse-step);if(coinSoundClock>0)--coinSoundClock;
    //성의 생산: 1초마다 성 안의 설비에서 동전 하나가 튀어나온다.
    if(!invasionLive()&&!raidPaused&&!state.over()&&(productionClock+=step)>=1.f){
        productionClock-=1.f;
        float coinX=0,coinY=0;castlePoint(coinX,coinY);
        dropCoins(std::max(24*scale(),coinX-hull.w*.2f),coinY+20*scale(),shop.production(),1);
    }
    const float s=scale();const Box g=goldBox();const Box target=invasionLive()?invasionGoldBox():g;const float gx=target.x+29*s,gy=target.y-target.h*.5f;
    for(auto& c:coins){
        c.age+=step;
        if(c.age<c.start||(invasionLive()&&!c.flying&&c.y>c.floor+2*s)){
            c.vy-=900*s*step;c.x+=c.vx*step;c.y+=c.vy*step;
            if(c.y<c.floor){c.y=c.floor;c.vy=-c.vy*.38f;c.vx*=.55f;}
            continue;
        }
        if(!c.flying){c.flying=true;c.fromX=c.x;c.fromY=c.y;}
        const float t=std::min(1.f,(c.age-c.start)/CoinFlight),ease=t*t;
        c.x=c.fromX+(gx-c.fromX)*ease+std::sin(t*3.14159265f)*(c.fromX<DX*.5f?-46:46)*s;
        c.y=c.fromY+(gy-c.fromY)*ease;
        if(t>=1)c.done=true;
    }
    const size_t before=coins.size();
    coins.erase(std::remove_if(coins.begin(),coins.end(),[](const Coin& c){return c.done;}),coins.end());
    if(coins.size()<before){
        coinArrivals+=(int)(before-coins.size());goldPulse=.18f;
        if(coinSoundClock==0){PlayMusic(M_COIN);coinSoundClock=14;}
    }
}
void drawCoins(){
    const float s=scale();
    for(const auto& c:coins){
        const int size=(int)((c.flying?24:20)*s);
        portraitGlyph(6,{(int)c.x-size/2,(int)c.y+size,size,size});
    }
}
void drawShop(){
    const float s=scale();const int top=shopTop();
    SetAlpha(24);mergeRect(0,top+(int)(6*s),DX,top+(int)(6*s),0x0B1118);SetAlpha(32);
    drawList();
    for(int i=0;i<3;++i)drawCard(i);
    drawReels();
    //골드 칸: 동전이 닿으면 반짝인다.
    const Box g=goldBox();const int grow=(int)(goldPulse/.18f*5*s);
    bevel(g,goldPulse>0?0xFFD447:0x8A6A2C,(int)(8*s));bevel(inset(g,std::max(2,(int)(3*s))),0x0E1A24,(int)(6*s));
    portraitGlyph(6,{g.x+(int)(12*s)-grow,g.y-(int)(9*s)+grow,(int)(34*s)+grow*2,(int)(36*s)+grow*2});
    outlinedNum(shownCoins(),g.x+(int)(54*s),g.y-(int)(12*s),LEFT,(1.1f+goldPulse*.7f)*s);
    char text[96];std::snprintf(text,sizeof(text),u8"동료 %d/%d",(int)shop.team.size(),shop.seats);
    SetFontColor(shop.full()?0xFFD36B:0xBFD6E4);FittedTextStrSolid(text,g.x+g.w-(int)(54*s),g.y-(int)(7*s),(int)(92*s),(int)(20*s),.72f*s,CENTER,true);
    std::snprintf(text,sizeof(text),u8"성 생산 +%.1f/초",shop.production());
    if(shop.gearStar(BossShop::Ring)==0)std::snprintf(text,sizeof(text),u8"성 생산 +%d/초",(int)BossRaidShopRules::ProductionCoins);
    SetFontColor(0xFFE08A);FittedTextStrSolid(text,g.x+g.w-(int)(54*s),g.y-(int)(30*s),(int)(92*s),(int)(18*s),.66f*s,CENTER,true);
    //다시 돌리기.
    const Box again=rerollBox();const bool can=shop.coins>=shop.rerollCost()&&landed(2);
    UiAction::Button reroll;reroll.content=UiAction::SplitIcons;reroll.fill=RaisedButton::Yellow;reroll.enabled=can;
    reroll.title=u8"\uB2E4\uC2DC \uB3CC\uB9AC\uAE30";reroll.titleAlign=UiAction::TitleRight;
    reroll.primary.paint=[](int x,int top,int n,int){portraitCog({x,top,n,n},gearAngle);};
    reroll.secondary.paint=[](int x,int top,int n,int){portraitGlyph(6,{x,top,n,n});};
    char costText[32];std::snprintf(costText,sizeof(costText),"%lld",(long long)shop.rerollCost());reroll.text=costText;
    DrawUiActionButton(again.x,again.y,again.w,again.h,reroll);
    drawFlips();
}
//상점 터치: 10~12 = 사기(구매 칸·릴), 13 = 다시 돌리기. 리스트는 listTouch 가 따로 받는다.
int shopPart(float x,float y){
    if(rerollBox().has(x,y))return 13;
    for(int i=0;i<3;++i)if(cardBox(i).has(x,y)||offerWindow(i).has(x,y))return 10+i;
    return 0;
}
void clearShopFx(){listCache.clear();listLit.clear();listPos.clear();listWake.clear();listStamp=-1;listPrimed=false;coins.clear();goldPulse=productionClock=0;coinArrivals=coinSoundClock=0;listScroll=0;listGoal=-1;listFinger=-1;listDragged=false;}
