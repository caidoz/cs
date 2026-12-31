// Boss playback halves each travel step; plan at two pixels to retain a one-pixel floor.
float enemyTravelMinimum(){return (run.bossWave()||RegionalEncounter::bossOnly(combatEnemyNpc()))?2.f:1.f;}
// Native CMF origins are not body centres. Include the forward neutral body
// extent and every living front seat before moving the whole formation.
float enemyApproachClearance(const Layout& l,int npc,int cmf,bool includeRange){
    float clearance=0;
    const auto include=[&](int memberNpc,int memberCmf,int seat,bool leader){
        if(cmfLoaded[memberCmf]!=memberCmf)CmfRead(memberCmf,memberCmf);
        const int motion=NativeRig::idle(memberNpc,crewPos[memberNpc*5]);
        const auto* b=cmfMotionImgSize[memberCmf]+motion*4;
        const float forward=std::max(0,(int)b[0]+b[2])*monsterZoom(l,memberNpc,memberCmf,leader);
        const float offset=MergeCombat::EnemyFormationSpacing*seat*l.scale;
        const float nativeRange=includeRange?std::max(0,enemyTurn.pattern.range)*monsterZoom(l,npc,cmf):0;
        clearance=std::max(clearance,offset+std::max(0.f,std::max(nativeRange,24*l.scale+forward)-SkillBodyBarrier::ContactInset*monsterZoom(l,memberNpc,memberCmf,leader)));
    };
    if(run.enemyHp>0)include(npc,cmf,0,true);
    if(run.groupCount>1)for(const auto& unit:run.monsterObjects)if(unit.hp>0){
        const int memberNpc=run.memberNpc(unit.steps),memberCmf=enemyData[memberNpc*ENEMYDATASIZE+ENEMYDATA_CMF];
        include(memberNpc,memberCmf,unit.steps,false);
    }
    return clearance;
}
// One native attack animation per active part weapon, never more than three.
void beginEnemyTurn(){
    run.normalizeMonsterSeats();
    FograCombat::enabled=false;resetNativeEnemyProjectiles();
    if(!run.counterContacts.active()||!damageNumberGroup)++damageNumberGroup;
    MonsterBoard::closeInspection();
    MonsterBoard::ensure();enemyTurn=EnemyTurn();enemyTurn.started=true;
    enemyTurn.visualClock=run.counterContacts.active()?run.counterContacts.clock:renderedEnemyVisualClock;
    enemyTurn.damage=run.counterDamage();enemyTurn.rawDamage=run.counterHit();enemyTurn.healing=run.monsterHealing();
    const int npc=combatEnemyNpc(),cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
    const auto l=run.monsterLoadout();enemyTurn.hits=std::max(1,std::min(3,l.weaponCount));
    const bool boss=run.bossWave();
    run.nativeBossSlot=boss?nativeEnemyPattern(npc,cmf,run.monsterActionTurn).index:-1;
    enemyTurn.rawDamage=run.counterHit();enemyTurn.damage=run.counterDamage();
    if(boss)enemyTurn.hits=1; // One whole native pattern per boss turn, not every weapon pattern.
    if(cmf>=0&&cmf<MAXCMF){
        if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
        if(FograCombat::fogra(npc)&&run.enemyHp>0&&(!run.tactical()||run.enemyDebuff[3]==0)){FograCombat::begin(npc,cmf,layout());slowBossEnemyTurn();prepareBossCamera();return;}
        for(int weapon=0;weapon<enemyTurn.hits;++weapon){
            const auto& a=MonsterParts::action(npc,weapon);
            const auto p=nativeEnemyPattern(npc,cmf,boss?run.monsterActionTurn:a.nativePattern);
            enemyTurn.weaponActions.push_back(&a);enemyTurn.rawShares.push_back(boss?run.counterHit():run.monsterWeaponDamage(weapon));
            enemyTurn.weaponPatterns.push_back(p);
            if(weapon==0){
                enemyTurn.pattern=p;enemyTurn.definition=&a;
                statusFrames(cmf,p.approach,enemyTurn.walk,&enemyTurn.walkDistance);
                statusFrames(cmf,p.back,enemyTurn.back,&enemyTurn.backDistance);
                statusFrames(cmf,p.rest,enemyTurn.rest,nullptr);
            }
            std::vector<int> motion;
            if(p.index>=0)statusFrames(cmf,p.attack,motion,nullptr);
            if(motion.empty())statusFrames(cmf,enemyAttackPattern[npc*ATTACKPATTERNTOTALDATASIZE],motion,nullptr);
            if(motion.empty())motion.push_back(crewPos[npc*5]);
            enemyTurn.weaponStarts.push_back((int)enemyTurn.motion.size());
            enemyTurn.impacts.push_back((int)enemyTurn.motion.size()+(int)motion.size()/2);
            enemyTurn.motion.insert(enemyTurn.motion.end(),motion.begin(),motion.end());
        }
        const Layout layoutNow=layout();enemyTurn.homeX=monsterHomeX(layoutNow,npc,cmf);
        const bool canMove=!enemyTurn.walkDistance.empty()&&enemyTurn.walkDistance.back()>0;
        enemyTurn.attackX=MergeCombat::enemyAttackPosition(enemyTurn.homeX,(float)monsterHeroX(layoutNow),enemyTurn.pattern.range,monsterZoom(layoutNow,npc,cmf),canMove,enemyApproachClearance(layoutNow,npc,cmf,true));
        if(railBossScene())enemyTurn.attackX=enemyTurn.homeX;
        enemyTurn.moves=enemyTurn.attackX<enemyTurn.homeX;
        enemyTurn.prepares=enemyTurn.pattern.index>=0&&enemyTurn.pattern.approach!=enemyAttackPattern[npc*ATTACKPATTERNTOTALDATASIZE];
    }
    int approach=enemyTurn.prepares?(int)enemyTurn.walk.size():0,back=0;
    const auto planWalker=[&](int seat,int actorNpc,int actorCmf){
        auto& walker=enemyTurn.walkers[seat];const float offset=MergeCombat::EnemyFormationSpacing*seat*layout().scale;
        walker.home=enemyTurn.homeX-offset;walker.target=enemyTurn.attackX-offset;
        walker.returnFrom=walker.target;
        std::vector<int> inPose,backPose;std::vector<float> inDistance,backDistance;
        const auto p=seat==0?enemyTurn.pattern:nativeEnemyPattern(actorNpc,actorCmf,0);
        walker.npc=actorNpc;walker.pattern=p;
        if(seat==0){walker.motion=enemyTurn.motion;walker.rest=enemyTurn.rest;}
        else {statusFrames(actorCmf,p.attack,walker.motion,nullptr);statusFrames(actorCmf,p.rest,walker.rest,nullptr);}
        if(walker.motion.empty())walker.motion.push_back(NativeRig::idle(actorNpc,crewPos[actorNpc*5]));
        statusFrames(actorCmf,p.approach,inPose,&inDistance);statusFrames(actorCmf,p.back,backPose,&backDistance);
        walker.inbound=NativeActorTravel::walk(inPose,inDistance,walker.home-walker.target,layout().scale,enemyTravelMinimum());
        if(walker.inbound.ticks()==0)walker.target=walker.home;
        walker.outbound=NativeActorTravel::walk(backPose,backDistance,walker.home-walker.target,layout().scale,enemyTravelMinimum());
        walker.phases.begin(std::max(walker.inbound.ticks(),p.approach!=enemyAttackPattern[actorNpc*ATTACKPATTERNTOTALDATASIZE]?(int)inPose.size():0),(int)walker.motion.size(),walker.outbound.ticks(),std::max(12,(int)walker.rest.size()));
        approach=std::max(approach,walker.inbound.ticks());back=std::max(back,walker.outbound.ticks());
        if(review){char trace[260];snprintf(trace,sizeof(trace),"NATIVE_WALK npc=%d seat=%d home=%.3f target=%.3f in=%d back=%d status=%d/%d poses=%d cycle=%.2f",actorNpc,seat,walker.home,walker.target,walker.inbound.ticks(),walker.outbound.ticks(),p.approach,p.back,(int)inPose.size(),inDistance.empty()?0.f:inDistance.back());reviewTrace(trace);}
    };
    planWalker(0,npc,cmf);
    if(run.broodBoss()&&run.groupCount==1){run.normalizeMonsterSeats();for(const auto& unit:run.monsterObjects){auto& walker=enemyTurn.walkers[unit.steps];walker.npc=npc;walker.home=enemyTurn.homeX-MergeCombat::EnemyFormationSpacing*unit.steps*layout().scale;walker.target=walker.home;walker.pattern=enemyTurn.pattern;walker.motion={PO_C50_BUG0,PO_C50_BUG1};walker.phases.begin(0,2,0,12);}}
    else for(const auto& unit:run.monsterObjects)if(unit.hp>0){const int member=run.memberNpc(unit.steps);planWalker(unit.steps,member,enemyData[member*ENEMYDATASIZE+ENEMYDATA_CMF]);}
    enemyTurn.phases.begin(approach,(int)enemyTurn.motion.size(),back,std::max(12,(int)enemyTurn.rest.size()));
    if(enemyTurn.impacts.empty())enemyTurn.impacts.push_back(enemyTurn.phases.impact());
    else for(int& frame:enemyTurn.impacts)frame+=approach;
    enemyTurn.time.begin(enemyTurn.phases.end(),enemyTurn.impacts.front(),0,1);
    if(boss){
        std::vector<int> contacts;
        for(int i=0;i<(int)enemyTurn.motion.size();++i){const int m=enemyTurn.motion[i];if(m>=0&&m<cmf_m_cnt[cmf]){const short* box=cmd_m_crash[cmf]+m*8;if(box[6]>0&&box[7]>0)contacts.push_back(approach+i);}}
        // Ranged native patterns own their attack window rather than a melee box.
        if(contacts.empty())for(int i=(int)enemyTurn.motion.size()/3;i<(int)enemyTurn.motion.size()*2/3;++i)contacts.push_back(approach+i);
        scheduleEnemyContacts(contacts);
    }
    planNativeEnemyProjectiles(npc,cmf);
    slowBossEnemyTurn();
    prepareBossCamera();
    if(review){char line[220];snprintf(line,sizeof(line),"MONSTER_PATTERN npc=%d turn=%d boss=%d pattern=%d status=%d clips=%d contacts=%d",npc,run.monsterActionTurn,boss,enemyTurn.pattern.index,enemyTurn.pattern.attack,(int)enemyTurn.weaponActions.size(),enemyTurn.hits);reviewTrace(line);}
}
void advanceEnemyContactBudget(){
    enemyTurn.time.advance();nativeEnemyProjectileAudio();
    while(enemyTurn.hitsShown<enemyTurn.hits&&enemyTurn.time.elapsed>=enemyTurn.impacts[enemyTurn.hitsShown]){
        const bool fogra=FograCombat::fogra(combatEnemyNpc())&&FograCombat::enabled;
        if(!run.counterContacts.active()){
            if(!run.beginCounterContacts(enemyTurn.impacts,fogra?(FograCombat::hitMask?~0u:0):~0u,fogra?FograCombat::powerPct:100))break;
            run.counterContacts.clock=enemyTurn.visualClock;
            run.counterContacts.originX=enemyTurn.contactOriginX;run.counterContacts.originY=enemyTurn.contactOriginY;
        }
        const auto before=run.counterContacts;
        const long long hp=run.lives,castle=run.castleHealth,guard=run.guard,enemy=run.monsterHealth();const int prior=run.debuffFresh,turn=run.monsterActionTurn;
        const long long rawBefore=EnemyStrike::Budget::prefix(before.raw,before.delivered,before.count),rawAfter=EnemyStrike::Budget::prefix(before.raw,before.delivered+1,before.count);
        const bool landed=fogra?FograCombat::at(enemyTurn.impacts[enemyTurn.hitsShown]).targets!=0:nativeEnemyProjectileLanded(enemyTurn.hitsShown);
        const long long blocked=landed?std::min(guard,before.blockedPrefix(before.landedRaw+rawAfter-rawBefore)-before.blockedPrefix(before.landedRaw)):0;
        if(!run.deliverCounterContact(landed))break;
        const long long damage=hp-run.lives+castle-run.castleHealth;
        for(int k=0;k<5;++k)if((run.debuffFresh&~prior)&(1<<k))combatStatusNotice(k,allyBodyX,allyBodyY+92*DX/640.f);
        floatingAbsorbed(blocked);floatingHeroDamage(damage,enemyHitTargets(enemyTurn.hitsShown),8);
        if(landed&&(damage>0||blocked>0))cuteHitStop=std::max(cuteHitStop,6);
        const int hit=++enemyTurn.hitsShown;if((damage>0||blocked>0)&&(hit==1||hit%3==0))PlayMusic(M_KUNG);
        enemyTurn.healing+=std::max(0LL,run.monsterHealth()-enemy);heroHpHold=-1;
        if(review){char trace[400];snprintf(trace,sizeof(trace),"ENEMY_CONTACT npc=%d turn=%d hit=%d/%d frame=%d damage=%lld blocked=%lld hp_before=%lld hp_after=%lld castle_before=%lld castle_after=%lld raw_total=%lld resolved=%d",run.monsterNpc,turn,hit,enemyTurn.hits,enemyTurn.time.elapsed,damage,blocked,hp,run.lives,castle,run.castleHealth,before.raw,run.counterResolved?1:0);reviewTrace(trace);}
        if(review&&getenv("CS_ENEMY_MULTIHIT_REVIEW")){
            long long shown=0;int pulseHits=0;
            for(const auto& number:combatNumbers)if(number.group==damageNumberGroup&&number.target==2){shown=-std::stoll(number.text);pulseHits=number.hits;}
            char trace[180];snprintf(trace,sizeof(trace),"ENEMY_CONTACT_NUMBER group=%llu hits=%d total=%lld",damageNumberGroup,pulseHits,shown);reviewTrace(trace);
        }
        if(review&&getenv("CS_ENEMY_MULTIHIT_REVIEW")&&run.counterContacts.active()){
            const auto wire=run.encode();Run restored;
            reviewTrace(restored.decode(wire)&&restored.encode()==wire?"PASS ENEMY_CONTACT_SAVE pending strikes roundtrip":"FAIL ENEMY_CONTACT_SAVE pending strikes");
        }
        if(review&&getenv("CS_ENEMY_MULTIHIT_REVIEW")&&hit==enemyTurn.hits)reviewCapture("enemy-contact-last");
        save();
    }
}
