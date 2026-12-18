// 거리 눈금 전투의 화면과 입력. 규칙은 FieldBattleModel.h, 수치는 Data/FieldRules.h.
// Included inside Func_MergeRoulette.cpp's private presentation namespace.
bool fieldCombat(){return run.field.active&&!siegeActive;}
bool fieldBattleView(){return active&&!siegeActive&&!nativeTitleIsolate&&run.field.active;}
//튜토리얼·공성전·성 방어는 한 마리와 싸우는 옛 규칙 그대로다. 옛 시험 화면도 CS_FIELD_REVIEW 일 때만 눈금 전투다.
// General battles retain one large opponent; the ruler is an explicit test mode.
bool fieldWanted(){return std::getenv("CS_FIELD_REVIEW")&&!siegeActive&&option.gameMode!=DEFENSERPG&&!MergeTutorialLive();}
//---- 포의 종류 ----
//
//직사포(투석기·포·기관포·석궁)는 고른 줄의 맨 앞 하나를 치고 한 칸 민다. 광역포는 줄 전체를 치고 밀지 않는다.
bool fieldCannonArea(){
    switch(TurretAttack::kind(std::max(0,std::min(18,run.stage)))){
    case TurretAttack::Mortar:case TurretAttack::Missiles:case TurretAttack::Laser:case TurretAttack::Magnetic:case TurretAttack::Composite:return true;
    default:return false;
    }
}
//지금 웨이브의 적을 세운다. 눈금 전투가 아니면 옛 규칙대로 몬스터 한 마리의 체력과 공격을 넣는다.
void fieldSpawnWave(){
    const long long full=waveHp(run.stage,run.wave),attack=waveAttack(run.stage,run.wave);
    if(!fieldWanted()){
        run.field=FieldBattle::State();run.enemyHp=run.enemyMax=full;
        if(run.realVitals)run.enemyAttack=attack;
        return;
    }
    //졸병 체력은 보스 배수를 뺀 그 웨이브의 값에서 나온다. 보스는 옛 보스 체력 그대로다.
    const int boss=BossTier(run.wave),mul=boss==3?300:boss==2?250:boss==1?200:100;
    run.beginField(std::max(1LL,full*100/mul),full,attack,CastleTeamBonus(2));
    run.field.bossNpc=stageEnemyNpc(run.wave);
    for(auto& e:run.field.enemies)if(e.kind==FieldRules::Boss)e.npc=stageEnemyNpc(run.wave);
}
//---- 눈금 ----
int fieldHeroX(const Layout& l){
    const Box gun=castleCannonBox(l);
    return std::max((int)(DX*.31f),std::min((int)(DX*.38f),gun.x+gun.w+(int)(30*l.scale)));
}
float fieldRowStep(const Layout& l){return (DX-30*l.scale-(fieldHeroX(l)+50*l.scale))/FieldRules::MapLength;}
float fieldRowX(const Layout& l,float row){return fieldHeroX(l)+50*l.scale+fieldRowStep(l)*row;}
//눈금 전체를 누를 수 있는 띠. 위는 서 있는 적의 키, 아래는 눈금까지다.
Box fieldStrip(const Layout& l){
    const int left=(int)(fieldRowX(l,0)-fieldRowStep(l)*.5f),top=l.ground+(int)(160*l.scale);
    return {left,top,DX-left,top-l.ground+(int)(28*l.scale)};
}
int fieldRowAt(const Layout& l,float x){
    return std::max(0,std::min((int)FieldRules::MapLength,(int)std::floor((x-fieldRowX(l,0))/fieldRowStep(l)+.5f)));
}
//---- 적의 그림 ----
//
//종류마다 몬스터 한 종이다. 졸병은 그 웨이브의 지역 잡몹, 나머지는 어느 지역에서나 같은 얼굴이라 알아볼 수 있다.
int fieldNpc(int kind){
    const int region=std::max(0,std::min(STAGEBG_REGION_CNT-1,combatRegion()));
    const int wave=std::max(0,std::min(WavesPerStage-1,run.wave));
    if(kind==FieldRules::Boss)return stageEnemyNpc(wave);
    int type;
    switch(kind){
    case FieldRules::Swarm:type=ENEMY_LARVA;break;
    case FieldRules::Shield:type=ENEMY_KNIGHT;break;
    case FieldRules::Brute:type=ENEMY_GOLEM;break;
    case FieldRules::Splitter:case FieldRules::Mini:type=ENEMY_SLIME;break;
    case FieldRules::Catapult:type=ENEMY_SLING;break;
    case FieldRules::Summoner:type=ENEMY_GHOST;break;
    case FieldRules::Drummer:type=ENEMY_PUMPKIN;break;
    default:{const int slot=wave<4?wave/2:wave<9?1+std::max(0,wave-5)/2:2+std::max(0,wave-10)/2;
        type=kRegionRoster[region].normal[std::max(0,std::min(3,slot))];}
    }
    const int colored=type+std::max(0,std::min(2,(run.stage%STAGE_PER_CYCLE)/4))*51;
    return colored<gTotalEnemy?colored:type;
}
struct FieldSprite {
    int id=0,kind=0,npc=0,cmf=-1,hurt=0,age=0;
    float x=0,y=0,zoom=1,alpha=0;
    long long pending=0;      //날아오는 중인 타격이 이미 보여 준 몫
    bool moving=false;
};
std::map<long long,FieldSprite> fieldSprites;
std::vector<FieldSprite> fieldCorpses;
//---- 적의 차례 ----
//
//모델은 한 번에 계산하고(Run::fieldTurn) 여기서 전진 -> 근접 공격 -> 투석 순으로 보여 준다.
struct FieldTurnFx {
    bool started=false,done=false,fell=false;   //fell: 이번 적의 차례에 히어로가 쓰러졌다
    int age=0;
    long long hero=0,blocked=0,castleMelee=0,castleSiege=0,castleShown=-1;
    std::vector<int> melee,siege,summon;
} fieldFx;
extern bool& pendingPass;   //아래 endSpinTurn 앞에서 정의, 저장된 회전 턴과 동일한 상태
void portraitShortAmount(char* out,size_t size,long long value);
void portraitStat(const Box& b,int kind,long long value,long long maximum,bool enemy);
bool fieldAiming=false;
int fieldAimRow=0,fieldAimFinger=-1;
//지금 날아가는 공격이 겨눈 곳
int fieldTargetId=0,fieldTargetRow=0;
std::vector<std::pair<int,long long>> fieldHits;
void fieldViewReset(){
    if(run.field.active){run.field.bossNpc=fieldNpc(FieldRules::Boss);for(auto& e:run.field.enemies)if(e.kind==FieldRules::Boss&&e.npc<3)e.npc=run.field.bossNpc;}
    fieldSprites.clear();fieldCorpses.clear();fieldFx=FieldTurnFx();fieldHits.clear();
    fieldAiming=false;fieldAimFinger=-1;fieldTargetId=0;fieldTargetRow=0;
}
long long fieldKey(int id){return ((long long)(run.stage*100+run.wave)<<32)|(unsigned)id;}
//같은 줄에 먼저 나온 적이 앞(아래)에 서고 뒤에 나온 적은 조금씩 위로 선다.
int fieldRank(const FieldBattle::Enemy& e){
    int rank=0;for(const auto& other:run.field.enemies)if(other.row==e.row&&other.id<e.id)++rank;
    return rank;
}
float fieldTargetX(const Layout& l,const FieldBattle::Enemy& e){return fieldRowX(l,(float)e.row)+((fieldRank(e)&1)?9*l.scale:0);}
float fieldTargetY(const Layout& l,const FieldBattle::Enemy& e){return l.ground+20*l.scale+std::min(6,fieldRank(e))*13*l.scale;}
void fieldLook(const Layout& l,FieldSprite& v){
    static const float tall[FieldRules::KindCount]={50,34,56,70,58,32,52,56,54,132};
    const auto* enemy=run.field.find(v.id);
    v.npc=enemy&&enemy->npc>=3?enemy->npc:fieldNpc(v.kind);v.cmf=enemyData[v.npc*ENEMYDATASIZE+ENEMYDATA_CMF];
    if(v.cmf<0||v.cmf>=MAXCMF){v.cmf=-1;return;}
    if(cmfLoaded[v.cmf]!=v.cmf)CmfRead(v.cmf,v.cmf);
    const int idle=v.kind==FieldRules::Mini&&enemy&&enemy->npc>=3?PO_C50_BUG0:NativeRig::idle(v.npc,crewPos[v.npc*5]);
    const auto* b=cmfMotionImgSize[v.cmf]+idle*4;
    const float h=tall[std::max(0,std::min(FieldRules::KindCount-1,v.kind))]*l.scale;
    float left,right,top,bottom;NativeRig::bounds(v.npc,v.cmf,left,right,top,bottom);
    const bool bug=v.kind==FieldRules::Mini&&enemy&&enemy->npc>=3;
    v.zoom=std::min(std::min(h/(bug?std::max(1,(int)b[3]):std::max(1,(int)(top-bottom))),h*1.15f/(bug?std::max(1,(int)b[2]):std::max(1,(int)(right-left)))),1.25f*l.scale);
}
bool fieldIncomingShown(){return waveTransition.incomingVisible()&&(!startEventActive()||startEventElapsed>=1.25f);}
FieldSprite& fieldSprite(const Layout& l,const FieldBattle::Enemy& e){
    auto found=fieldSprites.find(fieldKey(e.id));
    if(found!=fieldSprites.end())return found->second;
    FieldSprite v;v.id=e.id;v.kind=e.kind;fieldLook(l,v);
    v.x=fieldTargetX(l,e);v.y=fieldTargetY(l,e);
    return fieldSprites[fieldKey(e.id)]=v;
}
//몸통 한가운데와 머리 꼭대기. 앵커 x 는 몸통이 아니라 그림의 끝이라 모션 상자로 잰다.
void fieldBody(const FieldSprite& v,int& cx,int& cy,int& top){
    cx=(int)v.x;cy=(int)(v.y+30*DX/640.f);top=(int)(v.y+60*DX/640.f);
    if(v.cmf<0)return;
    const auto* b=cmfMotionImgSize[v.cmf]+NativeRig::idle(v.npc,crewPos[v.npc*5])*4;
    const int height=std::max(10,std::min((int)(170*DX/640.f),(int)(b[3]*v.zoom)));
    cy=(int)v.y+height/2;top=(int)v.y+height;
    if(NativeRig::special(v.npc)&&v.kind!=FieldRules::Mini){float left,right,up,down;NativeRig::bounds(v.npc,v.cmf,left,right,up,down);cy-=(int)(down*v.zoom);top=(int)(v.y+(up-down)*v.zoom);}
}
int fieldDrawX(const FieldSprite& v){
    if(v.cmf<0)return (int)v.x;
    const auto* b=cmfMotionImgSize[v.cmf]+NativeRig::idle(v.npc,crewPos[v.npc*5])*4;
    const float half=b[2]*v.zoom*.5f;
    //큰 보스는 맨 오른쪽 줄에서 화면 밖으로 반쯤 나가지 않게 안으로 당긴다.
    const float center=std::min((float)DX-std::min(half,70*DX/640.f),v.x);
    return (int)(center+(b[0]*v.zoom+half));
}
//지금 공격이 닿을 곳을 정한다. 포는 고른 줄의 맨 앞(광역은 그 줄), 나머지는 성문에서 가장 가까운 적.
void fieldAimShot(const Block& block){
    fieldTargetId=0;fieldHits.clear();
    if(!fieldCombat())return;
    const FieldBattle::Enemy* target=nullptr;
    if(block.family<0){fieldTargetRow=block.x>=0?block.x:0;target=run.field.frontOfRow(fieldTargetRow);}
    else target=run.field.front();
    if(!target)return;
    fieldTargetId=target->id;fieldTargetRow=target->row;
    const Layout l=layout();const FieldSprite& v=fieldSprite(l,*target);
    int top=0;fieldBody(v,enemyBodyX,enemyBodyY,top);enemyBodyKnown=true;
}
//---- 적의 차례 연출 ----
enum { FieldStrike=28, FieldImpact=40, FieldRockLand=52, FieldBusy=72, FieldQuiet=34 };
void fieldCastlePoint(const Layout& l,int& x,int& y){const Box hull=portraitCastleBox(l);x=std::max((int)(70*l.scale),hull.x+hull.w*3/5);y=l.ground+(int)(90*l.scale);}
void fieldNumber(long long value,float x,float y,int color){
    if(value>0)combatNumbers.push_back({"-"+std::to_string(value),x,y,color});
}
bool fieldTurnStep(){
    if(!fieldCombat())return false;
    if(!fieldFx.started){
        if(!run.fieldTurnPending())return false;
        const long long hp=run.lives,guard=run.guard,castle=run.field.castle;
        std::vector<std::pair<int,int>> before;for(const auto& e:run.field.enemies)before.push_back({e.id,e.kind});
        if(!run.fieldTurn())return false;
        fieldFx=FieldTurnFx();fieldFx.started=true;
        fieldFx.fell=hp>0&&run.lives<=0;
        fieldFx.hero=hp-run.lives;fieldFx.blocked=std::max(0LL,guard-run.guard);fieldFx.castleShown=castle;
        const Layout l=layout();
        for(const auto& event:run.field.events){
            if(event.type==FieldBattle::Attack)fieldFx.melee.push_back(event.id);
            else if(event.type==FieldBattle::CastleHit){
                if(event.from==0){fieldFx.melee.push_back(event.id);fieldFx.castleMelee+=event.amount;}
                else{fieldFx.siege.push_back(event.id);fieldFx.castleSiege+=event.amount;}
            }else if(event.type==FieldBattle::Summon)fieldFx.summon.push_back(event.id);
            else if(event.type==FieldBattle::Hit){   //지속 피해
                const auto found=fieldSprites.find(fieldKey(event.id));
                if(found!=fieldSprites.end()){found->second.hurt=8;fieldNumber(event.amount,found->second.x,found->second.y+54*l.scale,0xFFB35A);}
            }
        }
        if(fieldFx.hero>0)heroHpHold=hp;
        save();return true;
    }
    if(fieldFx.done)return false;
    const Layout l=layout();const float s=l.scale;
    const int age=++fieldFx.age;
    int cx=0,cy=0;fieldCastlePoint(l,cx,cy);
    if(age==FieldImpact){
        heroHpHold=-1;
        if(fieldFx.blocked>0)floatingAbsorbed(fieldFx.blocked);
        if(fieldFx.hero>0){floatingDamage(fieldFx.hero,false);allyFlash=20;PlayMusic(M_KUNG);}
        if(fieldFx.castleMelee>0){
            fieldFx.castleShown-=fieldFx.castleMelee;fieldNumber(fieldFx.castleMelee,(float)cx,(float)cy,0xFF9E91);
            cuteHitBurst((float)cx,(float)cy,0xFFB18D,1.1f);cuteCamera(.02f,(float)cx,(float)cy);PlayMusic(M_BANG);
        }
    }
    if(age==FieldStrike&&!fieldFx.siege.empty())PlayMusic(M_SWORDSTRONG);
    if(age==FieldRockLand&&fieldFx.castleSiege>0){
        fieldFx.castleShown-=fieldFx.castleSiege;fieldNumber(fieldFx.castleSiege,(float)cx+24*s,(float)cy+12*s,0xFF9E91);
        cuteHitBurst((float)cx,(float)cy,0xD9C7A8,1.f,ImpactKind::Blunt);PlayMusic(M_BANG);
    }
    const bool busy=!fieldFx.melee.empty()||!fieldFx.siege.empty();
    if(age>=(busy?FieldBusy:FieldQuiet)){fieldFx.done=true;fieldFx.castleShown=-1;heroHpHold=-1;}
    return !fieldFx.done;
}
//쓰러진 히어로의 장비와 겨눌 적이 없는 공격은 차례를 건너뛴다.
void fieldSkipShots(){
    while((fieldCombat()||siegeActive)&&run.nextShot<(int)run.shots.size()){
        const Block& b=run.shots[run.nextShot].block;
        const bool resting=run.heroDown()&&b.family>=Roles;
        if(!resting&&(siegeActive||b.family<0||run.field.front()))break;
        ++run.nextShot;
    }
}
void fieldViewTick(){
    if(!fieldCombat()){if(!fieldSprites.empty()||fieldAiming)fieldViewReset();return;}
    const Layout l=layout();const float s=l.scale;
    if(fieldAiming&&(run.attacking||animation>0||run.lost||pendingPass||spinFlying()||waveTransition.active())){fieldAiming=false;fieldAimFinger=-1;}
    std::vector<long long> alive;
    for(const auto& e:run.field.enemies){
        alive.push_back(fieldKey(e.id));
        if(!fieldIncomingShown())continue;
        const bool fresh=fieldSprites.find(fieldKey(e.id))==fieldSprites.end();
        FieldSprite& v=fieldSprite(l,e);
        if(fresh)v.x+=60*s;
        const float tx=fieldTargetX(l,e),ty=fieldTargetY(l,e),dx=tx-v.x;
        v.moving=dx<-2*s;   //앞으로 걸을 때만 걷는 그림. 밀려날 때는 선 채로 미끄러진다.
        const float pace=std::max(1.4f*s,std::abs(dx)*.14f);
        v.x=std::abs(dx)<=pace?tx:v.x+(dx<0?-pace:pace);
        v.y+=(ty-v.y)*.2f;
        v.alpha=std::min(1.f,v.alpha+.08f);
        if(v.hurt>0)--v.hurt;
    }
    for(auto it=fieldSprites.begin();it!=fieldSprites.end();){
        if(std::find(alive.begin(),alive.end(),it->first)!=alive.end()){++it;continue;}
        it->second.age=0;fieldCorpses.push_back(it->second);it=fieldSprites.erase(it);
    }
    for(auto& corpse:fieldCorpses)++corpse.age;
    fieldCorpses.erase(std::remove_if(fieldCorpses.begin(),fieldCorpses.end(),[](const FieldSprite& v){return v.age>=26;}),fieldCorpses.end());
}
//---- 그리기 ----
void fieldDrawRuler(const Layout& l){
    const float s=l.scale;
    bool occupied[FieldRules::Rows]={};
    for(const auto& e:run.field.enemies)occupied[e.row]=true;
    //숫자 없이 가는 선과 작은 눈금만 둔다. 성문(0)은 붉게, 겨눈 칸은 크게.
    const int top=l.ground-(int)(4*s),thin=std::max(1,(int)(2*s)),edge=std::max(1,(int)s);
    const int first=(int)fieldRowX(l,0),last=(int)fieldRowX(l,(float)FieldRules::MapLength);
    SetAlpha(20);mergeRect(first,top,last-first,thin,0x8CA3AE);SetAlpha(32);
    for(int row=0;row<FieldRules::Rows;++row){
        const bool aimed=fieldAiming&&row==fieldAimRow;
        const int w=(int)((aimed?8:4)*s),h=(int)((aimed?17:row==0?13:9)*s),x=(int)fieldRowX(l,(float)row)-w/2;
        const int color=aimed?0xFFE27A:row==0?0xFF7466:fieldAiming&&occupied[row]?0xD9A93C:0xB7CBD6;
        mergeRect(x-edge,top+edge,w+2*edge,h+2*edge,0x0B141C);
        mergeRect(x,top,w,h,color);
    }
}
//성문 체력은 아래 하트 칸과 같은 칸이다(아이콘만 성). 하트 칸 바로 위, 눈금 왼쪽에 선다.
void fieldDrawCastleGauge(const Layout& l){
    const float s=l.scale;
    const int left=(int)(24*s),right=(int)(fieldRowX(l,0)-fieldRowStep(l)*.5f-8*s);
    const long long castle=fieldFx.castleShown>=0?fieldFx.castleShown:run.field.castle;
    portraitStat({left,l.arenaBottom+l.plateH+(int)(8*s),right-left,l.plateH},3,std::max(0LL,castle),std::max(1LL,run.field.castleMax),false);
}
void fieldDrawBadge(const FieldBattle::Enemy& e,int x,int top,float s){
    const int n=(int)(18*s);
    if(e.kind==FieldRules::Shield&&e.shield){
        mergeRect(x,top,n,n,0x14273A);mergeRect(x+(int)(3*s),top-(int)(3*s),n-(int)(6*s),(int)(8*s),0x7FC4F0);
        mergeRect(x+(int)(6*s),top-(int)(11*s),n-(int)(12*s),(int)(4*s),0x7FC4F0);
    }else if(FieldRules::Defs[e.kind].cooldown>0){
        mergeRect(x,top,n,n,e.cooldown<=1?0xC9372F:0x7A4A1E);
        char text[8];std::snprintf(text,sizeof(text),"%d",e.cooldown);
        label(text,x+n/2,top+(int)(1*s),.45f,0xFFF4D8);
    }else if(e.kind==FieldRules::Drummer){
        mergeRect(x,top,n,n,0x5C3472);
        mergeRect(x+(int)(10*s),top-(int)(3*s),(int)(2*s),(int)(10*s),0xFFE27A);
        mergeRect(x+(int)(5*s),top-(int)(10*s),(int)(7*s),(int)(5*s),0xFFE27A);
        mergeRect(x+(int)(10*s),top-(int)(3*s),(int)(5*s),(int)(2*s),0xFFE27A);
    }
}
void fieldDrawSprite(const Layout& l,const FieldSprite& v,int motion,int xShift,int yShift,float alpha){
    if(v.cmf<0)return;
    if(motion<0||motion>=cmf_m_cnt[v.cmf])motion=crewPos[v.npc*5];
    SetAlpha(std::max(0,std::min(32,(int)(32*alpha))));
    if(v.hurt>0)SetColor(0xFF9B8A);
    const int x=fieldDrawX(v)+xShift,ground=(int)v.y;
    drawDeckShadow(v.cmf,(int)v.x+xShift,ground,v.zoom);
    const bool striking=fieldFx.started&&!fieldFx.done&&fieldFx.age>=FieldStrike&&fieldFx.age<FieldRockLand;
    const float phase=striking?(fieldFx.age-FieldStrike)/(float)(FieldRockLand-FieldStrike):-1;
    const auto* enemy=run.field.find(v.id);
    if(enemy&&enemy->kind==FieldRules::Mini&&enemy->npc>=3){
        const int m=PO_C50_BUG0+(ticks/8)%2;const auto* b=cmfMotionImgSize[v.cmf]+m*4;
        DrawCmfDetail(v.cmf,m,(int)v.x-(int)((b[0]+b[2]*.5f)*v.zoom),ground+yShift,LEFT,v.zoom,false,false);
    }else {float left,right,top,bottom;NativeRig::bounds(v.npc,v.cmf,left,right,top,bottom);
        NativeRig::draw(v.npc,v.cmf,motion,x,ground+yShift-(NativeRig::special(v.npc)?(int)(bottom*v.zoom):0),LEFT,v.zoom,ticks/60.f,phase,run.field.turn,(float)(enemy?enemy->hp/(double)enemy->maxHp:1));}
    SetColor(0);SetAlpha(32);
}
void fieldDrawEnemies(const Layout& l){
    const float s=l.scale,step=fieldRowStep(l);
    fieldDrawRuler(l);
    if(fieldAiming){
        const int x=(int)(fieldRowX(l,(float)fieldAimRow)-step*.5f),top=l.ground+(int)(150*s);
        SetAlpha(8);mergeRect(x,top,(int)step,top-l.ground,0xFFD94A);SetAlpha(32);
        MemRectFrameThick(x,top,(int)step,top-l.ground,0xFFE88A,std::max(1,(int)(2*s)));
    }
    for(const auto& corpse:fieldCorpses){
        const float t=corpse.age/26.f;
        fieldDrawSprite(l,corpse,crewPos[corpse.npc*5],0,-(int)(t*14*s),1.f-t);
    }
    //먼 줄부터, 같은 줄에서는 뒤(위)부터 그려 앞사람이 덮는다.
    std::vector<const FieldBattle::Enemy*> order;
    if(fieldIncomingShown())for(const auto& e:run.field.enemies)order.push_back(&e);
    std::sort(order.begin(),order.end(),[](const FieldBattle::Enemy* a,const FieldBattle::Enemy* b){
        return a->row!=b->row?a->row>b->row:a->id>b->id;});
    for(const auto* e:order){
        FieldSprite& v=fieldSprite(l,*e);
        if(v.cmf<0)continue;
        const int frames=std::max(1,(int)crewPos[v.npc*5+1]);
        int motion=GetNpcNeutralMotion(v.npc,ticks+e->id*6),shift=0,lift=0;
        const bool striking=fieldFx.started&&!fieldFx.done&&fieldFx.age>=FieldStrike&&fieldFx.age<FieldRockLand&&
            (std::find(fieldFx.melee.begin(),fieldFx.melee.end(),e->id)!=fieldFx.melee.end()||
             std::find(fieldFx.siege.begin(),fieldFx.siege.end(),e->id)!=fieldFx.siege.end());
        if(striking||v.moving){
            const auto pattern=nativeEnemyPattern(v.npc,v.cmf,0);
            std::vector<int> poses;
            if(pattern.index>=0)statusFrames(v.cmf,striking?pattern.attack:pattern.approach,poses,nullptr);
            if(!poses.empty()){
                const int at=striking?(fieldFx.age-FieldStrike)*(int)poses.size()/(FieldRockLand-FieldStrike):(ticks/4+e->id)%(int)poses.size();
                motion=poses[std::max(0,std::min((int)poses.size()-1,at))];
                if(!NativeRig::special(v.npc))lift=(int)(NativeRig::vertical(v.cmf,striking?pattern.attack:pattern.approach,at/(float)std::max(1,(int)poses.size()))*v.zoom);
            }
            if(striking&&e->row==0)shift=-(int)(std::sin((fieldFx.age-FieldStrike)/(float)(FieldRockLand-FieldStrike)*3.14159265f)*22*s);
            if(v.moving&&poses.empty())lift=(int)(std::abs(std::sin(ticks*.35f+e->id))*5*s);
        }
        fieldDrawSprite(l,v,motion,shift,lift,v.alpha);
    }
    //머리 위 표시는 그림을 다 그린 뒤에 얹는다.
    for(const auto* e:order){
        const FieldSprite& v=fieldSprite(l,*e);
        int cx=0,cy=0,top=0;fieldBody(v,cx,cy,top);
        cx=(int)std::min((float)DX-20*s,v.x);
        const int w=(int)(std::min(step-4*s,(e->kind==FieldRules::Boss?76.f:28.f)*s)),h=std::max(4,(int)(7*s)),left=cx-w/2,bar=top+(int)(8*s);
        const long long shown=std::max(0LL,e->hp-v.pending);
        mergeRect(left-1,bar+1,w+2,h+2,0x160C12);
        mergeRect(left,bar,(int)(w*(shown/(double)std::max(1LL,e->maxHp))),h,e->shield?0x6FBBEF:0xED6D81);
        if(e->dotTurns>0)mergeRect(left+w+(int)(2*s),bar,h,h,0xFF9A3C);
        if(fieldRank(*e)==0){
            if(shown<10000){SetColor(e->shield?0xBFE4FF:0xFFE4D4);imageNumber(shown,cx,bar+(int)(19*s),.34f*s);SetColor(0);}
            else{char text[32];portraitShortAmount(text,sizeof(text),shown);label(text,cx,bar+(int)(24*s),.5f,e->shield?0xBFE4FF:0xFFE4D4);}   //눈금 한 칸에 들어가게 줄인다
        }
        fieldDrawBadge(*e,left-(int)(8*s),bar-(int)(8*s),s);
        if(fieldAiming&&e->row==fieldAimRow&&(fieldCannonArea()||fieldRank(*e)==0))
            MemRectFrameThick(cx-(int)(22*s),top+(int)(4*s),(int)(44*s),top-(int)v.y+(int)(6*s),0xFFE88A,std::max(1,(int)(2*s)));
    }
    //투석: 돌이 성으로 날아간다.
    if(fieldFx.started&&!fieldFx.done&&fieldFx.age>=FieldStrike&&fieldFx.age<FieldRockLand){
        int tx=0,ty=0;fieldCastlePoint(l,tx,ty);
        const float t=(fieldFx.age-FieldStrike)/(float)(FieldRockLand-FieldStrike);
        for(int id:fieldFx.siege){
            const auto found=fieldSprites.find(fieldKey(id));if(found==fieldSprites.end())continue;
            const float fx=found->second.x,fy=found->second.y+50*s;
            const int x=(int)(fx+(tx-fx)*t),y=(int)(fy+(ty-fy)*t+std::sin(t*3.14159265f)*110*s),size=(int)(22*s);
            const int img=TURRET_IRONBALL_IMG;if(!sprite[img])LoadImg(img);
            if(sprite[img]){const auto dim=sprite[img]->getTexture()->getContentSizeInPixels();
                turretPart(img,0,0,(int)dim.width,(int)dim.height,{x-size/2,y+size/2,size,size},fieldFx.age*12.f,.5f,.5f,false,0xC9B59C);}
        }
    }
    if(fieldFx.started&&!fieldFx.done&&!fieldFx.summon.empty()&&fieldFx.age<30){
        for(int id:fieldFx.summon){
            const auto found=fieldSprites.find(fieldKey(id));if(found==fieldSprites.end())continue;
            const int r=(int)((12+fieldFx.age)*s),x=(int)found->second.x,y=(int)(found->second.y+34*s);
            SetAlpha(32-fieldFx.age);MemRectFrameThick(x-r,y+r,r*2,r*2,0xC89BFF,std::max(1,(int)(3*s)));SetAlpha(32);
        }
    }
    //날아가는 공격의 표적. 광역포는 그 줄의 한가운데를 겨눈다.
    if(run.attacking&&action.index>=0&&action.index<(int)run.shots.size()){
        const Block& b=run.shots[action.index].block;
        const auto found=fieldSprites.find(fieldKey(fieldTargetId));
        if(b.family<0&&b.y==1){enemyBodyX=(int)fieldRowX(l,(float)fieldTargetRow);enemyBodyY=l.ground+(int)(44*s);enemyBodyKnown=true;}
        else if(found!=fieldSprites.end()){int top=0;fieldBody(found->second,enemyBodyX,enemyBodyY,top);enemyBodyKnown=true;}
        else{enemyBodyX=(int)fieldRowX(l,(float)fieldTargetRow);enemyBodyY=l.ground+(int)(44*s);enemyBodyKnown=true;}
    }else if(const FieldBattle::Enemy* nearest=run.field.front()){
        int top=0;fieldBody(fieldSprite(l,*nearest),enemyBodyX,enemyBodyY,top);enemyBodyKnown=true;
    }
    if(run.heroDown()){
        const int x=fieldHeroX(l),y=l.ground+(int)(20*s),n=(int)(8*s);
        mergeRect(x-n/2,y+(int)(42*s),n,(int)(40*s),0xB8C2CC);mergeRect(x-(int)(15*s),y+(int)(32*s),(int)(30*s),n,0xB8C2CC);
        label(u8"쓰러짐",x,y+(int)(94*s),.5f,0xFFC9BE);
    }
}
//---- 포 겨누기 ----
//
//대포 단추를 누르면 눈금에서 줄을 고른다. 눌러서 끌면 줄이 따라오고 떼면 쏜다. 단추를 다시 누르면 접는다.
void fieldBeginAim(){
    const FieldBattle::Enemy* nearest=run.field.front();
    fieldAiming=true;fieldAimFinger=-1;fieldAimRow=nearest?nearest->row:0;message="";
}
void fieldCancelAim(){fieldAiming=false;fieldAimFinger=-1;}
void fieldFire(int row){
    if(!run.field.frontOfRow(row)){message=u8"그 줄에는 적이 없습니다.";messageTime=2;PlayMusic(M_ERROR);return;}
    if(!run.fireCannon(stats,cannonShell(),row,fieldCannonArea()))return;
    Funnel::Mark(Funnel::Cannon);
    run.spendBattleEnergy();spentHeart=run.battleEnergy;heartBlink=.36f;
    action=CombatAction();enemyTurn=EnemyTurn();animation=0;fieldCancelAim();message="";save();
}
bool fieldAimTouch(int phase,int id,float x,float y){
    if(!fieldAiming||!active||run.lost||quitPromptOpen||RewardPopup::open())return false;
    const Layout l=layout();
    if(phase==0){
        if(fieldAimFinger>=0||!fieldStrip(l).has(x,y))return false;
        fieldAimFinger=id;fieldAimRow=fieldRowAt(l,x);PlayMusic(M_JOYSTICK);return true;
    }
    if(id!=fieldAimFinger)return false;
    if(phase==1){fieldAimRow=fieldRowAt(l,x);return true;}
    fieldAimFinger=-1;
    if(phase==2&&fieldStrip(l).has(x,y)){fieldAimRow=fieldRowAt(l,x);fieldFire(fieldAimRow);}
    return true;
}
void fieldDrawAimPanel(const Layout& l){
    if(!fieldAiming)return;
    const float s=l.scale;
    const Box box={(int)(24*s),l.arenaBottom+(int)(8*s),DX-(int)(48*s),(int)(62*s)};
    panel(box,0x182735,0xE4C374);
    int counts[FieldRules::KindCount]={};
    for(const auto& e:run.field.enemies)if(e.row==fieldAimRow)++counts[e.kind];
    char line[200];std::snprintf(line,sizeof(line),u8"거리 %d ·",fieldAimRow);
    std::string text=line;bool any=false;
    for(int kind=0;kind<FieldRules::KindCount;++kind)if(counts[kind]){
        std::snprintf(line,sizeof(line),u8"%s %s %d",any?",":"",FieldRules::Defs[kind].name,counts[kind]);text+=line;any=true;
    }
    if(!any)text+=u8" 적 없음";
    boxLabel(text.c_str(),box.x+box.w/2,box.y-(int)(4*s),box.w-(int)(24*s),any?0xFFE6B0:0x9FB0BC);
    std::snprintf(line,sizeof(line),fieldCannonArea()?u8"광역포 %lld · 줄 전체 · 밀지 않음":u8"직사포 %lld · 맨 앞 하나 · 한 칸 밀기",cannonShell());
    boxLabel(line,box.x+box.w/2,box.y-(int)(30*s),box.w-(int)(24*s),0xCFE3F2);
}
