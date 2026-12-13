// Experimental defense adapter. Inventory/roulette keep their existing model;
// the defense clock, enemies and cooldowns do not use turn completion.
RealtimeDefense::Model defense;
Shot defenseShot;
struct DefenseBullet {int target=0,crew=-1;float x=0,y=0,life=0;long long damage=0;OBJECT native={};bool ranged=false;ImpactKind impact=ImpactKind::Blunt;};
std::vector<DefenseBullet> defenseBullets;
std::map<long long,float> defenseCooldown;
float defenseHeroAuto=0;long long defenseLastCaster=-1;
int defenseRangedShots=0;float defenseSwing[64]={};
int defenseAutoShots=0,defenseImpacts=0,defenseNativeCasts=0,defenseRegens=0;
bool defenseOn(){return option.gameMode==DEFENSERPG&&active&&!siegeActive;}
void defenseSync(){
 run.lives=defense.hp;run.maxLives=defense.maxHp;run.lost=defense.hp<=0;run.wave=defense.wave;
 auto* e=defense.front();run.enemyHp=e?e->hp:0;run.enemyMax=e?e->maxHp:std::max(1LL,run.enemyMax);run.enemyGuard=0;
 if(e)run.monsterNpc=e->npc;
 if(defenseCasting)run.shots.assign(1,defenseShot);
}
void defenseReset(){
 defense.reset(run.maxLives,std::max(stats.weapon,run.preview(stats)),stats.heroArmor);
 defenseBullets.clear();defenseCooldown.clear();defenseCasting=false;defenseHeroAuto=0;defenseLastCaster=-1;
 defenseAutoShots=defenseImpacts=defenseNativeCasts=defenseRegens=defenseRangedShots=0;
 std::fill(defenseSwing,defenseSwing+64,0.f);
 action=CombatAction();run.attacking=false;run.spins=std::max(5,run.spins);run.battleEnergy=5;
 defenseSync();
}
void defenseHit(int id,long long damage,ImpactKind impact=ImpactKind::Blunt){
 auto* e=defense.find(id);if(!e||damage<=0)return;
 const float s=DX/640.f;const float x=e->x*DX,y=layout().ground+48*s;
 const long long actual=std::min(e->hp,damage);
 if(!defense.damage(id,damage))return;
 ++defenseImpacts;
 combatNumbers.push_back({"-"+std::to_string(actual),x,y+40*s,0xFFE19A});
 cuteHitBurst(x,y,0xDCA7FF,1.f,impact);cuteHitStop=std::max(cuteHitStop,3);cuteRecoilAge=0;cuteImpactPower=.6f;PlayMusic(M_SWORDHIT);
}
void defenseCast(const Shot& shot,int direct=-1){
 if(defenseCasting||!defense.front())return;
 action=CombatAction();action.index=0;action.skill=direct>=0?-1:actionSkill(shot.block);
 action.kind=action.skill>=0?SkillKind(action.skill):HEROSKILL;action.crewFrames=16;
 requestHeroAction(action.skill,action.kind==SUMMONHERO,direct);
 run.shots.assign(1,shot);run.nextShot=0;
 prepareCombatPresentation();defenseShot=run.shots.front();
 defenseCasting=true;++defenseNativeCasts;
}
void defenseCreateBullet(OBJECT& result,int skill){
 NativeSkillWorldScope scope;
 const OBJECT owner=ao[PLAYER],bullet=ao[BULLET];
 ao[PLAYER]=hero;ao[PLAYER].active=true;ao[PLAYER].dirF=ao[PLAYER].dirX=RIGHT;ao[PLAYER].currentSkill=skill;
 AddObject(&ao[BULLET],&ao[PLAYER],ADDOBJ_CREWBULLET);result=ao[BULLET];
 ao[PLAYER]=owner;ao[BULLET]=bullet;
}
void defenseShoot(const Shot& shot){
 auto* target=defense.front();if(!target||shot.damage<=0)return;
 const Block& b=shot.block;const int crew=b.crew;
 int skill=actionSkill(b),basic=-1;
 if(crew>=0&&crew<64){
  basic=crewData[crew*CREWDATASIZE+CREWDATA_SKILL1];
  if(skill<0||SkillKind(skill)!=CREWBULLET)skill=basic;
 }
 const bool ranged=skill>=0&&SkillKind(skill)==CREWBULLET;
 if(!ranged&&target->x>.77f)return;
 DefenseBullet p;p.target=target->id;p.crew=crew;p.damage=shot.damage;p.ranged=ranged;p.impact=combatImpactKind(b);
 p.x=crew>=0&&crew<64&&deckCrewPositionKnown[crew]?deckCrewX[crew]:(float)allyBodyX;
 p.y=layout().ground+46*DX/640.f;
 if(ranged){
  defenseCreateBullet(p.native,skill);
 }
 defenseBullets.push_back(p);++defenseAutoShots;if(ranged)++defenseRangedShots;if(crew>=0&&crew<64)defenseSwing[crew]=.3f;
}
void defenseTick(float dt){
 if(entering()||introActive()||startEventActive()||defense.won)return;
 for(auto& age:defenseSwing)age=std::max(0.f,age-dt);
 defense.armor=stats.heroArmor;
 for(int i=0;i<(int)run.board.size();++i)if(DefensiveGear(run.board[i].family)&&run.fits(run.board[i],i))defense.armor+=run.armorOf(run.board[i],stats);
 const long long previous=defense.hp;
 defense.advance(dt,stageEnemyNpc(std::min(14,defense.wave*4+defense.totalSpawned%3)));
 if(defense.hp<previous){allyFlash=10;cuteAllyAge=0;cuteHitBurst(allyBodyX,allyBodyY,0xFFB18D,.85f);PlayMusic(M_BANG);}
 if(defense.regen>=3.5f){
  defense.regen-=3.5f;
  // Landing plans contain a Run snapshot; do not inject resources into an
  // in-flight plan that would overwrite them on its final animation frame.
  if(animation==0&&!spinFlying()&&!automaticMerge.active()){
   ++defenseRegens;run.spins=std::min(8,run.spins+1);run.battleEnergy=std::min(5,run.battleEnergy+1);heartDisplay=run.battleEnergy;
  }else defense.regen=3.5f;
 }
 defenseSync();if(run.lost)return;
 for(auto& p:defenseBullets){
  auto* target=defense.find(p.target);if(!target){target=defense.front();if(target)p.target=target->id;}
  if(!target){p.life=10;continue;}
  p.life+=dt;const float tx=target->x*DX,ty=layout().ground+46*DX/640.f;
  const float dx=tx-p.x,dy=ty-p.y,distance=std::sqrt(dx*dx+dy*dy),speed=430*DX/640.f;
  if((p.ranged&&distance<=speed*dt)||(!p.ranged&&p.life>=.22f)){
   defenseHit(target->id,p.damage,p.impact);p.life=10;
  }else if(p.ranged){p.x+=dx/std::max(1.f,distance)*speed*dt;p.y+=dy/std::max(1.f,distance)*speed*dt;}
 }
 defenseBullets.erase(std::remove_if(defenseBullets.begin(),defenseBullets.end(),[](const DefenseBullet& p){return p.life>=4;}),defenseBullets.end());
 if(defenseCasting){
  run.shots.assign(1,defenseShot);
  {
   const int before=action.time.elapsed;action.time.advance();advanceNativeSkillObjects();
   for(int i=action.contactIndex;i<(int)action.contacts.size()&&action.contacts[i]<=action.time.elapsed;++i){
    if(action.contacts[i]<=before)continue;
    if(action.visual.utility()){
     applySkillUtility();defense.hp=run.lives;
    }else if(auto* target=defense.front()){
     defenseHit(target->id,CombatSkill::share(defenseShot.damage,i,(int)action.contacts.size()),combatImpactKind(defenseShot.block,true));
     if(i==0)cuteCamera(.032f,(allyBodyX+target->x*DX)*.5f,layout().ground+55*DX/640.f);
    }
    action.contactIndex=i+1;
   }
   if(action.time.finished()||!defense.front()){defenseCasting=false;action=CombatAction();}
  }
 }
 for(auto& cd:defenseCooldown)cd.second=std::max(0.f,cd.second-dt);
 if(defense.front()){
  Effects effects;std::map<int,int> copies;std::vector<std::pair<long long,Shot>> dueCasters;
  for(const auto& b:run.ordered()){
   if(b.family>=Roles||b.crew<0||b.crew>=64)continue;
   int index=-1;for(int k=0;k<(int)run.board.size();++k)if(run.board[k].x==b.x&&run.board[k].y==b.y&&run.board[k].crew==b.crew){index=k;break;}
   if(index<0||!run.fits(b,index))continue;
   const int group=b.crew*16+b.level;const long long key=(long long)group*64+copies[group]++;
   Shot shot=run.evaluate(b,stats,effects);
   float& cooldown=defenseCooldown[key];if(cooldown>0)continue;
   const int skill=actionSkill(b),kind=skill>=0?SkillKind(skill):-1;
   if(kind==HEROSKILL||kind==SUMMONHERO){
    shot.damage=std::max(shot.damage,std::max(1LL,stats.crew[b.crew].power));dueCasters.push_back({key,shot});
   }else{
    if(shot.damage>0)defenseShoot(shot);cooldown=1.15f;
   }
  }
  if(!defenseCasting&&!dueCasters.empty()){
   std::sort(dueCasters.begin(),dueCasters.end(),[](const std::pair<long long,Shot>& a,const std::pair<long long,Shot>& b){return a.first<b.first;});
   auto chosen=dueCasters.begin();for(auto it=dueCasters.begin();it!=dueCasters.end();++it)if(it->first>defenseLastCaster){chosen=it;break;}
   defenseCast(chosen->second);defenseCooldown[chosen->first]=5.f;defenseLastCaster=chosen->first;
  }
  defenseHeroAuto-=dt;
  if(defenseHeroAuto<=0){
   Shot shot;shot.block.family=Sword;shot.block.level=1;shot.damage=std::max(1LL,stats.weapon);
   Effects gearEffects;for(const auto& gear:run.board)if(gear.family==Sword&&run.fits(gear,(int)(&gear-run.board.data())))shot.damage+=run.evaluate(gear,stats,gearEffects).damage;
   defenseShoot(shot);defenseHeroAuto=1.4f;
  }
 }
 defenseSync();
}
bool defenseCommand(bool cannon){
 if(defense.won||run.lost||!defense.front())return false;
 if(cannon){
  if(defense.cannon>0||run.battleEnergy<=0){message=u8"\ub300\ud3ec \ucda9\uc804 \uc911";messageTime=1.5f;return false;}
  --run.battleEnergy;heartDisplay=run.battleEnergy;defense.cannon=8.f;
  const auto muzzle=cannonMuzzle(layout(),std::max(0,std::min(18,run.stage)),false,0);
  for(const auto& e:defense.enemies)if(e.hp>0){
   DefenseBullet p;p.target=e.id;p.damage=cannonShell();p.x=muzzle.x;p.y=muzzle.y;p.ranged=true;
   // The existing crew bullet constructor supplies the native icon/animation.
   defenseCreateBullet(p.native,NPC_CAPTAIN_SKILL1);defenseBullets.push_back(p);
  }
  cuteCamera(.045f,(float)DX*.6f,layout().ground+55*DX/640.f);PlayMusic(M_GUNSTRONG);return true;
 }
 if(defense.hero>0||defenseCasting){message=u8"\ud788\uc5b4\ub85c \uc2a4\ud0ac \ucda9\uc804 \uc911";messageTime=1.5f;return false;}
 Shot shot;shot.block.family=Sword;shot.block.level=1;shot.damage=std::max(stats.weapon*3,run.preview(stats));
 defenseCast(shot,hero.type==ROBIN?18:hero.type==DIANA?48:79);defense.hero=6.f;return true;
}
int defenseCrewMotion(int crew,int cmf){
 if(crew<0||crew>=64||defenseSwing[crew]<=0)return -1;
 const short* poses=cmf_status_data[cmf][2];if(!poses||poses[0]<=0)return -1;
 const int motion=poses[2+std::min((int)poses[0]-1,(int)((.3f-defenseSwing[crew])*60)/3)];
 return motion>=0&&motion<cmf_m_cnt[cmf]?motion:-1;
}
void defenseDrawEnemies(const Layout& l){
 auto* front=defense.front();const float s=l.scale;
 for(auto it=defense.enemies.rbegin();it!=defense.enemies.rend();++it){
  const auto& e=*it;if(e.hp<=0)continue;const int cmf=enemyData[e.npc*ENEMYDATASIZE+ENEMYDATA_CMF];
  if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  int motion=crewPos[e.npc*5]+(ticks/6)%std::max(1,(int)crewPos[e.npc*5+1]);
  const int status=e.x>.661f?1:2;
  if(status<MAXSTATUS){const short* poses=cmf_status_data[cmf][status];if(poses&&poses[0]>0)motion=poses[2+(ticks/5)%poses[0]];}
  if(motion<0||motion>=cmf_m_cnt[cmf])motion=crewPos[e.npc*5];
  const auto* bounds=cmfMotionImgSize[cmf]+motion*4;const float z=std::min(1.15f*s,115*s/std::max(1,(int)bounds[3]));
  const int x=(int)(e.x*DX+(bounds[0]+bounds[2]*.5f)*z+(e.hit>0?std::sin(e.hit*25)*3*s:0));
  const int y=l.ground+12*s;
  if(e.hit>0)SetColor(0xFFE1BC);
  DrawCmfDetailShadow(cmf,motion,x,y,LEFT,z);SetColor(0);
  const int top=std::min(DY-180*s,y+std::max(35.f,bounds[3]*z)+12*s);
  mergeRect((int)(e.x*DX-25*s),top,50*s,5*s,0x1E1724);
  mergeRect((int)(e.x*DX-25*s),top,std::max(1,(int)(50*s*e.hp/e.maxHp)),4*s,0xE77E92);
  if(front&&e.id==front->id){
   enemyBodyX=e.x*DX;enemyBodyY=y+40*s;enemyBodyKnown=true;monsterDrawn=true;
   monsterDrawOrder=++objectDrawOrder;renderedEnemyX=x;renderedEnemyMotion=motion;renderedEnemyDir=LEFT;
  }
 }
}
void defenseDrawEffects(const Layout& l){
 for(const auto& p:defenseBullets)if(p.ranged){
  if(!sprite[CREWBULLET_IMG])LoadImg(CREWBULLET_IMG);
  DrawCrewBulletAni(p.native.icon,(int)p.x,(int)p.y,std::max(.6f,p.native.zoom)*l.scale,GetCrewBulletAni(p.native.icon),(int)(p.life*60),RIGHT);
 }
 if(defense.won){panel({DX/2-(int)(125*l.scale),l.ground+(int)(180*l.scale),(int)(250*l.scale),(int)(52*l.scale)},0x12332D,0x91E6B0);label(u8"\ubc29\uc5b4 \uc131\uacf5!",DX/2,l.ground+(int)(168*l.scale),.9f,0xB4FFCC);}
}
void defenseHud(const Layout& l){
 char text[160];std::snprintf(text,sizeof(text),u8"DEFENSE  %d / 3    %02d:%02d",defense.wave+1,(int)defense.time/60,(int)defense.time%60);
 label(text,DX/2,DY-(int)(30*l.scale),.55f,0xFFE9B3);
 std::snprintf(text,sizeof(text),u8"\uaca9\ud30c %d / \uc801 %d / \ub300\ud3ec %.0f\ucd08",defense.kills,(int)defense.enemies.size(),std::ceil(defense.cannon));
 label(text,DX/2,DY-(int)(65*l.scale),.4f,0x9FE4CD);
}

void defenseReview(const Layout& l);
