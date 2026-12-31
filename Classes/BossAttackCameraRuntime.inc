// Predict the full native body path, then pan the world before its attack clock.
float bossCameraPanY(){return active&&!siegeActive&&!defenseOn()&&!run.field.active?bossAttackCamera.y:0;}
float bossControlPanY(){
    const auto l=layout();float bottom=l.arenaBottom-l.plateH;
    if(AdaptiveUi::enabled()){
        const auto& a=AdaptiveUi::state().layout;const float rail=a.tabletop?a.worldBottom+216:a.height*.28f;
        const int h=a.tabletop?40:std::max(l.plateH,std::min(64,(int)((a.height*.28f-48)/4)));
        bottom=rail-24*l.scale-4*h-3*8*l.scale;
    }
    return BossAttackCamera::controls(bossCameraPanY(),bottom,12*l.scale);
}
void prepareBossCamera(){
    if(!active||siegeActive||defenseOn()||run.field.active||!run.bossWave()||run.enemyHp<=0||(run.tactical()&&run.enemyDebuff[3]>0)){bossAttackCamera.clear();return;}
    const auto l=layout();const int npc=combatEnemyNpc(),cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
    const float z=monsterZoom(l,npc,cmf),floor=railBossScene()?combatRailY():l.ground+20*l.scale;
    float high=-1.e30f,low=1.e30f;
    const auto include=[&](int motion,float y){if(motion<0||motion>=cmf_m_cnt[cmf])return;const auto* b=cmfMotionImgSize[cmf]+motion*4;if(b[2]<=0||b[3]<=0)return;high=std::max(high,y-b[1]*z);low=std::min(low,y-(b[1]+b[3])*z);};
    if(FograCombat::enabled){for(const auto& frame:FograCombat::frames){include(PO_C40_OPENEYE2,frame.body.y);for(const auto& part:frame.satellite)include(PO_C40_CIRCLE0,part.y);}} // Frame the bodies, not the laser effect's long collision/art bounds.
    else {
        float left,right,top,bottom;NativeRig::bounds(npc,cmf,left,right,top,bottom);
        const float origin=floor-(NativeRig::special(npc)?NativeRig::groundBottom(npc,cmf)*z:0);
        const auto frames=[&](const std::vector<int>& motions,int status,bool attacking){
            for(int f=0;f<(int)motions.size();++f){const float phase=f/(float)std::max(1,(int)motions.size());const float lift=NativeRig::special(npc)?0:std::min(100.f*l.scale,NativeRig::vertical(cmf,status,phase)*z);
                for(const auto& part:NativeRig::parts(npc,cmf,motions[f],(ticks+f)/60.f,attacking?phase:-1,enemyTurn.pattern.index,(float)(run.enemyHp/(double)std::max(1LL,run.enemyMax))))include(part.motion,origin+lift+part.y*z);
            }
        };
        frames(enemyTurn.walk,enemyTurn.pattern.approach,false);frames(enemyTurn.motion,enemyTurn.pattern.attack,true);frames(enemyTurn.back,enemyTurn.pattern.back,false);frames(enemyTurn.rest,enemyTurn.pattern.rest,false);
    }
    if(high<low){bossAttackCamera.clear();return;}
    const auto& a=AdaptiveUi::state().layout;
    const float base=AdaptiveUi::enabled()?(a.tabletop?a.worldBottom+std::min(144.f,a.worldHeight*.25f):a.height*.28f)-l.ground:0;
    const float ceiling=(AdaptiveUi::enabled()?a.height:DY)-56*l.scale;
    bossAttackCamera.begin(high,low,ceiling,base);
    const float barTop=AdaptiveUi::enabled()?l.ground-24*l.scale:l.arenaBottom;
    bossAttackCamera.target=BossAttackCamera::keepAbove(bossAttackCamera.target,l.ground+20*l.scale,barTop+32*l.scale);
    if(review){char line[240];snprintf(line,sizeof(line),"BOSS_CAMERA_PREP npc=%d top=%.3f bottom=%.3f ceiling=%.3f base=%.3f pan=%.3f zoom=%.4f",npc,high,low,ceiling,base,bossAttackCamera.target,z);reviewTrace(line);}
}
void advanceBossCamera(){
    if(review&&hitParticleReviewFrozen&&std::getenv("CS_HIT_PARTICLE_REVIEW"))return;
    if(!active||siegeActive||defenseOn()||run.field.active){bossAttackCamera.clear();return;}
    if(!enemyTurn.started||enemyTurn.complete||run.lost)bossAttackCamera.release();
    bossAttackCamera.advance();
}
