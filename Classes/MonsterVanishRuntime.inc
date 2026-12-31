// Keep only the final live native poses. Death rendering is the existing VANISHDRAW handler.
struct MonsterVanishPose {SkillEnemyAnchor pose;int born;};
std::vector<MonsterVanishPose> monsterVanishPoses;
std::vector<SkillEnemyAnchor> monsterLastLive;
int monsterLastStage=-1,monsterLastWave=-1,monsterLastCampaign=-2,monsterVanishDraws=0;
bool monsterVanishSeatAlive(int seat){
 if(run.ship.active)return seat<4?run.ship.cannon[seat]>0:run.ship.hull>0;
 if(seat==0)return run.enemyHp>0;
 for(const auto& unit:run.monsterObjects)if(unit.steps==seat)return unit.hp>0;
 return false;
}
void captureMonsterVanish(){
 if(monsterLastStage!=run.stage||monsterLastWave!=run.wave||monsterLastCampaign!=run.campaignStage)return;
 for(const auto& pose:monsterLastLive)if(!monsterVanishSeatAlive(pose.seat))monsterVanishPoses.push_back({pose,ticks});
 monsterLastLive.erase(std::remove_if(monsterLastLive.begin(),monsterLastLive.end(),[](const SkillEnemyAnchor& p){return !monsterVanishSeatAlive(p.seat);}),monsterLastLive.end());
}
void drawMonsterVanish(){
 monsterVanishDraws=0;
 monsterVanishPoses.erase(std::remove_if(monsterVanishPoses.begin(),monsterVanishPoses.end(),[](const MonsterVanishPose& p){return ticks-p.born>=FPS/2||ticks<p.born;}),monsterVanishPoses.end());
 const auto saved=ao[ENEMY];const bool replay=nativeSkillObjectReplay;nativeSkillObjectReplay=true;
 const int alpha=m_lgrpAlpha,color=baseColor;
 const int origin=STATUSWIN_Y+(rh-4)*TSIZE+OBJIMGGAP-ry;
 for(const auto& dead:monsterVanishPoses){const auto& pose=dead.pose;auto& body=ao[ENEMY];body=OBJECT();
  body.active=true;body.type=pose.npc;body.cmf=pose.cmf;body.motion=pose.motion;body.dirF=body.dirX=pose.dir;body.zoom=pose.zoom;
  body.x=(int)(pose.originX-xOffset+rx);body.y=(int)(origin-pose.originY);body.drawHandler=VANISHDRAW;
  InitMotion(&body);body.frame=ticks-dead.born;VanishDraw(&body);++monsterVanishDraws;UnSetBlend();
 }
 ao[ENEMY]=saved;nativeSkillObjectReplay=replay;SetAlpha(alpha);SetColor(color);
}
void rememberLiveMonsters(){
 monsterLastLive=skillEnemyAnchors;monsterLastStage=run.stage;monsterLastWave=run.wave;monsterLastCampaign=run.campaignStage;
}
void clearMonsterVanish(){monsterVanishPoses.clear();monsterLastLive.clear();monsterLastStage=monsterLastWave=-1;}
