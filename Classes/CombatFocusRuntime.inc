// Camera-only choreography; follows the exact saved action and native trajectories.
// No simulation delay, mutation, actor rescaling or independent projectile clock.
CombatText::SkillTitle combatSkillTitle;
int combatSkillTitleId=-1;
constexpr float BossArrivalDuration=2.2f;
float bossArrivalAge=BossArrivalDuration;
std::string bossArrivalName;
bool bossArrivalVisible(){return bossArrivalAge<BossArrivalDuration&&active&&!siegeActive&&!defenseOn()&&!run.lost&&!RewardPopup::open()&&!entering();}
void beginBossArrival(){
 if(!combatEnemyIsBoss())return;
 const int npc=combatEnemyNpc();
 bossArrivalName=tutorialTreeBoss()?u8"늪의 주인":npc>=0&&npc<CAP_ENEMY?textId[TEXT_MONSTERNAME_START+npc]:"BOSS";
 bossArrivalAge=0;
 EffectSound(M_EMERGENCY);
}
void drawBossArrival(const Layout& l){
 if(!bossArrivalVisible())return;
 auto* art=cocos2d::Director::getInstance()->getTextureCache()->addImage("res/boss-arrival-heraldic-v1.png");
 if(!art)return;
 art->setAliasTexParameters();
 const float age=bossArrivalAge,s=l.scale;
 const float enter=std::max(0.f,1-age/.26f),leave=std::max(0.f,(age-1.88f)/.32f);
 const float slide=enter*enter*enter-leave*leave*leave;
 const int width=combatBossBannerWidth(l),height=(int)(width*art->getPixelsHigh()/(float)art->getPixelsWide());
 const bool compact=width<std::min(DX-48*s,464*s);
 const int center=(int)(DX*.5f+slide*DX);
 const int top=combatAlertTop(l,height);
 const int keep=m_lgrpAlpha,oldColor=baseColor,oldGray=grayScale;
 const float alpha=std::min(1.f,std::min(age/.07f,(BossArrivalDuration-age)/.12f));
 SetColor(0);grayScale=0;SetAlpha((int)(32*std::max(0.f,alpha)));
 DrawMenuBackdropCrop(art,0,0,art->getPixelsWide(),art->getPixelsHigh(),center-width/2,top,width,height);
 const int nameWidth=(int)std::min(408*s,width*1.2f),nameTop=top-height+(int)((compact?6:8)*s);
 SetAlpha((int)(25*std::max(0.f,alpha)));MemRect(center-nameWidth/2,nameTop,nameWidth,(int)((compact?24:44)*s),0x1C0811);
 SetAlpha((int)(32*std::max(0.f,alpha)));
 DrawUiOutlinedText(bossArrivalName.c_str(),center-nameWidth/2,nameTop-(int)(4*s),nameWidth,(int)((compact?22:36)*s),(int)((compact?18:28)*s),0xFFF0CA);
 grayScale=oldGray;SetColor(oldColor);SetAlpha(keep);
}
enum CombatFocusSubject { FocusNone,FocusCrew,FocusTransfer,FocusHero,FocusProjectile,FocusEnemy,FocusBeneficiary };
void updateCombatFocus(const Layout& l){
 if(review&&hitParticleReviewFrozen&&std::getenv("CS_HIT_PARTICLE_REVIEW"))return;
 static float focusX=0,focusY=0;
 const bool playing=active&&!siegeActive&&!defenseOn()&&!RewardPopup::open()&&!entering()&&!run.lost;
 const bool valid=playing&&action.index>=0&&action.index<(int)run.shots.size();
 const float titleDt=std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime());
 if(!playing)bossArrivalAge=BossArrivalDuration;
 else if(!quitPromptOpen&&!(review&&reviewCapturePending))bossArrivalAge=std::min(BossArrivalDuration,bossArrivalAge+titleDt);
 if(!quitPromptOpen)combatSkillTitle.advance(titleDt);
 if(!playing)combatSkillTitle.hide();
 if(valid&&action.handoff&&action.time.elapsed>=action.heroStart&&combatSkillTitle.show(damageNumberGroup))combatSkillTitleId=action.caster.currentSkill;
 float gain=0,x=cuteCameraX,y=cuteCameraY;int subject=FocusNone;
 if(valid){
  const auto& shot=run.shots[action.index];const int age=action.time.elapsed;
  const bool cannon=shot.block.family<0;
  if(cannon){
   const int launch=turretFire.launch(0);
   const auto from=cannonMuzzle(l,turretFire.castle,false,std::min(age,launch));
   const TurretAttack::Point to={(float)enemyBodyX,(float)enemyBodyY};
   gain=.30f;x=from.x;y=from.y;subject=FocusProjectile;
   if(age>=launch){
    // Track the first round through its actual authored path; beams track their tip.
    const float t=std::min(1.f,(age-launch)/(float)std::max(1,turretFire.flight));
    const auto at=TurretAttack::position(turretFire.castle,turretFire.projectile(0),t,from,to,0,l.scale);
    x=at.x;y=at.y;gain=t>=1?.24f:.34f;subject=t>=1?FocusEnemy:FocusProjectile;
   }
  }else if(action.heroVisual){
   const SkillHandoff::Point source=action.sourceHeadKnown?action.sourceHead:SkillHandoff::Point{(float)allyBodyX,(float)(allyBodyY+64*l.scale)};
   const SkillHandoff::Point target=action.targetHeadKnown?action.targetHead:SkillHandoff::Point{(float)allyBodyX,(float)(allyBodyY+64*l.scale)};
   const auto pose=SkillHandoff::pose(age,source,target,l.scale);
   if(action.handoff&&age<SkillHandoff::Rise){x=source.x;y=source.y;gain=.26f;subject=FocusCrew;}
   else if(action.handoff&&age<SkillHandoff::Rise+SkillHandoff::Flight){x=pose.at.x;y=pose.at.y;gain=.36f;subject=FocusTransfer;}
   else {x=target.x;y=target.y;gain=.28f;subject=FocusHero;}
   // Keep the actual encounter framed when an authored charge leaves the viewport.
   if(subject==FocusHero&&(x<0||x>DX||y<0||y>DY)&&!action.visual.utility()){x=enemyBodyX;y=enemyBodyY;subject=FocusEnemy;}
   if(age>=action.time.release&&!action.visual.utility()){
    float nearest=1.e30f;
    for(int i=BULLET;i<ENEMY;++i)if(nativeSkill.world[i].active){
     const float px=nativeSkill.world[i].x*nativeSkillObjectScale,py=-nativeSkill.world[i].y*nativeSkillObjectScale;
     if(px<-32*l.scale||px>DX+32*l.scale||py<0||py>DY)continue;
     const float distance=(px-enemyBodyX)*(px-enemyBodyX)+(py-enemyBodyY)*(py-enemyBodyY);
     if(distance<nearest){nearest=distance;x=px;y=py;gain=.32f;subject=FocusProjectile;}
    }
   }
   if(action.contactIndex>0&&!action.visual.utility()){x=enemyBodyX;y=enemyBodyY;gain=.26f;subject=FocusEnemy;}
   if(action.contactIndex>0&&action.visual.utility()){x=allyBodyX;y=allyBodyY+48*l.scale;gain=.28f;subject=FocusBeneficiary;}
  }else if(shot.block.family>=0&&shot.block.family<Roles){
   const float sourceX=action.sourceHeadKnown?action.sourceHead.x:action.emitterReady?action.emitterX:allyBodyX;
   const float sourceY=action.sourceHeadKnown?action.sourceHead.y:action.emitterReady?action.emitterY:allyBodyY+48*l.scale;
   gain=.26f;x=sourceX;y=sourceY;subject=FocusCrew;
   if(action.bulletIcon>=0&&age>=action.time.release&&action.contactIndex==0){
    const float t=std::min(1.f,(age-action.time.release)/(float)std::max(1,action.time.impact-action.time.release));
    x=action.bulletX+(enemyBodyX-action.bulletX)*t;y=action.bulletY+(enemyBodyY-action.bulletY)*t;gain=.32f;subject=FocusProjectile;
   }
   if(action.contactIndex>0){
    if(action.plannedDamage>0||shot.damage>0||action.bulletIcon>=0){x=enemyBodyX;y=enemyBodyY;gain=.26f;subject=FocusEnemy;}
    else{
     x=allyBodyX;y=allyBodyY+48*l.scale;gain=.28f;subject=FocusBeneficiary;
     // Match the actual summoned actor's existing rendered seat.
     for(int i=0;i<(int)run.summons.size()&&i<3;++i)if(run.summons[i].block.crew==shot.block.crew){x=DX*(.59f+i*.06f);y=l.ground+32*l.scale;break;}
     if(shot.block.crew>=0&&stats.crew[shot.block.crew].trait==Inspire){
      for(int i=action.index+1;i<(int)run.shots.size();++i)if(run.shots[i].damage>0){
       const int crew=run.shots[i].block.crew;
       if(crew>=0&&crew<64&&deckCrewPositionKnown[crew]){x=deckCrewX[crew];y=deckCrewY[crew]+48*l.scale;}
       break;
      }
     }
    }
   }
  }
 }
 if(playing&&!valid&&tutorialTreeBoss()&&waveTransition.active()&&waveTransition.incomingVisible()){
  const float t=(waveTransition.age-MergeCombat::WaveTransition::EnterStart)/(float)(MergeCombat::WaveTransition::Duration-MergeCombat::WaveTransition::EnterStart);
  gain=.22f*std::sin(std::max(0.f,std::min(1.f,t))*3.14159265f);x=enemyBodyX;y=enemyBodyY;
 }
 if(!playing||std::abs(bossCameraPanY())>.001f){combatFocusGain=0;return;}
 if(quitPromptOpen)return;
 const float dt=std::min(.05f,cocos2d::Director::getInstance()->getDeltaTime()),follow=1-std::exp(-dt*14.f);
 if(gain>0){
  if(combatFocusGain<=.001f){focusX=x;focusY=y;}
  focusX+=(x-focusX)*follow;focusY+=(y-focusY)*follow;
 }
 combatFocusGain+=(gain-combatFocusGain)*follow;
 // Opt-in native QA footage: real rendered frames and contact/camera evidence.
 if(review&&valid&&action.handoff)if(const char* directory=getenv("CS_SKILL_READABLE_FRAMES")){
  static bool pending=false;static int lastAge=-1000,sequence=0;
  const int age=action.time.elapsed;
  if(!pending&&!reviewCapturePending&&(age<lastAge||age-lastAge>=6)){
   lastAge=age;pending=true;reviewCapturePending=true;char path[1024];snprintf(path,sizeof(path),"%s/frame-%05d.png",directory,sequence++);
   cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;reviewCapturePending=false;},path);
   int hits=0;long long shown=0;for(const auto& number:combatNumbers)if(number.group==damageNumberGroup&&number.target==1){hits=number.hits;shown=-std::stoll(number.text);}
   char trace[300];snprintf(trace,sizeof(trace),"READABLE age=%d contact=%d count=%d hits=%d shown=%lld zoom=%.3f focus=%.1f,%.1f",age,action.contactIndex,(int)action.contacts.size(),hits,shown,1+combatFocusGain,x,y);reviewTrace(trace);
  }
 }

 if(combatFocusGain<.001f){combatFocusGain=0;skillAuditPresentation(1.f,x,y,subject);return;}
 // A single whole-world zoom/pan places the subject in the arena's central area.
 // Express the translation as a zoom pivot, shared by world, sprites and numbers.
 const float z=1+combatFocusGain;
 const float weight=gain>0?std::min(1.f,combatFocusGain/gain):combatFocusGain/.30f;
 const float centerX=focusX+(DX*.62f-focusX)*weight;
 const float centerY=focusY+(l.ground+100*l.scale-focusY)*weight;
 // The portrait world is a viewport-sized buffer. Bound its pivot so a pan
 // cannot uncover unrendered black edges while following an edge target.
 cuteCameraX=std::max(0.f,std::min((float)DX,(z*focusX-centerX)/combatFocusGain));
 cuteCameraY=std::max(0.f,std::min((float)DY,(z*focusY-centerY)/combatFocusGain));
 // Keep the lowest visible hero's feet above the fixed stat bar while panning.
 float feet=l.ground+20*l.scale;
 for(int h=0;h<3;++h)if(drawnPartyVisible[h])feet=std::min(feet,drawnPartyY[h]);
 const float barTop=AdaptiveUi::enabled()?l.ground-24*l.scale:l.arenaBottom;
 const float pan=BossAttackCamera::keepAbove(-combatFocusGain*cuteCameraY,z*feet,barTop+32*l.scale);
 cuteCameraY=-pan/combatFocusGain;
 skillAuditPresentation(z,x,y,subject);
}
void drawCombatSkillTitle(const Layout& l){
 drawBossArrival(l);
 if(!combatSkillTitle.visible()||combatSkillTitleId<0||combatSkillTitleId>=gTotalSkill)return;
 const float offset=combatSkillTitle.offset()*l.scale;
 const int oldAlpha=m_lgrpAlpha;
 SetAlpha((int)(32*combatSkillTitle.opacity()));
 label(u8"스킬 발동",DX/2,DY-130*l.scale+offset,.65f,0xFFE59B);
 label(TEXTPTR(TEXT_SKILLNAME_COMMON_ROBIN1+combatSkillTitleId),DX/2,DY-160*l.scale+offset,.80f,0xFFF4D4);
 SetAlpha(oldAlpha);
}
