// 보스 습격의 히어로 셋. Included inside namespace BossRaidScene (MergeBossRaid.inc).
//
//셋은 규칙(BossRaidModel.h)이 정한 자리로 뛰어가 기본 공격이 닿는 곳에서 친다. 화면은 본래 게임의
//기본 공격(동작 · 총알 · 부메랑)을 판 시작에 한 번 기록해 두고, 칠 때마다 그 히어로 자리에서 되돌린다.
//날아가는 검광 같은 새 연출은 만들지 않는다.

//기록해 둔 공격의 지금 프레임.
int heroFrame(int h){
    const BossRaid::Hero& one=state.party[h];
    return std::max(0,(int)((one.lasts-one.busy)*FPS));
}
//기본 공격 한 번을 본래의 객체 처리기로 돌려 기록한다. 전투판의 상태는 그대로 되돌려 놓는다.
void recordHero(int h){
    HeroActor& a=actors[h];
    const CombatAction savedAction=action;
    const NativeSkillReplay savedReplay=nativeSkill;
    const std::vector<NativeSkillFrame> savedFrames=nativeSkillFrames;
    const bool savedPlayback=nativeSkillPlayback;const size_t savedFrame=nativeSkillFrame;
    const OBJECT savedHero=hero;
    const int savedAlly=allyBodyX,savedEnemyX=enemyBodyX,savedEnemyY=enemyBodyY;
    const float savedScale=nativeSkillObjectScale;
    hero=a.body;
    resetNativeSkillObjects();
    action=CombatAction();
    const bool demo=demoEnabled();
    const int demoAttack=h==ROBIN?ROBIN_SKILL_STAB:h==DIANA?DIANA_SKILL_LASER:MAXX_SKILL_MEGA;
    requestHeroAction(-1,false,demo?CombatSkill::nativeSkill(h,demoAttack):-1);
    action.heroStart=0;action.heroPlayback=(int)action.heroMotion.size()*MOTIONDIV;
    action.contacts={action.heroHit};
    action.time.begin(action.heroPlayback,action.heroHit,0,1);
    //닿는 거리에 서 있는 표적을 두고 기록한다.
    const Layout l=layout();
    allyBodyX=(int)(DX*.30f);
    enemyBodyX=allyBodyX+std::max((int)(30*scale()),(int)(state.party[h].reach*lane));
    enemyBodyY=l.ground+(int)(40*scale());
    const bool savedRaidRecording=nativeRaidSkillRecording;nativeRaidSkillRecording=true;
    planNativeSkillContacts();
    nativeRaidSkillRecording=savedRaidRecording;
    a.motion=action.heroMotion;a.sounds=action.heroSounds;a.caster=action.caster;
    a.frames=nativeSkillFrames;a.originX=(float)allyBodyX;a.originGround=(float)l.ground;a.unit=nativeSkillObjectScale;
    //맞는 순간: 처음 닿은 프레임. 칼처럼 소리(휘두름)보다 앞서면 소리가 나는 프레임에 맞춘다.
    int swing=0;for(int f=0;f<(int)action.heroSounds.size()&&!swing;++f)if(action.heroSounds[f]>0)swing=f*MOTIONDIV;
    const int hit=std::max(std::max(1,swing),action.contacts.empty()?action.heroHit:action.contacts.front());
    a.contacts=action.contacts;
    if(h>0){char line[220];std::snprintf(line,sizeof(line),"BOSS RANGE hero=%d reach_px=%.1f spacing_px=%.1f native_collisions=%d",h,state.party[h].reach*lane,state.partySpacing*lane,a.frames.empty()?0:a.frames.back().collisions);reviewTrace(line);}
    const int length=std::max(action.heroPlayback,a.frames.empty()?0:a.frames.back().elapsed);
    //칼은 몸이 붙어 있어 첫 프레임에 닿은 것으로 잡힌다. 휘두르는 중간에 맞게 한다.
    const int landed_=h==0?std::max(hit,length*9/20):hit;
    state.party[h].delay=std::max(.05f,std::min(demo?12.f:1.f,(demo?hit:landed_)/(float)FPS));
    state.party[h].lasts=std::max(state.party[h].delay+.1f,std::min(demo?12.f:2.4f,length/(float)FPS));
    if(demo){char line[200];std::snprintf(line,sizeof(line),"BOSS DEMO hero=%d skill=%d attack=%d frames=%d contacts=%d delay=%.2f lasts=%.2f",h,action.caster.currentSkill,action.caster.attack,length,(int)a.contacts.size(),state.party[h].delay,state.party[h].lasts);reviewTrace(line);}
    action=savedAction;nativeSkill=savedReplay;nativeSkillFrames=savedFrames;
    nativeSkillPlayback=savedPlayback;nativeSkillFrame=savedFrame;hero=savedHero;
    allyBodyX=savedAlly;enemyBodyX=savedEnemyX;enemyBodyY=savedEnemyY;nativeSkillObjectScale=savedScale;
}
//셋의 몸을 세우고 산 장비를 입힌 뒤 기본 공격을 기록한다.
void setupHeroes(){
    for(int h=0;h<BossShop::Heroes;++h){
        HeroActor& a=actors[h];
        a=HeroActor();
        if(!(shop.heroMask&(1<<h)))continue;
        a.body=hero;
        if(h!=std::max(0,std::min(2,(int)hero.type))){
            a.body.type=a.body.cmf=h;
            std::memcpy(a.body.equip,robin.charData[h].equip,sizeof(a.body.equip));
        }
        if(a.body.equip[EQUIP_WEAPON].type==EMPTY)MakeItem(&a.body.equip[EQUIP_WEAPON],gearItemTypes[BossShop::Weapon]+h,1,GRADE_NORMAL,0,0);
        if(cmfLoaded[a.body.cmf]!=a.body.cmf)CmfRead(a.body.cmf,a.body.cmf);
        a.caster=a.body;
    }
    applyHeroGear();
    for(int h=0;h<BossShop::Heroes&&h<(int)state.party.size();++h)if(shop.heroMask&(1<<h))recordHero(h);
}
//날아간 총알·부메랑. 기록의 자리를 이 히어로의 자리로 옮겨 그린다.
void drawHeroShots(int h){
    const BossRaid::Hero& one=state.party[h];const HeroActor& a=actors[h];
    if(one.hp<=0||one.busy<=0||a.frames.empty())return;
    const int now=heroFrame(h);
    const NativeSkillFrame* frame=nullptr;
    for(const auto& f:a.frames){if(f.elapsed>now)break;frame=&f;}
    if(!frame||frame->objects.empty())return;
    const NativeSkillReplay saved=nativeSkill;const float savedScale=nativeSkillObjectScale;
    nativeSkill=NativeSkillReplay();
    nativeSkillObjectScale=a.unit;
    const float dx=(screenX(one.x)-a.originX)/a.unit,dy=(ground-a.originGround)/a.unit;
    for(const auto& object:frame->objects){
        OBJECT moved=object.second;
        //뒤를 보고 칠 때는 기록(오른쪽)을 좌우로 뒤집는다.
        if(one.facing<0){
            const float origin=a.originX/a.unit;
            moved.x=origin*2-moved.x;moved.icon=origin*2-moved.icon;moved.dirF=moved.dirX=LEFT;
        }
        moved.x+=dx;moved.icon+=dx;moved.y-=dy;moved.name-=dy;
        nativeSkill.world[object.first]=moved;
    }
    nativeSkill.world[PLAYER]=frame->owner;nativeSkill.world[ENEMY]=frame->target;
    drawNativeSkillObjects();
    nativeSkill=saved;nativeSkillObjectScale=savedScale;
}
//총처럼 한 동작에 여러 발이 맞으면, 첫 발 뒤의 발마다 앞의 적이 번쩍인다(피해는 첫 발에 모아 준다).
void flashHeroShots(float step){
    for(int h=0;h<(int)state.party.size()&&h<BossShop::Heroes;++h){
        const BossRaid::Hero& one=state.party[h];const HeroActor& a=actors[h];
        if(one.hp<=0||one.busy<=0||a.contacts.size()<2)continue;
        const int now=heroFrame(h),before=now-std::max(1,(int)(step*FPS));
        for(size_t k=1;k<a.contacts.size();++k)if(a.contacts[k]>before&&a.contacts[k]<=now){
            int at=-1;float best=1e9f;
            for(const auto& e:state.enemies){const float where=e.boss?e.x-state.bossHalf:e.x,gap=std::fabs(where-one.x);if(gap<best&&gap<=one.reach+.08f){best=gap;at=e.id;}}
            float x=0,y=0;if(at<0||!targetPoint(at,x,y))break;
            enemyFx[at].hurt=.1f;cuteHitBurst(x,y,0xFFE08A,.35f,ImpactKind::Blunt);
            break;
        }
    }
}
//서 있는 보스의 앞면(그림 기준)을 규칙에 알려 준다. 검사는 여기까지 뛰어가야 칼이 닿는다.
void aimBossFront(){
    const BossRaid::Enemy* boss=state.boss();
    if(!boss||bossLook.cmf<0)return;
    const auto* body=cmfMotionImgSize[bossLook.cmf]+raidMotionProfile(bossLook.npc).idle*4;
    const float front=enemyCenter(bossLook,true,boss->x)-body[2]*bossLook.zoom*.38f;
    //성까지 온 보스도 앞줄의 히어로가 칠 수 있게 앞면은 히어로 자리에서 멈춘 것으로 본다.
    state.bossHalf=boss->x-std::max(.02f,(front-heroX)/std::max(1.f,lane));
}
