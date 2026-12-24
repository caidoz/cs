// CS_RAID_REVIEW: 보스 습격을 로비 단추부터 승리·패배까지 실제 화면과 입력으로 돌려 본다.
//   tools/raid/verify_boss_raid.py · CS_RAID_STAGE(성) · CS_RAID_CREW(동료 수)
namespace BossRaidScene {
void entranceReviewRun(){
 static int phase=0,wait=0;static bool initialized=false,done=false;
 if(done||reviewCapturePending)return;
 if(!initialized){
  EarlyProgression::initialize(robin.earlyProgression,false);robin.earlyProgression.legacy=1;
  run.stage=14;clearSave();start();guide.stop();
  const char* pick=std::getenv("CS_RAID_ENTRANCE_NPC");const int npc=pick?std::atoi(pick):ENEMY_CASTLE_BOSS4_RED;
  const int color=std::max(0,std::min(2,(run.stage%STAGE_PER_CYCLE)/4));
  bossLook=battleLook(npc-color*51,true);state.spawn=state.rush=state.cannonTimer=10000;
  if(auto* b=state.boss())b->hp=b->maxHp=1000000000000LL;
  reviewTrace("FIXTURE isolated boss entrance playback; no natural progression evidence");initialized=true;
 }
 static const float times[]={0.f,1.5f,3.1f,11.f};
 static const char* names[]={"entrance-0-outside","entrance-1-advancing","entrance-2-body-visible","entrance-3-eleven-seconds"};
 if(++wait>2000){reviewTrace("FAIL boss entrance stalled");done=true;return;}
 for(int i=0;i<8&&state.time<times[phase];++i){state.castle=state.castleMax;advance(1.f/60+.00001f);}
 draw();
 if(state.time<times[phase])return;
 const auto* b=state.boss();if(!b){reviewTrace("FAIL boss entrance lost target");done=true;return;}
 const auto& profile=raidMotionProfile(bossLook.npc);const float width=(cmfMotionImgSize[bossLook.cmf]+profile.idle*4)[2]*bossLook.zoom;
 const float center=(float)enemyCenter(bossLook,true,b->x);
 const float visible=std::max(0.f,std::min((float)DX,center+width*.5f)-std::max(0.f,center-width*.5f));
 char row[220];std::snprintf(row,sizeof(row),"ENTRANCE npc=%d time=%.2f model_x=%.4f center=%.1f body_width=%.1f visible=%.1f",bossLook.npc,state.time,b->x,center,width,visible);reviewTrace(row);
 if(phase>=2&&visible<width*.6f){reviewTrace("FAIL boss body remains outside after entrance");done=true;return;}
 reviewCapture(names[phase]);
 if(++phase==4){reviewTrace("PASS boss advances from outside and shows body by three seconds");reviewTrace("DONE boss entrance review");done=true;}
}
void scaleReviewRun(){
 static int region=0;static bool initialized=false,done=false;
 if(done||reviewCapturePending)return;
 active=false;
 if(!initialized){
  run.stage=0;start();initialized=true;
  bool all=true;
  for(int npc=TOTALCHAR;npc<NPC_CAPTAIN;++npc){const Look v=battleLook(npc,false);all=all&&v.cmf>=0&&std::abs(v.zoom-actorZoom()*.75f)<.001f;}
  reviewTrace(all?"PASS all native monsters stand at three quarters of the hero pixel scale":"FAIL native monster scale");
  cocos2d::Director::getInstance()->setDisplayStats(false);
 }
 if(region>=15){close();active=true;reviewTrace("DONE raid side view review");done=true;return;}
 const auto& roster=kRegionRoster[region];
 bossLook=battleLook(roster.boss[2],true);
 for(int n=0;n<4;++n)minionLook[n]=battleLook(raidMinionType(region,n),false);
 bool normalOnly=true;
 for(const auto& look:minionLook)normalOnly=normalOnly&&!raidBossType(look.npc);
 reviewTrace(normalOnly?"PASS reinforcement species exclude all bosses":"FAIL boss in reinforcement pool");
 const auto& bounds=raidMotionProfile(bossLook.npc);
 reviewTrace(enemyCenter(bossLook,true,BossRaidRules::BossStartX)+bounds.left*bossLook.zoom>=DX?"PASS boss begins fully outside the screen":"FAIL boss starts on screen");
 state.waveRegion=region;state.enemies.clear();corpses.clear();
 BossRaid::Enemy boss;boss.id=1;boss.boss=true;boss.hp=boss.maxHp=10000;boss.x=BossRaidRules::BossStandX;state.enemies.push_back(boss);
 bool sameFloor=true;const int baseline=floorY();
 for(int n=0;n<8;++n){BossRaid::Enemy e;e.id=n+2;e.lane=n;e.look=n%4;e.x=.1f+n*.15f;e.age=3+n*.27f;e.hp=e.maxHp=100;state.enemies.push_back(e);
  sameFloor=sameFloor&&enemyLaneLift(e)==0&&floorY()==baseline;
  e.x=.95f-n*.09f;e.age+=1;sameFloor=sameFloor&&enemyLaneLift(e)==0;
 }
 const auto& profile=raidMotionProfile(bossLook.npc);const auto* body=cmfMotionImgSize[bossLook.cmf]+profile.idle*4;
 reviewTrace(sameFloor?"PASS every approach lane shares the hero floor":"FAIL displaced shadow floor");
 reviewTrace(bossLook.zoom>=actorZoom()*2.f&&body[3]*bossLook.zoom>=260*scale()-.1f?"PASS boss body is enlarged above hero scale":"FAIL small boss body");
 for(auto& h:state.party){h.hp=h.hpMax;h.timer=100;h.busy=0;}state.sumParty();
 draw();active=true;
 char name[64];std::snprintf(name,sizeof(name),"side-view-region-%02d",region+1);reviewCapture(name);++region;
}
void swarmReviewRun(){
 if(std::getenv("CS_RAID_SCALE_REVIEW")){scaleReviewRun();return;}
 static bool initialized=false,done=false;static int phase=0,maximum=0;
 if(done||reviewCapturePending)return;
 active=false;
 if(!initialized){
  for(int c=0;c<64;++c){ITEM item={};item.type=ITEM_CREW;item.detail=c;item.lv=1;item.count=1;item.id=940000+c;robin.inven[100+c]=item;}
  run.stage=18;start();state.waveRegion=13;state.spawnGap=0;state.minionTotal=0;for(auto& h:state.party)h.hp=0;state.sumParty();state.castle=state.castleMax;
  for(auto& f:state.fighters)f.damage=1;
  initialized=true;cocos2d::Director::getInstance()->setDisplayStats(false);
 }
 for(int step=0;step<6;++step){
  for(auto& e:state.enemies){e.attack=10000;e.windup=0;e.hp=e.maxHp=1000000000000LL;}
  advance(1.f/60+.00001f);maximum=std::max(maximum,state.minions());
 }
 draw();active=true;
 const int expected[3]={30,60,100};
 if(phase<3&&state.spawned>=expected[phase]&&state.time>=10+phase*16){
  char name[64];snprintf(name,sizeof(name),"swarm-%03d",expected[phase]);reviewCapture(name);++phase;
 }
 if(phase==3&&!reviewCapturePending){
  bool valid=state.spawned==100&&maximum==100&&state.minions()==100&&state.currentWave==3&&!state.over();int looks=0;
  for(const auto& e:state.enemies)if(!e.boss){valid=valid&&e.lane>=0&&e.lane<8;looks|=1<<e.look;}
  reviewTrace(valid&&looks==15?"PASS native raid draws 100 live minions in four species and eight attack queues":"FAIL native raid swarm");
  reviewTrace("DONE raid swarm review");done=true;
 }
}
//CS_RAID_CANNON_REVIEW: 성의 자리, 대포 포격, 화면 오르내림. tools/raid/verify_raid_castle.py
void cannonReviewRun(){
    static int phase=0,wait=0;static long long bossBefore=0;static bool shot=false;
    if(phase<0)return;
    titleLobbyClock=-1;resumePromptOpen=false;
    if(phase==0&&wait==0){
        const char* v=std::getenv("CS_RAID_STAGE");robin.castle=std::max(0,std::min(18,v?std::atoi(v):18));clearSave();resumeChecked=false;
        // Explicit presentation fixture, not evidence of natural mode unlock.
        EarlyProgression::initialize(robin.earlyProgression,false);robin.earlyProgression.legacy=1;
        reviewTrace("FIXTURE raid cannon review bypasses early mode unlock and funds companion purchases; not natural progression");
    }
    MergeRouletteLobbySceneDraw();
    if(reviewCapturePending)return;
    if(++wait>2400){reviewTrace("FAIL raid cannon review stalled");phase=-1;return;}
    const auto check=[](bool ok,const char* pass,const char* fail){reviewTrace(ok?pass:fail);if(!ok)phase=-1;return ok;};
    const auto next=[]{++phase;wait=0;shot=false;};
    const auto step=[]{state.castle=state.castleMax;if(BossRaid::Enemy* b=state.boss())b->hp=b->maxHp;advance(1.f/60+.00001f);};
    //조건이 되는 순간까지 한 걸음씩 가서 찍는다.
    const auto reach=[&](bool(*done)(),const char* name){
        if(shot){next();return;}
        for(int i=0;i<4&&!done();++i)step();
        if(done()){shot=true;reviewCapture(name);}
    };
    switch(phase){
    case 0:{
        if(wait<30)return;
        start();shop.coins=100000000;
        for(int n=0;n<200&&(int)shop.team.size()<shop.seats;++n){
            reelAge=3;int pick=-1;for(int i=0;i<3;++i)if(shop.offers[i].valid()&&shop.offers[i].kind==BossShop::Ally&&shop.canBuy(i))pick=i;
            if(pick>=0)buyOffer(pick);else rerollOffers();
        }
        syncMembers();shop.coins=500;reelAge=3;message.clear();messageTime=0;
        bool sized=!members.empty(),inside=true;
        for(const auto& m:members){sized=sized&&std::abs(m.zoom-actorZoom()*CrewScale)<.001f;inside=inside&&m.x>=0&&m.x<=DX&&m.x<=hull.x+hull.w&&m.foot>=ground;}
        char line[160];std::snprintf(line,sizeof(line),"INFO members=%d seats=%d range=%.0f hull=%d,%d,%d,%d heroX=%d",(int)members.size(),(int)seats.size(),cameraRange(),hull.x,hull.y,hull.w,hull.h,heroX);reviewTrace(line);
        if(!check((int)members.size()==shop.seats&&sized,"PASS every companion keeps the same castle scale","FAIL raid companion scale"))return;
        if(!check(inside,"PASS every companion sits inside the castle on screen","FAIL raid companion seat"))return;
        if(!check(std::abs(castleZoom-PortraitGame::battleCastleScale(DX,PortraitCastleArt::BattleReferenceAssemblyHeight))<.0001f,"PASS the raid castle uses the battle zoom","FAIL raid castle zoom"))return;
        const float wheel=PortraitCastleArt::WheelSize(castle)*castleZoom;
        const float nearWheel=hull.y-hull.h-wheel*.58f;
        const float rail=ground+PortraitGame::battleRailOffset(DX,portraitRailGauge(castleZoom));
        if(!check(std::abs(nearWheel-rail)<=2.f,"PASS cannon scene wheels retain rail contact above the hero lane","FAIL cannon scene wheel rail contact"))return;
        Layout view=layout();view.ground=ground;raidCastleView=true;
        const Box gun=castleCannonBox(view);bool ports=true;
        // The articulated catapult cup rises beyond the static atlas canvas.
        const float margin=castle==0?gun.h*.6f:4*scale();
        for(int i=0;i<turretFire.count;++i){const auto p=cannonMuzzle(view,castle,false,turretFire.launch(i),i);ports=ports&&std::isfinite(p.x)&&std::isfinite(p.y)&&p.x>=gun.x-margin&&p.x<=gun.x+gun.w+margin&&p.y>=gun.y-gun.h-margin&&p.y<=gun.y+margin;}
        raidCastleView=false;
        if(!check(ports,"PASS all volley ports stay registered to the raised turret","FAIL cannon volley port registration"))return;
        state.cannonTimer=.5f;next();return;}
    case 1:
        if(wait==1){
            const float expected=ground+PortraitGame::battleRailOffset(DX,portraitRailGauge(castleZoom));
            if(!check(std::abs(portraitRailGround-expected)<1.f,"PASS rendered raid rail matches the actual wheel plane","FAIL rendered raid rail differs from wheel plane"))return;
        }
        reach([]{return turretFire.age>=turretFire.release/2;},"cannon-1-charge");return;
    case 2:
        if(wait==1&&!shot)bossBefore=0;
        reach([]{return turretFire.age>=turretFire.release*9/10;},"cannon-2-ready");return;
    case 3:
        if(wait==1){BossRaid::Enemy* b=state.boss();if(b)b->x=std::min(b->x,.75f);}
        reach([]{return turretFire.age>=turretFire.release+turretFire.flight*3/4;},"cannon-3-fire");return;
    case 4:{
        if(shot){next();return;}
        bool hit=false;
        for(int i=0;i<3&&!hit;++i){state.castle=state.castleMax;advance(1.f/60+.00001f);for(const auto& ev:state.events)if(ev.type==BossRaid::Hit&&ev.source==BossRaid::CannonSource)hit=true;
            for(const auto& ev:state.events)if(ev.type==BossRaid::Death&&ev.source==BossRaid::CannonSource)hit=true;}
        if(turretFire.age<0&&!hit&&wait>200){check(false,"","FAIL raid cannon never hit");return;}
        if(hit){reviewTrace("PASS the cannon volley lands on the enemies");shot=true;reviewCapture("cannon-4-impact");}
        return;}
    case 5:{
        if(shot){next();return;}
        const float range=cameraRange(),x=DX*.5f,y=ground+80*scale();
        if(range<=1){reviewTrace("PASS the whole castle already fits the screen");shot=true;reviewCapture("cannon-5-top");return;}
        MergeRouletteTouch(0,974,x,y);MergeRouletteTouch(1,974,x,y-range-60*scale());MergeRouletteTouch(2,974,x,y-range-60*scale());
        bool all=true;for(const auto& m:members)all=all&&m.foot+m.height-raidCamera<=DY-100*scale();
        if(!check(std::abs(raidCamera-range)<1&&cameraFinger<0&&all,"PASS dragging shows the top of the castle","FAIL raid camera drag"))return;
        shot=true;reviewCapture("cannon-5-top");return;}
    case 6:{
        const float held=raidCamera,x=DX*.5f,y=ground+80*scale();
        for(int i=0;i<12;++i){step();if(raidCamera!=held){check(false,"","FAIL raid camera moved by itself");return;}}
        if(wait<150)return;   //다음 포격을 지나도 그 자리다
        reviewTrace("PASS the view stays where the player left it");
        MergeRouletteTouch(0,975,x,y);MergeRouletteTouch(1,975,x,y+held+60*scale());MergeRouletteTouch(2,975,x,y+held+60*scale());
        if(!check(raidCamera<=1,"PASS dragging back returns to the ground","FAIL raid camera back"))return;
        BossRaidScene::close();clearSave();reviewTrace("DONE raid cannon review");phase=-1;return;}
    default:return;
    }
}
 #include "BossInvasionReview.inc"
void reviewRun(){
    if(std::getenv("CS_BOSS_INVASION_REVIEW")){invasionReviewRun();return;}
    if(std::getenv("CS_RAID_ENTRANCE_REVIEW")){entranceReviewRun();return;}
    if(std::getenv("CS_RAID_CANNON_REVIEW")){cannonReviewRun();return;}
    static int phase=0,wait=0;static float heldTime=0;static long long heldCoins=0;static int heldTeam=0;static std::vector<char> fired;static bool shot=false;
    if(phase<0)return;
    const auto tap=[](const Box& b){const float x=b.x+b.w*.5f,y=b.y-b.h*.5f;MergeRouletteTouch(0,971,x,y);MergeRouletteTouch(2,971,x,y);};
    const auto check=[](bool ok,const char* pass,const char* fail){reviewTrace(ok?pass:fail);if(!ok)phase=-1;return ok;};
    const auto next=[](){++phase;wait=0;shot=false;};
    static int heroHits[3]={},heroFar=0;
    const auto run_=[](int frames){for(int i=0;i<frames&&!reviewCapturePending;++i){advance(1.f/60+.00001f);
        for(const auto& ev:state.events)if(ev.type==BossRaid::Fire&&ev.source<=BossRaid::HeroSourceBase){
            const int h=BossRaid::heroOf(ev.source);++heroHits[h];
            for(const auto& e:state.enemies)if(e.id==ev.target&&std::abs((e.boss?e.x-state.bossHalf:e.x)-state.party[h].x)>state.party[h].reach+.06f)++heroFar;}
        for(int k=0;k<(int)members.size();++k){if(k>=(int)fired.size())fired.push_back(0);if(members[k].swing>0)fired[k]=1;}}};
    const auto cheapest=[](){int best=-1;for(int i=0;i<3;++i)if(shop.offers[i].valid()&&(best<0||shop.price(shop.offers[i])<shop.price(shop.offers[best])))best=i;return best;};
    const auto buyable=[](){for(int i=0;i<3;++i)if(shop.canBuy(i))return i;return -1;};
    const auto saved=[](BossRaid::State& s,BossShop::Shop& p){BossShop::Meta m;return readSave(s,p,m);};
    titleLobbyClock=-1;resumePromptOpen=false;
    if(phase==0&&wait==0){const char* v=std::getenv("CS_RAID_STAGE");robin.castle=std::max(0,std::min(18,v?std::atoi(v):0));clearSave();resumeChecked=false;}
    MergeRouletteLobbySceneDraw();
    if(reviewCapturePending)return;
    ++wait;
    if(wait>3000){reviewTrace("FAIL raid review stalled");phase=-1;return;}
    switch(phase){
    case 0:
        if(wait<60)return;
        {const Box b=lobbyBox(),vault=CastleVault::box(),pvp=lobbyPvp(layout());
        const auto apart=[](const Box& a,const Box& c){return a.x+a.w<=c.x||c.x+c.w<=a.x||a.y-a.h>=c.y||c.y-c.h>=a.y;};
        if(!check(lobbyAllowed()&&!resumeAsk&&apart(b,vault)&&apart(b,pvp)&&apart(b,lobbyStart(layout()))&&b.x+b.w<=DX,"PASS lobby shows the raid button clear of other buttons","FAIL lobby button"))return;}
        reviewCapture("raid-01-lobby");next();return;
    case 1:{
        if(wait==1){tap(lobbyBox());return;}
        //돌고 날아오르는 동안에도 전투는 흐른다.
        if(!shot){
            if(reelAge<landTime(0)-.2f){run_(1);return;}
            if(!check(!landed(0)&&state.time>.5f&&std::abs(state.time-reelAge)<.05f&&!buyOffer(0)&&shop.purchases==0,
                "PASS the battle runs while the results fly and nothing can be bought yet","FAIL flight"))return;
            shot=true;reviewCapture("raid-02-flight");return;}
        if(!landed(2)||reelAge<1.8f){run_(2);return;}
        const char* v=std::getenv("CS_RAID_CREW");const int crew=v?std::atoi(v):12;
        char line[240];std::snprintf(line,sizeof(line),"INFO open=%d castle=%d owned=%d seats=%d coins=%lld offers=%d,%d,%d price=%lld,%lld,%lld boss_hp=%lld",
            open?1:0,castle,ownedCount,shop.seats,shop.coins,shop.offers[0].id,shop.offers[1].id,shop.offers[2].id,
            shop.price(shop.offers[0]),shop.price(shop.offers[1]),shop.price(shop.offers[2]),state.boss()?state.boss()->hp:0LL);reviewTrace(line);
        if(!check(open&&state.boss()&&members.empty()&&state.fighters.empty()&&ownedCount==std::min(64,crew)&&shop.seats>=SeatMinimum&&shop.seats<=SeatLimit&&state.party.size()==3&&state.spawnGap>0,
            "PASS the raid starts with the three heroes and no companions","FAIL raid entry"))return;
        {bool native=true;
        for(int h=0;h<3;++h){int objects=0;for(const auto& f:actors[h].frames)objects=std::max(objects,(int)f.objects.size());
            char info[160];std::snprintf(info,sizeof(info),"INFO hero=%d motions=%d frames=%d objects=%d delay=%.2f lasts=%.2f",h,(int)actors[h].motion.size(),(int)actors[h].frames.size(),objects,state.party[h].delay,state.party[h].lasts);reviewTrace(info);
            //검과 총은 날아가는 것 없이 동작이 전부이고, 부메랑만 본래의 날아가는 물건이 있다.
            native=native&&actors[h].body.cmf==h&&actors[h].motion.size()>1&&!actors[h].contacts.empty()&&(h==2?objects>0:objects==0);}
        if(!check(native,"PASS each hero plays its own native basic attack","FAIL native attacks"))return;}
        bool offers=true;for(const auto& o:shop.offers)offers=offers&&o.valid();
        if(!check(offers&&shop.offers[cheapest()].star<=2&&shop.coins<BossRaidShopRules::Price[2],"PASS three offers stand and the expensive ones are out of reach","FAIL offers"))return;
        const auto basic=PortraitGame::battle(DX,DY);const Box slot=shopSlot(),list=listBox(),gold=goldBox(),again=rerollBox();const float k=scale();
        //위부터 상태 막대 · 보유 리스트 · 구매 칸 · 룰렛 · 골드 칸이 겹치지 않고 선다.
        bool fits=slot.w==basic.slotWidth&&slot.h==basic.slotHeight&&gold.y-gold.h>=0&&slot.y-slot.h>=gold.y&&again.x>=gold.x+gold.w&&again.x+again.w<=DX
            &&list.y<=ground-(int)(90*k)&&list.h>=(int)(144*k)&&list.y-list.h>=cardBox(0).y&&list.x>=0&&list.x+list.w<=DX;
        for(int i=0;i<3;++i){const Box c=cardBox(i),a=artBox(i);fits=fits&&c.x>=0&&c.x+c.w<=DX&&c.y-c.h>=slot.y&&c.w*c.h<=(int)(17000*k*k)
            &&a.h>=(int)(40*k)&&priceBox(i).y-priceBox(i).h>=c.y-c.h&&a.y-a.h>=priceBox(i).y;}
        for(int i=0;i<2;++i)fits=fits&&cardBox(i).x+cardBox(i).w<cardBox(i+1).x;
        if(!check(fits&&heroX>hull.x+hull.w*.8f&&heroX<DX*.7f,"PASS the list, half sized stands, slot and gold bar stack without overlap","FAIL layout"))return;
        for(int slot=0;slot<BossShop::SlotCount;++slot){
            std::string names;int count=0;
            for(const auto& i:shop.pool)if(i.kind==BossShop::Gear&&i.slot==slot){++count;names+=std::string(" | ")+itemName(i)+" *"+std::to_string(i.star)+(i.owned?"(own)":"");}
            reviewTrace(("INFO slot "+std::to_string(slot)+" type "+std::to_string(gearItemType(slot))+" count "+std::to_string(count)+names).c_str());
        }
        {int owned=0;for(const auto& i:shop.pool)owned+=i.owned;bool gray=true;for(const auto& e:listEntries())gray=gray&&!e.active&&e.item.owned;
        if(!check(gray&&(int)listEntries().size()==owned&&listWake.empty(),"PASS every owned item waits in gray before it is bought","FAIL gray list"))return;}
        reviewCapture("raid-03-stands");next();return;}
    case 2:{
        //코인은 전투가 번다. 가장 싼 것을 살 수 있을 때까지 돌린다.
        const int at=cheapest();
        if(!shop.canBuy(at)){run_(6);return;}
        static bool bought=false;
        if(!bought){
            const BossShop::Item item=shop.offers[at];const long long coins=shop.coins,price=shop.price(item);const float time=state.time;
            tap(priceBox(at));bought=true;
            const bool applied=item.kind==BossShop::Ally?members.size()==1&&state.fighters.size()==1&&members[0].crew==item.id
                :shop.gear[item.slot].id==item.id;
            if(!check(applied&&shop.coins==coins-price&&shop.purchases==1&&!shop.offers[0].same(item)&&!shop.offers[1].same(item)&&!shop.offers[2].same(item),
                "PASS tapping a price buys it once and the reels spin again","FAIL buy"))return;
            const auto& list=listEntries();int lit=0;for(const auto& e:list)lit+=e.active;
            if(!check(lit==1&&list.front().active&&list.front().item.same(item)&&listWake.count(item.key())==1,"PASS the bought item lights up and moves to the front","FAIL activate"))return;
            BossRaid::State s;BossShop::Shop p;
            if(!check(saved(s,p)&&p.purchases==1&&p.coins==shop.coins&&s.time==time,"PASS the purchase is saved at once","FAIL save after buy"))return;
            return;
        }
        if(!landed(2)||reelAge<1.8f){run_(2);return;}
        reviewCapture("raid-04-bought");next();return;}
    case 3:{
        if(!landed(2)){run_(2);return;}
        const long long coins=shop.coins;shop.coins=0;const int purchases=shop.purchases;
        tap(priceBox(0));tap(rerollBox());
        if(!check(shop.coins==0&&shop.purchases==purchases&&shop.rerolls==0,"PASS nothing can be bought or re-spun without coins","FAIL poor"))return;
        shop.coins=coins+shop.rerollCost();const long long cost=shop.rerollCost(),before=shop.coins;
        tap(rerollBox());
        if(!check(shop.rerolls==1&&shop.coins==before-cost&&reelAge==0,"PASS paying re-spins the three reels","FAIL reroll"))return;
        const float time=state.time;tap(priceBox(0));
        if(!check(shop.purchases==purchases&&state.time==time,"PASS a spinning reel cannot be bought","FAIL spinning"))return;
        next();return;}
    case 4:{
        //넉넉한 코인으로 사 모은다. 산 것은 다시 나오지 않아야 한다.
        const int want=std::min(shop.seats,22);   //리스트가 넘치게 모은다
        shop.coins=1000000;
        if(!landed(2)){run_(1);return;}
        int gearCount=0;for(const auto& g:shop.gear)gearCount+=g.valid();
        if((int)shop.team.size()<want||gearCount<3){
            int at=-1;for(int i=0;i<3;++i)if(shop.canBuy(i)){at=i;if((shop.offers[i].kind==BossShop::Ally)==((int)shop.team.size()<want))break;}
            if(at<0)tap(rerollBox());else tap(cardBox(at));
            reelAge=2.f;return;
        }
        reelAge=2.f;
        bool unique=true,inside=true;
        for(int i=0;i<(int)shop.team.size();++i)for(int k=i+1;k<(int)shop.team.size();++k)unique=unique&&shop.team[i].id!=shop.team[k].id;
        for(const auto& o:shop.offers)if(o.valid())unique=unique&&!shop.wasBought(o);
        for(const auto& m:members)inside=inside&&m.x>=hull.x&&m.x<=hull.x+hull.w&&m.foot>=ground&&m.foot<=hull.y;
        for(int i=0;i<(int)members.size();++i)for(int k=i+1;k<(int)members.size();++k)inside=inside&&(std::abs(members[i].x-members[k].x)>2||std::abs(members[i].foot-members[k].foot)>2);
        if(!check(unique&&inside&&members.size()==shop.team.size()&&state.fighters.size()==shop.team.size(),
            "PASS bought companions fill separate seats and never return to the reels","FAIL team"))return;
        shop.coins=500;fired.assign(members.size(),0);
        reviewCapture("raid-05-team");next();return;}
    case 5:
        //보스를 제자리에 세워 검사가 뛰어갈 곳을 만든다.
        if(wait==1&&state.boss())state.boss()->x=BossRaidRules::BossStandX;
        state.castle=state.castleMax;
        run_(6);
        if(wait<150||(int)state.shots.size()<1||coins.empty())return;
        if(!shot){
            bool all=true;for(char f:fired)all=all&&f;
            const BossRaid::Enemy* boss=state.boss();
            if(!check(all&&boss&&boss->hp<boss->maxHp&&state.spawned>3,"PASS every bought companion fires while the shop stays open","FAIL combat"))return;
            {char info[120];std::snprintf(info,sizeof(info),"INFO hero attacks=%d,%d,%d far=%d boss_front=%.2f x=%.2f,%.2f,%.2f",heroHits[0],heroHits[1],heroHits[2],heroFar,state.boss()?state.boss()->x-state.bossHalf:0.f,state.party[0].x,state.party[1].x,state.party[2].x);reviewTrace(info);}
            if(!check(heroHits[0]>0&&heroHits[1]>0&&heroHits[2]>0&&heroFar==0,"PASS all three heroes run into reach before attacking","FAIL hero reach"))return;
            if(!check(coinArrivals>0&&!coins.empty()&&shownCoins()<=shop.coins&&shownCoins()>=shop.coins-(long long)flyingValue()-1,
                "PASS hits drop coins that fly into the gold bar","FAIL coins"))return;
            //리스트는 손가락으로 민다. 밀어도 아무것도 사지 않는다.
            const Box list=listBox();const float cx=list.x+list.w*.5f,cy=list.y-list.h*.7f,room=listMax(),push=100*scale();
            const int purchases=shop.purchases;listScroll=0;listGoal=-1;
            {char line[120];std::snprintf(line,sizeof(line),"INFO list items=%d rows=%d height=%d overflow=%d",(int)listEntries().size(),listRows(),list.h,(int)room);reviewTrace(line);}
            //긴 화면에서 한눈에 다 보이면 밀리지 않아야 한다. 낮은 화면은 반드시 넘친다.
            MergeRouletteTouch(0,972,cx,cy);MergeRouletteTouch(1,972,cx,cy+push);
            const float moved=listScroll;MergeRouletteTouch(2,972,cx,cy+push);
            if(!check((room>0||DY>1000*scale())&&std::abs(moved-std::min(room,push))<1.5f&&shop.purchases==purchases&&listFinger<0,"PASS the owned list scrolls by dragging","FAIL scroll"))return;
            MergeRouletteTouch(0,972,cx,cy);MergeRouletteTouch(1,972,cx,cy-room-push);MergeRouletteTouch(2,972,cx,cy-room-push);
            if(!check(listScroll==0,"PASS the owned list stops at its top","FAIL scroll back"))return;
            messageTime=0;shot=true;reviewCapture("raid-06-fight");return;
        }
        next();return;
    case 6:{
        if(wait==1&&state.boss())state.boss()->x=state.bossStop;   //성까지 온 보스의 모습을 찍는다
        state.castle=state.castleMax;run_(2);
        const BossRaid::Enemy* boss=state.boss();
        if(!boss||boss->windup<=0||boss->windup>.45f)return;
        reviewCapture("raid-07-boss-attack");next();return;}
    case 7:
        run_(1);
        if(wait==2){tap(exitBox());heldTime=state.time;if(!check(confirming,"PASS the pause button asks before leaving","FAIL pause"))return;}
        if(wait<30)return;
        if(!shot){shot=true;reviewCapture("raid-08-confirm");return;}
        {const bool held=state.time==heldTime;tap(dialogButton(2,3));
        if(!check(held&&open&&!confirming,"PASS the battle waits while paused and resumes","FAIL resume"))return;}
        heldTime=state.time;heldCoins=shop.coins;heldTeam=(int)shop.team.size();
        tap(exitBox());tap(dialogButton(1,3));
        {BossRaid::State s;BossShop::Shop p;
        if(!check(!open&&!active&&saved(s,p)&&s.time==heldTime&&p.coins==heldCoins,"PASS leaving for later keeps the battle saved","FAIL keep"))return;}
        next();return;
    case 8:
        if(wait==2)tap(lobbyBox());
        if(wait<40)return;
        if(!shot){if(!check(resumeAsk&&!open,"PASS the lobby button asks to continue the saved battle","FAIL ask"))return;shot=true;reviewCapture("raid-09-resume-ask");return;}
        tap(dialogButton(1,2));
        if(!check(open&&state.time==heldTime&&shop.coins==heldCoins&&(int)shop.team.size()==heldTeam&&(int)members.size()==heldTeam,
            "PASS continuing restores time coins and companions","FAIL restore"))return;
        run_(60);
        //앱이 꺼졌다 켜진 것처럼: 화면과 메모리를 버리고 저장만 남긴다.
        suspend();heldTime=state.time;open=false;state=BossRaid::State();shop=BossShop::Shop();members.clear();raidCastleView=false;
        resumeChecked=false;savePending=false;clearEffects();next();return;
    case 9:
        if(wait<20)return;
        if(!check(resumeAsk,"PASS a battle cut off by closing the app is offered again","FAIL cold start"))return;
        if(!check(MergeRouletteRaidBack()&&!resumeAsk&&savePending,"PASS back closes the question and keeps the save","FAIL back ask"))return;
        tap(lobbyBox());tap(dialogButton(1,2));
        if(!check(open&&state.time==heldTime&&(int)shop.team.size()==heldTeam,"PASS the cut off battle continues","FAIL cold resume"))return;
        next();return;
    case 10:
        if(wait==1){
            //검사만 남기고 졸병 앞에 세운다.
            for(int h=0;h<(int)state.party.size();++h){state.party[h].hp=h==0?1:0;state.party[h].busy=0;}
            state.party[0].x=.2f;state.sumParty();state.castle=state.castleMax;
            BossRaid::Enemy m;m.id=state.nextId++;m.x=.2f+BossRaidRules::MeleeX;m.hp=m.maxHp=state.minionHp*100000;m.speed=BossRaidRules::MinionSpeed;
            state.enemies.erase(std::remove_if(state.enemies.begin(),state.enemies.end(),[](const BossRaid::Enemy& e){return !e.boss;}),state.enemies.end());
            state.enemies.push_back(m);
        }
        state.castle=state.castleMax;
        run_(4);
        {if(!state.heroDown()||wait<60)return;}
        if(!shot){shot=true;reviewCapture("raid-10-hero-down");return;}
        {BossShop::Item armor;for(const auto& i:shop.pool)if(i.kind==BossShop::Gear&&i.slot==BossShop::slotOf(0,BossShop::Armor)&&shop.eligible(i)){armor=i;break;}
        if(armor.valid()){shop.offers[0]=armor;shop.coins=1000000;reelAge=2.f;tap(priceBox(0));
            if(!check(!state.heroDown()&&state.party[0].hp==state.party[0].hpMax&&state.party[1].hp==0,"PASS buying a hero's armour raises that hero","FAIL armour"))return;}}
        next();return;
    case 11:
        if(wait==1){state.castle=state.castleMax;state.waveRegion=-1;state.spawn=state.rush=100000;state.spawned=state.minionTotal;
            state.enemies.erase(std::remove_if(state.enemies.begin(),state.enemies.end(),[](const BossRaid::Enemy& e){return !e.boss;}),state.enemies.end());
            if(state.boss()){state.boss()->hp=1;state.boss()->x=BossRaidRules::BossStandX;}
            for(auto& h:state.party){h.hp=h.hpMax;h.timer=h.busy=0;}state.sumParty();}
        run_(3);
        if(!resultShown())return;
        //결과 창은 다음 그리기에 뜬다. 그 화면을 찍는다.
        if(!shot){BossRaid::State s;BossShop::Shop p;
            if(!check(state.won&&!state.lost&&!saved(s,p),"PASS winning ends the battle and drops the save","FAIL win"))return;shot=true;wait=2;return;}
        if(wait<60)return;
        if(wait==60){reviewCapture("raid-11-win");return;}
        tap(dialogButton(0,1));
        if(!check(!open&&!active&&cuteBursts.empty()&&combatNumbers.empty(),"PASS the result button returns to a clean lobby","FAIL return"))return;
        next();return;
    case 12:
        if(wait==10)tap(lobbyBox());
        if(wait<20)return;
        if(!check(open&&!state.over()&&state.time<.1f&&shop.team.empty()&&shop.purchases==0,"PASS the next raid starts fresh","FAIL re-entry"))return;
        state.castle=1;for(auto& h:state.party)h.hp=0;state.sumParty();state.boss()->x=BossRaidRules::BossStandX;state.boss()->attack=.1f;next();return;
    case 13:
        run_(3);
        if(!resultShown())return;
        {BossRaid::State s;BossShop::Shop p;
        if(!shot){if(!check(state.lost&&!state.won&&state.castle==0&&!saved(s,p),"PASS the castle falling loses","FAIL loss"))return;shot=true;wait=2;return;}}
        if(wait<60)return;
        reviewCapture("raid-12-lost");next();return;
    case 14:
        if(!check(MergeRouletteRaidBack()&&!open&&!MergeRouletteRaidBack(),"PASS back leaves the raid","FAIL back"))return;
        reviewTrace("DONE raid review");phase=-1;return;
    default:return;
    }
}
}
