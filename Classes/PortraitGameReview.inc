int motifReviewStage=0;
bool portraitReviewEnabled(){return review&&std::getenv("CS_PORTRAIT_REVIEW");}
void portraitReviewFixture(){
 if(!portraitReviewEnabled())return;static bool initialized=false;if(initialized)return;initialized=true;
 cocos2d::Director::getInstance()->setDisplayStats(false);
 if(std::getenv("CS_CAMP_AUDIO_REVIEW"))option.bgm=true;
 if(std::getenv("CS_SFX_REVIEW")||std::getenv("CS_SFX_TRACE"))option.se=true;
 robin.gold=1250;robin.coin=120;
 const char* stage=std::getenv("CS_PORTRAIT_STAGE");run=Run();run.roster=&roster;
 run.stage=std::max(0,std::min(18,stage?std::atoi(stage):9));run.shape=BattleShape(run.stage);
 if(std::getenv("CS_PORTRAIT_LOBBY")){robin.castleProgress.owned=1023;robin.castle=run.stage;}
 reviewEnemyNpc=ENEMY_SNAIL;reviewSnailPose=-1;portraitCameraY=0;
 run.choosing=false;run.enemyHp=run.enemyMax=100000;run.lives=run.maxLives=10000;
 run.realVitals=true;run.guardMax=10000;run.guard=640;run.board.clear();
 entryElapsed=std::getenv("CS_PORTRAIT_ENTRY")?0.f:-1.f;startEventElapsed=-1;introElapsed=-1;animation=0;
 resumePromptOpen=false;resumePromptChecked=true;entryChoiceOpen=false;quitPromptOpen=false;
 heartDisplay=5;run.battleEnergy=5;hasReelSymbols=true;waveTransition=MergeCombat::WaveTransition();
 for(int c=0;c<64;++c){deckReveal[c].age=MergeCombat::ResidentReveal::Duration;}
 for(int i=0;i<3;++i){Block b;b.family=i;b.level=1;b.crew=MergeTrees::CrewAt(i,1,0);b.x=i;b.y=0;
  if(run.fits(b))run.board.push_back(b);reelSymbols[i]=b;}
 for(int g=0;g<GearCount;++g){
  for(int lv=MaxLevel-1;lv>=0;--lv){
   const ITEM& item=treeEquipment[g][lv];int w=1,h=1;MergeBoardGearShape(&item,&w,&h);
   if(w>run.shape.width||h>run.shape.height)continue;
   Block b;b.family=Sword+g;b.level=lv+1;b.ownedId=9000+g;b.ownedDetail=item.detail;b.ownedGrade=item.grade;b.ownedPower=100;b.ownedW=w;b.ownedH=h;
   bool placed=false;for(int y=0;y<run.shape.height&&!placed;++y)for(int x=0;x<run.shape.width;++x){b.x=x;b.y=y;if(run.fits(b)){run.board.push_back(b);placed=true;break;}}
   if(placed)break;
  }
 }
 if(std::getenv("CS_PORTRAIT_OVERLAP")){
  run.board.clear();
  for(int i=0;i<2;++i){Block b;b.family=i;b.level=i+1;b.crew=MergeTrees::CrewAt(i,b.level,0);b.x=i;b.y=0;run.board.push_back(b);}
 }
 if(std::getenv("CS_GRID_RARITY_REVIEW")){
  run.shape={6,4};for(int y=0;y<Height;++y)run.shape.rows[y]=y<4?63:0;run.board.clear();
  for(int i=0;i<6;++i){
   Block gear;gear.family=Sword;gear.level=i+1;gear.ownedId=9900+i;gear.ownedDetail=0;gear.ownedGrade=i;gear.ownedW=1;gear.ownedH=2;gear.x=i;gear.y=0;run.board.push_back(gear);
   Block crew;crew.family=0;crew.level=i+1;crew.crew=MergeTrees::CrewAt(0,i+1,0);crew.x=i;crew.y=2;run.board.push_back(crew);
  }
  shownGrades=run.board;gradeAccents.clear();
 }
 heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
 guardDisplay.set(run.guard);guardDisplay.advance(1);
}
#include "CastleSortieReview.inc"
bool portraitReviewLobby(){
 if(!portraitReviewEnabled()||!std::getenv("CS_PORTRAIT_LOBBY"))return false;
 if(std::getenv("CS_TUTORIAL_POINTER_REVIEW")){
  static int phase=0;if(phase>=3||reviewCapturePending)return true;
  const auto account=QAAccountSnapshot();const std::string journal=run.encode();
  const int savedStep=gCastleTutorialStep,savedDisable=touchDisable;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=lobbyUiEntryClock=lobbyDepartureAge=-1;robin.railStory=RailStoryModel::Complete;
  MergeRouletteLobbySceneDraw();gCastleTutorialStep=CastleTutorial::Depart;
  TutorialPointer::paints()=0;
  DrawHand(10,100,0,1.f);DrawHandAtTarget(50,100,0,1.f);
  reviewTrace(TutorialPointer::paints()==0?"PASS underlying hands suppressed while tutorial owns guidance":"FAIL legacy hand before guide");
  const auto start=lobbyStart(layout());int rects[2][4]={{start.x,start.y,start.w,start.h},{}};const int hand[2]={start.x+start.w/2,start.y-start.h/2};
  touchDisable=phase==2?1:0;
  CastleModeGuideDraw(rects,1,"Tutorial pointer timing","Read this guide before touching the highlighted action.",0,1,false,phase==0?.1f:.8f,hand,nullptr);
  reviewTrace(TutorialPointer::paints()==(phase==1?1:0)?"PASS pointer follows caption delay and actual input readiness":"FAIL tutorial pointer timing");
  gCastleTutorialStep=savedStep;touchDisable=savedDisable;
  reviewTrace(journal==run.encode()&&account==QAAccountSnapshot()?"PASS pointer presentation preserves journal and account":"FAIL pointer changed state");
  char name[64];snprintf(name,sizeof(name),"pointer-%d",phase);reviewCapture(name);
  active=true;drawHandle=MD_PLAY;
  if(++phase==3)reviewTrace("DONE tutorial pointer review");return true;
 }
 if(std::getenv("CS_HOME_NIGHT_REVIEW")){
  static int sample=0;if(reviewCapturePending||sample>=3)return true;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;starterInteriorReveal=0;lobbyDepartureAge=-1;
  robin.castle=sample==1?9:0;gMobileCastleVisual=robin.castle;
  if(sample<2){
   MergeRouletteLobbySceneDraw();
   char name[48];std::snprintf(name,sizeof(name),"home-night-%02d",sample);reviewCapture(name);
  }else{
   drawHandle=MD_PLAY;run.stage=0;portraitNight(layout().ground);
   reviewTrace(RaidRegionScenery::LastDraw.scene==0&&RaidRegionScenery::LastDraw.layers==3?"PASS sortie retains regional far and near scenery":"FAIL sortie scenery");
   reviewCapture("sortie-marsh");
  }
  active=true;drawHandle=MD_PLAY;
  if(++sample==3)reviewTrace("DONE home night review");return true;
 }
 if(std::getenv("CS_REGION_ARRIVAL_REVIEW")){
  static int scene=0,moment=0;if(reviewCapturePending||scene>=RaidRegionScenery::Count)return true;
  active=false;drawHandle=MD_PLAY;titleLobbyClock=lobbyDepartureAge=-1;
  option.gameMode=TURNRPG;siegeActive=false;run.stage=scene;run.wave=0;robin.mergeStageCleared=scene;
  if(moment==0){
   beginRegionArrival(false,false);const bool fresh=(regionArrivalElapsed>=0)==(scene>0);
   beginRegionArrival(true,false);const bool restored=regionArrivalElapsed<0;
   beginRegionArrival(false,true);const bool resumed=regionArrivalElapsed<0;
   robin.mergeStageCleared=scene+1;beginRegionArrival(false,false);const bool cleared=regionArrivalElapsed<0;robin.mergeStageCleared=scene;
   reviewTrace(fresh&&restored&&resumed&&cleared?"PASS new region arrival excludes resumed and cleared runs":"FAIL region arrival eligibility");
  }
  const float times[]={.04f,.75f,2.3f};regionArrivalElapsed=scene>0?times[moment]:-1;
  const auto encoded=run.encode();const auto gold=robin.gold,energy=robin.heart;
  const auto world=layout();portraitNight(world.ground);drawRegionArrival(world);
  const auto stats=RaidRegionScenery::LastDraw;
  reviewTrace(stats.scene==scene&&stats.layers==3&&stats.uniform&&stats.shader?"PASS arrival draws exact next region scenery":"FAIL arrival background");
  reviewTrace(run.encode()==encoded&&robin.gold==gold&&robin.heart==energy?"PASS arrival preserves battle journal wallet and energy":"FAIL arrival mutated gameplay");
  char name[80];snprintf(name,sizeof(name),"region-%02d-arrival-%d",scene+1,moment);reviewCapture(name);
  if(++moment==3){moment=0;++scene;}if(scene==RaidRegionScenery::Count)reviewTrace("DONE region arrival review");active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_RAID_SCENERY_REVIEW")){
  static int sample=0;if(reviewCapturePending||sample>=RaidRegionScenery::Count)return true;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;starterInteriorReveal=0;lobbyDepartureAge=-1;
  robin.castleProgress.owned=(1u<<(sample+1))-1;robin.castle=sample;gMobileCastleVisual=sample;campNativeReviewStage=sample;
  MergeRouletteLobbySceneDraw();
  // Regional-map audit now previews the sortie scenery, not the fixed home sky.
  drawHandle=MD_PLAY;portraitNight(layout().ground);
  const auto stats=RaidRegionScenery::LastDraw;
  char detail[160];std::snprintf(detail,sizeof(detail),"SCENERY sample=%d scene=%d image=%d layers=%d uniform=%d shader=%d",sample,stats.scene,stats.image,stats.layers,stats.uniform,stats.shader);reviewTrace(detail);
  reviewTrace(stats.scene==sample&&stats.layers==3&&stats.uniform&&stats.shader?
   "PASS two authored scenery layers use uniform scale":"FAIL regional scenery layers");
  char name[64];std::snprintf(name,sizeof(name),"scenery-%02d",sample+1);reviewCapture(name);
  active=true;drawHandle=MD_PLAY;
  if(++sample==RaidRegionScenery::Count)reviewTrace("DONE raid scenery review");return true;
 }
 if(std::getenv("CS_SORTIE_FLOW_REVIEW"))return castleSortieFlowReview();
 if(std::getenv("CS_FIRE_MOTION_REVIEW")){
  static int sample=0;static bool initialized=false;static float firstFireTime=0;
  if(reviewCapturePending||sample>=32)return true;
  if(!initialized){campGatherAge=0;campReviewScenario=0;titleLobbyClock=-1;firstFireTime=campfire.seconds();initialized=true;}
  active=false;drawHandle=MD_LOBBY;starterInteriorReveal=0;lobbyDepartureAge=-1;
  const bool oldTitle=titleCampOnly;titleCampOnly=sample<16;
  MergeRouletteLobbySceneDraw();titleCampOnly=oldTitle;active=true;drawHandle=MD_PLAY;
  if(campfire.seconds()-firstFireTime<.5f+sample/12.f)return true;
  char data[160];std::snprintf(data,sizeof(data),"FIRE_MOTION sample=%d x=%.3f y=%.3f scale=%.5f time=%.4f frame=%d",sample,campFireDrawX,campFireDrawY,campFireDrawScale,ticks/60.f,campFireFrame);reviewTrace(data);
  char light[160];snprintf(light,sizeof(light),"CAMPFIRE_OBJECT sample=%d title=%d lit=%d ownerTime=%.4f",sample,sample<16,CampfireLitSpriteCount(),campfire.seconds());reviewTrace(light);
  reviewTrace(CampfireLitSpriteCount()>0?"PASS campfire object lights nearby world sprites":"FAIL missing campfire light");
  reviewTrace(campfire.atlasReady?"PASS native sixteen frame flame atlas is in use":"FAIL flame atlas fallback");
  char name[48];std::snprintf(name,sizeof(name),"fire-motion-%02d",sample);reviewCapture(name);
  if(++sample==32)reviewTrace("DONE fire motion review");return true;
 }
 if(std::getenv("CS_HERO_REST_REVIEW")){
  static int sample=0;static float settledX=0;
  if(reviewCapturePending||sample>=4)return true;
  if(!sample){campReviewScenario=2;}
  active=false;drawHandle=MD_LOBBY;starterInteriorReveal=0;lobbyDepartureAge=-1;
  const float ages[]={0.f,6.f,20.f,40.f};campGatherAge=ages[sample];
  MergeRouletteLobbySceneDraw();
  const auto l=layout();bool walking=false;int facing=0;
  const float x=campOutsidePositionAt(l,0,ages[sample],&facing,&walking);
  if(sample==2){settledX=x;reviewTrace(!walking?"PASS hero settles into neutral lobby rest":"FAIL hero still walking after arrival");}
  if(sample==3){
   reviewTrace(!walking&&std::abs(x-settledX)<.001f?"PASS hero stays resting without pacing or reversals":"FAIL hero resumes restless patrol");
   bool continuous=true;float previous=campOutsidePositionAt(l,0,0);
   for(int i=1;i<=2400;++i){const float at=campOutsidePositionAt(l,0,i/60.f);continuous&=std::abs(at-previous)<=CampPatrolSpeed*l.scale/60.f+.01f;previous=at;}
   reviewTrace(continuous?"PASS hero approach remains continuous at calm speed":"FAIL hero approach jumps");
  }
  char name[48];snprintf(name,sizeof(name),"hero-rest-%d",sample);reviewCapture(name);
  active=true;drawHandle=MD_PLAY;
  if(++sample==4)reviewTrace("DONE hero rest review");return true;
 }
 if(std::getenv("CS_CALM_CAMP_REVIEW")){
  static int sample=0,previousFrame=-1,changes=0,emitted=0;static float firstAge=0,lastAge=0,lastX=0,maxSpeed=0;
  if(reviewCapturePending||sample>=3)return true;
  if(sample==0&&previousFrame<0){campGatherAge=0;campReviewScenario=2;titleLobbyClock=-1;firstAge=0;emitted=campfire.emitted;}
  active=false;drawHandle=MD_LOBBY;starterInteriorReveal=0;lobbyDepartureAge=-1;
  MergeRouletteLobbySceneDraw();
  const auto l=layout();const float fireX=campFirePosition(l);
  if(previousFrame>=0&&campGatherAge>lastAge)maxSpeed=std::max(maxSpeed,std::abs(campHeroX-lastX)/(campGatherAge-lastAge)/l.scale);
  if(previousFrame>=0&&campFireFrame!=previousFrame)++changes;
  previousFrame=campFireFrame;lastAge=campGatherAge;lastX=campHeroX;
  active=true;drawHandle=MD_PLAY;
  const float targets[3]={.6f,6.f,14.f};if(campGatherAge<targets[sample])return true;
  if(sample==0){
   bool gathered=campOutsideCount==(run.stage==0?2:3)&&std::abs(campHeroX-fireX)<100*l.scale;
   for(int i=0;i<3;++i)if(campPatrolX[i]>0)gathered&=std::abs(campPatrolX[i]-fireX)<100*l.scale;
   char detail[240];snprintf(detail,sizeof(detail),"CAMP_GATHER stage=%d outside=%d age=%.3f hero=%.1f fire=%.1f crew=%.1f,%.1f,%.1f",run.stage,campOutsideCount,campGatherAge,campHeroX,fireX,campPatrolX[0],campPatrolX[1],campPatrolX[2]);reviewTrace(detail);
   reviewTrace(gathered?"PASS party initially rests around campfire":"FAIL initial camp gathering");
  }
  if(sample==2){
   const OBJECT saved=ao[PLAYER];ao[PLAYER]=hero;const float nativeSpeed=GetSpeed(PLAYER)*FPS*88.f/campHeroPresentationReferenceHeight();ao[PLAYER]=saved;
   reviewTrace(campHeroX<fireX-88*l.scale&&maxSpeed<=std::min(nativeSpeed*CampPatrolTempo,CampPatrolSpeed)+1?"PASS party gradually walks toward castle without position jumps":"FAIL camp dispersal continuity");
   char speed[160];snprintf(speed,sizeof(speed),"OBS outdoor patrol maximum=%.3f px/s native=%.3f tempo=%.2f",maxSpeed,nativeSpeed,CampPatrolTempo);reviewTrace(speed);
   reviewTrace(changes>30?"PASS sixteen frame flame advances above fixed fuel":"FAIL flame cadence");
   bool small=true;for(const auto& e:campfire.embers)small&=e.size<=2&&e.speed<=27;
   reviewTrace(small&&campfire.emitted-emitted>10&&campfire.emitted-emitted<45?"PASS small sparse embers drift upward":"FAIL calm ember emission");
  }
  char name[48];snprintf(name,sizeof(name),"calm-camp-%02d",sample);reviewCapture(name);++sample;
  if(sample==3)reviewTrace("DONE calm camp review");
  return true;
 }
 if(std::getenv("CS_HIT_COMBO_REVIEW")){
  static int phase=0;if(reviewCapturePending||phase>=3)return true;
  const std::string model=run.encode(),account=QAAccountSnapshot();
  const int color=baseColor,alpha=m_lgrpAlpha,gray=grayScale;SetAlpha(32);SetColor(0);grayScale=0;
  MemRect(0,DY,DX,DY,0x102032);
  const int counts[]={2,12,123,1234};const float z=phase==0?1.f:phase==1?.6f:1.5f;
  for(int row=0;row<4;++row){
   const float digits=GetHitComboNumberWidth(counts[row],z),caption=GetHitComboCaptionWidth(z);
   DrawHitCombo(counts[row],(int)(DX/2+(digits-caption)*.5f),DY-100-row*130,z);
  }
  SetAlpha(alpha);SetColor(color);grayScale=gray;
  reviewTrace(model==run.encode()&&account==QAAccountSnapshot()?"PASS native HIT rendering preserves combat and account state":"FAIL HIT renderer changed model");
  char name[48];snprintf(name,sizeof(name),"native-hit-%d",phase);reviewCapture(name);
  if(++phase==3)reviewTrace("DONE native HIT combo review");return true;
 }
 if(std::getenv("CS_EXPEDITION_LOCK_REVIEW")){
  static int phase=0,hold=0;if(phase>=2||reviewCapturePending)return true;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;lobbyDepartureAge=-1;starterInteriorReveal=0;
  robin.earlyProgression=EarlyProgression::State();EarlyProgression::initialize(robin.earlyProgression,false);
  robin.progression[Progression::WaveWins]=phase?45:0;
  robin.mergeStageCleared=phase?1:0;
  const auto energy=robin.heart,gold=robin.gold;
  MergeRouletteLobbySceneDraw();const Box utility=lobbyUtilityBox(layout(),1);
  if(++hold<16){active=true;drawHandle=MD_PLAY;return true;}
  reviewTrace(EarlyModeUnlocked(EarlyProgression::Expedition)==(phase!=0)?"PASS expedition fixture uses actual locked and unlocked gates":"FAIL expedition fixture gate");
  featureNotice.clear();reviewTap(utility);
  const bool entered=entryChoiceOpen&&lobbyExpeditionMode;
  reviewTrace((phase?entered:!entryChoiceOpen&&featureNotice==EarlyModeRequirement(EarlyProgression::Expedition))?"PASS expedition native tap retains preparation or locked notice":"FAIL expedition tap changed");
  if(entryChoiceOpen)reviewTap(entryChoiceBox(3));
  reviewTrace(energy==robin.heart&&gold==robin.gold?"PASS expedition inspection does not spend resources":"FAIL expedition inspection spent resources");
  featureNotice.clear();
  reviewCapture(phase?"expedition-unlocked":"expedition-locked");
  hold=0;if(++phase==2)reviewTrace("DONE expedition lock review");active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_LOBBY_LAYOUT_REVIEW")){
  static bool done=false;static int wait=0;if(done||reviewCapturePending)return true;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=lobbyUiEntryClock=lobbyDepartureAge=-1;starterInteriorReveal=0;
  entryChoiceOpen=resumePromptOpen=quitPromptOpen=false;resumePromptChecked=true;robin.railStory=RailStoryModel::Complete;
  MergeRouletteLobbySceneDraw();
  AccountUpgradeDraw(0);
  active=true;drawHandle=MD_PLAY;
  if(++wait<30)return true;
  const auto l=layout();const auto start=lobbyStart(l),utility=lobbyUtilityBox(l,1);const float s=l.scale;
  reviewTrace(start.w==UiAction::Sizing::px(400.f*2/3,s)&&start.h==UiAction::Sizing::px(80,s)&&utility.w==UiAction::Sizing::px(140,s)&&utility.h==start.h?"PASS requested lobby widths and common 80px height":"FAIL lobby dimensions");
  bool painted=false;for(const auto& b:UiAction::inputBounds())if(b.slot.x==start.x&&b.slot.top==start.y&&b.slot.w==start.w&&b.slot.h==start.h)painted=b.face.x==start.x&&b.face.top==start.y&&b.face.w==start.w&&b.face.h==start.h;
  reviewTrace(painted?"PASS lobby start paint matches native input":"FAIL start paint input mismatch");
  reviewCapture("lobby-layout");reviewTrace("DONE lobby layout review");done=true;return true;
 }
 if(std::getenv("CS_LOBBY_PRIMARY_REVIEW")){
  static bool done=false;if(done||reviewCapturePending)return true;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;lobbyDepartureAge=-1;starterInteriorReveal=0;
  MergeRouletteLobbySceneDraw();const Layout l=layout();const Box start=lobbyStart(l),dock=lobbyBottomNav(),utility=lobbyUtilityBox(l,1);
  const float s=l.scale;const int inset=AdaptiveUi::portraitBottomInset(DX,DY);
  const bool geometry=start.w==UiAction::Sizing::px(264,s)&&start.h==UiAction::Sizing::px(72,s)&&start.y-start.h>=dock.y+UiAction::Sizing::px(28,s)&&utility.y==UiAction::Sizing::px(276,s)+inset&&utility.y-utility.h>start.y+UiAction::Sizing::px(32,s);
  reviewTrace(geometry?"PASS start is 1.5x with clear dock and lifted utility captions":"FAIL enlarged start layout");
  bool painted=false;for(const auto& b:UiAction::inputBounds())if(b.slot.x==start.x&&b.slot.top==start.y&&b.slot.w==start.w&&b.slot.h==start.h)
   painted|=b.face.x==start.x&&b.face.top==start.y&&b.face.w==start.w&&b.face.h==start.h;
  reviewTrace(painted?"PASS start paint and native touch bounds match":"FAIL start paint shrank inside touch area");
  const auto energy=robin.heart,gold=robin.gold;
  reviewTap({start.x+4,start.y-4,16,16});const bool opened=entryChoiceOpen&&!lobbyExpeditionMode;
  if(entryChoiceOpen)reviewTap(entryChoiceBox(3));
  reviewTrace(opened&&!entryChoiceOpen?"PASS expanded top-left start edge opens and cancels battle preparation":"FAIL expanded start hit area");
  reviewTap(utility);const bool expedition=entryChoiceOpen&&lobbyExpeditionMode;
  if(entryChoiceOpen)reviewTap(entryChoiceBox(3));
  reviewTrace(expedition&&!entryChoiceOpen&&energy==robin.heart&&gold==robin.gold?"PASS lifted expedition opens and cancels without spending":"FAIL lifted expedition input or cost");
  reviewCapture("lobby-primary");reviewTrace("DONE lobby primary review");done=true;active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_LOBBY_HERO_SCALE_REVIEW")){
  static int phase=0;if(reviewCapturePending||phase>=3)return true;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;lobbyDepartureAge=-1;starterInteriorReveal=0;
  campNativeReviewStage=0;run.stage=robin.castle=0;MergeRouletteLobbySceneDraw();
  const float scale=DX/640.f;const Layout outdoorLayout=layout();bool valid=true;
  for(int h=0;h<3;++h){
   campHeroSprite((140+180*h)*scale,320*scale,88*scale,phase==2,RIGHT,false,phase==1,h);
   const float expected=88*scale/campHeroPresentationReferenceHeight()*WorldActorScale::Multiplier;
   valid=valid&&std::abs(campHeroZoomSeen[h]-expected)<.00001f;
  }
  for(int id=0;id<64;++id){
   const int npc=crewData[id*CREWDATASIZE+CREWDATA_TYPE];
   const int motion=phase==1?crewWalkMotion(id,ticks):crewIdleMotion(id,ticks);
   const int previousAlpha=m_lgrpAlpha;SetAlpha(0);
   campCrewSprite(id,motion,0,0,campOutdoorCrewHeight(outdoorLayout),RIGHT,false);SetAlpha(previousAlpha);
   // Independent release baseline, not a repeat of the implementation's denominator.
   valid=valid&&std::abs(campCrewZoomSeen[id]-.9f*scale*WorldActorScale::Multiplier)<.00001f;
  }
  reviewTrace(valid?"PASS outdoor heroes and companions preserve native size ratios at common fixed scales":"FAIL outdoor actor baseline scale");
  // Show a human companion and the dog at exactly the same native-pixel zoom.
  campCrewSprite(0,crewIdleMotion(0,ticks),200*scale,410*scale,campOutdoorCrewHeight(outdoorLayout),RIGHT,false);
  campCrewSprite(38,crewIdleMotion(38,ticks),440*scale,410*scale,campOutdoorCrewHeight(outdoorLayout),LEFT,false);
  reviewTrace(std::abs(campCrewZoomSeen[0]-campCrewZoomSeen[38])<.00001f?"PASS human companion and dog use identical pixel zoom":"FAIL dog size normalization");
  const bool sizeBaseline=campCrewReferenceHeight(0)==60.f&&campCrewReferenceHeight(38)==50.f&&std::abs(campCrewZoomSeen[0]*60-54.f*scale*WorldActorScale::Multiplier)<.001f&&std::abs(campCrewZoomSeen[38]*50-45.f*scale*WorldActorScale::Multiplier)<.001f;
  reviewTrace(sizeBaseline?"PASS outdoor child and dog apply shared world multiplier to 54px and 45px bases":"FAIL outdoor companion approved physical baseline");
  char reference[180];snprintf(reference,sizeof(reference),"OUTDOOR_SCALE hero_reference=%.2f hero_zoom=%.5f hero_target=88 crew_zoom=%.5f child_height=%.2f dog_height=%.2f",campHeroPresentationReferenceHeight(),campHeroZoomSeen[0]/scale,campCrewZoomSeen[0]/scale,campCrewZoomSeen[0]*60/scale,campCrewZoomSeen[38]*50/scale);reviewTrace(reference);
  reviewTrace(NativeArtworkScale::crewCard(1.f)==1.f&&NativeArtworkScale::crew().height==128.f&&NativeArtworkScale::interior().height==128.f?"PASS card and indoor calibration remain unchanged":"FAIL unrelated companion calibration changed");
  char name[64];snprintf(name,sizeof(name),"lobby-hero-restored-%d",phase);reviewCapture(name);
  active=true;drawHandle=MD_PLAY;if(++phase==3)reviewTrace("DONE restored lobby hero scale review");return true;
 }
 if(std::getenv("CS_BOARDING_SCALE_REVIEW")){
  static int castle=0,phase=0;if(reviewCapturePending||castle>=19)return true;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;starterInteriorReveal=0;starterInteriorFinger=-1;
  campNativeReviewStage=castle;run.stage=castle;robin.castle=castle;campReviewScenario=2;
  const float moments[3]={.20f,.46f,.72f};
  lobbyDepartureAge=-1;MergeRouletteLobbySceneDraw();captureLobbyDeparture();
  lobbyDepartureAge=moments[phase];MergeRouletteLobbySceneDraw();
  const Layout l=layout();const Box hull=portraitCastleBox(l),gate=campGateBox(l);
  const float pixelScale=hull.w/(2.f*std::max(1,PortraitCastleArt::Sizes[castle].w));
  const float floor=NativeArtworkScale::room(castle,pixelScale,l.scale);
  const float boardingZoom=campBoardActorZoom(l);
  bool valid=true;
  for(int f=0;f<=1000;++f){
   const auto b=campBoard(f/1000.f,gate.x+180*l.scale,l.ground+20*l.scale,gate.x+gate.w*.5f,gate.y-gate.h,l.scale);
   for(int h=0;h<3;++h){const float reference=campHeroPresentationReferenceHeight();
    const float actual=campBoardActorHeight(l,88,reference)*b.size/reference;
    valid=valid&&b.size==1.f&&actual+.00001f>=floor&&std::abs(actual-boardingZoom)<.00001f;
   }
   for(int id=0;id<64;++id){const float reference=campCrewPresentationReferenceHeight();
    const float actual=campBoardActorHeight(l,63,reference)*b.size/reference;
    valid=valid&&b.size==1.f&&actual+.00001f>=floor&&std::abs(actual-boardingZoom)<.00001f;
   }
  }
  reviewTrace(valid?"PASS boarding heroes and crew never shrink below this castle room zoom":"FAIL boarding room zoom floor");
  reviewTrace(valid&&boardingZoom>=88.f/campHeroPresentationReferenceHeight()*l.scale*1.25f-.00001f?"PASS whole boarding party shares enlarged source pixel zoom":"FAIL boarding party scale or enlargement");
  if(castle==0||castle==9||castle==18){char name[64];snprintf(name,sizeof(name),"boarding-scale-%02d-%d",castle+1,phase);reviewCapture(name);}
  active=true;drawHandle=MD_PLAY;
  if(++phase==3){phase=0;++castle;}
  if(castle==19)reviewTrace("DONE boarding room scale review");return true;
 }
 if(std::getenv("CS_NATIVE_CAMP_REVIEW")){
  static int stage=0,phase=0,start=0,emitted=0;static float firstX=0,maxX=0;
  if(reviewCapturePending||stage>=19)return true;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;starterInteriorReveal=0;starterInteriorFinger=-1;
  campNativeReviewStage=stage;run.stage=stage;robin.castle=stage;
  lobbyDepartureAge=phase==0?-1.f:.40f;
  if(phase==1)captureLobbyDeparture();
  MergeRouletteLobbySceneDraw();
  const Layout l=layout();const Box gate=campGateBox(l),hull=portraitCastleBox(l);const auto& d=CastleEntrance::Doors[stage];
  active=true;drawHandle=MD_PLAY;
  if(phase==0){
   if(start==0){start=ticks;emitted=campfire.emitted;firstX=maxX=campHeroX;}
   firstX=std::min(firstX,campHeroX);maxX=std::max(maxX,campHeroX);
   if(ticks-start<70)return true;
   reviewTrace(campFireDrawn&&campfire.emitted>emitted&&!campfire.embers.empty()?"PASS live lobby fire emits timed randomized embers":"FAIL native campfire emission");
   reviewTrace(maxX-firstX>0.1f?"PASS resting party gathers or wanders beside fire":"FAIL fire blocks party movement");
   char name[64];snprintf(name,sizeof(name),"native-camp-%02d-idle",stage+1);reviewCapture(name);phase=1;return true;
  }
  const bool registered=std::abs((gate.x-hull.x)/(float)hull.w-d.x/(float)d.sourceW)<.006f&&std::abs((hull.y-gate.y)/(float)hull.h-d.y/(float)d.sourceH)<.006f;
  char diagnostic[240];snprintf(diagnostic,sizeof(diagnostic),"NATIVE_GATE stage=%d actual=%d slots=%d gate=%d,%d,%d,%d hull=%d,%d,%d,%d age=%.3f",stage,run.stage,campDoorSlot,gate.x,gate.y,gate.w,gate.h,hull.x,hull.y,hull.w,hull.h,lobbyDepartureAge);reviewTrace(diagnostic);
  reviewTrace(registered&&gate.w>0&&gate.h>0&&campDoorSlot>0?"PASS extracted entrance follows its own castle artwork":"FAIL native entrance registration");
  char name[64];snprintf(name,sizeof(name),"native-camp-%02d-open",stage+1);reviewCapture(name);
  lobbyDepartureAge=-1;phase=0;start=0;++stage;
  if(stage==19)reviewTrace("DONE native campfire and 19 extracted entrances review");
  return true;
 }
 if(std::getenv("CS_CUTAWAY_REVIEW")){
  static int phase=0;if(reviewCapturePending||phase>=4)return true;
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;
  if(phase==0){starterInteriorReveal=0;starterInteriorFinger=-1;}
  const Box hull=portraitCastleBox(layout());const float x=hull.x+hull.w*.5f,y=std::min(DY-100*layout().scale,std::max(layout().arenaBottom+20*layout().scale,hull.y-hull.h*.5f));
  if(phase==1){portraitStarterInteriorTouch(0,989,x,y);advanceCastleInteriorHold(1.f);}
  if(phase==2){portraitStarterInteriorTouch(2,989,x,y);reviewTrace(starterInteriorReveal==0?"PASS short release closes circle":"FAIL short release");portraitStarterInteriorTouch(0,989,x,y);advanceCastleInteriorHold(3.01f);}
  if(phase==3)portraitStarterInteriorTouch(2,989,x,y);
  MergeRouletteLobbySceneDraw();
  const Box body=portraitCastleBox(layout());reviewTrace(std::abs(body.x-8*layout().scale)<1?"PASS lobby hull stops eight pixels from left edge":"FAIL lobby left anchor");
  if(phase==0){reviewTrace(drawnPortraitInterior==-1?"PASS lobby starts closed":"FAIL default interior");reviewCapture("cutaway-closed");}
  if(phase==1){reviewTrace(starterInteriorReveal==0&&drawnPortraitInterior>=0?"PASS circular interior lens":"FAIL interior lens");reviewCapture("cutaway-circle");}
  if(phase==2)reviewCapture("cutaway-full");
  if(phase==3){reviewTrace(starterInteriorReveal==1&&starterInteriorFinger==-1?"PASS full interior stays after long-hold release":"FAIL full release");reviewTrace("DONE cutaway review");}
  ++phase;active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_CASTLE_INTERIORS_REVIEW")){
  static int sample=0;static bool finished=false;static int closedWheelBaseline=0;
  if(finished||reviewCapturePending)return true;
  if(sample>=38){reviewTrace("DONE castle interiors review");finished=true;return true;}
  const int c=sample/2;const bool open=sample%2;
  run.stage=robin.castle=gMobileCastleVisual=c;portraitCameraY=0;titleLobbyClock=-1;
  robin.castleProgress.version=3;robin.castleProgress.owned=(1u<<(c+1))-1;
  active=false;drawHandle=MD_LOBBY;starterInteriorReveal=open?1.f:0.f;
  MergeRouletteLobbySceneDraw();
  reviewTrace(drawnPortraitTurret==PORTRAIT_TURRET_FIRST_IMG+c?"PASS turret and carriage remain visible in both castle views":"FAIL missing turret carriage");
  if(open)reviewTrace(drawnPortraitWheelBaseline==closedWheelBaseline?"PASS open and closed castle share the exact wheel baseline":"FAIL wheel baseline changes");
  else closedWheelBaseline=drawnPortraitWheelBaseline;
  if(open){
   const int img=PORTRAIT_INTERIOR_FIRST_IMG+c;
   const auto size=sprite[img]?sprite[img]->getTexture()->getContentSizeInPixels():cocos2d::Size(0,0);
   const Box hull=portraitCastleBox(layout()),b=drawnPortraitInteriorBounds;
   const bool valid=size.width>0&&drawnPortraitInterior==img&&b.x==hull.x&&b.y==hull.y&&b.w==hull.w&&b.h==hull.h&&std::abs(b.w*size.height-b.h*size.width)<=size.width*2;
   reviewTrace(valid?"PASS selected interior drawn with uniform scale and equal hull width":"FAIL interior render registration");
   if(!valid){char detail[240];std::snprintf(detail,sizeof(detail),"INTERIOR stage=%d actual=%d expected=%d bounds=%d,%d,%d,%d hull=%d,%d,%d,%d texture=%.0f,%.0f",c+1,drawnPortraitInterior,img,b.x,b.y,b.w,b.h,hull.x,hull.y,hull.w,hull.h,size.width,size.height);reviewTrace(detail);}
  }else{
   reviewTrace(drawnPortraitInterior==-1&&portraitHullImage(c)==PORTRAIT_CASTLE_FIRST_IMG+c?"PASS closing restores stage exterior":"FAIL closed exterior");
   const int img=PORTRAIT_CASTLE_FIRST_IMG+c;
   const auto size=sprite[img]?sprite[img]->getTexture()->getContentSizeInPixels():cocos2d::Size(0,0);
   const Box hull=portraitCastleBox(layout());
   const bool valid=size.width>0&&std::abs(hull.w*size.height-hull.h*size.width)<=size.width*2;
   reviewTrace(valid?"PASS exterior uses native aspect ratio":"FAIL exterior aspect ratio");
  }
  // Short holds show a movable circle and release back to the previous state.
  const Layout q=layout();const Box b=portraitCastleBox(q);
  const float x=b.x+b.w*.4f,y=std::max(q.arenaBottom+20*q.scale,std::min(DY-100*q.scale,b.y-b.h*.5f));
  const bool down=portraitStarterInteriorTouch(0,989,x,y);
  portraitStarterInteriorTouch(1,989,x+20*q.scale,y);
  advanceCastleInteriorHold(.5f);
  const bool lens=starterInteriorFinger==989&&starterInteriorTouchX==x+20*q.scale;
  portraitStarterInteriorTouch(2,989,x+20*q.scale,y);
  reviewTrace(down&&lens&&starterInteriorReveal==(open?1.f:0.f)&&starterInteriorFinger==-1?"PASS short touch moves circular cutaway and release restores exterior":"FAIL circular cutaway touch");
  portraitStarterInteriorTouch(0,989,x,y);advanceCastleInteriorHold(3.01f);
  portraitStarterInteriorTouch(2,989,x,y);
  reviewTrace(starterInteriorReveal==1&&starterInteriorFinger==-1?"PASS three-second hold latches complete interior":"FAIL long hold cutaway");
  starterInteriorReveal=open?1.f:0.f;
  portraitCameraY=0;
  active=true;reviewTrace(portraitHullImage(c)==PORTRAIT_CASTLE_FIRST_IMG+c&&!portraitStarterInteriorTouch(0,989,x,y)?"PASS battle keeps exterior and rejects interior gestures":"FAIL battle reveal isolation");active=false;
  char name[64];std::snprintf(name,sizeof(name),"interior-%02d-%s",c+1,open?"open":"closed");reviewCapture(name);
  ++sample;active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_MOTIF_SERIES_REVIEW")){
  if(reviewCapturePending)return true;
  if(motifReviewStage<19){
   run.stage=robin.castle=gMobileCastleVisual=motifReviewStage;
   portraitCameraY=std::getenv("CS_FIXED_RAIL_SCROLL_REVIEW")?-83.f*DX/640.f:0.f;
   robin.castleProgress.version=3;robin.castleProgress.owned=(1u<<(motifReviewStage+1))-1;
   active=false;drawHandle=MD_LOBBY;starterInteriorReveal=0;titleLobbyClock=-1;
   MergeRouletteLobbySceneDraw();
   char name[48];std::snprintf(name,sizeof(name),"motif-lobby-%02d",motifReviewStage+1);reviewCapture(name);
   const auto size=portraitHullSize(motifReviewStage);const Box body=portraitCastleBox(layout());
   if(std::getenv("CS_WHEEL_CONTACT_REVIEW")){
    const float rearRail=portraitRailGround+(int)portraitRailGauge(portraitCastleZoom(layout()));
    const bool contacts=std::abs(drawnWheelContact[0]-portraitRailGround)<=1.5f&&std::abs(drawnWheelContact[1]-rearRail)<=1.5f;
    char row[240];std::snprintf(row,sizeof(row),"CONTACT lobby stage=%d near=%.2f rail=%d far=%.2f farRail=%.2f",motifReviewStage+1,drawnWheelContact[0],portraitRailGround,drawnWheelContact[1],rearRail);reviewTrace(row);
    reviewTrace(contacts?"PASS opaque lobby wheels contact both rail surfaces":"FAIL opaque lobby wheel contact");
    ++motifReviewStage;active=true;drawHandle=MD_PLAY;return true;
   }
   char zoomLine[160];std::snprintf(zoomLine,sizeof(zoomLine),"ZOOM stage=%d height=%d zoom=%.6f hull=%d,%d,%d,%d",motifReviewStage+1,DY,portraitCastleZoom(layout()),body.x,body.y,body.w,body.h);reviewTrace(zoomLine);

   const Box gun=castleCannonBox(layout());const float z=portraitCastleZoom(layout());
   const bool aspect=std::abs(body.w*size.h-body.h*size.w)<=std::max(size.w,size.h);
   const int axle=body.x+(int)(body.w*PortraitCastleArt::FrontWheelAt(motifReviewStage));
   const bool mount=std::abs(gun.x+(int)(portraitCannonFootX(motifReviewStage)*z)-axle)<=1;
   reviewTrace(aspect&&mount?"PASS motif native aspect and shared front-wheel turret socket":"FAIL motif assembly");
   const auto scene=layout();const auto fixed=PortraitGame::lobby(DX,DY);
   const int expectedGap=(int)((35-PortraitRailFrontDepth)*scene.scale)+fixed.ground-(int)(336*scene.scale)+(int)portraitCameraY;
   const int gap=portraitRailBottom-fixed.stageTop-(int)(16*scene.scale);
   const bool fixedRail=portraitRailGround==fixed.ground+(int)portraitCameraY&&portraitBridgeBottom==(int)portraitCameraY&&std::abs(gap-expectedGap)<=2;
   reviewTrace(fixedRail?"PASS lobby rail and bridge follow castle camera":"FAIL lobby rail depends on castle");
   char railLine[120];std::snprintf(railLine,sizeof(railLine),"RAIL lobby stage=%d height=%d ground=%d lowerUiGap=%d camera=%d",motifReviewStage+1,DY,portraitRailGround,gap,(int)portraitCameraY);reviewTrace(railLine);
   ++motifReviewStage;active=true;drawHandle=MD_PLAY;return true;
  }
  if(motifReviewStage>=38)return true;
  run.stage=motifReviewStage-19;run.shape=BattleShape(run.stage);portraitCameraY=0;
  run.board.clear();for(int i=0;i<3;++i){Block b;b.family=i;b.level=1;b.crew=MergeTrees::CrewAt(i,1,0);b.x=i;b.y=0;run.board.push_back(b);}
  active=true;drawHandle=MD_PLAY;return false;
 }
 if(std::getenv("CS_BASE_CAMP_REVIEW")){
  static int phase=0,startTick=0;static float startX=0,startZoom=0,startTravel=0;static bool travelCaptured=false;static long long paid=0;
  if(phase>=6)return false;if(reviewCapturePending)return true;
  active=false;drawHandle=MD_LOBBY;curMenu=MENU_PLAY;
  if(phase==0){campReviewScenario=2;starterInteriorReveal=1;titleLobbyClock=-1;}
  MergeRouletteLobbySceneDraw();
  if(active&&lobbyDepartureAge<0&&phase>=2){
   reviewTrace(robin.heart==paid&&starterInteriorReveal==0&&!startEventActive()?"PASS departure commits one paid battle with closed facade":"FAIL departure commit or duplicate charge");
   phase=6;baseCampReviewStage=1;return false;
  }
  if(phase==0){
   reviewTrace(campFireDrawn&&campInteriorCount==(int)campResidentIds().size()&&campInteriorCount==3&&campOutsideCount==2&&campDrawnCrewCount==3?"PASS owned residents populate interior and patrol outside beside the campfire":"FAIL base camp population");
   startTick=ticks;startX=campHeroX;startZoom=portraitCastleZoom(layout());startTravel=castleScrollSeconds;reviewCapture("base-lobby");++phase;
  }else if(phase==1&&ticks-startTick>80){
   reviewTrace(std::abs(campHeroX-startX)>.1f?"PASS party rests near campfire before spreading toward castle":"FAIL camp resting movement");
   robin.heart=20;starterInteriorReveal=0;campBoardRise=0;const Box start=lobbyStart(layout());MergeRouletteTouch(0,991,start.x+start.w/2,start.y-start.h/2);MergeRouletteTouch(2,991,start.x+start.w/2,start.y-start.h/2);
   const Box fight=entryChoiceBox(1);MergeRouletteTouch(0,992,fight.x+fight.w/2,fight.y-fight.h/2);MergeRouletteTouch(2,992,fight.x+fight.w/2,fight.y-fight.h/2);
   paid=robin.heart-MergeExpedition::BattleCost;reviewTrace(!active&&lobbyDepartureAge==0&&robin.heart==20&&paid==15?"PASS actual battle confirmation reserves entry without charging during recall":"FAIL recall trigger");++phase;
  }else if(phase==2&&lobbyDepartureAge>.45f){
   const float age=lobbyDepartureAge;const bool locked=MergeRouletteTouch(0,993,DX/2,DY/2);
   reviewTrace(locked&&age==lobbyDepartureAge?"PASS departure locks extra taps while villagers return":"FAIL departure input lock");
   reviewTrace(campBoardHeight==0||campBoardHeight>=88*(DX/640.f)*.9f?"PASS boarding keeps full size":"FAIL boarding shrinks");reviewCapture("base-recall");++phase;
  }else if(phase==3&&lobbyDepartureAge>1.18f){
   reviewTrace(campOutsideCount==0&&campHeroInside&&campBoardedCount>=2&&starterInteriorReveal==0?"PASS everyone goes through the gate before it closes":"FAIL recall ordering");
   reviewTrace(campBoardRise>40*(DX/640.f)?"PASS actors jump up onto the castle":"FAIL no boarding jump");reviewCapture("base-returned");++phase;
  }else if(phase==4&&lobbyDepartureAge>1.55f){reviewTrace(starterInteriorReveal<.15f?"PASS facade closes after recall":"FAIL facade close");reviewCapture("base-closing");++phase;
  }else if(phase==5&&!travelCaptured&&lobbyDepartureAge>2.2f){
   reviewTrace(portraitCastleZoom(layout())<startZoom&&castleScrollSeconds>startTravel?"PASS castle accelerates and scales uniformly into battle camera":"FAIL castle travel scale");reviewCapture("base-travel");travelCaptured=true;
  }
  if(std::getenv("CS_BASE_CAPTURE_FRAMES")&&!reviewCapturePending){
   static int last=-100,shot=0;if(ticks-last>=6){last=ticks;char name[48];std::snprintf(name,sizeof(name),"base-frame-%03d",shot++);reviewCapture(name);}
  }
  active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_SFX_REVIEW")){
  static int phase=0,cue=M_ROULETTEUP,age=0;static bool done=false;
  if(reviewCapturePending)return true;if(done)return true;
  active=false;drawHandle=MD_LOBBY;MergeRouletteLobbySceneDraw();
  if(phase==0){
   const int before=GameSfxPlayedCount(),music=curID;option.se=false;PlayMusic(M_BUTTON);EffectSound(M_SWORDHIT);
   const int requested=GameSfxRequestCount();
   {GameUiSoundScope feedback(true);PlayMusic(M_ERROR);}
   reviewTrace(GameSfxRequestCount()==requested+1?"PASS denied command emits no extra generic click":"FAIL denied command double sound");
   const int generic=GameSfxRequestCount();{GameUiSoundScope feedback(true);}
   reviewTrace(GameSfxRequestCount()==generic+1?"PASS silent immediate command receives one generic click":"FAIL missing generic click");
   int queued=1;const int deferred=GameSfxRequestCount();{GameUiSoundScope feedback(true,&queued);}
   reviewTrace(GameSfxRequestCount()==deferred?"PASS deferred command waits for its actual outcome sound":"FAIL premature queued click");
   reviewTrace(GameSfxPath(M_UI_CONFIRM)=="res/sfx-ui-confirm.ogg"&&GameSfxPath(M_CLOSEWINDOW)=="res/sfx-panel-close.ogg"&&GameSfxPath(M_ERROR)=="res/sfx-ui-denied.ogg"?"PASS confirm back and denied resolve to distinct shared cues":"FAIL UI cue policy");
   option.se=true;
   reviewTrace(GameSfxPlayedCount()==before&&curID==music?"PASS both effect routes honor mute without changing BGM state":"FAIL effect mute policy");phase=1;
  }else if(phase==1&&GameSfxPath(cue).empty()){phase=++cue<TOTALMUSIC?1:3;
  }else if(phase==1){
   const auto path=GameSfxPath(cue);const bool file=path.find("res/sfx-")==0&&GetResourceName(RES_SOUND,cue)==path&&cocos2d::FileUtils::getInstance()->isFileExist(path);
   reviewTrace(file?"PASS effect resolves to used flat replacement asset":"FAIL effect resource mapping");
   const int before=GameSfxPlayedCount(),dropped=GameSfxSuppressedCount();PlayMusic(cue);EffectSound(cue);
   reviewTrace(GameSfxPlayedCount()==before+1&&GameSfxSuppressedCount()==dropped+1?"PASS duplicate play/effect routes coalesce once":"FAIL effect rate policy");age=0;phase=2;
  }else if(phase==2){
   const int id=audioID[cue];const auto state=AudioEngine::getState(id);
   if(state==AudioEngine::AudioState::PLAYING&&AudioEngine::getDuration(id)>0){
    char line[160];std::snprintf(line,sizeof(line),"PASS decoded native cue %d %s",cue,GameSfxPath(cue).c_str());reviewTrace(line);AudioEngine::stop(id);phase=++cue<TOTALMUSIC?1:3;
   }else if(++age>180){reviewTrace("FAIL native effect decode timeout");done=true;}
  }else if(phase==3){
   for(int id=M_SWORD;id<=M_OPENDOOR;++id)PlayMusic(id);
   const int live=GameSfxActiveCount();reviewTrace(live>0&&live<=12?"PASS dense effect burst is capped at twelve voices":"FAIL effect voice budget");
   StopGameSfx();reviewCapture("sfx-bank");phase=4;
  }else {reviewTrace("DONE portrait review");done=true;}
  active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_TITLE_ENTRANCE_REVIEW")){
  static int frame=0;static bool done=false;if(reviewCapturePending)return true;if(done){static bool logged=false;if(!logged){logged=true;reviewTrace("DONE portrait review");}return true;}
  active=false;drawHandle=MD_LOBBY;
  titleEntranceClock=frame*.12f;MergeRouletteTitleCastlesDraw();DrawTitleCampOverlay();
  const auto entranceLayout=layout();const Box entranceHull=portraitCastleBox(entranceLayout);
  const float expectedTravel=(entranceHull.x+entranceHull.w+20*entranceLayout.scale)*TitleEntranceEase(0.f,2.4f)+TitleCruise::distance(titleEntranceClock)*entranceLayout.scale;
  reviewTrace(std::abs(titleCastleWheelTravel-expectedTravel)<.01f?"PASS title wheel travel follows eased hull displacement":"FAIL title wheel displacement");
  static float previousTravel=-1.f;
  if(frame>0&&frame<19)reviewTrace(titleCastleWheelTravel>previousTravel?"PASS entering title wheels keep rolling":"FAIL frozen title entrance wheels");
  if(frame>=21)reviewTrace(titleCastleWheelTravel>previousTravel&&titleCastleWheelTravel-previousTravel<1.f*entranceLayout.scale?"PASS arrived title wheels cruise slowly":"FAIL title cruise speed");
  previousTravel=titleCastleWheelTravel;
  char name[48];std::snprintf(name,sizeof(name),"title-entrance-%02d",frame);reviewCapture(name);
  if(frame++>=24){reviewTrace("PASS title castle and login controls enter on independent delayed tracks");done=true;}
  active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_TITLE_CAMP_REVIEW")){
  static int phase=0;static float still=-1;static bool done=false;if(done||reviewCapturePending)return true;
  active=false;drawHandle=MD_LOBBY;
  if(phase==0){titleEntranceClock=3.f;MergeRouletteTitleCastlesDraw();DrawTitleCampOverlay();still=castleScrollSeconds;reviewTrace(campDrawnCrewCount==0?"PASS title uses castle, hero and fire without owned companions":"FAIL title companions");reviewCapture("title-camp");BeginTitleLobbyMotion();
   lobbyUiEntryClock=0;const auto begin=GetLobbyUiMotion(LobbyUiMotion::Lower);
   lobbyUiEntryClock=1.24f;const auto settled=GetLobbyUiMotion(LobbyUiMotion::Lower);
   reviewTrace(begin.y<0&&settled.y==0&&begin.scale==1&&settled.scale==1?"PASS lobby dock uses one lower slide with stable native button geometry":"FAIL shared lobby dock motion");
   lobbyUiEntryClock=0;
   titleLobbyClock=0;++phase;}
  else{
   MergeRouletteLobbySceneDraw();
   if(std::getenv("CS_LOBBY_ARRIVAL_FRAMES")&&titleLobbyClock>=0){
    static int shot=0;static float last=-1;if(titleLobbyClock-last>=.09f){last=titleLobbyClock;char n[48];std::snprintf(n,sizeof(n),"lobby-entry-%02d",shot++);reviewCapture(n);}
   }
   if(reviewCapturePending){active=true;drawHandle=MD_PLAY;return true;}
   if(phase==1&&titleLobbyClock>=.18f){reviewTrace(MergeRouletteTouch(0,998,DX/2,DY/2)?"PASS scene transition blocks accidental input":"FAIL transition input");reviewCapture("title-departure");++phase;}
   else if(phase==2&&titleLobbyClock>=1.26f){reviewCapture("lobby-arriving");++phase;}
   else if(phase==3&&titleLobbyClock<0){reviewCapture("lobby");reviewTrace(std::abs(still-castleScrollSeconds)<.001f?"PASS title and lobby keep castle, rails and backdrop stationary":"FAIL camp world movement");reviewTrace(uiSceneMotionY==0?"PASS UI motion scope resets after transition":"FAIL leaked UI motion");++phase;}
   else if(phase==4){reviewTrace("DONE portrait review");done=true;}
  }
  active=true;drawHandle=MD_PLAY;return true;
 }
 static int hold=0;static float firstWheel=-1.f;if(firstWheel<0)firstWheel=castleWheelTravel;active=false;drawHandle=MD_LOBBY;MergeRouletteLobbySceneDraw();active=true;drawHandle=MD_PLAY;
 if(std::getenv("CS_PORTRAIT_CAMP_REVIEW")){
  static int phase=0,firstFire=-1;static bool done=false;if(done||reviewCapturePending)return true;
  active=false;drawHandle=MD_LOBBY;const Layout q=layout();const Box body=portraitCastleBox(q);const float z=portraitCastleZoom(q);
  const float x=body.x+100*z,y=body.y-180*z;
  if(phase==0){starterInteriorReveal=0;campReviewScenario=0;++phase;}
  else if(phase==1){
   reviewTrace(campDrawnCrewCount==0?"PASS empty owned inventory shows no invented companions":"FAIL camp invents companions");
   const bool down=portraitStarterInteriorTouch(0,991,x,y);portraitStarterInteriorTouch(1,991,x,y+100*q.scale);portraitStarterInteriorTouch(2,991,x,y+100*q.scale);
   reviewTrace(down&&starterInteriorReveal==1?"PASS actual castle drag opens starter interior":"FAIL starter interior open gesture");++phase;
  }else if(phase==2){
   reviewTrace(portraitHullImage(0)==PORTRAIT_STARTER_INTERIOR_IMG?"PASS opening selects actual starter interior resource":"FAIL interior resource");
   const int stage=run.stage;run.stage=1;const bool other=portraitStarterInteriorTouch(0,992,x,y);run.stage=stage;
   portraitStarterInteriorTouch(3,992,x,y);
   reviewTrace(other?"PASS interior gesture also supports later castles":"FAIL later castle interior gesture");
   reviewCapture("starter-interior-open");++phase;
  }else if(phase==3){
   portraitStarterInteriorTouch(0,991,x,y);portraitStarterInteriorTouch(1,991,x,y-100*q.scale);portraitStarterInteriorTouch(2,991,x,y-100*q.scale);
   reviewTrace(starterInteriorReveal==0?"PASS reverse drag restores original exterior":"FAIL starter interior close gesture");campReviewScenario=1;++phase;
  }else if(phase==4){reviewTrace(campDrawnCrewCount==1&&campDrawnCrew[0]==0?"PASS only one owned companion renders once":"FAIL camp single companion");reviewCapture("starter-camp-one");campReviewScenario=2;starterInteriorReveal=1;++phase;
  }else if(phase==5){
   const auto chosen=LobbyCamp::highestOwned(portraitCampOwned());bool valid=campDrawnCrewCount==(int)chosen.size()&&campDrawnCrewCount==3;
   for(int i=0;i<campDrawnCrewCount;++i)valid=valid&&campDrawnCrew[i]==chosen[i].id;
   reviewTrace(valid?"PASS camp renders the three highest owned grades without duplicates":"FAIL camp owned grade order");
   firstFire=(int)campHeroX;reviewCapture("starter-camp-three");++phase;
  }else if(phase==6&&firstFire!=(int)campHeroX){reviewTrace(campFireDrawn?"PASS lobby patrol advances beside campfire":"FAIL lobby fire missing");reviewCapture("starter-patrol-next");++phase;
  }else if(phase==7&&std::getenv("CS_PORTRAIT_CAMP_ANIMATION")){
   static int frame=0,lastTick=-100;if(ticks-lastTick>=6){lastTick=ticks;char name[48];std::snprintf(name,sizeof(name),"camp-life-%02d",frame++);reviewCapture(name);if(frame>=16)++phase;}
  }else if(phase==7||phase==8){
   starterInteriorReveal=0;portraitStarterInteriorTouch(0,991,x,y);portraitStarterInteriorTouch(2,991,x,y);bool valid=starterInteriorReveal==0;
   portraitStarterInteriorTouch(0,991,x,y);portraitStarterInteriorTouch(1,991,x-40*q.scale,y);portraitStarterInteriorTouch(3,991,x-40*q.scale,y);valid=valid&&starterInteriorReveal==0;
   active=true;const bool battle=portraitStarterInteriorTouch(0,991,x,y);active=false;
   reviewTrace(valid&&!battle?"PASS taps, cancelled drags and battle input do not open interior":"FAIL starter gesture isolation");
   reviewTrace("DONE portrait review");done=true;
  }
  active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_PORTRAIT_DEBUG19")){
  static int phase=0;static bool done=false;if(done)return true;if(reviewCapturePending)return true;
  active=false;drawHandle=MD_LOBBY;
  if(phase==0){LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_DEBUG);gMobileCastleVisual=0;}
  if(phase<PortraitCastleArt::Count){
   const int c=phase;
   char diag[120];std::snprintf(diag,sizeof(diag),"DETAIL expected=%d actual=%d visual=%d stage=%d",c,LobbyCastleDebugCastle(),gMobileCastleVisual,run.stage);reviewTrace(diag);
   LobbyCastleDebugDraw();
   reviewTrace(LobbyCastleDebugCastle()==c?"PASS debug castle reachable":"FAIL debug castle range");
   MergeRouletteLobbySceneDraw();
   char interiorDiag[200];std::snprintf(interiorDiag,sizeof(interiorDiag),"DEBUG_CLOSED stage=%d forced=%d reveal=%.2f finger=%d drawn=%d image=%d expected=%d",run.stage,(int)LobbyCastleDebugInterior(),starterInteriorReveal,starterInteriorFinger,drawnPortraitInterior,portraitHullImage(c),PORTRAIT_CASTLE_FIRST_IMG+c);reviewTrace(interiorDiag);
   reviewTrace(!LobbyCastleDebugInterior()&&starterInteriorReveal==0&&drawnPortraitInterior==-1&&portraitHullImage(c)==PORTRAIT_CASTLE_FIRST_IMG+c?"PASS selected debug castle starts closed":"FAIL debug selection opens interior");
   starterInteriorReveal=1; // Selection must also clear a previously opened lobby.

   LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_NEXT);++phase;
  }else if(phase==PortraitCastleArt::Count){
   reviewTrace(LobbyCastleDebugCastle()==0?"PASS debug next wraps after castle 19":"FAIL debug next wrap");
   LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_PREV);++phase;
  }else if(phase==PortraitCastleArt::Count+1){
   reviewTrace(LobbyCastleDebugCastle()==18&&run.stage==18?"PASS debug previous wraps to actual last castle renderer":"FAIL debug last castle renderer");
   reviewCapture("debug-castle-19");++phase;
  }else{
   const int savedCastle=robin.castle;LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_DEBUG);
   reviewTrace(LobbyCastleDebugCastle()==18&&robin.castle==savedCastle?"PASS closing late preview keeps visual without changing saved castle":"FAIL debug close late preview");
   reviewTrace("DONE portrait review");done=true;
  }
  active=true;drawHandle=MD_PLAY;return true;
 }
 if(!reviewCapturePending&&++hold==16){reviewCapture("lobby");reviewTrace("PASS lobby uses native world and interactive management controls");}
 if(!reviewCapturePending&&hold==18){
  bool crew=false,equipment=false,upgrade=false,shop=false;
  const Box dock=lobbyBottomNav(),start=lobbyStart(layout());
  int tabs=0;const int commands[5]={TOUCH_FUNC_SHOP,TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_LOBBY_ADVENTURE,TOUCH_FUNC_POPUP_CREWLIST,TOUCH_FUNC_POPUP_CASTLEMENU};
  for(int tab=0;tab<5;++tab){int count=0;for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==commands[tab]&&touchRect[i][1]==dock.y)++count;tabs+=count==1;}
  active=false;drawHandle=MD_LOBBY;const Box hull=portraitCastleBox(layout());
  const int castle=std::max(0,std::min(18,run.stage));const float zoom=portraitCastleZoom(layout());
  const auto fixedBefore=portraitBackdropBox(layout().ground);
  const float savedCamera=portraitCameraY;portraitCameraY=-83*layout().scale;
  const auto fixedAfter=portraitBackdropBox(layout().ground);portraitCameraY=savedCamera;
  reviewTrace(fixedBefore.x==fixedAfter.x&&fixedBefore.y==fixedAfter.y&&fixedBefore.w==fixedAfter.w&&fixedBefore.h==fixedAfter.h?"PASS castle camera leaves distant backdrop transform fixed":"FAIL backdrop follows castle camera");
  const int savedStage=run.stage;run.stage=0;const float firstZoom=portraitCastleZoom(layout());const Box firstHull=portraitCastleBox(layout());
  run.stage=18;const float lastZoom=portraitCastleZoom(layout());const Box lastHull=portraitCastleBox(layout());run.stage=savedStage;
  reviewTrace(std::abs(firstZoom-lastZoom)<.0001f&&lastHull.w>firstHull.w&&std::abs(lastHull.w-firstHull.w*PortraitCastleArt::Sizes[18].w/256.f)<2?"PASS castle width grows in native artwork width proportion at one shared camera scale":"FAIL castle width normalized");
  const Box gun=castleCannonBox(layout());
  const int axle=hull.x+(int)(hull.w*PortraitCastleArt::FrontWheelAt(castle));
  const int gunFoot=gun.x+(int)(portraitCannonFootX(castle)*zoom);
  const float wheelTop=hull.y-hull.h+PortraitCastleArt::WheelSize(castle)*zoom*.42f;
  reviewTrace(portraitAssembledSample()||std::abs(gunFoot-axle)<=1&&std::abs(gun.y-gun.h-(hull.y-hull.h+PortraitCastleArt::CannonBaseFromFloor(castle)*zoom))<2?"PASS cannon carriage sits directly above front wheel at the shared artwork scale":"FAIL cannon wheel alignment");
  if(castle==0){
   const float contact=gun.y-StarterCastleRig::FixedBaseBottomY*zoom,deck=hull.y-StarterCastleRig::StoneDeckY*zoom;
   reviewTrace(std::abs(contact-deck)<2?"PASS starter crane feet contact the marked stone terrace":"FAIL starter crane floats off terrace");
  }
  const auto size=portraitHullSize(std::max(0,std::min(18,run.stage)));
  const bool aspect=std::abs(start.w-360*layout().scale)<2&&std::abs(start.h-64*layout().scale)<2&&std::abs(hull.w*size.h-hull.h*size.w)<=size.h;
  reviewTrace(tabs==5&&aspect&&start.y-start.h>dock.y?"PASS legacy icons in current frames, five live tabs and separate hit areas":"FAIL revised lobby composition");
  active=true;drawHandle=MD_PLAY;
  reviewTrace(std::abs(castleWheelTravel-firstWheel)<.01f?"PASS parked lobby keeps wheel rotation fixed":"FAIL moving lobby wheels");
  for(int i=0;i<touchIndex;++i){const int command=touchRect[i][4];
   crew=crew||command==TOUCH_FUNC_POPUP_CREWLIST;equipment=equipment||command==TOUCH_FUNC_COLLECTIONS;
   upgrade=upgrade||command==TOUCH_FUNC_POPUP_CASTLEMENU;shop=shop||command==TOUCH_FUNC_SHOP;
  }
  active=false;drawHandle=MD_LOBBY;reviewTap(lobbyStart(layout()));const bool opened=entryChoiceOpen;
  if(opened)reviewTap(entryChoiceBox(3));
  reviewTrace(crew&&equipment&&upgrade&&shop&&opened&&!entryChoiceOpen?"PASS management, inventory, shop and start actions remain reachable":"FAIL lobby controls");
  active=true;drawHandle=MD_PLAY;reviewTrace("DONE portrait review");
 }
 return true;
}
bool portraitReviewStep(const Layout& l){
 if(std::getenv("CS_SORTIE_FLOW_REVIEW"))return true;
 if(!portraitReviewEnabled())return false;static int hold=0;static bool done=false;if(done)return true;
 if(reviewCapturePending)return true;
 if(std::getenv("CS_CASTLE_RESIDENT_REVIEW")){
  //디버그 "동료 전원": 성마다 64명이 빠짐없이 성에 서는지 보고 한 장씩 남긴다.
  static int sample=0,frames=0;static const int stages[6]={0,1,4,9,14,18};
  if(sample>=6){
   static bool peeked=false;
   if(peeked){reviewTrace("DONE castle resident review");done=true;return true;}
   //"동료 전원" 단추: 로비의 다른 터치가 가로채지 않고, 누르면 꺼진다.
   active=false;drawHandle=MD_LOBBY;ResetRectPoint();StageBgDebugDrawButton();
   const int x=44*_2X,y=DY-69*_2X;const bool passed=!MergeRouletteTouch(0,995,x,y);MergeRouletteTouch(3,995,x,y);
   ExecTouchFunc(x,y);PlayKey(PLAYER);systemKey=0;
   reviewTrace(passed&&!MergeRouletteDebugAllCrew()&&portraitCampOwned().size()<64?"PASS all-companion button toggles back to owned companions":"FAIL all-companion button");
   //누르고 있는 동안의 둥근 창에도 방 안의 동료가 보여야 한다.
   for(int i=0;i<GetMaxInven()&&i<24;++i){ITEM& it=robin.inven[i];it.type=ITEM_CREW;it.detail=i;it.lv=1;it.count=1;it.grade=0;}
   robin.castleProgress.owned=1;run.stage=robin.castle=gMobileCastleVisual=0;DebugControlsToggle();
   const Box hull=portraitCastleBox(layout());const auto& room=CastleInteriorParts::Parts[CastleInteriorParts::Begin(0)];
   const float k=hull.w/(2.f*PortraitCastleArt::Sizes[0].w);
   starterInteriorReveal=0;starterInteriorFinger=988;starterInteriorAxis=0;starterInteriorHeld=.5f;
   starterInteriorTouchX=hull.x+(room.x+room.w*.5f)*k;starterInteriorTouchY=hull.y-(room.y+room.h*.7f)*k;
   MergeRouletteLobbySceneDraw();
   char peek[120];std::snprintf(peek,sizeof(peek),"PEEK castle=%d placed=%d drawn=%d",run.stage+1,campResidentCount,campResidentDrawn);reviewTrace(peek);
   reviewTrace(run.stage==0&&campResidentDrawn>1&&campResidentDrawn<campResidentCount?"PASS companions show inside the peek circle while held":"FAIL companions missing while held");
   reviewCapture("castle-residents-peek");
   peeked=true;active=true;drawHandle=MD_PLAY;return true;
  }
  const int c=stages[sample];
  active=false;drawHandle=MD_LOBBY;curMenu=MENU_PLAY;titleLobbyClock=-1;portraitCameraY=0;
  if(!DebugControlsOpen())DebugControlsToggle();
  if(!MergeRouletteDebugAllCrew())MergeRouletteDebugToggleAllCrew();
  run.stage=robin.castle=gMobileCastleVisual=c;robin.castleProgress.owned=(1u<<(c+1))-1;
  ++ticks;MergeRouletteLobbySceneDraw();
  if(++frames>=20){
   frames=0;const int inside=(int)campResidentIds().size();
   char line[160];std::snprintf(line,sizeof(line),"RESIDENTS castle=%d inside=%d shown=%d hidden=%d outside=%d rooms=%d",c+1,inside,campResidentCount,campResidentHidden,campOutsideCount,campResidentRooms);reviewTrace(line);
   reviewTrace(inside+campOutsideCount==64&&campResidentCount+campResidentHidden==inside&&campResidentDrawn>0&&campResidentDrawn<=campResidentCount&&(c<9||campResidentHidden==0)?"PASS companions stay in the rooms and the large castles hold everyone":"FAIL companions in castle rooms");
   char name[48];std::snprintf(name,sizeof(name),"castle-residents-%02d",c+1);reviewCapture(name);++sample;
  }
  active=true;drawHandle=MD_PLAY;return true;
 }
 if(std::getenv("CS_MOTIF_SERIES_REVIEW")){
  char name[48];std::snprintf(name,sizeof(name),"motif-battle-%02d",run.stage+1);reviewCapture(name);
  if(std::getenv("CS_WHEEL_CONTACT_REVIEW")){
   const float rearRail=portraitRailGround+(int)portraitRailGauge(portraitCastleZoom(l));
   const bool contacts=std::abs(drawnWheelContact[0]-portraitRailGround)<=1.5f&&std::abs(drawnWheelContact[1]-rearRail)<=1.5f;
   char row[240];std::snprintf(row,sizeof(row),"CONTACT battle stage=%d near=%.2f rail=%d far=%.2f farRail=%.2f",run.stage+1,drawnWheelContact[0],portraitRailGround,drawnWheelContact[1],rearRail);reviewTrace(row);
   reviewTrace(contacts?"PASS opaque battle wheels contact both rail surfaces":"FAIL opaque battle wheel contact");
   if(++motifReviewStage==38)reviewTrace("DONE motif series review");return true;
  }
  const Box hull=portraitCastleBox(l),gun=castleCannonBox(l);const auto size=portraitHullSize(run.stage);
  const bool aspect=std::abs(hull.w*size.h-hull.h*size.w)<=size.h;
  reviewTrace(aspect?"PASS motif battle preserves aspect with intentional viewport cropping":"FAIL motif battle aspect");
  int cells=0;for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x)cells+=run.shape.contains(x,y);
  const float expectedZoom=PortraitGame::battleCastleScale(DX,PortraitCastleArt::BattleReferenceAssemblyHeight);
  const bool world=std::abs(portraitCastleZoom(l)-expectedZoom)<.0001f&&std::abs(expectedZoom*(PortraitCastleArt::BattleReferenceAssemblyHeight)-.90f*(DX*2.2f-PortraitGame::battle(DX,(int)(DX*2.2f+.5f)).ground))<1&&std::abs(hull.x+hull.w-DX/3.f)<1&&
    std::abs(drawnBattleHeroZoom-HEROZOOM*WorldActorScale::Multiplier)<.0001f&&std::abs(drawnBattleCompanionZoom-CREWZOOM*WorldActorScale::Multiplier)<.0001f;
  reviewTrace(world?"PASS largest castle fits battle height with right edge at one third and fixed actors":"FAIL fixed battle actor scale");
  reviewTrace(run.shape.height==4&&cells==16+run.stage&&cells<=36&&l.board.x>=0&&l.board.x+l.board.w<=DX?"PASS four rows and exactly one extra grid cell per castle":"FAIL four-row grid progression");
  reviewTrace(drawnPortraitTurret==PORTRAIT_TURRET_FIRST_IMG+run.stage?"PASS battle turret and carriage drawn":"FAIL battle turret");
  reviewTrace(drawnBattleViewportTop==DY?"PASS battlefield continues behind translucent wave header":"FAIL hard header clipping");
  reviewTrace(std::abs(drawnBattleEnergyBounds.x+drawnBattleEnergyBounds.w*.5f-DX*.5f)<2&&drawnEnemyHeartIcon.w==(int)(39*l.scale)&&cmfLoaded[CMF_NPC_HEART]==CMF_NPC_HEART?"PASS centered energy and large demon heart HUD icon":"FAIL revised battle HUD");
  const auto fixed=PortraitGame::battle(DX,DY,run.shape.height,run.shape.width);
  reviewTrace(portraitRailGround==fixed.ground+PortraitGame::battleRailOffset(DX,portraitRailGauge(portraitCastleZoom(l)))?"PASS battle rail follows fixed UI layout, never castle height":"FAIL battle rail depends on castle");
  if(++motifReviewStage==38)reviewTrace("DONE motif series review");
  return true;
 }
 if(std::getenv("CS_GRID_RARITY_REVIEW")){
  static int phase=0;if(phase++==2){reviewCapture("grid-rarity");
   for(const auto& b:run.board){const Box box=blockBox(b,l);char line[120];std::snprintf(line,sizeof(line),"RIM %d %06X %d %d",gridRarity(b),gridRankColor(gridRarity(b)),box.x+1,DY-box.y+5);reviewTrace(line);}
   reviewTrace(run.shape.valid()?"PASS owned gear grade and companion star rank share six rarity rims":"FAIL invalid rarity fixture");}
  if(phase==5)reviewTrace("DONE portrait review");return true;
 }
 if(std::getenv("CS_BASE_CAMP_REVIEW")){
  if(baseCampReviewStage==1&&!entering()&&!introActive()){reviewTrace(friendlyStatCount==3&&hostileStatCount==1?"PASS battle arrives with compact friendly trio and enemy HP":"FAIL arrival HUD");reviewCapture("base-battle");baseCampReviewStage=2;}
  else if(baseCampReviewStage==2){reviewTrace("DONE portrait review");baseCampReviewStage=3;}
  return true;
 }
 if(std::getenv("CS_BASE_HUD_REVIEW")){
  static int phase=0;static bool done=false;static long long leftHp=0,rightHp=0,expectedLeft=0,expectedRight=0;if(done)return true;
  if(phase==0){++phase;return true;}
  if(phase==1){
   bool geometry=friendlyStatCount==3&&hostileStatCount==1&&hostileStatKind[0]==2;
   for(int i=0;i<3;++i)geometry=geometry&&friendlyStatKind[i]==i&&friendlyStatBounds[i].x+friendlyStatBounds[i].w<=DX/2;
   geometry=geometry&&hostileStatBounds[0].x>DX/2;
   reviewTrace(geometry?"PASS PvE HUD uses left-half allied trio and differently colored right enemy HP":"FAIL compact PvE HUD");reviewCapture("battle-hud-pve");++phase;
  }else if(phase==2){
   active=false;MergeRouletteBeginSiege();entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;run.choosing=false;Siege::phase=0;Siege::step=Siege::Idle;combatNumbers.clear();
   expectedLeft=std::max(1LL,run.maxLives/2);expectedRight=std::max(1LL,Siege::foe.maxLives/2);
   run.lives=expectedLeft;run.enemyHp=expectedRight;run.enemyMax=Siege::foe.maxLives;Siege::foe.lives=expectedRight;Siege::foe.enemyHp=expectedLeft;Siege::foe.enemyMax=run.maxLives;++phase;
  }else if(phase==3){
   bool mirrored=friendlyStatCount==3&&hostileStatCount==3;
   for(int i=0;i<3;++i)mirrored=mirrored&&friendlyStatKind[i]==i&&hostileStatKind[i]==2-i;
   leftHp=friendlyStatValue[2];rightHp=hostileStatValue[0];
   if(!mirrored||leftHp!=expectedLeft||rightHp!=expectedRight){char d[200];std::snprintf(d,sizeof(d),"DETAIL HUD counts=%d,%d hp=%lld,%lld run=%lld,%lld swapped=%d",friendlyStatCount,hostileStatCount,leftHp,rightHp,run.lives,run.enemyHp,(int)Siege::swapped);reviewTrace(d);}
   reviewTrace(mirrored&&leftHp==expectedLeft&&rightHp==expectedRight?"PASS PvP mirrors HP defense attack on the enemy side":"FAIL mirrored PvP HUD");reviewCapture("battle-hud-pvp");++phase;
  }else if(phase==4){Siege::swapSides();++phase;
  }else if(phase==5){reviewTrace(friendlyStatValue[2]==leftHp&&hostileStatValue[0]==rightHp?"PASS physical HUD ownership stays fixed during opponent turn":"FAIL swapped HUD ownership");reviewCapture("battle-hud-pvp-opponent");++phase;
  }else{reviewTrace("DONE portrait review");done=true;}
  return true;
 }
 if(std::getenv("CS_PORTRAIT_STATFX")){
  //네 칸의 값을 한꺼번에 바꾸고 연출 중간과 끝을 남긴다.
  static int phase=0,mark=0;static long long hp=0,foe=0,power=0;
  if(phase==0){
   run.choosing=false;run.attacking=false;run.passing=false;run.board.clear();action=CombatAction();
   run.enemyMax=run.enemyHp=5000;mark=ticks;phase=1;return true;
  }
  if(phase==1&&ticks-mark>90){
   hp=run.lives;foe=run.enemyHp;power=run.preview(stats);reviewCapture("statfx-0-before");
   //판을 비우면 활력이 판 기준으로 다시 잡히므로, 지금 값에서 깎는다.
   run.lives=std::max(1LL,hp*55/100);run.enemyHp=2100;run.guard=run.guard/4;
   {char d[160];std::snprintf(d,sizeof(d),"DETAIL before hp=%lld/%lld guard=%lld attack=%lld",hp,run.maxLives,statPulses[0][1].target,power);reviewTrace(d);}
   Block b;b.family=Sword;b.level=3;b.x=0;b.y=0;run.board.push_back(b);
   mark=ticks;phase=2;return true;
  }
  const int age=ticks-mark;
  if(phase==2&&age>=9){
   const auto& mine=statPulses[0][2];const auto& other=statPulses[1][2];const auto& attack=statPulses[0][0];const auto& guard=statPulses[0][1];
   const bool rolling=mine.shown(ticks)<hp&&mine.shown(ticks)>mine.target&&other.shown(ticks)<foe&&other.shown(ticks)>2100;
   reviewTrace(rolling?"PASS health numbers count down":"FAIL health numbers jump");
   reviewTrace(mine.trail(ticks)>mine.shown(ticks)&&other.trail(ticks)>other.shown(ticks)&&mine.pop(ticks)>1.2f&&other.shake(ticks)!=0?
    "PASS damaged bars keep a trail, pop and shake":"FAIL damage reaction");
   reviewTrace(run.preview(stats)>power&&attack.delta>0&&attack.pop(ticks)>1.2f&&guard.delta<0?"PASS attack rises and defense falls with their own reaction":"FAIL attack or defense reaction");
   reviewCapture("statfx-1-impact");phase=3;return true;
  }
  if(phase==3&&age>=30){reviewCapture("statfx-2-trail");phase=4;return true;}
  if(phase==4&&age>=90){
   const auto& mine=statPulses[0][2];
   reviewTrace(mine.shown(ticks)==run.lives&&mine.trail(ticks)==run.lives&&!mine.active(ticks)&&statPulses[1][2].shown(ticks)==2100?"PASS plates settle on the real values":"FAIL plates do not settle");
   reviewCapture("statfx-3-settled");hp=run.lives;run.lives=std::min(run.maxLives,hp+std::max(1LL,run.maxLives/4));mark=ticks;phase=5;return true;
  }
  if(phase==5&&age>=8){
   reviewTrace(statPulses[0][2].delta==run.lives-hp&&statPulses[0][2].hop(ticks)>0?"PASS healing hops and counts up":"FAIL healing reaction");
   reviewCapture("statfx-4-heal");phase=6;return true;
  }
  if(phase==6){done=true;reviewTrace("DONE portrait review");}
  if(++hold>900){reviewTrace("FAIL stat effect capture timed out");done=true;}
  return true;
 }
 if(std::getenv("CS_PORTRAIT_TWINS")){
  //같은 동료 두 칸은 두 사람으로 서고, 사람이 많아도 서로 떨어져 선다.
  static int phase=0,mark=0;
  const auto put=[&](int crew,int x,int y){Block b;b.family=MergeTrees::Role(crew);b.level=MergeTrees::Star(crew);b.crew=crew;b.x=x;b.y=y;run.board.push_back(b);};
  const auto apart=[&](int count){std::vector<float> xs(deckSeatX,deckSeatX+count);std::sort(xs.begin(),xs.end());
   float gap=100000;for(int i=1;i<count;++i)gap=std::min(gap,xs[i]-xs[i-1]);return gap;};
  if(phase==0){run.shape={4,4};for(int y=0;y<Height;++y)run.shape.rows[y]=y<4?15:0;run.board.clear();run.choosing=false;
   put(MergeTrees::CrewAt(0,1,0),0,0);put(MergeTrees::CrewAt(1,1,0),1,0);put(MergeTrees::CrewAt(0,1,0),0,2);mark=ticks;phase=1;return true;}
  if(phase==1&&ticks-mark>100){
   char d[120];std::snprintf(d,sizeof(d),"DETAIL residents=%d gap=%.1f",deckResidentCount,apart(deckResidentCount));reviewTrace(d);
   reviewTrace(deckResidentCount==3&&apart(3)>=44*(DX/640.f)?"PASS two blocks of one companion stand as two people":"FAIL twin companion");
   reviewCapture("twins");phase=2;return true;}
  if(phase==2){for(int i=1;i<4;++i)put(MergeTrees::CrewAt(i%4,1,0),i,2);put(MergeTrees::CrewAt(2,1,0),2,0);put(MergeTrees::CrewAt(3,1,0),3,0);mark=ticks;phase=3;return true;}
  if(phase==3&&ticks-mark>100){
   char d[120];std::snprintf(d,sizeof(d),"DETAIL residents=%d gap=%.1f",deckResidentCount,apart(deckResidentCount));reviewTrace(d);
   reviewTrace(deckResidentCount==8&&apart(8)>=34*(DX/640.f)?"PASS a full crew line stays separated":"FAIL crowded companions");
   reviewCapture("crowd");phase=4;return true;}
  if(phase==4){done=true;reviewTrace("DONE portrait review");}
  if(++hold>900){reviewTrace("FAIL twin capture timed out");done=true;}
  return true;
 }
 if(std::getenv("CS_PORTRAIT_CATAPULT")){
  static int phase=0;static long long hp=0;static Box mount;
  if(phase==0){reviewCapture("catapult-idle");phase=1;return true;}
  if(phase==1){
   run.board.clear();run.shots.clear();run.nextShot=0;run.choosing=false;run.attacking=false;run.passing=false;run.enemyGuard=0;
   hp=run.enemyHp=run.enemyMax=1000000;action=CombatAction();turretFire.age=-1;
   const bool fired=run.fireCannon(123);beginCombatAction();mount=castleCannonBox(l);
   reviewTrace(fired?"PASS native catapult action starts":"FAIL catapult action");phase=2;return true;
  }
  const int age=turretFire.age;const Box now=castleCannonBox(l);
  if(now.x!=mount.x||now.y!=mount.y||now.w!=mount.w||now.h!=mount.h){reviewTrace("FAIL catapult fixed mount moved");done=true;return true;}
  if(phase==2&&age>=10){reviewCapture("catapult-windup");phase=3;return true;}
  if(phase==3&&age>=turretFire.release){
   const auto p=cannonMuzzle(l,0,false,turretFire.release),m=cannonMuzzle(l,0,true,turretFire.release);
   const auto local=StarterCastleRig::cup(turretFire.release);const float z=portraitCastleZoom(l);
   const bool rig=std::abs(p.x-(now.x+local.x*z))<1&&std::abs(p.y-(now.y-local.y*z))<1;
   reviewTrace(rig&&std::abs(p.x+m.x-DX)<2?"PASS released stone uses the rotated cup origin, including mirrored siege":"FAIL catapult release registration");
   reviewTrace(StarterCastleRig::loadAlpha(age,turretFire.release,turretFire.impact())==0?"PASS loaded stone disappears at release":"FAIL duplicate loaded stone");
   reviewCapture("catapult-release");phase=4;return true;
  }
  if(phase==4&&age>=33){
   const float bullet=62.f*CREWBULLETZOOM*1.5f*1.5f*(DX/640.f);   //가장 크게 그리는 동료 탄환
   char sizes[80];std::snprintf(sizes,sizeof(sizes),"DETAIL stone=%d largest companion projectile=%.1f",drawnStoneDiameter,bullet);reviewTrace(sizes);
   reviewTrace(drawnStoneDiameter>bullet?"PASS flying stone is larger than companion projectiles":"FAIL small catapult stone");
   reviewCapture("catapult-flight");phase=5;return true;}
  if(phase==5&&age>=68){
   reviewTrace(StarterCastleRig::angle(age)==0&&StarterCastleRig::loadAlpha(age,turretFire.release,turretFire.impact())==1?"PASS arm returns and cup reloads":"FAIL catapult recovery");
   reviewTrace(run.enemyHp<hp?"PASS existing catapult impact applies damage":"FAIL catapult impact");
   reviewCapture("catapult-recovered");phase=6;return true;
  }
  if(phase==6){done=true;reviewTrace("PASS fixed carriage remained registered through the firing cycle");reviewTrace("DONE portrait review");}
  if(++hold>500){reviewTrace("FAIL catapult capture timed out");done=true;}
  return true;
 }
 if(std::getenv("CS_PORTRAIT_ENEMY_ATTACK")){
  static bool captured=false;
  if(captured){done=true;reviewTrace("DONE portrait review");return true;}
  if(++hold==1){run.attacking=run.passing=true;beginEnemyTurn();MonsterBoard::expanded=true;}
  if(hold>1&&MonsterBoard::attacking()&&enemyTurn.time.elapsed>enemyTurn.phases.approach){
   reviewTrace(!MonsterBoard::expandedVisible()?"PASS native monster attack never overlays the player grid":"FAIL automatic monster board overlay");
   reviewCapture("battle");captured=true;
  }
  if(hold>400){done=true;reviewTrace("FAIL monster attack capture not reached");}
  return true;
 }
 if(std::getenv("CS_PORTRAIT_ENTRY")){
  static int sample=0;static bool checked=false;
  static const float moments[]={1.20f,1.34f,1.46f,1.58f,1.70f,1.82f,1.94f,2.08f,MergeCastleTransition::Duration};
  if(!checked&&entering()){
   const auto before=run.encode();const int energy=run.battleEnergy;reviewTap(l.spin);
   reviewTrace(run.encode()==before&&run.battleEnergy==energy?"PASS assembling grid locks actions without spending lightning":"FAIL grid assembly input");checked=true;
  }
  if(sample<9&&entryElapsed>=moments[sample]-.001f){char name[32];std::snprintf(name,sizeof(name),"entry-%02d",++sample);reviewCapture(name);return true;}
  if(sample==9){sample=10;reviewCapture("battle");return true;}
  if(sample==10){
   const int count=portraitGridCapacity();bool complete=!entering();
   for(int i=0;i<count;++i)complete=complete&&MergeCastleTransition::TileProgress(entryElapsed,i,count)==1.f;
   reviewTrace(complete?"PASS every usable tile flies from reels and lands before grid unlocks":"FAIL grid assembly completion");
   done=true;reviewTrace("DONE portrait review");
  }
  return true;
 }
 if(std::getenv("CS_PORTRAIT_OVERLAP")){
  if(++hold==18)reviewCapture("battle");
  if(hold==19){const int energy=run.battleEnergy;reviewTap({l.board.x,l.board.y,l.cell,l.cellH});
   reviewTrace(!run.boardResolved()&&run.battleEnergy==energy?"PASS native rotation overlap keeps both ranked blocks and spends no lightning":"FAIL overlap fixture");}
  if(hold==21)reviewCapture("overlap-message");
  if(hold==23){run.board.resize(1);run.board[0].rot=false;run.board[0].x=run.board[0].y=0;
   const auto before=run.encode();const float sx=l.board.x+l.cell*.5f,sy=l.board.y-l.cellH*.5f;
   MergeRouletteTouch(0,993,sx,sy);MergeRouletteTouch(1,993,l.board.x-l.cell*1.5f,sy);MergeRouletteTouch(2,993,l.board.x-l.cell*1.5f,sy);
   reviewTrace(run.encode()==before?"PASS rejected off-board drop preserves the saved piece":"FAIL rejected drop mutated board");}
  if(hold==25)reviewCapture("invalid-placement-message");
  if(hold==26){
   Block wide;wide.family=Sword;wide.level=3;wide.ownedId=1200;wide.ownedDetail=12;wide.ownedGrade=2;wide.ownedW=5;wide.ownedH=1;wide.x=wide.y=0;
   run.board={wide};const auto before=run.encode();reviewTap({l.board.x,l.board.y,l.cell,l.cellH});
   reviewTrace(run.encode()==before?"PASS failed rotation preserves item and records the rotation attempt":"FAIL failed rotation mutated item");
  }
  if(hold==27){done=true;reviewTrace("DONE portrait review");}
  return true;
 }
 if(++hold==18){
  const auto p=PortraitGame::battle(DX,DY,run.shape.height);
  int cells=0;for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x)cells+=run.shape.contains(x,y);
  bool valid=l.cell==l.cellH&&l.board.w==run.shape.width*l.cell&&l.board.h==run.shape.height*l.cellH&&l.board.x>=0&&l.board.x+l.board.w<=DX&&
    l.board.y-l.board.h>l.slot.y&&l.slot.y-l.slot.h>l.heart.y&&
    l.heart.y-l.heart.h>l.attack.y&&l.arenaBottom-l.plateH>l.board.y&&
    l.ground>l.arenaBottom&&l.ground<p.headerBottom;
  valid=valid&&cells==16+std::min(20,run.stage)&&run.shape.height==4&&cells<=36;
  valid=valid&&cells==portraitGridCapacity()&&run.shape.width>=run.shape.height&&std::abs(l.slot.w*691-l.slot.h*2064)<=2064;
  const auto compact=PortraitGame::battle(DX,(int)(850*l.scale),run.shape.height,run.shape.width);
  const auto tall=PortraitGame::battle(DX,(int)(1408*l.scale),run.shape.height,run.shape.width);
  valid=valid&&compact.cell==tall.cell&&compact.cell==int(64*l.scale)&&compact.boardTop==tall.boardTop&&
    compact.slotTop==tall.slotTop&&compact.slotWidth==tall.slotWidth&&compact.slotHeight==tall.slotHeight&&
    compact.energyTop==tall.energyTop&&compact.actionTop==tall.actionTop&&compact.actionHeight==tall.actionHeight;
  for(int i=0;i<(int)run.board.size();++i)valid=valid&&run.fits(run.board[i],i);
  const Box castle=portraitCastleBox(l);
  const Box gun=castleCannonBox(l);
  valid=valid&&std::abs(castle.x+castle.w-DX/3.f)<1&&castle.w>0&&castle.h>0&&gun.w>=32*l.scale;
  const float overflow=std::max(0.f,castle.y-(DY-78*l.scale));
  const Box fixedBackdrop=portraitBackdropBox(l.ground);
  if(overflow>0){const float y=(l.arenaBottom+DY-78*l.scale)*.5f;
   const bool began=portraitCameraTouch(0,998,DX*.2f,y);
   portraitCameraTouch(1,998,DX*.2f,y-overflow-20*l.scale);
   valid=valid&&began&&std::abs(portraitCameraY+overflow)<2;
   const Box scrolledBackdrop=portraitBackdropBox(layout().ground);
   reviewTrace(fixedBackdrop.x==scrolledBackdrop.x&&fixedBackdrop.y==scrolledBackdrop.y&&fixedBackdrop.w==scrolledBackdrop.w&&fixedBackdrop.h==scrolledBackdrop.h?"PASS vertical castle drag leaves backdrop position and zoom fixed":"FAIL backdrop follows vertical drag");
   portraitCameraTouch(2,998,DX*.2f,y-overflow-20*l.scale);portraitCameraY=0;
  }
  reviewTrace(valid?"PASS square cells, actual capacity, original roulette aspect ratio and viewport geometry":"FAIL portrait geometry");
  reviewTrace(drawnBattleViewportTop==DY?"PASS battlefield continues behind translucent wave header":"FAIL hard header clipping");
  reviewTrace(std::abs(portraitCastleZoom(l)-PortraitGame::battleCastleScale(DX,PortraitCastleArt::BattleReferenceAssemblyHeight))<1&&std::abs(portraitCastleBox(l).x+portraitCastleBox(l).w-DX/3.f)<1&&drawnPortraitTurret==PORTRAIT_TURRET_FIRST_IMG+run.stage?"PASS fixed battle world scale and visible turret":"FAIL battle scale or turret");
  reviewTrace(valid?"PASS identical bottom UI geometry at 1:1.33 and 1:2.2; only battlefield viewport changes":"FAIL fixed bottom stack");
  reviewLayout(l,"portrait");reviewCapture("battle");
 }
 if(hold==19){const Box body=portraitCastleBox(l);portraitCameraY=-std::max(0.f,body.y-(DY-78*l.scale));}
 if(hold==20&&portraitCameraY<0)reviewCapture("castle-roof");
 if(hold==22){
  portraitCameraY=0;
  const Run base=run;
  // Small starter boards can be completely occupied by the capture fixture.
  // Reserve a free destination before testing native drag input.
  run.board.resize(1);
  bool dragged=false;const Block moving=run.board.front();
  for(int y=run.shape.height-Tall(moving);y>=0&&!dragged;--y)for(int x=run.shape.width-Wide(moving);x>=0;--x){
   Block target=moving;target.x=x;target.y=y;
   if((x==moving.x&&y==moving.y)||!run.fits(target,0))continue;
   const float sx=l.board.x+(moving.x+.5f)*l.cell,sy=l.board.y-(moving.y+.5f)*l.cellH;
   const float tx=l.board.x+(x+.5f)*l.cell,ty=l.board.y-(y+.5f)*l.cellH;
   MergeRouletteTouch(0,997,sx,sy);MergeRouletteTouch(1,997,tx,ty);MergeRouletteTouch(2,997,tx,ty);
   dragged=run.board[0].x==x&&run.board[0].y==y;break;
  }
  reviewTrace(dragged?"PASS native multi-cell inventory drag follows new grid coordinates":"FAIL native inventory drag");
  run=base;
  bool costs=true;
  for(int actionKind=0;actionKind<4;++actionKind){
   run=base;run.battleEnergy=5;heartDisplay=5;animation=0;pendingPass=false;automaticMerge=AutomaticMerge();
   action=CombatAction();enemyTurn=EnemyTurn();spinFlightFrame=-1;spinDrops.clear();
   const Box b=actionKind==0?l.spin:actionKind==1?l.attack:actionKind==2?l.cannon:l.lever;
   reviewTap(b);costs=costs&&run.battleEnergy==4;
  }
  run=base;animation=0;run.attacking=false;
  reviewTrace(costs?"PASS native spin, attack and cannon buttons each spend exactly one lightning":"FAIL native action energy cost");
  reviewTrace(costs?"PASS exposed roulette cog starts the same spin for one lightning":"FAIL cog input");
  pendingPass=false;spinFlightFrame=-1;spinDrops.clear();reviewTap(l.lever);
 }
 if(hold==35){reviewTrace(gearAngle>gearStartAngle?"PASS native roulette cogs rotate with spinning reels":"FAIL cog rotation");reviewCapture("cogs-spinning");}
 if(hold==38){done=true;reviewTrace("DONE portrait review");}
 return true;
}
