// 보스 습격의 화면과 입력. 규칙은 BossRaidModel.h, 수치는 Data/BossRaidRules.h.
// Included inside Func_MergeRoulette.cpp's private presentation namespace.
//
//로비 오른쪽의 우주 회오리·보스 배지로 들어간다. 성은 실내가 열린 채 서고, 보유 동료는 방에 멈춰 서서 저마다의
//쿨타임이 차면 쏜다. 히어로는 성 바로 앞에서 친다. 판(격자)도 릴도 없다.
namespace BossRaidScene {
bool demoEnabled(){
#if defined(_DEBUG)
    const char* account=std::getenv("CS_QA_ACCOUNT_PATH");
    return std::getenv("CS_QA_BOSS_DEMO")&&account&&std::string(account).find("debug-party-account")!=std::string::npos;
#else
    return false;
#endif
}
bool entryAsk=false,enterResume=false;
float invasionAge=-1,entryAge=-1,raidUiAge=0;
int entryFinger=-1,entryPressed=-1;
void invasionUpdate();void invasionSnapshot();bool invasionClaim();bool invasionLive();
void invasionLobbyArt();void invasionEntryDraw();void invasionGoldDraw();Box invasionGoldBox();
bool open=false;
bool autoMode=false;float autoThink=0;
BossRaid::State state;
struct Member {
    int crew=0,npc=0,cmf=0,icon=0;
    float x=0,foot=0,height=0,zoom=1,swing=0;
    std::vector<int> attack;
};
std::vector<Member> members;   //state.fighters 와 같은 순서
struct Look {int npc=0,cmf=-1;float zoom=1;bool bug=false;};
Look bossLook,minionLook[4],bugLook;
struct EnemyFx {float hurt=0,strike=0;long long pending=0;};
std::map<int,EnemyFx> enemyFx;
struct Corpse {Look look;float x=0;int age=0;bool boss=false;int floor=0,shift=0;};
std::vector<Corpse> corpses;
struct SeenEnemy {float x=0;int look=0,lane=0;bool boss=false;};
std::map<int,SeenEnemy> enemySeen;
//히어로 셋의 몸과 기본 공격. 공격 동작·총알·부메랑은 본래 게임의 기본 공격을 한 번 기록해 되돌려 쓴다.
struct HeroActor {
    OBJECT body,caster;
    std::vector<int> motion,sounds,contacts;   //contacts = 맞는 프레임들(총은 여러 발)
    std::vector<NativeSkillFrame> frames;
    float originX=0,originGround=0,unit=1;
};
HeroActor actors[3];
int castle=0,ownedCount=0,finger=-1,pressed=0,lobbyFinger=-1,numberClock=0,numberSide=0,soundClock=0;
float accumulator=0,resultAge=0,windupShown=0;
bool confirming=false;
Box hull={0,0,0,0};
int ground=0,heroX=0;
float castleZoom=1,lane=1;
const float MemberSwingTime=.4f;
bool storeOverview(){return review&&std::getenv("CS_STORE_VIDEO_REVIEW")&&std::getenv("CS_STORE_RAID_OVERVIEW");}
float storeOverviewScale(){return storeOverview()?castleZoom/PortraitGame::battleCastleScale(DX,PortraitCastleArt::BattleReferenceAssemblyHeight):1.f;}

float scale(){return DX/640.f;}
float actorZoom(){return HEROZOOM*WorldActorScale::Multiplier*storeOverviewScale();}
int floorY(){return ground+(int)(20*scale());}
int screenX(float x){return heroX+(int)(x*lane);}
long long epochDay(){return (long long)(std::time(nullptr)/86400);}

//---- 로비 단추 ----
Box lobbyBox(){
    const float s=scale();const Box siege=lobbyPvp(layout());
    return {siege.x,siege.y-(int)(104*s),siege.w,(int)(110*s)};
}
bool lobbyAllowed(){
    return !active&&drawHandle==MD_LOBBY&&titleLobbyClock<0&&lobbyUiEntryClock<0&&lobbyDepartureAge<0&&popUpCnt==0&&!LoadoutOpen()&&
        !RewardPopup::open()&&!entryChoiceOpen&&!resumePromptOpen&&!titleCampOnly&&!MergeTutorialLive();
}
//중단한 전투(중간 저장). 로비에 처음 설 때 한 번 먼저 묻는다.
bool resumeAsk=false,resumeChecked=false,savePending=false;
void checkSave();
void drawLobbyButton(bool presenting=false){
    if(!lobbyAllowed()&&!presenting)return;
    invasionUpdate();
    if(!EarlyModeUnlocked(EarlyProgression::Raid))return;
    invasionLobbyArt();
    const float s=scale();const auto motion=GetLobbyUiMotion(LobbyUiMotion::Side,3);const Box b=lobbySideMotionBox(lobbyBox(),motion);
    const int lift=lobbyFinger>=0?(int)(3*s):0;
    const long long now=(long long)std::time(nullptr);
    const long long remaining=BossRaidRules::secondsUntilInvasion(now);checkSave();
    char text[96];
    const auto& campaign=robin.bossInvasion;const int phase=(int)campaign.value[BossInvasion::Status];
    if(savePending&&phase==BossInvasion::Hidden)std::snprintf(text,sizeof(text),u8"\uBCF4\uC2A4\uB808\uC774\uB4DC\n\uC774\uC5B4\uD558\uAE30");
    else if(phase==BossInvasion::Active){const long long left=std::max(0LL,(long long)campaign.value[BossInvasion::Deadline]-(long long)MC_knlCurrentTimeStamp());
        std::snprintf(text,sizeof(text),u8"\uBCF4\uC2A4\uB808\uC774\uB4DC\n%lld:%02lld:%02lld",left/3600,left/60%60,left%60);
    }else std::snprintf(text,sizeof(text),phase==BossInvasion::Cleared?u8"\uBCF4\uC2A4 \uACA9\uD30C!":u8"\uCE68\uACF5 \uC885\uB8CC");
    UiAction::Button ui;ui.content=UiAction::IconText;ui.surface=UiAction::Shortcut;ui.text=text;ui.iconSize=64*motion.scale;ui.textZoom=.58f*motion.scale;
    ui.primary.tag=std::max(0,std::min(STAGEBG_REGION_CNT-1,combatRegion()));
    ui.primary.paint=[](int x,int top,int size,int region){
     const float s=size/64.f;const int cx=x+size/2,cy=top-size/2;
     const int portal=MAP_OBJ_IMG+18;if(!sprite[portal])LoadImg(portal);
     DrawNeutral(OBJ_BLACKHOLE0+(ticks/6)%15,cx,cy,0,64.f*s/(48*_2X));
     const int npc=kRegionRoster[region].boss[2],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
     if(cmf>=0&&cmf<MAXCMF){
      if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
      const int motion=GetNpcNeutralMotion(npc,ticks);
      const auto* bounds=cmfMotionImgSize[cmf]+motion*4;
      const float zoom=std::min(48.f*s/std::max(1,(int)bounds[2]),50.f*s/std::max(1,(int)bounds[3]));
      DrawCmfDetail(cmf,motion,cx,cy,LEFT,zoom,0,true);
     }
    };
    const int alpha=m_lgrpAlpha;SetAlpha((int)(alpha*motion.alpha));DrawUiActionButton(b.x,b.y-lift,b.w,b.h,ui);SetAlpha(alpha);
}

//---- 들어가기 ----
void geometry(){
    const float s=scale();
    ground=std::max((int)(540*s),(int)(DY*.45f));   //아래에 보유 리스트 · 구매 칸 · 룰렛 · 골드 칸이 선다
    const auto size=portraitHullSize(castle);
    const float wheel=PortraitCastleArt::WheelSize(castle);
    //성의 배율과 자리는 일반 전투와 같다. 화면에 맞춰 줄이지 않는다: 앞은 화면의 1/3 에 서고,
    //큰 성은 왼쪽과 위로 넘어간다(성문은 화면 안에 남는다). portraitCastleBox 의 전투 자리와 같은 식이다.
    castleZoom=PortraitGame::battleCastleScale(DX,PortraitCastleArt::BattleReferenceAssemblyHeight);
    const auto& door=CastleEntrance::Doors[castle];
    int left=std::max(DX/3-(int)(size.w*castleZoom),(int)(16*s-size.w*castleZoom*door.x/door.sourceW));
    //성 안의 동료가 모두 보이도록, 왼쪽 끝 방이 화면에 들어올 때까지 성을 앞으로 낸다.
    float first=1e9f;
    for(int i=CastleInteriorParts::Begin(castle);i<CastleInteriorParts::End(castle);++i)
        if(!CastleInteriorParts::Parts[i].structure)first=std::min(first,(float)CastleInteriorParts::Parts[i].x);
    if(first<1e8f)left=std::max(left,(int)(2*s-first*castleZoom*.5f));
    left-=(int)(80*s);
    // Optional isolated marketing camera: preserve one world scale for the
    // entire castle, its residents and monsters instead of cropping upstairs.
    if(storeOverview()){
        const float available=DY-ground-138*s;
        castleZoom=std::min(castleZoom,available/std::max(1.f,size.h+wheel*.58f));
        castleZoom=std::min(castleZoom,DX*.53f/std::max(1.f,(float)size.w));left=(int)(8*s);
    }
    hull={left,ground+(int)(wheel*castleZoom*.58f+size.h*castleZoom),(int)(size.w*castleZoom),(int)(size.h*castleZoom)};
    hull.y+=PortraitGame::battleRailOffset(DX,portraitRailGauge(castleZoom));
    raidCastleZoom=castleZoom;raidCastleHull=hull;
    Layout l=layout();l.ground=ground;
    raidCastleView=true;const Box gun=castleCannonBox(l);raidCastleView=false;
    heroX=std::min((int)(DX*.66f)-(int)(80*s),std::max(hull.x+hull.w,gun.x+gun.w)+(int)(22*s));
    lane=DX-heroX-30*s;
}
//공격 자세와 총탄 그림.
void armMember(Member& m){
    const int star=MergeTrees::Star(m.crew),band=star<=2?0:star<=4?1:2;
    int previous=-1;
    for(int phase=HERE;phase<=COMING;++phase){
        int status=enemyAttackPattern[m.npc*ATTACKPATTERNTOTALDATASIZE+2+ATTACKPATTERNDATASIZE*band+phase];
        if(!status)status=enemyAttackPattern[m.npc*ATTACKPATTERNTOTALDATASIZE+2+phase];
        if(status<=0||status>=MAXSTATUS||status==previous)continue;
        const short* st=cmf_status_data[m.cmf][status];
        if(!st||st[0]<=0)continue;
        for(int i=0;i<st[0];++i)if(st[2+i]>=0&&st[2+i]<cmf_m_cnt[m.cmf])m.attack.push_back(st[2+i]);
        previous=status;
    }
    m.icon=m.crew*2;
    for(int tier=0;tier<3;++tier){
        const int skill=crewData[m.crew*CREWDATASIZE+CREWDATA_SKILL1+tier];
        if(skill<0||skill>=gTotalSkill)continue;
        const int kind=SkillKind(skill);
        if((kind==CREWBULLET||kind==CREWSUMMON)&&SkillBulletIcon(skill)>=0){m.icon=SkillBulletIcon(skill);break;}
    }
}
int enemyCenter(const Look&,bool,float);
void castlePoint(float& x,float& y);
void armCannon();
void resetCannon();
bool targetPoint(int id,float& x,float& y);
#include "RaidEnemyMotion.inc"
Look makeLook(int type,float height,float widest){
    const int color=std::max(0,std::min(2,(run.stage%STAGE_PER_CYCLE)/4));
    Look v;v.npc=type+color*51<gTotalEnemy?type+color*51:type;
    v.cmf=enemyData[v.npc*ENEMYDATASIZE+ENEMYDATA_CMF];
    if(v.cmf<0||v.cmf>=MAXCMF){v.cmf=-1;return v;}
    if(cmfLoaded[v.cmf]!=v.cmf)CmfRead(v.cmf,v.cmf);
    const auto& profile=raidMotionProfile(v.npc);
    v.zoom=std::min(height/profile.height,widest/profile.width);
    return v;
}
// World actors share one pixel density. Boss size is based on the body, never a
// fit-to-window cap (large attack bounds and small screens must not shrink them).
bool raidBossType(int npc){
 if(npc<TOTALCHAR||npc>=NPC_CAPTAIN)return true;
 if(RegionalEncounter::bossOnly(npc))return true;
 const int base=TOTALCHAR+(npc-TOTALCHAR)%51;
 for(const auto& roster:kRegionRoster)for(int boss:roster.boss)if(base==boss)return true;
 return false;
}
int raidMinionType(int region,int slot){
 std::vector<int> pool;
 const auto add=[&](int npc){if(!raidBossType(npc)&&std::find(pool.begin(),pool.end(),npc)==pool.end())pool.push_back(npc);};
 region=std::max(0,std::min(14,region));
 for(int npc:kRegionRoster[region].normal)add(npc);
 for(const auto& roster:kRegionRoster)for(int npc:roster.normal)add(npc);
 return pool.empty()?ENEMY_SNAIL:pool[std::max(0,slot)%std::min(4,(int)pool.size())];
}
Look battleLook(int type,bool boss){
 Look v=makeLook(type,1,1);if(v.cmf<0)return v;
 v.zoom=NormalEncounterGroups::monsterZoom(boss?3:0)*scale()*storeOverviewScale();
 return v;
}
bool raidPaused=false;   //첫 안내가 떠 있는 동안 전투를 멈춘다
//---- 화면 높이 · 성의 대포 ----
//큰 성은 위가 화면 밖이다. raidCamera 만큼 전장 전체를 내려 위층을 보여 준다.
float raidCamera=0,cameraDown=0,cameraStart=0;int cameraFinger=-1;
int cannonShot=-1,cannonTarget=-1;float cannonX=0,cannonY=0;
//원작에서 자리를 지키던 보스(거대 용의 몸, 기계). 이들만 앞으로 걸어오지 않는다.
bool raidBossStands(int npc){
 if(npc<TOTALCHAR)return false;
 const int base=TOTALCHAR+(npc-TOTALCHAR)%51;
 return base==ENEMY_BAHAMUT;
}
#include "MergeBossRaidShop.inc"
#include "BossInvasionRuntime.inc"
#include "MergeBossRaidHeroes.inc"
#include "MergeBossRaidGuide.inc"
Box autoBox(){const float s=scale();return {(int)(18*s),DY-AdaptiveUi::portraitTopInset(DX,DY)-(int)(174*s),(int)(128*s),(int)(44*s)};}
void advanceAuto(float dt){
    if(!autoMode||confirming||guide.running()||state.over()||RewardPopup::open()||finger>=0||listFinger>=0||cameraFinger>=0)return;
    autoThink=std::max(0.f,autoThink-dt);
    if(autoThink>0||!landed(2))return;
    autoThink=.9f;
    const int choice=autoChoice();
    if(choice>=0)buyOffer(choice);
    else if(autoShouldReroll())rerollOffers();
}
void clearEffects(){
    combatNumbers.clear();cuteBursts.clear();cuteCameraAge=100;cuteHitStop=0;pendingStatDeltas.clear();
    for(auto& side:statPulses)for(auto& pulse:side)pulse=MergeCombat::StatPulse();
    enemyFx.clear();corpses.clear();enemySeen.clear();
    accumulator=resultAge=windupShown=0;numberClock=soundClock=0;confirming=false;finger=-1;pressed=0;clearShopFx();
    message="";messageTime=0;
}
//동료 없이 히어로만으로 시작하거나, 중간 저장에서 이어 싸운다.
void start(bool resume=false){
    if(!resume&&!EarlyModeUnlocked(EarlyProgression::Raid)){message=EarlyModeRequirement(EarlyProgression::Raid);messageTime=3;PlayMusic(M_ERROR);return;}
    if(!resume&&saveAllowed()){
        invasionUpdate();
        if(!invasionLive())return;
        if(robin.heart<BossInvasion::Cost){message=u8"\uC5D0\uB108\uC9C0 30\uC774 \uD544\uC694\uD569\uB2C8\uB2E4.";messageTime=3;PlayMusic(M_ERROR);return;}
    }
    demonRealmClear();
    BossRaid::State saved;BossShop::Shop savedShop;BossShop::Meta meta;
    if(resume&&invasionLive()&&BossInvasion::expire(robin.bossInvasion,invasionNow())){clearSave();invasionSave();return;}
    if(resume&&!readSave(saved,savedShop,meta)){
        clearSave();message=u8"저장한 전투를 읽지 못했습니다.";messageTime=2;PlayMusic(M_ERROR);return;
    }
    if(resume&&meta.hero!=curHero)SetPlayerHero(meta.hero);
    if(!resume)SetPlayerHero(ROBIN);
    autoMode=false;autoThink=0;
    configure();
    castle=resume?meta.castle:invasionLive()?(int)robin.bossInvasion.value[BossInvasion::Castle]:std::max(0,std::min(18,run.stage));
    if(!resume&&review&&std::getenv("CS_RAID_REVIEW")){const char* v=std::getenv("CS_RAID_STAGE");castle=std::max(0,std::min(18,v?std::atoi(v):0));}
    run.stage=castle;
    portraitCameraY=0;starterInteriorReveal=0;starterInteriorFinger=-1;lobbyFinger=-1;
    clearEffects();resumeAsk=false;
    const float s=scale();
    geometry();
    buildSeats();
    const std::vector<BossShop::Item> pool=buildPool();
    ownedCount=0;for(const auto& item:pool)ownedCount+=item.kind==BossShop::Ally&&item.owned;
    int region=std::max(0,std::min(STAGEBG_REGION_CNT-1,combatRegion()));
    if(invasionLive())region=(int)robin.bossInvasion.value[BossInvasion::Region];
    int heroLevels[3];for(int h=0;h<3;++h)heroLevels[h]=HeroGrowthLevel(h);
    if(review&&std::getenv("CS_RAID_REGION"))region=std::max(0,std::min(STAGEBG_REGION_CNT-1,std::atoi(std::getenv("CS_RAID_REGION"))));
    if(resume){
        region=std::max(0,std::min(STAGEBG_REGION_CNT-1,meta.region));
        state=saved;
        if(invasionLive()&&robin.bossInvasion.value[BossInvasion::MaxHp]>0)for(auto& enemy:state.enemies)if(enemy.boss)enemy.hp=std::min(enemy.hp,(long long)robin.bossInvasion.value[BossInvasion::Hp]);
        shop=savedShop;shop.pool=pool;std::copy(heroLevels,heroLevels+3,shop.heroLevels);
    }else{
        state.begin({},stats.weapon,stats.heroHealth,CastleTeamBonus(2),region);
        const unsigned seed=review?12345u:(unsigned)std::time(nullptr)^(unsigned)(ticks*2654435761u);
        int heroMask=1;for(int h=1;h<3;++h)if(IsGetHero(h))heroMask|=1<<h;
        shop.begin(state,pool,(int)seats.size(),seed,heroMask,heroLevels);
        // Snapshot the same owned turret/room quote used by normal combat.
        const long long gunBase=stats.weapon*100/(100+CastleTeamBonus(0));
        const int gunLevel=std::max(0,std::min(5,CastleVisualPartLevel(castle,3)));
        const int room=CastleEffectiveRoomBonus(robin.castleProgress,robin.castle,CastleRoomGrowth::TurretDamage);
        state.cannonDamage=std::max(1LL,gunBase*CastleMenuModel::CannonTurnPercent(castle,gunLevel)/100*(100+room)/100);
        for(int h=0;h<(int)state.party.size();++h)state.party[h].home=state.party[h].x=-96*h*s/std::max(1.f,lane);
    }
    if(!resume&&invasionLive()){
        auto& c=robin.bossInvasion;
        if(auto* boss=state.boss()){
            if(c.value[BossInvasion::MaxHp]>0){boss->maxHp=c.value[BossInvasion::MaxHp];boss->hp=c.value[BossInvasion::Hp];}
            else{c.value[BossInvasion::MaxHp]=boss->maxHp;c.value[BossInvasion::Hp]=boss->hp;}
        }
        if(saveAllowed()){robin.heart-=BossInvasion::Cost;++c.value[BossInvasion::Attempts];invasionSave();}
    }
    syncMembers();
    state.partySpacing=96*s/std::max(1.f,lane);
    for(int h=1;h<(int)state.party.size();++h)
        state.party[h].reach=state.party[0].reach+state.partySpacing*h+24*s/std::max(1.f,lane);
    if(resume)for(int h=0;h<(int)state.party.size();++h){
        auto& one=state.party[h];const float home=-96*h*s/std::max(1.f,lane);
        one.x+=home-one.home;one.home=home;
    }
    setupHeroes();
    bossLook=battleLook(kRegionRoster[region].boss[2],true);
    bugLook=NativeRig::species(bossLook.npc)==ENEMY_CASTLE_BOSS3?bossLook:battleLook(ENEMY_CASTLE_BOSS3,false);bugLook.bug=true;
    state.bossNpc=bossLook.npc;
    for(int h=0;h<(int)state.party.size()&&h<3;++h){
        auto& one=state.party[h];const OBJECT& actor=actors[h].body;
        one.weaponElement=CombatElement::equipment(actor.equip[EQUIP_WEAPON].type,actor.equip[EQUIP_WEAPON].detail);
        one.armorElement=CombatElement::equipment(actor.equip[EQUIP_ARMOR].type,actor.equip[EQUIP_ARMOR].detail);
        one.immuneMask=0;for(int k=0;k<5;++k)if(actor.immune[k])one.immuneMask|=1<<k;
        one.resistPct=(int)std::max(0LL,std::min(100LL,(long long)actor.ps[PS_DEBUFREGIST]));
    }
    state.nativePatternMask=0;for(int turn=0;turn<3;++turn){const int slot=nativeEnemyPattern(bossLook.npc,bossLook.cmf,turn).index;if(slot>=0)state.nativePatternMask|=1<<slot;}
    state.summonerNpc=NativeRig::species(bossLook.npc)==ENEMY_CASTLE_BOSS3?bossLook.npc:-1;
    for(int i=0;i<4;++i){minionLook[i]=battleLook(raidMinionType(region,i),false);state.minionNpc[i]=minionLook[i].npc;}state.minionNpc[4]=bugLook.npc;
    if(raidBossStands(bossLook.npc))state.holdBoss();
    armCannon();resetCannon();raidCamera=0;cameraFinger=-1;
    open=true;raidUiAge=0;entryAge=-1;reelAge=0;Funnel::Mark(Funnel::RaidStart);
    guideCardFinger=-1;guide.stop();guide.begin(CastleTutorial::HintRaid,GuidePages);
    if(resume){message=u8"중단한 전투를 이어 갑니다.";messageTime=2;}
    writeSave();
    PlayMusic(M_TITLE);
}
//keep 이면 저장을 남겨 두고 나간다(나중에 이어하기).
void close(bool keep=false){
    autoMode=false;autoThink=0;
    demonRealmClear();
    guide.stop();raidPaused=false;
    resetCannon();raidCamera=0;cameraFinger=-1;
    if(invasionLive()){
        invasionSnapshot();
        if(state.won){if(!invasionClaim()){message=u8"\uBCF4\uC0C1 \uC815\uC0B0\uC744 \uB2E4\uC2DC \uC2DC\uB3C4\uD574 \uC8FC\uC138\uC694.";messageTime=3;return;}}
        else if(!state.over())writeSave();else clearSave();
    }else if(keep)writeSave();else clearSave();
    open=false;clearEffects();raidCastleView=false;state=BossRaid::State();members.clear();shop=BossShop::Shop();
    campGatherAge=0;
    PlayMusic(M_BUTTON);
}
//앱이 뒤로 가는 순간에도 남긴다.
void suspend(){if(open)writeSave();}

//---- 적의 몸 ----
const Look& lookOf(const BossRaid::Enemy& e){return e.boss?bossLook:e.look==4?bugLook:minionLook[std::max(0,std::min(3,e.look))];}
int enemyLaneLift(const BossRaid::Enemy&){return 0;} // Logical attack queues share the side-view floor.
int enemyLaneShift(const BossRaid::Enemy& e){return 0;}
//몸통 한가운데의 화면 x. 걷는 보스는 화면 밖에서 성에 앞면이 닿는 곳까지 전진한다.
//자리를 지키는 보스는 서는 자리에서 화면 밖으로 나가지 않게 안으로 당긴다.
int enemyCenter(const Look& v,bool boss,float x){
    if(!boss||v.cmf<0)return screenX(x);
    const auto* b=cmfMotionImgSize[v.cmf]+crewPos[v.npc*5]*4;
    const float s=scale(),right=raidMotionProfile(v.npc).right*v.zoom;
    //히어로가 뛰어갈 틈: 보스의 앞면은 히어로 출발선에서 이만큼 떨어져 선다. 몸이 크면 뒤쪽이 화면 밖에 조금 걸친다.
    const float width=(cmfMotionImgSize[v.cmf]+raidMotionProfile(v.npc).idle*4)[2]*v.zoom;
    const float clear=std::min(heroX+130*s+width*.38f,DX+width*.5f-width*.7f);
    const float stand=std::max(clear,std::max(heroX+80*s,std::min((float)screenX(BossRaidRules::BossStandX),DX-right-2*s)));
    const float outside=DX-raidMotionProfile(v.npc).left*v.zoom+24*s;
    if(NativeRig::species(v.npc)==ENEMY_CASTLE_BOSS4){
        const float destination=state.bossStop<BossRaidRules::BossStandX?heroX-22*s+width*.38f:stand;
        const float visible=std::max(destination+24*s,DX-std::min(width*.25f,96*s));
        return (int)RaidBossEntrance::center(outside,visible,destination,BossRaidRules::BossStartX,state.bossStop,state.bossSpeed,x);
    }
    if(state.bossStop<BossRaidRules::BossStandX){
        const float contact=heroX-22*s+width*.38f;
        const float walked=(x-state.bossStop)/(BossRaidRules::BossStartX-state.bossStop);
        return (int)(contact+walked*(outside-contact));
    }
    const float approach=(x-BossRaidRules::BossStandX)/(BossRaidRules::BossStartX-BossRaidRules::BossStandX);
    return (int)(stand+approach*(outside-stand));
}
int enemyHeight(const Look& v){
    if(v.cmf<0)return (int)(50*scale());
    if(v.bug)return std::max(10,(int)(cmfMotionImgSize[v.cmf][PO_C50_BUG0*4+3]*v.zoom));
    return std::max(10,(int)(raidMotionProfile(v.npc).height*v.zoom));
}
bool targetPoint(int id,float& x,float& y){
    BossRaid::Enemy* e=state.find(id);if(!e)return false;
    const Look& v=lookOf(*e);
    const auto fx=enemyFx.find(id);const auto pose=raidActorPose(v,*e,fx==enemyFx.end()?0:fx->second.strike);
    x=(float)enemyCenter(v,e->boss,e->x)+enemyLaneShift(*e)+pose.shift;y=ground+8*scale()+enemyLaneLift(*e)+pose.lift+enemyHeight(v)*(e->boss?.42f:.5f);
    return true;
}
//성이 화면 위로 넘어가므로 맞는 자리는 보이는 부분 안에서 잡는다.
void castlePoint(float& x,float& y){x=std::max(24*scale(),hull.x+hull.w*.72f);y=ground+std::min(hull.h*.38f,(DY-ground-118*scale())*.6f);}

//---- 성의 대포: 일반 전투와 같은 충전 · 포격 연출 ----
TurretAttack::Sequence cannonSequence(){
    TurretAttack::Sequence q;q.begin(castle,std::max(0,std::min(5,CastleVisualPartLevel(castle,3))));
    if(castle==18){q.type=TurretAttack::Laser;q.count=1;q.flight=12;}
    q.release=std::max(1,(int)(state.cannonEvery*FPS+.5f));
    return q;
}
//충전·비행 시간과 맞는 범위를 규칙에 알려 준다. 직사(투석·포·연사)는 하나, 나머지는 화면의 적 모두.
void armCannon(){
    const auto q=cannonSequence();
    state.cannonFlight=(q.impact()-q.release)/(float)FPS;
    state.cannonArea=q.type!=TurretAttack::Stone&&q.type!=TurretAttack::Shell&&q.type!=TurretAttack::Rapid;
}
void resetCannon(){StopTurretSfx();turretFire.age=-1;action=CombatAction();cannonShot=cannonTarget=-1;}
void advanceCannon(){
    const BossRaid::Shot* shot=nullptr;
    for(const auto& one:state.shots)if(one.source==BossRaid::CannonSource)shot=&one;
    const int before=turretFire.age;
    const auto prepare=[&](){
        turretFire=cannonSequence();
        turretFire.age=std::max(0,std::min(turretFire.release-1,
            turretFire.release-(int)(state.cannonTimer*FPS+.5f)));
        if(before<0||before>=turretFire.release){
            BeginTurretSfx(turretFire);
        }
        AdvanceTurretSfx(turretFire);
    };
    if(!shot&&!state.over()&&(before<0||before<turretFire.release)){
        if(state.cannonEvery>0)prepare();
        return;
    }
    if(shot){
        if(shot->id!=cannonShot){
            cannonShot=shot->id;turretFire=cannonSequence();
            Layout l=layout();l.ground=ground;
            raidCastleView=true;const auto muzzle=cannonMuzzle(l,castle,false,turretFire.release);raidCastleView=false;
            action=CombatAction();action.emitterX=(int)muzzle.x;action.emitterY=(int)muzzle.y;action.emitterReady=true;
            if(turretFire.type==TurretAttack::Laser){for(int i=0;i<3;++i)action.contacts.push_back(turretFire.release+turretFire.flight+i*TurretEnergy::look(turretFire.castle).gap);}
            else for(int i=0;i<turretFire.count;++i)action.contacts.push_back(turretFire.launch(i)+turretFire.flight);
            cannonX=(float)DX*.86f;cannonY=ground+60*scale();
        }
        cannonTarget=shot->target;
        turretFire.age=turretFire.release+std::max(0,(int)(shot->age*FPS+.5f));
    }else if(turretFire.age>=0)++turretFire.age;
    if(turretFire.age<0)return;
    if(state.over())StopTurretSfx();else AdvanceTurretSfx(turretFire);
    float x=0,y=0;if(targetPoint(cannonTarget,x,y)){
        if(const auto* enemy=state.find(cannonTarget)){
            const auto& look=lookOf(*enemy);
            if(look.cmf>=0){const auto* bounds=cmfMotionImgSize[look.cmf]+raidMotionProfile(look.npc).idle*4;
                x-=bounds[2]*look.zoom*.35f;
            }
        }
        cannonX=x;cannonY=y;
    }
    if(!turretFire.running()){StopTurretSfx();turretFire.age=-1;}
    // The same preparation pose spans the actual cooldown. Once the old
    // impact has finished there is no idle gap and no second charge on fire.
    if(!shot&&turretFire.age<0&&!state.over()&&state.cannonEvery>0){
        prepare();
    }
}
void drawCannonFire(const Layout& l){
    if(turretFire.age<0)return;
    const int lift=(int)raidCamera;
    raidCastleView=true;
    const auto muzzle=cannonMuzzle(l,castle,false,turretFire.age);
    action.emitterX=(int)muzzle.x;action.emitterY=(int)muzzle.y;action.emitterReady=true;
    drawTurretAttack(l,(int)cannonX,(int)cannonY-lift);
    if(demoEnabled()&&castle==18){
        static unsigned captured=0;
        const int thresholds[3]={120,turretFire.release,turretFire.release+6};
        const char* names[3]={"boss-laser-charge","boss-laser-release","boss-laser-recoil"};
        for(int i=0;i<3;++i)if(!(captured&(1u<<i))&&turretFire.age>=thresholds[i]){
            captured|=1u<<i;reviewCapture(names[i]);
            char line[240];const auto box=castleCannonBox(l);
            std::snprintf(line,sizeof(line),"BOSS LASER age=%d charge=%d hullX=%d gunX=%d muzzle=%.1f,%.1f recoil=%.1f camera=%d",turretFire.age,turretFire.release,hull.x,box.x,muzzle.x,muzzle.y,raidLaserRecoil(castle,turretFire.age,l.scale),lift);reviewTrace(line);
        }
    }
    raidCastleView=false;
}
//---- 화면 높이 ----
//큰 성은 손가락으로 밀어 위층을 본다. 저절로 움직이지 않고, 밀어 둔 높이에 머문다.
float cameraRange(){
    float top=(float)hull.y;for(const auto& m:members)top=std::max(top,m.foot+m.height);
    return std::max(0.f,top+10*scale()-(DY-118*scale()));
}

//---- 진행 ----
void damageNumber(long long value,float x,float y,int color){
    if(value<=0)return;
    if(combatNumbers.size()>=14)combatNumbers.erase(combatNumbers.begin());
    combatNumbers.push_back({"-"+std::to_string(value),x,y,color});
}
void handle(const BossRaid::Event& ev){
    const float s=scale();
    if(storeOverview()&&(ev.type==BossRaid::CannonFire||ev.type==BossRaid::Fire||
       (ev.type==BossRaid::Hit&&ev.source==BossRaid::CannonSource))){
        const auto* boss=state.boss();char row[240];
        std::snprintf(row,sizeof(row),"STORE_RAID_EVENT frame=%d time=%.3f type=%d source=%d target=%d damage=%lld bossHp=%lld bossMax=%lld",StoreVideoCapture::frame,state.time,ev.type,ev.source,ev.target,ev.amount,boss?boss->hp:0LL,boss?boss->maxHp:0LL);reviewTrace(row);
    }
    switch(ev.type){
    case BossRaid::Fire:
        if(ev.source<=BossRaid::HeroSourceBase){
            const int h=BossRaid::heroOf(ev.source);
            if(h<BossShop::Heroes&&soundClock<=0)for(int id:actors[h].sounds)if(id>0){PlayMusic(id);break;}
        }
        else if(ev.source>=0&&ev.source<(int)members.size())members[ev.source].swing=MemberSwingTime;
        break;
    case BossRaid::Hit:{
        EnemyFx& fx=enemyFx[ev.target];fx.hurt=.16f;fx.pending+=ev.amount;
        float x=0,y=0;
        if(targetPoint(ev.target,x,y)){
            const BossRaid::Enemy* e=state.find(ev.target);
            if(e&&e->boss){x+=(((int)(state.time*97)%7)-3)*16*s;y+=(((int)(state.time*53)%5)-2)*18*s;}
            if(ev.source==BossRaid::CannonSource)cuteHitBurst(x,y,TurretEnergy::look(castle).color,1.3f,ImpactKind::Blast);
            else cuteHitBurst(x,y,ev.source<0?0xFFE08A:0xC9E8FF,ev.source<0?.65f:.55f,ImpactKind::Blunt);
        }
        else{
            //이 타격으로 쓰러져 이미 사라진 적: 마지막으로 서 있던 자리.
            const auto seen=enemySeen.find(ev.target);
            if(seen!=enemySeen.end()){x=(float)screenX(seen->second.x);y=ground+30*s;}
        }
        const auto seen=enemySeen.find(ev.target);
        const auto* target=state.find(ev.target);
        const bool bossTarget=(target&&target->boss)||(!target&&seen!=enemySeen.end()&&seen->second.boss);
        if(invasionLive()&&bossTarget&&ev.amount>0){
            const long long gain=BossInvasion::coins(ev.amount);BossInvasion::earn(robin.bossInvasion,ev.amount);
            if(x>0)dropCoins(std::min(x,DX-20*s),y,(double)gain,(int)std::min(96LL,gain));
        }else if(!invasionLive()&&x>0)dropCoins(std::min(x,DX-20*s),y,shop.value(ev),2);
        if(soundClock<=0){PlayMusic(M_SWORDHIT);soundClock=9;}
        break;}
    case BossRaid::Restored:{damageNumber(ev.amount,DX*.25f,ground+60*s,0x8EF4B6);break;}
    case BossRaid::Death:{
        const auto seen=enemySeen.find(ev.target);
        const auto fx=enemyFx.find(ev.target);
        const bool boss=ev.amount!=0;
        const float x=seen!=enemySeen.end()?seen->second.x:boss?BossRaidRules::BossStandX:.5f;
        const Look look=boss?bossLook:seen!=enemySeen.end()&&seen->second.look==4?bugLook:minionLook[seen!=enemySeen.end()?std::max(0,std::min(3,seen->second.look)):0];
        BossRaid::Enemy dead;dead.id=ev.target;dead.boss=boss;dead.lane=seen!=enemySeen.end()?seen->second.lane:0;
        corpses.push_back({look,x,0,boss,enemyLaneLift(dead),enemyLaneShift(dead)});
        if(invasionLive()&&boss){robin.bossInvasion.value[BossInvasion::Hp]=0;if(!state.won){state.won=true;handle({BossRaid::Won,0,ev.target,0});}}
        if(!invasionLive())dropCoins(std::min((float)enemyCenter(look,boss,x),DX-20*s),ground+enemyHeight(look)*.5f,shop.value(ev),2);
        if(fx!=enemyFx.end()){damageNumber(fx->second.pending,(float)enemyCenter(look,boss,x),ground+enemyHeight(look)*.7f,boss?0xFFD36B:0xFFF0D0);enemyFx.erase(fx);}
        if(boss&&state.minionTotal>0&&!state.won){message=u8"보스 격파! 남은 적을 마저 잡으세요.";messageTime=2.5f;}
        break;}
    case BossRaid::Windup:windupShown=BossRaidRules::BossWindup;PlayMusic(state.waveRegion==13?M_HEART:M_SWORDSTRONG);break;
    case BossRaid::HeartFire:PlayMusic(M_LASER);windupShown=0;break;
    case BossRaid::CastleHit:{
        float x=0,y=0;castlePoint(x,y);
        BossRaid::Enemy* e=state.find(ev.source);
        if(e&&e->boss){
            const bool heart=state.waveRegion==13;
            if(ev.group){const auto previous=damageNumberGroup;damageNumberGroup=(1ull<<63)|(unsigned)ev.group;accumulateCombatDamage(ev.amount,2,x,y+30*s,heart?0xEDACFF:0xFF8A7A);damageNumberGroup=previous;enemyFx[ev.source].strike=.35f;}
            else damageNumber(ev.amount,x,y+30*s,heart?0xEDACFF:0xFF8A7A);
            cuteHitBurst(x,y,heart?0xC88AFF:0xFFB18D,heart?2.3f:1.7f,heart?ImpactKind::Energy:ImpactKind::Blast);
            if(heart&&!ev.group)cuteHitStop=std::max(cuteHitStop,4);
            cuteCamera(.04f,x,y);if(!ev.group||soundClock<=0){PlayMusic(M_BANG);soundClock=3;}windupShown=0;
        }else{
            enemyFx[ev.source].strike=.35f;cuteHitBurst(x,ground+30*s,0xFFC9A0,.6f);
            damageNumber(ev.amount,x,ground+60*s,0xFFB3A6);
        }
        break;}
    case BossRaid::HeroHit:{
        const float x=ev.target<(int)state.party.size()?(float)screenX(state.party[ev.target].x):(float)heroX;
        enemyFx[ev.source].strike=.35f;cuteHitBurst(x,ground+36*s,0xFF9B8A,.7f);
        damageNumber(ev.amount,x,ground+66*s,0xFF9E91);
        break;}
    case BossRaid::HeroDown:
        message=std::string(HeroDisplayName(std::max(0,std::min(BossShop::Heroes-1,ev.target))))+u8" 쓰러짐! 그 히어로의 갑옷을 사면 일어섭니다.";
        messageTime=2.5f;PlayMusic(M_KUNG);break;
    case BossRaid::Won:{Funnel::Mark(Funnel::RaidWin);
        const int before=GetItemCount(ITEM_ESSENCE,18,0);ProgressionBossWin();const bool proof=GetItemCount(ITEM_ESSENCE,18,0)>before;
        if(proof){ITEM reward={};reward.type=ITEM_ESSENCE;reward.detail=18;reward.lv=1;reward.count=1;SharedRewardShow(&reward,1);}
        message=proof?u8"용맹의 증표 +1 · 일일 최대 3개":"";messageTime=proof?3.5f:0;
        cuteCamera(.045f,DX*.75f,ground+150*s);PlayMusic(M_POWERUP);break;}
    case BossRaid::Lost:PlayMusic(M_KUNG);break;
    }
}
void advance(float dt){
    if(confirming){StopTurretSfx();return;}
    raidPaused=guide.running();
    if(raidPaused){   //첫 안내: 전투는 멈추고 룰렛과 카드만 움직인다.
        StopTurretSfx();
        accumulator+=dt;
        while(accumulator>=1.f/60){accumulator-=1.f/60;advanceReels(1.f/60);messageTime=std::max(0.f,messageTime-1.f/60);cuteAdvance();}
        return;
    }
    accumulator+=dt;
    const float step=1.f/60;
    while(accumulator>=step){
        accumulator-=step;
        // The store capture bypasses the lobby's normal presentation clock.
        if(review&&std::getenv("CS_STORE_VIDEO_REVIEW"))++ticks;
        if(cuteHitStop>0){--cuteHitStop;cuteAdvance(false);continue;}
        for(auto& e:state.enemies){enemySeen[e.id]={e.x,e.look,e.lane,e.boss};
            e.stride=raidActorPose(lookOf(e),e,0).stride;
        }
        const float before=state.time;
        aimBossFront();
        state.cannonPercent=castle==robin.castle?CastleRepair::effect(robin.castleRepair,CastleRepair::Turret,100):100;
        state.step(step);
        shop.earn(state,step);
        for(const auto& ev:state.events)handle(ev);
        advanceCannon();
        advanceReels(step);
        if(state.enrageAt>0&&before<state.enrageAt&&state.time>=state.enrageAt){message=u8"보스가 광폭해졌습니다!";messageTime=2.5f;PlayMusic(M_KUNG);}
        //중간 저장. 끝난 판은 남기지 않는다.
        if(state.over()){if(resultAge==0){invasionSnapshot();invasionSave();clearSave();}}
        else if((saveClock+=step)>=BossRaidShopRules::AutoSaveSeconds)writeSave();
        flashHeroShots(step);
        windupShown=std::max(0.f,windupShown-step);
        messageTime=std::max(0.f,messageTime-step);
        for(auto& m:members)m.swing=std::max(0.f,m.swing-step);
        for(auto& q:enemyFx){q.second.hurt=std::max(0.f,q.second.hurt-step);q.second.strike=std::max(0.f,q.second.strike-step);}
        if(soundClock>0)--soundClock;
        //피해 숫자는 모아서 띄운다(졸병은 쓰러질 때, 보스는 잠깐마다 자리를 옮겨 가며). 한 발마다 띄우면 읽을 수 없다.
        if(++numberClock>=42){
            numberClock=0;++numberSide;
            const BossRaid::Enemy* boss=state.boss();
            if(boss){
                const auto found=enemyFx.find(boss->id);float x=0,y=0;
                if(found!=enemyFx.end()&&found->second.pending>0&&targetPoint(boss->id,x,y)){
                    damageNumber(found->second.pending,x+(numberSide%3-1)*70*scale(),y+(70+(numberSide%2)*34)*scale(),0xFFD36B);
                    found->second.pending=0;
                }
            }
        }
        for(auto& number:combatNumbers)++number.age;
        combatNumbers.erase(std::remove_if(combatNumbers.begin(),combatNumbers.end(),[](const CombatNumber& n){return n.age>=MergeCombat::DamageNumberFrames;}),combatNumbers.end());
        for(auto& c:corpses)++c.age;
        corpses.erase(std::remove_if(corpses.begin(),corpses.end(),[](const Corpse& c){return c.age>=(c.boss?70:24);}),corpses.end());
        cuteAdvance();
        if(state.over())resultAge+=step;
    }
}

//---- 그리기 ----
bool resultShown(){return state.over()&&resultAge>=1.2f;}
void drawEnemy(const Look& v,int motion,int center,float alpha,int lift,int floorLift=0,int headMotion=-1,float seconds=-1,float phase=-1,int pattern=0,float health=1.f){
    if(v.cmf<0)return;
    if(v.bug){const int m=PO_C50_BUG0+((int)((seconds>=0?seconds:state.time)*8)%2);const auto* b=cmfMotionImgSize[v.cmf]+m*4;
        SetAlpha(std::max(0,std::min(32,(int)(32*alpha))));drawDeckShadow(v.cmf,center,floorY(),v.zoom);
        DrawCmfDetail(v.cmf,m,center-(int)((b[0]+b[2]*.5f)*v.zoom),floorY()+lift,LEFT,v.zoom,false,false);SetAlpha(32);return;}
    if(motion<0||motion>=cmf_m_cnt[v.cmf])motion=crewPos[v.npc*5];
    const auto& profile=raidMotionProfile(v.npc);
    const auto* b=cmfMotionImgSize[v.cmf]+profile.idle*4;
    //앵커 x 는 몸통이 아니라 그림의 끝이라 모션 상자로 잰다(왼쪽을 볼 때).
    const auto* current=cmfMotionImgSize[v.cmf]+motion*4;
    // MoveObj's map-floor collision has no tile map in raids. Keep its landing
    // plane explicitly, including crouching / downward attack frames.
    const auto anchor=profile.cinematic?raidHumanoidAnchor(v.cmf,motion,b):std::pair<float,float>{b[0]+b[2]*.5f,(float)(current[1]+current[3])};
    const int floorCorrection=(int)(std::max(0.f,anchor.second)*v.zoom);
    float left,right,top,bottom;NativeRig::bounds(v.npc,v.cmf,left,right,top,bottom);
    const int x=center-(int)(anchor.first*v.zoom),y=floorY()+lift+(NativeRig::special(v.npc)?(int)(-bottom*v.zoom):floorCorrection);
    SetAlpha(std::max(0,std::min(32,(int)(32*alpha))));
    drawDeckShadow(v.cmf,center,floorY(),v.zoom);
    NativeRig::draw(v.npc,v.cmf,motion,x,y,LEFT,v.zoom,seconds>=0?seconds:state.time,phase,pattern,health);
    SetAlpha(32);
}
void drawEnemies(){
    const float s=scale();
    for(const auto& c:corpses){
        const float t=c.age/(c.boss?70.f:24.f);
        drawEnemy(c.look,crewPos[c.look.npc*5],enemyCenter(c.look,c.boss,c.x)+c.shift,1.f-t,c.boss?-(int)(t*60*s):0,c.floor);
    }
    //보스가 맨 뒤, 졸병은 먼 것부터 그려 앞이 덮는다.
    std::vector<const BossRaid::Enemy*> order;for(const auto& e:state.enemies)order.push_back(&e);
    std::sort(order.begin(),order.end(),[](const BossRaid::Enemy* a,const BossRaid::Enemy* b){
        return a->boss!=b->boss?a->boss:enemyLaneLift(*a)!=enemyLaneLift(*b)?enemyLaneLift(*a)>enemyLaneLift(*b):a->x>b->x;});
    for(const BossRaid::Enemy* e:order){
        const Look& v=lookOf(*e);if(v.cmf<0)continue;
        const auto fx=enemyFx.find(e->id);
        const float hurt=fx!=enemyFx.end()?fx->second.hurt:0,strike=fx!=enemyFx.end()?fx->second.strike:0;
        const auto pose=raidActorPose(v,*e,strike);
        const int center=enemyCenter(v,e->boss,e->x)+enemyLaneShift(*e)+(int)pose.shift+(hurt>0&&!e->boss?(int)(std::sin(hurt*80)*3*s):0);
        if(hurt>0)SetColor(0xFFB0A0);
        else if(e->boss&&e->windup>0&&(ticks/5)%2)SetColor(0xFF8070);
        const float phase=e->windup>0?1-e->windup/(e->boss?BossRaidRules::BossWindup:BossRaidRules::MinionWindup):-1;
        if(e->look==4&&!e->boss){
            const int motion=PO_C50_BUG0+((int)(e->age*8)%2);
            drawDeckShadow(v.cmf,center,floorY(),v.zoom);
            const auto* b=cmfMotionImgSize[v.cmf]+motion*4;
            DrawCmfDetail(v.cmf,motion,center-(int)((b[0]+b[2]*.5f)*v.zoom),floorY(),LEFT,v.zoom,false,false);
        }else drawEnemy(v,pose.motion,center,1.f,(int)pose.lift,enemyLaneLift(*e),pose.headMotion,e->age,phase,std::max(0,pose.pattern),(float)(e->hp/(double)e->maxHp));
        SetColor(0);
        if(!e->boss&&e->hp<e->maxHp){
            const int motion=v.bug||e->look==4?PO_C50_BUG0+((int)(e->age*8)%2):pose.motion;
            const auto* b=cmfMotionImgSize[v.cmf]+motion*4;
            float origin=floorY();
            if(v.bug||e->look==4){} // Bug sprites stand directly on the shadow floor, not the parent boss's body anchor.
            else if(NativeRig::special(v.npc)){float left,right,top,bottom;NativeRig::bounds(v.npc,v.cmf,left,right,top,bottom);origin-=bottom*v.zoom;}
            else origin+=std::max(0,(int)(b[1]+b[3]))*v.zoom;
            drawEnemyHpBar(center,enemyDrawnTop(v.npc,v.cmf,motion,origin+pose.lift,v.zoom,e->age,phase,pose.pattern,(float)(e->hp/(double)e->maxHp),v.bug||e->look==4),e->hp,e->maxHp,0xED6D81,v.npc);
        }
        DrawBattleStatusHud(state.statuses(e->id),center,ground+enemyLaneLift(*e)+enemyHeight(v)+(int)pose.lift,s,(int)(state.time*60));
    }
}
void drawCastle(const Layout& l){
    const float s=scale(),z=castleZoom;
    castleWheelTravel=0;
    drawPortraitFarWheels(castle,hull,z,0,false);
    portraitImage(PORTRAIT_INTERIOR_FIRST_IMG+castle,hull);
    //뒷줄(위)부터.
    std::vector<int> order;for(int i=0;i<(int)members.size();++i)order.push_back(i);
    std::stable_sort(order.begin(),order.end(),[](int a,int b){return members[a].foot>members[b].foot;});
    for(int i:order){
        const Member& m=members[i];
        if(cmfLoaded[m.cmf]!=m.cmf)CmfRead(m.cmf,m.cmf);
        //움직임을 멈추고 적을 향해 선다. 쏘는 동안만 공격 자세를 낸다.
        int motion=GetNpcNeutralMotion(m.npc,ticks);
        if(m.swing>0&&!m.attack.empty())motion=m.attack[std::min((int)m.attack.size()-1,(int)((1.f-m.swing/MemberSwingTime)*m.attack.size()))];
        const int x=(int)m.x+(m.swing>0?(int)(std::sin((1.f-m.swing/MemberSwingTime)*3.14159265f)*4*s):0);
        DrawCmfDetailShadow(m.cmf,motion,x,(int)m.foot,RIGHT,m.zoom);
    }
    //발밑의 쿨타임 막대. 사람을 모두 그린 뒤에 얹는다.
    for(int i=0;i<(int)members.size()&&i<(int)state.fighters.size();++i){
        const Member& m=members[i];const auto& f=state.fighters[i];
        const float ready=1.f-std::max(0.f,std::min(1.f,f.timer/f.interval));
        const int w=(int)(22*s),h=std::max(2,(int)(3*s)),x=(int)m.x-w/2,y=(int)m.foot-(int)(1*s);
        mergeRect(x-1,y+1,w+2,h+2,0x0B0F14);
        mergeRect(x,y,std::max(1,(int)(w*ready)),h,m.swing>0?0xFFFFFF:0xFFD447);
    }
    const int img=PORTRAIT_WHEEL_FIRST_IMG+castle;if(!sprite[img])LoadImg(img);
    if(sprite[img]){const auto size=sprite[img]->getTexture()->getContentSizeInPixels();
        for(int i=0;i<PortraitCastleArt::WheelCount(castle);++i){const float at=PortraitCastleArt::WheelAt(castle,i);
            drawPortraitWheel(castle,hull.x+(int)(hull.w*at),hull.y-hull.h,z,0);}}
    drawCastleCannon(l,castle,false);
}
//히어로 셋. 달릴 때는 뛰는 동작, 칠 때는 기본 공격 동작, 그 밖에는 선 자세다.
void drawHeroes(){
    const float s=scale();const int y=floorY();
    //뒤에 선 사람부터.
    int order[BossShop::Heroes]={1,2,0};
    for(int h:order){
        if(!(shop.heroMask&(1<<h)))continue;
        if(h>=(int)state.party.size())continue;
        const BossRaid::Hero& one=state.party[h];HeroActor& a=actors[h];
        const int x=screenX(one.x);
        if(one.hp<=0){
            const int n=(int)(8*s);
            mergeRect(x-n/2,y+(int)(42*s),n,(int)(40*s),0xB8C2CC);mergeRect(x-(int)(15*s),y+(int)(32*s),(int)(30*s),n,0xB8C2CC);
            continue;
        }
        const bool attacking=one.busy>0&&!a.motion.empty();
        OBJECT& body=attacking?a.caster:a.body;
        if(body.cmf>=0&&body.cmf<MAXCMF&&cmfLoaded[body.cmf]!=body.cmf)CmfRead(body.cmf,body.cmf);
        int motion=heroNeutralMotion(a.body);
        if(attacking)motion=a.motion[std::max(0,std::min((int)a.motion.size()-1,heroFrame(h)/MOTIONDIV))];
        else if(one.running){
            int run_=GetHeroLoopMotion(a.body.cmf,HEROLOOP_RUN,ticks/2+h*3);
            if(run_<0)run_=GetHeroLoopMotion(a.body.cmf,HEROLOOP_WALK,ticks/2+h*3);
            if(run_>=0)motion=run_;
        }
        DrawPlayer(&body,motion,x,y,one.facing<0?LEFT:RIGHT,actorZoom(),0,false,true);
        BattleStatusView::List ailments;for(int k=0;k<5;++k)if(one.debuff[k]>0)BattleStatusView::add(ailments,BattleStatusView::legacyKind(k),(int)std::ceil(one.debuff[k]),BattleStatusView::Seconds);
        DrawBattleStatusHud(ailments,x,y+BattleStatusHeadOffset(body,motion,actorZoom()),s,ticks);
    }
    for(int h=0;h<(int)state.party.size()&&h<BossShop::Heroes;++h)drawHeroShots(h);
}
void drawShots(){
    const float s=scale()*storeOverviewScale();
    if(!sprite[CREWBULLET_IMG])LoadImg(CREWBULLET_IMG);
    for(const auto& shot:state.shots){
        if(shot.source==BossRaid::PeriodicSource||shot.age<0)continue;
        if(shot.source==BossRaid::HeartSource||(shot.source==BossRaid::EnemyBurstSource&&state.waveRegion==13)){
            float tx=0,ty=0;castlePoint(tx,ty);
            const float t=std::max(0.f,std::min(1.f,shot.age/shot.flight));
            const int img=MONSTER_IMG+CMF_NPC_HEART;if(!sprite[img])LoadImg(img);
            for(int tail=3;tail>=0;--tail){
                const float u=std::max(0.f,t-tail*.045f),z=(tail?.48f:.95f)*s;
                const float x=demonHeartX+(tx-demonHeartX)*u,y=demonHeartY+(ty-demonHeartY)*u;
                SetAlpha(tail?10-tail*2:32);
                DrawImage(40,48,96+((int)(shot.age*14)%4)*40,64,(int)(x-20*z),(int)(y+24*z),true,0,0,0,0,z,sprite[img],img);
            }
            SetAlpha(32);continue;
        }
        float tx=0,ty=0;
        if(!targetPoint(shot.target,tx,ty)){BossRaid::Enemy* b=state.boss();if(!b||!targetPoint(b->id,tx,ty))continue;}
        const float t=std::max(0.f,std::min(1.f,shot.age/shot.flight));
        if(shot.source<0){
            continue;   //히어로의 총알·부메랑은 본래 동작이 그린다. 검은 날아가는 것이 없다.
        }else if(shot.source<(int)members.size()){
            const Member& m=members[shot.source];
            const float fx=m.x+8*s,fy=m.foot+m.height*.6f;
            const float x=fx+(tx-fx)*t,y=fy+(ty-fy)*t+std::sin(t*3.14159265f)*(40+(shot.source%4)*16)*s;
            DrawCrewBulletAni(m.icon,(int)x,(int)y,.9f*s,GetCrewBulletAni(m.icon),(int)(shot.age*60),RIGHT);
        }
    }
}
Box exitBox(){return layout().exit;}
//히어로 한 사람의 칸: 이름, 남은 체력, 막대. 쓰러지면 붉게 식는다.
void drawHeroBar(const Box& b,int i){
    const float s=scale();const BossRaid::Hero& one=state.party[i];const bool down=one.hp<=0;
    const double ratio=std::max(0.0,std::min(1.0,one.hp/(double)std::max(1LL,one.hpMax)));
    bevel(b,down?0x8A3A44:0x486878,(int)(5*s));bevel(inset(b,std::max(1,(int)(2*s))),0x101A22,(int)(4*s));
    const int cx=b.x+b.w/2,room=b.w-(int)(8*s);
    SetFontColor(down?0xB9838A:0xFFE9B3);FittedTextStrSolid(HeroDisplayName(i),cx,b.y-(int)(3*s),room,(int)(18*s),.7f*s,CENTER,true);
    char text[32];if(down)std::snprintf(text,sizeof(text),u8"쓰러짐");else std::snprintf(text,sizeof(text),"%lld",one.hp);
    SetFontColor(down?0xFF8A8A:0xFFFFFF);FittedTextStrSolid(text,cx,b.y-(int)(21*s),room,(int)(17*s),.66f*s,CENTER,true);
    const int x=b.x+(int)(6*s),w=b.w-(int)(12*s),y=b.y-b.h+(int)(10*s),tall=std::max(3,(int)(5*s));
    mergeRect(x,y,w,tall,0x2A3640);
    if(ratio>0)mergeRect(x,y,std::max(1,(int)(w*ratio)),tall,ratio<.3?0xFF5A52:0x45D977);
}
void drawBars(){
    const float s=scale();
    const BossRaid::Enemy* boss=state.boss();
    const long long bossMax=boss?boss->maxHp:1,bossHp=boss?boss->hp:0;
    static long long keptMax=1;if(boss)keptMax=bossMax;
    char title[160];
    const int seconds=(int)state.time;
    //증원 차수는 제목 줄에 함께 둔다. 전장 위쪽은 성과 피해 숫자의 자리다.
    const bool angry=state.rage()>1.f;
    char wave[48]="";if(state.waveRegion>=0)std::snprintf(wave,sizeof(wave),angry?u8" · 광폭!":u8" · %d차 증원",state.waveCycle+1);
    if(state.minionTotal>0)std::snprintf(title,sizeof(title),u8"%s · 처치 %d/%d  %02d:%02d%s",textId[TEXT_MONSTERNAME_START+bossLook.npc],state.slain(),state.waveSize(),seconds/60,seconds%60,angry?u8" · 광폭!":"");
    else std::snprintf(title,sizeof(title),u8"%s   %02d:%02d%s",textId[TEXT_MONSTERNAME_START+bossLook.npc],seconds/60,seconds%60,wave);
    //큰 성은 제목과 보스 막대 뒤까지 올라온다. 글자가 읽히도록 어둡게 깐다.
    {const int saved=m_lgrpAlpha;SetAlpha(22);mergeRect(0,DY,DX,AdaptiveUi::portraitTopInset(DX,DY)+(int)(116*s),0x0A0F16);SetAlpha(saved);}
    boxLabel(title,(DX-(int)(60*s))/2,DY-AdaptiveUi::portraitTopInset(DX,DY)-(int)(14*s),DX-(int)(110*s),angry?0xFF8A72:0xFFE9B3);
    if(state.waveRegion>=0){const auto& b=BattleStrategy::boss(state.strategyKind());char cue[160];
        std::snprintf(cue,sizeof(cue),u8"%s · %s",b.name,(ticks/180)%2?BattleStrategy::raidHint(state.strategyKind()):u8"공병: 대포 강화 · 치유: 생존 · 연타: 광역");
        label(cue,DX/2,DY-AdaptiveUi::portraitTopInset(DX,DY)-(int)(112*s),.55f,0xFFF3D9);
    }
    portraitStat({(int)(30*s),DY-AdaptiveUi::portraitTopInset(DX,DY)-(int)(62*s),DX-(int)(54*s),(int)(48*s)},2,bossHp,boss?bossMax:keptMax,true);
    const Box out=exitBox();
    DrawUiButton(out.x,out.y,out.w,out.h,"II",0);
    if(!state.over()){
        const Box b=autoBox();UiAction::Button button;button.surface=UiAction::Secondary;button.content=UiAction::Text;
        button.text=autoMode?u8"오토 ON":u8"오토 OFF";button.fill=autoMode?0xE8D69B:0x33414C;
        DrawUiActionButton(b.x,b.y,b.w,b.h,button);
    }
    const int top=ground-(int)(42*s),h=(int)(48*s),w=DX/2-(int)(36*s);
    portraitStat({(int)(24*s),top,w,h},3,state.castle,state.castleMax,false);
    //히어로 셋의 체력은 오른쪽 절반을 셋으로 나눈다.
    int count=0;for(int i=0;i<BossShop::Heroes;++i)if(shop.heroMask&(1<<i))++count;
    const int each=(DX/2-(int)(20*s))/std::max(1,count);
    int column=0;for(int i=0;i<(int)state.party.size()&&i<BossShop::Heroes;++i)if(shop.heroMask&(1<<i))
        drawHeroBar({DX/2+(int)(4*s)+column++*(each+(int)(3*s)),top,each,h},i);
    pendingStatDeltas.clear();   //맞은 몫은 피해 숫자가 알린다
}
//팝업 단추 자리는 공용 식에서 받는다.
Box dialogButton(int index,int count){int x,top,w,h;UiDialogButtonRect(index,count,&x,&top,&w,&h);return {x,top,w,h};}
void drawDialogs(){
    if(confirming){
        static const char* labels[3]={u8"포기하기",u8"나중에",u8"계속하기"};
        static const int fills[3]={0x8C3F32,0x2B5E7A,0x196345};
        ResetRectPoint();
        DrawUiDialog(u8"보복 토벌",u8"잠시 멈췄습니다.\n나중에 하면 지금 상태에서 이어집니다.",nullptr,3,labels,nullptr,fills,nullptr);
    }else if(resultShown()){
        static const char* labels[1]={u8"요새로"};
        static const int fills[1]={0x196345};
        char body[200];const int seconds=(int)state.time;
        if(state.won)std::snprintf(body,sizeof(body),state.minionTotal>0?u8"보복대와 대장을 격파했습니다.\n%d분 %02d초 · 남은 성 %d%%\n구매 %d번 · 동료 %d명":u8"마왕군 대장을 격파했습니다.\n%d분 %02d초 · 남은 성 %d%%\n구매 %d번 · 동료 %d명",
            seconds/60,seconds%60,(int)(state.castle*100/std::max(1LL,state.castleMax)),shop.purchases,(int)shop.team.size());
        else std::snprintf(body,sizeof(body),u8"성이 함락되었습니다.\n%d분 %02d초 버텼습니다.\n구매 %d번 · 동료 %d명",
            seconds/60,seconds%60,shop.purchases,(int)shop.team.size());
        std::string note=u8"시험 운영 · 보상은 아직 없습니다.";
        if(invasionLive())note=state.won?u8"\uC784\uC2DC \uACE8\uB4DC \uC815\uC0B0 + \uC0C1\uC810 \uB450 \uBC88\uC9F8 \uC0C1\uC790":u8"\uBCF4\uC2A4 HP\uC640 \uC784\uC2DC \uACE8\uB4DC\uB294 \uC720\uC9C0\uB429\uB2C8\uB2E4. 3\uC77C \uC548\uC5D0 \uC7AC\uB3C4\uC804\uD558\uC138\uC694.";
        if(!invasionLive()&&!shop.trials.empty()){
            note=u8"체험한 미획득: ";note+=itemName(shop.trials.back());
            if(shop.trials.size()>1){char more[24];std::snprintf(more,sizeof(more),u8" 외 %d",(int)shop.trials.size()-1);note+=more;}
        }
        ResetRectPoint();
        DrawUiDialog(state.won?u8"보복군 격파!":u8"패배",body,note.c_str(),1,labels,nullptr,fills,nullptr);
    }
}
//중단한 전투가 있으면 로비에서 묻는다.
void drawLobbyPrompt(){
    if(!lobbyAllowed())return;
    if(entryAsk){invasionEntryDraw();return;}
    if(!resumeAsk)return;
    static const char* labels[2]={u8"포기하기",u8"이어하기"};
    static const int fills[2]={0x8C3F32,0x196345};
    BossRaid::State saved;BossShop::Shop savedShop;BossShop::Meta meta;
    if(!readSave(saved,savedShop,meta)){resumeAsk=false;clearSave();return;}
    char body[160];const int seconds=(int)saved.time;
    std::snprintf(body,sizeof(body),u8"중단한 전투가 있습니다.\n%d분 %02d초 · 동료 %d명\n이어서 싸울까요?",seconds/60,seconds%60,(int)savedShop.team.size());
    ResetRectPoint();
    DrawUiDialog(u8"보복 토벌",body,nullptr,2,labels,nullptr,fills,nullptr);
}
void draw(){
    const float s=scale();
    geometry();
    ResetRectPoint();SetAlpha(32);SetColor(0);grayScale=0;uiSceneMotionX=uiSceneMotionY=0;
    UnSectionClip(false);
    portraitCameraY=0;
    if(!confirming){
        demonRealm.step(state.boss()&&demonRealmNpc(bossLook.npc),200000+castle*512+bossLook.npc);
        RaidAtmosphere::step(state.boss()&&!demonRealmNpc(bossLook.npc),state.waveRegion,bossLook.npc);
    }
    const BossRaid::Enemy* chargingBoss=state.boss();
    demonHeartCharge=chargingBoss&&demonRealmNpc(bossLook.npc)?std::max(0.f,std::min(1.f,1-chargingBoss->windup/BossRaidRules::BossWindup)):0;
    if(!chargingBoss||chargingBoss->windup<=0)demonHeartCharge=0;
    demonHeartKick=0;for(const auto& shot:state.shots)if(shot.source==BossRaid::HeartSource)demonHeartKick=std::max(demonHeartKick,std::max(0.f,1-shot.age/.18f));
    {AdaptiveUi::WorldScope adaptiveWorld((float)ground,(float)DY);
    portraitNight(ground,castleZoom,0);
    //위층을 보는 동안에는 전장 전체를 내려 그린다. 아래 화면은 그대로다.
    const int lift=(int)raidCamera;
    if(lift>0){
        SetSectionClip(0,DY,DX,DY-(ground-(int)(16*s)),false);
        ground-=lift;hull.y-=lift;raidCastleHull=hull;for(auto& m:members)m.foot-=lift;
        portraitNight(ground,castleZoom,0);
    }
    Layout l=layout();l.ground=ground;
    {
        BattleSceneScope camera;
        raidCastleView=true;drawCastle(l);raidCastleView=false;
        drawEnemies();
        drawHeroes();
        drawShots();
        drawCannonFire(l);
        if(lift<12*s)drawCuteBursts();   //타격 효과와 숫자는 땅이 제자리일 때만
    }
    if(lift<12*s)drawCombatNumbers();
    if(lift>0){
        ground+=lift;hull.y+=lift;raidCastleHull=hull;for(auto& m:members)m.foot+=lift;
        UnSectionClip(false);l.ground=ground;
    }
    demonRealmFront();}
    const BossRaid::Enemy* boss=state.boss();
    if(boss&&boss->windup>0&&(ticks/6)%2==0){
        //성이 화면을 크게 차지하므로 경고는 보스 막대 아래 가운데에 띄운다.
        label(u8"거대 공격!",DX*2/3,DY-AdaptiveUi::portraitTopInset(DX,DY)-(int)(130*s),.8f,0xFF7A66);
    }
    const float uiEase=1-std::min(1.f,raidUiAge/.65f);
    uiSceneMotionY=DY*uiEase;drawBars();invasionGoldDraw();
    uiSceneMotionY=-DY*uiEase;drawShop();uiSceneMotionY=0;
    drawCoins();   //전장에서 골드 칸까지 아래 화면 위를 날아간다
    if(messageTime>0&&!message.empty()){
        const Box toast={(int)(24*s),DY-AdaptiveUi::portraitTopInset(DX,DY)-(int)(118*s),DX-(int)(48*s),(int)(46*s)};   //성 안의 동료를 가리지 않게 보스 막대 아래
        panel(toast,0x352332,0xDD957B);
        boxLabel(message.c_str(),DX/2,toast.y-(int)(9*s),toast.w-(int)(24*s),0xFFE6C0);
    }
    if(!confirming&&!state.over())drawGuide();
    drawDialogs();
    ResetRectPoint();if(RewardPopup::open())RewardPopup::draw();
}
void frame(){
    const float dt=review&&reviewCapturePending?0.f:std::min(.05f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime()));
    raidUiAge+=dt;
    if(invasionLive()&&BossInvasion::expire(robin.bossInvasion,invasionNow())){invasionSave();close();return;}
    run.stage=castle;run.setBattleShape(castle,ProgressionGridLevel());
    const bool energyShot=turretFire.age>=0&&(turretFire.type==TurretAttack::Laser||turretFire.type==TurretAttack::Magnetic||turretFire.type==TurretAttack::Composite);
    const float shotPace=energyShot&&turretFire.age>=turretFire.release-12&&turretFire.age<turretFire.release+24?.35f:1.f;
    if(!std::getenv("CS_RAID_REVIEW")||!review)advance(dt*(demoEnabled()?2.f:1.f)*shotPace);
    advanceAuto(dt);
    draw();
}

//---- 입력 ----
bool touch(int phase,int id,float x,float y){
    if(RewardPopup::open())return RewardPopup::touch(x,y,phase,id);
    int part=0;
    //첫 안내 중에는 일시정지 단추만 그대로 눌린다.
    if(guide.running()&&!confirming&&!state.over()&&id!=finger&&!(phase==0&&exitBox().has(x,y)))return guideTouch(phase,id,x,y);
    if(confirming||resultShown())listFinger=-1;
    else if(!state.over()&&listTouch(phase,id,x,y))return true;
    if(confirming){for(int i=0;i<3;++i)if(dialogButton(i,3).has(x,y))part=2+i;}
    else if(resultShown()){if(dialogButton(0,1).has(x,y))part=5;}
    else if(!state.over()){part=exitBox().has(x,y)?1:autoBox().has(x,y)?21:demonRealm.visible()&&demonCastleDrawn.has(x,y)?20:shopPart(x,y);}
    if(cameraFinger==id){
        if(phase==1)raidCamera=std::max(0.f,std::min(cameraRange(),cameraStart+(cameraDown-y)));
        else if(phase>=2)cameraFinger=-1;
        return true;
    }
    if(phase==0&&cameraFinger<0&&part==0&&!confirming&&!state.over()&&y>ground+10*scale()&&y<DY-118*scale()&&cameraRange()>0){
        cameraFinger=id;cameraDown=y;cameraStart=raidCamera;return true;
    }
    if(phase==0){if(finger<0){finger=id;pressed=part;}return true;}
    if(id!=finger||(phase!=2&&phase!=3))return true;
    const int chosen=pressed;finger=-1;pressed=0;
    if(phase!=2||chosen==0||chosen!=part)return true;
    if(chosen==1){confirming=true;writeSave();PlayMusic(M_BUTTON);}
    else if(chosen==2)close(true);
    else if(chosen==3)close(true);
    else if(chosen==4){confirming=false;PlayMusic(M_BUTTON);}
    else if(chosen==5)close();
    else if(chosen==13)rerollOffers();
    else if(chosen==20){demonCastleInterior=!demonCastleInterior;PlayMusic(M_BUTTON);}
    else if(chosen==21){autoMode=!autoMode;autoThink=.9f;PlayMusic(M_BUTTON);}
    else if(chosen>=10)buyOffer(chosen-10);
    return true;
}
bool lobbyTouch(int phase,int id,float x,float y){
    if(entryAge>=0||invasionAge>=0)return true;
    if(entryAsk&&lobbyAllowed()){
        int part=-1;for(int i=0;i<2;++i)if(dialogButton(i,2).has(x,y))part=i;
        if(phase==0){if(entryFinger<0){entryFinger=id;entryPressed=part;}return true;}
        if(id!=entryFinger||(phase!=2&&phase!=3))return true;
        const int chosen=entryPressed;entryFinger=entryPressed=-1;
        if(phase==2&&chosen>=0&&chosen==part){entryAsk=false;if(chosen==1){
            if(enterResume||robin.heart>=BossInvasion::Cost)entryAge=0;
            else{message=u8"\uC5D0\uB108\uC9C0 30\uC774 \uD544\uC694\uD569\uB2C8\uB2E4.";messageTime=3;PlayMusic(M_ERROR);}
        }}
        return true;
    }
    if(resumeAsk&&lobbyAllowed()){
        int part=-1;for(int i=0;i<2;++i)if(dialogButton(i,2).has(x,y))part=i;
        if(phase==0){if(promptFinger<0){promptFinger=id;promptPressed=part;}return true;}
        if(id!=promptFinger||(phase!=2&&phase!=3))return true;
        const int chosen=promptPressed;promptFinger=promptPressed=-1;
        if(phase==2&&chosen>=0&&chosen==part){
            resumeAsk=false;
            if(chosen==0){clearSave();PlayMusic(M_BUTTON);}
            else{PlayMusic(M_BUTTON);start(true);}
        }
        return true;
    }
    if(phase==0){
        if(lobbyFinger>=0||!lobbyAllowed()||!lobbyBox().has(x,y))return false;
        lobbyFinger=id;return true;
    }
    if(id!=lobbyFinger)return false;
    if(phase==1)return true;
    lobbyFinger=-1;
    if(phase==2&&lobbyAllowed()&&lobbyBox().has(x,y)){
        if(!EarlyModeUnlocked(EarlyProgression::Raid)){message=EarlyModeRequirement(EarlyProgression::Raid);messageTime=3;return true;}
        invasionUpdate();if(!invasionLive())return true;
        if(robin.bossInvasion.value[BossInvasion::MaxHp]>0&&robin.bossInvasion.value[BossInvasion::Hp]==0){invasionClaim();return true;}
        BossRaid::State saved;BossShop::Shop savedShop;BossShop::Meta meta;
        enterResume=readSave(saved,savedShop,meta);resumeAsk=false;entryAsk=true;PlayMusic(M_BUTTON);
    }
    return true;
}
bool back(){
    if(RewardPopup::open()){RewardPopup::advance();return true;}
    if(!open){
        if(entryAge>=0||invasionAge>=0)return true;
        if(entryAsk){entryAsk=false;return true;}
        if(resumeAsk&&lobbyAllowed()){resumeAsk=false;PlayMusic(M_BUTTON);return true;}   //묻는 창만 닫는다. 저장은 남는다.
        return false;
    }
    if(state.over()){close();return true;}
    confirming=!confirming;if(confirming)writeSave();PlayMusic(M_BUTTON);
    return true;
}
}
