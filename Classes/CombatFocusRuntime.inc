// Camera-only choreography; follows the exact saved action and native trajectories.
// No simulation delay, mutation, actor rescaling or independent projectile clock.
CombatText::SkillTitle combatSkillTitle;
int combatSkillTitleId=-1;
void updateCombatFocus(const Layout& l){
 static float focusX=0,focusY=0;
 const bool playing=active&&!siegeActive&&!defenseOn()&&!RewardPopup::open()&&!entering()&&!run.lost;
 const bool valid=playing&&action.index>=0&&action.index<(int)run.shots.size();
 const float titleDt=std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime());
 if(!quitPromptOpen)combatSkillTitle.advance(titleDt);
 if(!playing)combatSkillTitle.hide();
 if(valid&&action.handoff&&action.time.elapsed>=action.heroStart&&combatSkillTitle.show(damageNumberGroup))combatSkillTitleId=action.caster.currentSkill;
 float gain=0,x=cuteCameraX,y=cuteCameraY;
 if(valid){
  const auto& shot=run.shots[action.index];const int age=action.time.elapsed;
  const bool cannon=shot.block.family<0;
  if(cannon){
   const int launch=turretFire.launch(0);
   const auto from=cannonMuzzle(l,turretFire.castle,false,std::min(age,launch));
   const TurretAttack::Point to={(float)enemyBodyX,(float)enemyBodyY};
   gain=.30f;x=from.x;y=from.y;
   if(age>=launch){
    // Track the first round through its actual authored path; beams track their tip.
    const float t=std::min(1.f,(age-launch)/(float)std::max(1,turretFire.flight));
    const auto at=TurretAttack::position(turretFire.castle,turretFire.projectile(0),t,from,to,0,l.scale);
    x=at.x;y=at.y;gain=t>=1?.24f:.34f;
   }
  }else if(action.handoff&&action.sourceHeadKnown&&action.targetHeadKnown){
   const auto pose=SkillHandoff::pose(age,action.sourceHead,action.targetHead,l.scale);
   if(age<SkillHandoff::Rise){x=action.sourceHead.x;y=action.sourceHead.y;gain=.26f;}
   else if(age<SkillHandoff::Rise+SkillHandoff::Flight){x=pose.at.x;y=pose.at.y;gain=.36f;}
   else {x=action.targetHead.x;y=action.targetHead.y;gain=.28f;}
   if(age>=action.time.release&&!action.visual.utility()){
    for(int i=BULLET;i<ENEMY;++i)if(nativeSkill.world[i].active){
     x=nativeSkill.world[i].x*nativeSkillObjectScale;y=-nativeSkill.world[i].y*nativeSkillObjectScale;gain=.32f;break;
    }
   }
   if(action.contactIndex>0&&!action.visual.utility()){x=enemyBodyX;y=enemyBodyY;gain=.26f;}
  }
 }
 if(!playing||std::abs(bossCameraPanY())>.001f){combatFocusGain=0;return;}
 if(quitPromptOpen)return;
 const float dt=std::min(.05f,cocos2d::Director::getInstance()->getDeltaTime()),follow=1-std::exp(-dt*14.f);
 if(gain>0){
  if(combatFocusGain<=.001f){focusX=x;focusY=y;}
  focusX+=(x-focusX)*follow;focusY+=(y-focusY)*follow;
 }
 combatFocusGain+=(gain-combatFocusGain)*follow;
 if(combatFocusGain<.001f){combatFocusGain=0;return;}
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
}
void drawCombatSkillTitle(const Layout& l){
 if(!combatSkillTitle.visible()||combatSkillTitleId<0||combatSkillTitleId>=gTotalSkill)return;
 const float offset=combatSkillTitle.offset()*l.scale;
 const int oldAlpha=m_lgrpAlpha;
 SetAlpha((int)(32*combatSkillTitle.opacity()));
 label(u8"스킬 발동",DX/2,DY-130*l.scale+offset,.65f,0xFFE59B);
 label(TEXTPTR(TEXT_SKILLNAME_COMMON_ROBIN1+combatSkillTitleId),DX/2,DY-160*l.scale+offset,.80f,0xFFF4D4);
 SetAlpha(oldAlpha);
}
