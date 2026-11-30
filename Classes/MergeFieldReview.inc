// CS_FIELD_REVIEW: 눈금 전투를 실제 화면과 입력으로 돌려 본다. tools/merge_roulette/verify_field.py
void fieldReviewSetup(int stage,int wave){
    run=Run();run.roster=&roster;run.choosing=false;run.stage=stage;run.wave=wave;robin.castle=std::min(18,stage);
    run.setBattleShape(stage);run.setVitals(stats.heroHealth,stats.heroArmor);run.lives=run.maxLives;run.guard=run.guardMax;
    run.families[0]=0;run.families[1]=Sword;run.families[2]=Armor;
    Block sword;sword.family=Sword;run.tray.push_back(sword);run.autoPlace(0);
    for(int role=0;role<Roles;++role){const int crew=roster.first(role,1);if(crew<0)continue;
        run.families[0]=role;Block b;b.family=role;b.crew=crew;run.tray.push_back(b);if(!run.autoPlace(0))run.tray.clear();
        deckReveal[crew].age=MergeCombat::ResidentReveal::Duration;break;}
    entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();
    automaticMerge=AutomaticMerge();animation=0;spinFlightFrame=-1;pendingPass=false;picked=finger=-1;quitPromptOpen=false;
    action=CombatAction();enemyTurn=EnemyTurn();combatNumbers.clear();cuteBursts.clear();cuteCameraAge=100;cuteHitStop=0;message="";messageTime=0;
    heartDisplay=run.battleEnergy;fieldViewReset();fieldSpawnWave();
}
//정해 둔 적만 세운다. 등장표의 남은 적이 끼어들지 않게 턴을 끝으로 민다.
void fieldReviewEnemies(const std::vector<std::pair<int,int>>& list){
    run.field.enemies.clear();run.field.turn=90;
    for(const auto& item:list)run.field.spawn(item.first,item.second,false);
    run.enemyMax=1;run.syncField();fieldViewReset();
}
void fieldReview(const Layout& l){
    namespace F=FieldRules;
    static int phase=0,wait=0,row=3;static std::vector<FieldBattle::Enemy> before;static bool gearActed=false,shot=false;static long long castle=0;
    if(reviewCapturePending||phase<0)return;
    const auto check=[](bool ok,const char* pass,const char* fail){reviewTrace(ok?pass:fail);if(!ok)phase=-1;return ok;};
    const char* value=std::getenv("CS_FIELD_STAGE");const int stage=value?std::max(0,std::min(18,std::atoi(value))):0;
    const auto next=[&](){++phase;wait=0;shot=false;};
    const auto roundTrip=[](){Run copy;copy.roster=run.roster;return copy.decode(run.encode())&&copy.encode()==run.encode();};
    const float rowY=l.ground+40*l.scale;
    ++wait;
    if(wait>1800){reviewTrace("FAIL field review stalled");phase=-1;return;}
    switch(phase){
    case 0:
        if(!check(run.field.active&&!run.field.enemies.empty()&&run.enemyHp==run.field.totalHp(),"PASS entering a battle starts on the ruler","FAIL battle entry"))return;
        fieldReviewSetup(stage,0);
        if(!check(run.field.active&&fieldBattleView()&&run.field.enemies.size()==1&&run.field.castle==run.field.castleMax,"PASS a wave starts on the ruler","FAIL field start"))return;
        fieldReviewEnemies({{F::Grunt,8},{F::Grunt,6},{F::Shield,5},{F::Brute,4},{F::Swarm,3},{F::Swarm,3},{F::Swarm,3},{F::Grunt,3},{F::Catapult,0},{F::Summoner,0},{F::Drummer,0}});
        run.field.gruntHp=std::max(run.field.gruntHp,cannonShell()*2);
        for(auto& e:run.field.enemies)e.hp=e.maxHp=run.field.hpOf(e.kind);
        run.enemyMax=1;run.syncField();next();return;
    case 1:
        if(wait<90)return;
        check(run.enemyHp==run.field.totalHp()&&roundTrip(),"PASS crowded field saves and restores","FAIL field save");
        reviewCapture("field-01-start");next();return;
    case 2:
        reviewTap(l.cannon);
        if(!check(fieldAiming&&!run.attacking,"PASS the cannon button opens row aiming","FAIL aim open"))return;
        reviewTap(l.cannon);
        if(!check(!fieldAiming&&!run.attacking,"PASS the cannon button closes row aiming","FAIL aim close"))return;
        reviewTap(l.cannon);
        MergeRouletteTouch(0,901,fieldRowX(l,2),rowY);
        MergeRouletteTouch(1,901,fieldRowX(l,(float)row),rowY);
        check(fieldAiming&&fieldAimRow==row&&!run.attacking,"PASS dragging along the ruler picks a row without firing","FAIL aim drag");next();return;
    case 3:
        if(wait<12)return;
        reviewCapture("field-02-aim");next();return;
    case 4:
        before=run.field.enemies;
        MergeRouletteTouch(2,901,fieldRowX(l,(float)row),rowY);
        check(run.attacking&&!fieldAiming&&run.shots.size()==1&&run.shots[0].block.x==row&&run.battleEnergy==4&&roundTrip(),"PASS releasing on a row fires at it for one lightning","FAIL fire");next();return;
    case 5:
        if(action.index<0||action.time.elapsed<turretFire.release+turretFire.flight/2)return;
        reviewCapture("field-03-flight");next();return;
    case 6:{
        if(run.nextShot<1)return;
        const bool area=fieldCannonArea();
        int front=0,changed=0,moved=0,inRow=0;bool right=true;
        for(const auto& e:before)if(e.row==row){++inRow;if(!front||e.id<front)front=e.id;}
        for(const auto& old:before){
            const FieldBattle::Enemy* now=run.field.find(old.id);
            const bool hit=!now||now->hp<old.hp;
            if(hit){++changed;right=right&&old.row==row&&(area||old.id==front);}
            if(now&&now->row!=old.row){++moved;right=right&&!area&&old.id==front&&now->row==old.row+1;}
        }
        char line[160];std::snprintf(line,sizeof(line),"INFO castle=%d area=%d row_count=%d hit=%d moved=%d shell=%lld grunt=%lld",stage,area?1:0,inRow,changed,moved,cannonShell(),run.field.gruntHp);reviewTrace(line);
        check(right&&changed==(area?inRow:1)&&moved<=(area?0:1),area?"PASS area cannon hits the whole row without knockback":"PASS direct cannon hits only the front enemy and pushes it","FAIL cannon targets");
        next();return;}
    case 7:
        if(wait==6){reviewCapture("field-04-impact");return;}
        if(run.attacking)return;
        check(run.field.turn==91&&run.field.enemies.size()>0,"PASS the enemy turn follows the shot","FAIL enemy turn");next();return;
    case 8:
        if(wait<50)return;
        reviewCapture("field-05-advanced");next();return;
    case 9:
        run.battleEnergy=5;before=run.field.enemies;reviewTap(l.attack);
        check(run.attacking,"PASS board attack starts","FAIL attack");next();return;
    case 10:
        if(!shot&&action.index>=0&&action.time.elapsed>=action.time.release+6){shot=true;reviewCapture("field-06-attack");return;}
        if(run.attacking)return;
        {const FieldBattle::Enemy* target=nullptr;
        for(const auto& e:before)if(!target||e.row<target->row||(e.row==target->row&&e.id<target->id))target=&e;
        const FieldBattle::Enemy* now=run.field.find(target->id);
        check(!now||now->hp<target->hp,"PASS board attacks go to the nearest enemy","FAIL attack target");}
        next();return;
    case 11:
        if(wait<30)return;
        run.battleEnergy=5;fieldReviewEnemies({{F::Grunt,1},{F::Brute,4},{F::Catapult,0},{F::Grunt,6}});
        for(auto& e:run.field.enemies)if(e.kind==F::Catapult)e.cooldown=1;
        run.lives=1;run.guard=0;castle=run.field.castle;next();return;
    case 12:
        if(wait<60)return;
        endSpinTurn();check(run.attacking&&run.passing,"PASS a spin turn hands the field to the enemies","FAIL pass turn");next();return;
    case 13:
        if(!shot&&fieldFx.started&&fieldFx.age>=FieldImpact+2){shot=true;reviewCapture("field-07-enemy-turn");return;}
        if(run.attacking)return;
        check(run.lives==0&&!run.lost&&run.field.castle==castle-F::CatapultDamage&&messageTime>0&&message.find(u8"쓰러졌")!=std::string::npos,"PASS the hero falls, the catapult hits the gate and the battle goes on","FAIL hero down");next();return;
    case 14:
        if(wait<45)return;
        reviewCapture("field-08-hero-down");next();return;
    case 15:
        run.battleEnergy=5;gearActed=false;castle=run.field.castle;reviewTap(l.attack);
        check(run.attacking,"PASS companions still attack after the hero falls","FAIL hero down attack");next();return;
    case 16:
        if(action.index>=0&&run.shots[action.index].block.family>=Roles)gearActed=true;
        if(run.attacking)return;
        check(!gearActed&&run.field.castle<castle,"PASS equipment rests and the gate takes the blows","FAIL equipment while down");next();return;
    case 17:
        if(wait<30)return;
        run.battleEnergy=3;fieldReviewEnemies({{F::Grunt,4}});run.field.enemies[0].hp=1;run.syncField();castle=run.field.castle;
        fieldFire(4);check(run.attacking,"PASS cannon still fires without the hero","FAIL hero down cannon");next();return;
    case 18:
        if(run.attacking||waveTransition.active()||wait<20)return;
        check(run.wave==1&&run.field.active&&!run.field.enemies.empty()&&run.field.castle==castle&&run.battleEnergy==Run::BattleEnergyMax&&run.heroDown(),
            "PASS clearing the field refills lightning and brings the next wave","FAIL next wave");next();return;
    case 19:
        if(wait<60)return;
        reviewCapture("field-09-next-wave");next();return;
    case 20:
        fieldReviewSetup(stage,4);fieldReviewEnemies({{F::Boss,5},{F::Grunt,5},{F::Grunt,8},{F::Splitter,2}});next();return;
    case 21:
        if(wait<90)return;
        reviewCapture("field-10-boss");next();return;
    case 22:
        fieldReviewEnemies({{F::Brute,1}});run.lives=0;run.field.castle=2;run.battleEnergy=5;endSpinTurn();next();return;
    case 23:
        if(run.attacking||wait<10)return;
        check(run.lost&&run.field.castle==0&&roundTrip(),"PASS losing the gate ends the battle","FAIL gate loss");next();return;
    case 24:
        if(wait<30)return;
        reviewCapture("field-11-lost");next();return;
    default:
        reviewTrace("DONE field review");phase=-1;return;
    }
}
