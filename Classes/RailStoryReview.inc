// Real pointer/command actions drive the complete fresh-account sequence.
#include "QACannonTactics.h"
namespace RailStoryReview {
static const char* directory=nullptr;static bool pending=false,started=false,done=false;
static int previous=-1,wait=0;static std::set<int> captured;
static bool completionChecked=false;
static bool preparationPending=false;static int preparationWait=0;
static std::string captureName,captureRetry;static int captureRetries=0;
static bool starterOnly(){int gear=0,crew=0;for(int i=0;i<GetMaxInven();++i){const auto& it=robin.inven[i];if(it.type==EMPTY||it.count<=0)continue;if(it.type==ITEM_CREW)crew+=it.count;else if(IsEquipItemType(it.type))++gear;}const auto& worn=robin.charData[ROBIN].equip[EQUIP_WEAPON];if(directory){FILE* f=fopen((std::string(directory)+"phases.log").c_str(),"a");if(f){fprintf(f,"OBS starter gear=%d crew=%d saved_weapon=%d/%d id=%lld story=%d\n",gear,crew,worn.type,worn.detail,worn.id,robin.railStory);fclose(f);}}return gear==1&&crew==0&&worn.type==ITEM_SWORD&&worn.detail==ITEM_SWORD_STICK&&worn.id>0;}
static void trace(const char* line){if(!directory)return;FILE* f=fopen((std::string(directory)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",line);fclose(f);}}
static void capture(const char* name){
 if(captureName!=name){captureName=name;captureRetries=0;}
 mustRefresh=true;pending=true;
 cocos2d::utils::captureScreen([](bool ok,const std::string&){
  if(ok){pending=false;captureName.clear();trace("PASS story capture");}
  else if(++captureRetries<=3){captureRetry=captureName;trace("OBS native screenshot busy; defer capture without advancing QA input");}
  else {pending=false;trace("FAIL story capture");}
 },std::string(directory)+name+".png");
}
static bool tapBox(const Box& box){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;cocos2d::Touch touch;touch.setTouchInfo(993,box.x+box.w*.5f,DY-box.y+box.h*.5f);
 if(getenv("CS_QA_PVP_PLAY")&&!active){const auto point=touch.getLocation();char out[200];snprintf(out,sizeof(out),"OBS Core PVP pointer expected=%.1f,%.1f actual=%.1f,%.1f",box.x+box.w*.5f,box.y-box.h*.5f,point.x,point.y);trace(out);}
 core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);return true;}
static bool tap(int command){Box box;if(!RailStory::find(command,&box))return false;
 float x=box.x+box.w*.5f,y=box.y-box.h*.5f;
 // A content card can contain a separate action. Hit the requested command,
 // never assume its enclosing rectangle's centre is unobstructed.
 const int centreCommand=GetTouchFunc((int)x,(int)y);
 if(centreCommand!=command){
  bool found=false;const float samples[]={.5f,.15f,.85f,.3f,.7f};
  for(float row:samples){for(float col:samples){
   const float px=box.x+box.w*col,py=box.y-box.h*row;
   if(GetTouchFunc((int)px,(int)py)==command){x=px;y=py;found=true;break;}
  }if(found)break;}
  if(!found)return false;
  char note[160];snprintf(note,sizeof(note),"OBS QA exposed pointer target=%d centre_command=%d hit_command=%d",command,centreCommand,GetTouchFunc((int)x,(int)y));trace(note);
 }
 if(robin.railStory==RailStoryModel::EquipmentCard&&command>=TOUCH_FUNC_ITEMDETAIL&&command<TOUCH_FUNC_ITEMDETAIL+INVENTORY_COMMAND_RANGE){
  Core* layer=nullptr;for(auto node:curScene->getChildren())if((layer=dynamic_cast<Core*>(node)))break;
  if(!layer)return false;
  cocos2d::Touch touch;auto move=[&](float px,float py){const auto p=cocos2d::Director::getInstance()->convertToUI({px,py});touch.setTouchInfo(991,p.x,p.y);};
  move(x,y);layer->onTouchBegan(&touch,nullptr);
  move(x,y-18);layer->onTouchMoved(&touch,nullptr);layer->onTouchEnded(&touch,nullptr);
  trace(menuDepth==0?"PASS real equipment drag does not open details":"FAIL equipment drag opens details");
  move(x,y);layer->onTouchBegan(&touch,nullptr);
  trace(menuDepth==0?"PASS equipment pointer down defers action":"FAIL equipment opens on pointer down");
  move(x+1,y-1);layer->onTouchMoved(&touch,nullptr);layer->onTouchEnded(&touch,nullptr);
  const bool opened=menuDepth==1&&menuItem==command-TOUCH_FUNC_ITEMDETAIL;
  trace(opened?"PASS real Core pointer release opens guided equipment without manual key dispatch":"FAIL guided equipment tap lost");return opened;
 }
 Core* layer=nullptr;for(auto node:curScene->getChildren())if((layer=dynamic_cast<Core*>(node)))break;
 if(!layer)return false;cocos2d::Touch touch;touch.setTouchInfo(991,x,DY-y);
 layer->onTouchBegan(&touch,nullptr);layer->onTouchEnded(&touch,nullptr);return true;
}
#include "QAVisibleDrag.inc"
#include "QAEquipmentTour.inc"
#include "QACastleGrowthTour.inc"
#include "QASalvageTour.inc"
#include "QAChestEconomyTour.inc"
#include "QAEconomicBoundaries.inc"
#include "QAPartyProjectiles.inc"
#include "QARaidParty.inc"
#include "QAAttackRestart.inc"
#include "QAEarnedExpedition.inc"
#include "QAEarnedLoadout.inc"
static bool frozenNormalHold(int kind,const char* setting){
 const char* configured=getenv(setting);if(!configured)return true;
 struct State {bool started=false,finished=false;int reported=-1,tick=0;std::string model,assets;std::chrono::steady_clock::time_point at;};
 static State states[2];auto& state=states[kind];if(state.finished)return true;
 const auto ownership=[](){auto value=QAAccountSnapshot();const auto first=value.find(','),second=value.find(',',first+1),third=value.find(',',second+1);value.erase(second+1,third-second-1);return value;};
 if(!state.started){state.started=true;state.at=std::chrono::steady_clock::now();state.model=run.encode();state.assets=ownership();state.tick=ticks;}
 if(state.model!=run.encode()||state.assets!=ownership()||ticks!=state.tick){trace("FAIL frozen normal scene changes combat or owned assets");done=true;return false;}
 const int elapsed=(int)std::chrono::duration<double>(std::chrono::steady_clock::now()-state.at).count(),seconds=std::max(10,std::min(600,atoi(configured)));
 if(elapsed/10!=state.reported){state.reported=elapsed/10;char line[220];snprintf(line,sizeof(line),"OBS normal frozen kind=%s seconds=%d target=%d game_frame=%d render_frame=%u",kind==0?"pause":"defeat",elapsed,seconds,frame,cocos2d::Director::getInstance()->getTotalFrames());trace(line);}
 if(elapsed<seconds)return false;
 trace(kind==0?"PASS normal pause hold preserves combat and owned assets":"PASS normal defeat hold preserves combat and owned assets");state.finished=true;return true;
}
static bool pvpPlayTour();
template<bool TutorialStage=false> static bool normalEncounter(){
 static bool campaignSiege=false;
 if(getenv("CS_QA_NATIVE_CLOCK")&&(siegeActive||campaignSiege)){
  campaignSiege=true;
  return pvpPlayTour();
 }
 static bool entered=false,chest=false,finished=false,lossSeen=false;static int actions=0,spins=0,merges=0,attacks=0,shells=0,cooldown=0,cleared=0,observedWave=-1;
 static long long initialGold=0,initialEnergy=0;static auto began=std::chrono::steady_clock::now();
 if(stepVisibleDrag())return false;
 if(SupplyScene::open){
  for(const auto& target:SupplyScene::targets)if(target.command==2){
   if(!captured.count(210)){captured.insert(210);capture("qa-normal-owned-preparation");return false;}
   tapBox(target.box);trace(!SupplyScene::open?"PASS normal play confirms the existing owned preparation through Core input":"FAIL normal preparation confirmation");return false;
  }
  return false;
 }
 static int heartbeat=0;if(entered&&++heartbeat%600==0){char line[280];snprintf(line,sizeof(line),"OBS combat heartbeat wave=%d actions=%d spins=%d merges=%d attacks=%d hp=%lld enemy=%lld energy=%d board=%d tray=%d entering=%d intro=%d spin=%d deck=%d transition=%d attacking=%d animation=%d automerge=%d",run.wave,actions,spins,merges,attacks,run.lives,run.enemyHp,run.battleEnergy,(int)run.board.size(),(int)run.tray.size(),entering(),introActive(),spinFlying(),deckArriving(),waveTransition.active(),run.attacking,animation,automaticMerge.active());trace(line);capture("qa-normal-current");return false;}
 if(cooldown>0){cooldown=std::max(0,cooldown-(getenv("CS_QA_MARATHON")?4:1));return false;}if(finished){if(getenv("CS_QA_MARATHON")){entered=chest=finished=lossSeen=false;actions=spins=merges=attacks=shells=cleared=0;observedWave=-1;}return true;}
 const int target=TutorialStage?CastleTutorial::CompletionWave+1:getenv("CS_QA_ENCOUNTERS")?std::max(1,atoi(getenv("CS_QA_ENCOUNTERS"))):1;
 if(lossSeen){if(active){if(!frozenNormalHold(1,"CS_QA_NORMAL_DEFEAT_SECONDS"))return false;tapBox(gameOverChoice(0));cooldown=90;return false;}trace(drawHandle==MD_LOBBY?"PASS defeat returns to lobby through actual button":"FAIL defeat cannot return to lobby");finished=true;return true;}
 if(!entered){
  if(CastleConstructionPresentationActive()){
   if(CastleCompletionScene::age>=19&&tap(1900000300))trace("OBS normal play acknowledged actual elapsed construction through Core input");
   return false;
  }
  if(!active){if(resumePromptOpen)tapBox(resumeChoiceBox(getenv("CS_QA_HERO_OPENING")?0:1));else if(entryChoiceOpen)tapBox(entryChoiceBox(1));else tapBox(lobbyStart(layout()));cooldown=30;return false;}
  entered=true;observedWave=run.wave;began=std::chrono::steady_clock::now();initialGold=robin.gold;initialEnergy=robin.heart;
  char line[240];std::snprintf(line,sizeof(line),"OBS normal start castle=%d wave=%d hero_hp=%lld enemy_hp=%lld weapon=%d/%d gold=%lld energy=%lld",run.stage,run.wave,run.lives,run.enemyHp,ao[PLAYER].equip[EQUIP_WEAPON].type,ao[PLAYER].equip[EQUIP_WEAPON].detail,initialGold,initialEnergy);trace(line);trace(("OBS initial run "+run.encode()).c_str());capture("qa-normal-start");return false;
 }
 if(RewardPopup::open()){
  if(getenv("CS_QA_REWARD_CHECKPOINT")){
   const char* boundary=getenv("CS_QA_REWARD_BOUNDARY");
   if(boundary&&std::string(boundary)!="closed"){
    if(!RewardPopup::chestOpened){if(RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});return false;}
    const int at=std::string(boundary)=="opening"?RewardPopup::OpenFrame+4:std::string(boundary)=="card"?RewardPopup::CardStart+8:RewardPopup::summaryStart()+8;
    if(RewardPopup::age<at)return false;
    char message[160];snprintf(message,sizeof(message),"OBS actual reward interruption boundary=%s age=%d cards=%d ready=%d",boundary,RewardPopup::age,(int)RewardPopup::entries.size(),RewardPopup::ready());trace(message);
   }
   trace(("OBS checkpoint run "+run.encode()).c_str());trace("PASS actual committed reward checkpoint before opening chest");
   if(getenv("CS_QA_CRASH_CHECKPOINT")||getenv("CS_QA_SUSPEND_REWARD")){
    if(getenv("CS_QA_SUSPEND_REWARD")){MergeRouletteSuspend();NetSuspend();trace("OBS reward checkpoint called production NetSuspend hook");}
    std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"live-reward-account.txt");f<<QAAccountSnapshot()<<'\n';finished=true;return true;
   }
   capture("qa-reward-checkpoint");finished=true;return false;}
  if(!chest){for(const auto& item:RewardPopup::entries){char detail[180];snprintf(detail,sizeof(detail),"OBS actual encounter reward type=%d detail=%d count=%lld fragment_hero=%d",item.type,item.detail,item.count,item.fragmentHero);trace(detail);}chest=true;char line[200];std::snprintf(line,sizeof(line),"OBS normal victory wave=%d spins=%d merges=%d attacks=%d cannon=%d seconds=%.1f cards=%d hp=%lld/%lld",observedWave,spins,merges,attacks,shells,std::chrono::duration<float>(std::chrono::steady_clock::now()-began).count(),(int)RewardPopup::entries.size(),run.lives,run.maxLives);trace(line);char image[64];snprintf(image,sizeof(image),"qa-normal-reward-%02d",observedWave);capture(image);return false;}
  if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});else if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});else if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});return false;
 }
 if(chest){char line[200];std::snprintf(line,sizeof(line),"OBS normal confirmed wave=%d gold_delta=%lld energy_after=%lld active=%d account_stage=%d",observedWave,robin.gold-initialGold,robin.heart,active,robin.stage);trace(line);trace("PASS first normal encounter completes through real actions and reward confirmation");++cleared;
  if(cleared>=target||!active){if(!active)trace("PASS sortie completes and returns to lobby after reward");finished=true;cooldown=90;return false;}
  chest=false;observedWave=run.wave;actions=spins=merges=attacks=shells=0;initialGold=robin.gold;began=std::chrono::steady_clock::now();cooldown=30;return false;
 }
 if(run.lost){char line[200];snprintf(line,sizeof(line),"OBS first normal encounter lost wave=%d hp=%lld/%lld energy=%d spins=%d merges=%d attacks=%d cannon=%d",run.wave,run.lives,run.maxLives,run.battleEnergy,spins,merges,attacks,shells);trace(line);capture("qa-normal-loss");lossSeen=true;return false;}
 if(combatHudEntry>=0||entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active()||run.attacking||animation||automaticMerge.active())return false;
 if(getenv("CS_QA_HERO_OPENING")){
  int expected=1,seen=0;for(int h=1;h<3;++h)if(IsGetHero(h))expected|=1<<h;
  bool valid=run.board.size()==3&&run.tray.empty();
  for(const auto& b:run.board)if(b.family==Sword)seen|=1<<b.weaponHero;
  valid=valid&&(seen&expected)==expected;
  if(expected==7)for(const auto& b:run.board)valid=valid&&b.family==Sword;
  trace(valid?"PASS actual opening has each acquired hero weapon and exactly three total results":"FAIL actual opening weapon identities or result count");
  bool ordered=valid;int weaponIndex=0;
  for(int h=2;h>=0;--h)if(expected&(1<<h)){
   ordered=ordered&&weaponIndex<(int)run.board.size()&&run.board[weaponIndex].weaponHero==h&&reelSymbols[weaponIndex].weaponHero==h;
   if(weaponIndex>0)ordered=ordered&&run.board[weaponIndex-1].x<run.board[weaponIndex].x;
   ++weaponIndex;
  }
  trace(ordered?"PASS opening reels and grid follow hunter gunner captain left to right":"FAIL opening reel or grid hero order");
  bool spaced=drawnPartyVisible[0];
  for(int h=1;h<3;++h)if(expected&(1<<h)){
   const float gap=drawnPartyX[0]-drawnPartyX[h];
   spaced=spaced&&drawnPartyVisible[h]&&std::abs(gap-MergeCombat::HeroRearSpacing*h*DX/640.f)<1.f;
   char line[160];snprintf(line,sizeof(line),"OBS idle hero=%d rear_gap=%.1f captain_x=%.1f hero_x=%.1f",h,gap,drawnPartyX[0],drawnPartyX[h]);trace(line);
  }
  trace(spaced?"PASS actual idle rear heroes stand 96 and 192 logical pixels behind unchanged captain":"FAIL actual idle party spacing");
  const int wheel=PORTRAIT_WHEEL_FIRST_IMG+run.stage;
  if(sprite[wheel]){
   const float z=portraitCastleZoom(layout()),diameter=sprite[wheel]->getTexture()->getContentSizeInPixels().height*z;
   const float nearContact=drawnPortraitWheelBaseline-(int)(diameter*.08f)-diameter*.5f;
   const float farContact=nearContact+(int)(StarterCastleRig::FarWheelDy*(PortraitCastleArt::Sizes[run.stage].w/256.f)*z);
   const float nearRail=(float)layout().ground+PortraitGame::battleRailOffset(DX,portraitRailGauge(z)),farRail=nearRail+(int)portraitRailGauge(z);
   char line[180];snprintf(line,sizeof(line),"OBS wheel/rail contact near=%.1f/%.1f far=%.1f/%.1f",nearContact,nearRail,farContact,farRail);trace(line);
   trace(std::abs(nearContact-nearRail)<=2.f&&std::abs(farContact-farRail)<=2.f?"PASS both drawn wheel planes meet their separate rails":"FAIL wheel rail contact planes");
  }
  Run restored;restored.roster=&roster;
  trace(restored.decode(run.encode())&&restored.encode()==run.encode()?"PASS hero opening weapons survive MR3 roundtrip":"FAIL hero opening save");
  capture("qa-hero-weapons-ready");return true;
 }
 // A final manual merge can finish before the deferred post-spin counter
 // begins. The real controls remain disabled until endSpinTurn settles it.
 // Keep arranging unresolved cards, but never issue a paid action in this gap.
 if(pendingPass&&run.tray.empty()&&run.boardResolved()){
  trace("OBS QA waits for actual post-spin turn handoff before another paid command");
  return false;
 }
 if(getenv("CS_QA_NORMAL_PAUSE_SECONDS")){
  static int pausePhase=0;
  if(pausePhase==0){tapBox(layout().exit);if(!quitPromptOpen){trace("FAIL actual normal pause input");return true;}pausePhase=1;return false;}
  if(pausePhase==1){if(!quitPromptOpen){trace("FAIL normal pause closed without input");return true;}if(!frozenNormalHold(0,"CS_QA_NORMAL_PAUSE_SECONDS"))return false;tapBox(resumeChoiceBox(1));if(quitPromptOpen||!active){trace("FAIL actual normal pause cancel input");return true;}trace("PASS actual pause cancel resumes the same normal battle");pausePhase=2;return false;}
 }
 if(actions==0){trace(("OBS ready run "+run.encode()).c_str());
  if(getenv("CS_QA_DIFFICULTY_AUDIT")){
   long long ownedPower=std::max(1LL,stats.weapon*Run::HeroGearPct/100);int ownedCrew=0;
   for(int n=0;n<GetMaxInven();++n){const auto& it=robin.inven[n];if(it.type==ITEM_CREW&&it.count>0&&it.lv>0&&it.detail>=0&&it.detail<64&&MergeTrees::OwnerHero(it.detail)==hero.type){++ownedCrew;ownedPower=std::max(ownedPower,stats.crew[it.detail].power);}}
   const auto expected=MergeWave::waveHp(run.stage,run.wave,ownedPower);
   char audit[240];snprintf(audit,sizeof(audit),"OBS owned difficulty crew=%d owned_power=%lld reachable_power=%lld expected_hp=%lld actual_max=%lld",ownedCrew,ownedPower,HeroPartyBalance::difficultyPower(stats,roster,hero.type),expected,run.enemyMax);trace(audit);
   // Passive/held-gear synchronization may change the captain after spawning;
   // saved encounters also retain their original HP. Audit the actual quote in
   // waveHp instead of retroactively requiring the current stat quote here.
   trace("OBS current passive stats do not retroactively rescale an already spawned enemy");
  }
  if(getenv("CS_QA_MARATHON")){
   bool positions=drawnPartyVisible[0];for(int h=1;h<3;++h)if(IsGetHero(h))positions=positions&&drawnPartyVisible[h]&&std::abs((drawnPartyX[0]-drawnPartyX[h])/(DX/640.f)-64*h)<1.f&&std::abs(drawnPartyY[0]-drawnPartyY[h])<1.f;
   if(!positions){trace("FAIL unlocked party does not stand at actual 64/128 logical offsets on the same ground");return true;}
   trace("PASS actual drawn unlocked party stands 64/128 logical pixels behind captain on the same ground");
   static std::set<int> formationCaptured;if(run.wave==0&&formationCaptured.insert(robin.castle).second){char image[80];snprintf(image,sizeof(image),"qa-party-formation-%02d",robin.castle);capture(image);return false;}
   static std::set<int> bossCaptured;if(run.wave==14&&bossCaptured.insert(robin.castle).second){char image[80];snprintf(image,sizeof(image),"qa-region-final-boss-%02d",robin.castle);capture(image);return false;}
  }
 }
 if(getenv("CS_QA_COMBAT_CHECKPOINT")&&(getenv("CS_QA_CHECKPOINT_WAVE")?run.wave==atoi(getenv("CS_QA_CHECKPOINT_WAVE")):actions>=3)){
  tapBox(layout().exit);if(!quitPromptOpen){trace("FAIL actual combat checkpoint cannot pause through Core");return true;}
  MergeRouletteSuspend();NetSuspend();
  trace(("OBS checkpoint run "+run.encode()).c_str());trace("PASS actual combat checkpoint without further actions");capture("qa-combat-checkpoint");finished=true;return false;
 }
 if(++actions>120){trace("FAIL normal encounter cannot make progress within 120 actual actions");finished=true;return true;}
 const auto l=layout();
 if(getenv("CS_QA_CANNON_ONCE")&&(shells==0||getenv("CS_QA_CANNON_REPEAT"))&&run.battleEnergy>0&&run.boardResolved()){
  const int energy=run.battleEnergy,c=run.stage,lv=CastleVisualPartLevel(c,3);const long long shell=cannonShell();
  tapBox(l.cannon);if(!run.attacking||run.battleEnergy!=energy-1){trace("FAIL expanded castle cannon input or energy cost");return true;}
  char out[200];snprintf(out,sizeof(out),"PASS actual cannon fires castle=%d level=%d percent=%d shell=%lld energy_cost=1",c,lv,CastleMenuModel::CannonTurnPercent(c,lv),shell);trace(out);
  ++shells;cooldown=30;return false;
 }
 if(getenv("CS_QA_LOSE")){
  // Empty only transient battle cards through the real trash target. Keeping
  // supply-granting boots would refill energy and invalidate a defeat test.
  for(int i=0;i<(int)run.board.size();++i){const Box source=visibleCell(i,l);if(source.w){queueVisibleDrag(source,rouletteTrash(l));cooldown=24;return false;}}
  if(!run.tray.empty()){queueVisibleDrag(slotWindow(l.slot,0),rouletteTrash(l));cooldown=24;return false;}
  tapBox(l.spin);++spins;cooldown=30;return false;
 }
 // A legal model merge can still have an occluded pointer target. Do not
 // retry that unchanged pair forever; continue to another real action.
 static std::string mergeAttemptBoard;static std::set<std::pair<int,int>> rejectedMergeTouches;
 const auto currentMergeBoard=run.encode();if(mergeAttemptBoard!=currentMergeBoard){mergeAttemptBoard=currentMergeBoard;rejectedMergeTouches.clear();}
 const bool attackOnly=getenv("CS_QA_PLAY_POLICY")&&std::string(getenv("CS_QA_PLAY_POLICY"))=="attack-only";
 if(!attackOnly||!run.boardResolved()||!run.tray.empty())for(int a=0;a<(int)run.board.size();++a)for(int b=a+1;b<(int)run.board.size();++b){Block result;const Box source=visibleCell(a,l),target=visibleCell(b,l);if(!rejectedMergeTouches.count({a,b})&&source.w&&target.w&&run.mergedPreview(b,run.board[a],a,result)){
  const auto seq=run.mergeSeq;const int family=result.family,level=result.level;const auto inventory=QAAccountSnapshot();
  queueVisibleDrag(source,target,[a,b,seq,family,level,inventory](){if(run.mergeSeq!=seq){++merges;char line[180];if(family<Roles)snprintf(line,sizeof(line),"PASS actual Core battle crew merge family=%d star=%d crew=%d inventory_unchanged=%d",family,level,run.mergeResult.crew,inventory==QAAccountSnapshot());else snprintf(line,sizeof(line),"PASS actual Core battle gear merge family=%d star=%d inventory_unchanged=%d",family,level,inventory==QAAccountSnapshot());trace(line);}else{rejectedMergeTouches.insert({a,b});trace("OBS planned merge touch rejected; skip this pair until board changes");}});cooldown=24;return false;
 }}
 if(!run.boardResolved()){
  for(int i=0;i<(int)run.board.size();++i){const Box source=visibleCell(i,l);if(!source.w)continue;const auto original=run.board[i];if(run.fits(original,i))continue;
   for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){auto moved=original;moved.x=x;moved.y=y;if((x==original.x&&y==original.y)||!run.fits(moved,i))continue;
    const int grabX=(source.x-l.board.x)/l.cell-original.x,grabY=(l.board.y-source.y)/l.cellH-original.y;
    const auto before=run.encode();queueVisibleDrag(source,{l.board.x+(x+grabX)*l.cell,l.board.y-(y+grabY)*l.cellH,l.cell,l.cellH},[before](){trace(run.encode()!=before?"OBS moved overlapping battle card into actual empty cells through visible drag":"FAIL visible board move rejected");},true);cooldown=24;return false;
   }
  }
  int discard=-1;for(int i=0;i<(int)run.board.size();++i)if(!run.discardBlockReason(false,i)&&visibleCell(i,l).w&&(discard<0||run.board[i].level<run.board[discard].level))discard=i;
  if(discard>=0){const auto count=run.board.size();queueVisibleDrag(visibleCell(discard,l),rouletteTrash(l),[count](){trace(run.board.size()+1==count?"PASS visible overflow discard removes exactly one battle card through Core release":"FAIL visible overflow discard count");},true);cooldown=24;return false;}
 }
 if(!run.tray.empty()){
  const auto item=run.tray[0];bool fits=false;for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){auto b=item;b.x=x;b.y=y;fits|=run.fits(b);}
  if(fits)tapBox(slotWindow(l.slot,0));
  else if(!run.discardBlockReason(true,0)){queueVisibleDrag(slotWindow(l.slot,0),rouletteTrash(l),[](){trace("OBS discarded unplaceable pending battle card through visible Core drag");},true);}
  else {
   int discard=-1;for(int i=0;i<(int)run.board.size();++i)if(!run.discardBlockReason(false,i)&&visibleCell(i,l).w&&(discard<0||run.board[i].level<run.board[discard].level))discard=i;
   if(discard<0){trace("FAIL protected overflow has no visible legal discard or merge");return true;}
   queueVisibleDrag(visibleCell(discard,l),rouletteTrash(l),[](){trace("OBS freed a discardable board card while preserving the protected pending weapon");},true);
  }
  cooldown=24;return false;
 }
 const long long hit=run.preview(stats);
 const bool marathon=getenv("CS_QA_MARATHON")!=nullptr;
 if(marathon&&run.wave==14&&attacks==0&&run.battleEnergy>=3&&run.boardResolved()&&!run.board.empty()){tapBox(l.attack);++attacks;cooldown=30;return false;}
 if(!attackOnly&&run.boardResolved()&&run.battleEnergy>0){
  const auto attack=QACannonTactics::forecast(run,stats,cannonShell(),false),cannon=QACannonTactics::forecast(run,stats,cannonShell(),true);
  if(actions==1){char out[280];snprintf(out,sizeof(out),"OBS action comparison wave=%d weapon=%lld turret_pct=%d shell=%lld attack_damage=%lld cannon_damage=%lld attack_supply_after=%d cannon_supply_after=%d",run.wave,stats.weapon,CastleMenuModel::CannonTurnPercent(run.stage,CastleVisualPartLevel(run.stage,3)),cannonShell(),attack.damage,cannon.damage,attack.energy,cannon.energy);trace(out);}
  const bool needsGrowth=!cannon.lethal&&cannon.remaining>cannon.damage*cannon.energy&&run.canSpin()&&spins<2&&run.battleEnergy>2;
  if(!needsGrowth&&QACannonTactics::preferCannon(attack,cannon)){
   char out[240];snprintf(out,sizeof(out),"OBS tactical cannon wave=%d attack_damage=%lld cannon_damage=%lld attack_supply_after=%d cannon_supply_after=%d lethal=%d",run.wave,attack.damage,cannon.damage,attack.energy,cannon.energy,cannon.lethal);trace(out);
   const int energy=run.battleEnergy;tapBox(l.cannon);if(!run.attacking||run.battleEnergy!=energy-1){char diagnostic[512];snprintf(diagnostic,sizeof(diagnostic),"OBS cannon rejection energy=%d->%d attacking=%d pending=%d finger=%d picked=%d camera_finger=%d animation=%d auto_merge=%d resolved=%d at=%d,%d message=%s",energy,run.battleEnergy,run.attacking,pendingPass,finger,picked,portraitCameraFinger,animation,automaticMerge.active(),run.boardResolved(),l.cannon.x+l.cannon.w/2,l.cannon.y-l.cannon.h/2,message.c_str());trace(diagnostic);trace(("OBS cannon rejected run "+run.encode()).c_str());trace("FAIL tactical cannon Core input or energy debit");return true;}++shells;cooldown=30;return false;
  }
 }
 // QA must budget actual remaining actions rather than spin until a one-hit kill.
 const long long enemyPool=run.monsterHealth();
 const bool finishWithinBudget=hit>0&&enemyPool>0&&1+(enemyPool-1)/hit<=run.battleEnergy;
 const bool growthPolicy=getenv("CS_QA_PLAY_POLICY")&&std::string(getenv("CS_QA_PLAY_POLICY"))=="growth";
 const bool grow=marathon?(run.board.empty()||(spins<2&&run.battleEnergy>2&&hit<(enemyPool+run.battleEnergy-2)/std::max(1,run.battleEnergy-1))):(!finishWithinBudget||(growthPolicy&&spins==0&&hit<enemyPool))&&spins<2&&run.battleEnergy>2;
 if(run.canSpin()&&run.battleEnergy>1&&(run.board.empty()||grow)){tapBox(l.spin);++spins;}
 else if(!run.board.empty()){tapBox(l.attack);++attacks;}
 else{tapBox(l.cannon);++shells;}
 cooldown=30;return false;
}
#include "QAMarathon.inc"
#include "QAPvpFallenReplay.inc"
#include "QAHeroAcquisition.inc"
#include "QAHeroGrid.inc"
#include "QAPvpCaptain.inc"
#include "QAEconomyObservation.inc"
#include "QAPvpPlay.inc"
#include "QAModeHandoff.inc"
#include "QAPvpMelee.inc"
#include "QAPvpParty.inc"
#include "QAPvpGuideStart.inc"
#include "QAPvpCannon.inc"
#include "QASettings.inc"
#include "QALocalizationTour.inc"
#include "QAGridCatalog.inc"
#include "QAScrollProbe.inc"
#include "QAEarlyClock.inc"
}
bool ProgressionBronzeAdReviewChecks();
bool RailStoryNativeReview(const char* directory){
 if(!getenv("CS_RAIL_STORY_REVIEW"))return false;
 using namespace RailStoryReview;RailStoryReview::directory=directory;
 #include "TutorialRecoveryReview.inc"
 if(!captureRetry.empty()){const auto name=captureRetry;captureRetry.clear();capture(name.c_str());return true;}
 if(getenv("CS_QA_SHOP_TOUR")){
  static int phase=0,last=-1,lastTab=-1,seenTabs=0,settle=0;static bool ended=false;static std::string assets;static std::chrono::steady_clock::time_point bottom;
  if(ended||pending)return true;
  if(phase==0){NewGame();CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;RailStory::set(RailStoryModel::Shop);phase=1;return true;}
  if(phase==1){if(++settle<90)return true;if(!tap(TOUCH_FUNC_SHOP))return true;phase=2;return true;}
  if(phase==2){
   if(assets.empty()){assets=QAAccountSnapshot();std::ofstream f(std::string(directory)+"assets-before.txt");f<<assets;}
   const int tour=RailStory::shopTour;
   if(tour==1&&RailStory::shopHold<.2f)return true;
     if(tour==1&&lastTab!=RailStory::shopTourTab){
      lastTab=RailStory::shopTourTab;seenTabs|=1<<lastTab;
      char name[64];snprintf(name,sizeof(name),"tour-tab-%d",lastTab);capture(lastTab==0?"01-start":name);
      trace("PASS automatic overview visits the next real shop category");
     }
     if(tour!=last){last=tour;if(tour==2){bottom=std::chrono::steady_clock::now();char name[64];snprintf(name,sizeof(name),"tour-bottom-%d",RailStory::shopTourTab);capture(name);trace(scY[MENU_SHOP]==scT[MENU_SHOP]?"PASS tour reaches actual list bottom":"FAIL incomplete shop tour");}if(tour==3)trace(std::chrono::duration<float>(std::chrono::steady_clock::now()-bottom).count()>=.3f?"PASS short bottom dwell before return":"FAIL bottom dwell");}
   if(tour<4){if(RailStory::target()!=0)trace("FAIL purchase enabled during tour");return true;}
   {std::ofstream f(std::string(directory)+"assets-after.txt");f<<QAAccountSnapshot();}
   if(QAAccountSnapshot()!=assets){trace("FAIL browsing changed account");ended=true;return true;}
     if(seenTabs!=7){trace("FAIL overview omitted a shop category");ended=true;return true;}
     trace("PASS overview visits treasure currency packages then returns without a purchase");
   Box box;if(!RailStory::find(TOUCH_FUNC_PROGRESSION+120,&box))return true;
   trace(box.y>100&&box.y<DY-180?"PASS returns to actual bronze free draw":"FAIL free draw offscreen");capture("03-bronze-guide");phase=3;return true;
  }
  if(phase==3){if(!tap(TOUCH_FUNC_PROGRESSION+120))return true;phase=4;return true;}
  if(phase==4){trace(robin.progression[Progression::ChestDay]==Progression::day(MC_knlCurrentTimeStamp())?"PASS actual free draw grants its daily reward":"FAIL daily draw");capture("04-reward");phase=5;return true;}
  if(phase==5){
   if(RewardPopup::open()){
    if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});
    else if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});else if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});
    return true;
   }
   if(RailStory::reaction!=1)return true;
   trace(popUpCnt>0&&curMenu==MENU_SHOP&&robin.railStory==RailStoryModel::FreeChest?"PASS reward returns to shop with daily reminder":"FAIL reward exits shop");capture("05-daily-reminder");settle=0;phase=6;return true;
  }
  if(phase==6){if(++settle<75)return true;if(!tapBox(RailStory::nextBox))return true;phase=7;return true;}
  if(phase==7){
   if(RailStory::reaction!=2)return true;Box back;
   trace(RailStory::target()==TOUCH_FUNC_POPUP_CLOSE&&RailStory::find(TOUCH_FUNC_POPUP_CLOSE,&back)?"PASS explicit back owns exit spotlight":"FAIL exit target");capture("06-back-guide");phase=8;return true;
  }
  if(phase==8){if(!tap(TOUCH_FUNC_POPUP_CLOSE))return true;phase=9;return true;}
  if(phase==9){
   if(popUpCnt>0||robin.railStory!=RailStoryModel::Complete)return true;
   trace("PASS tutorial completes only after actual shop back input");if(!tap(TOUCH_FUNC_SHOP))return true;settle=0;phase=10;return true;
  }
  if(phase==10){
   if(++settle<75)return true;
   Box video,paid;const bool buttons=RailStory::find(TOUCH_FUNC_PROGRESSION+124,&video)&&RailStory::find(TOUCH_FUNC_SHOP_BUYBOX1,&paid);
   if(!buttons||video.h<48||paid.h<48||video.y-video.h<24){scY[MENU_SHOP]=Min(scT[MENU_SHOP],scY[MENU_SHOP]+16);return true;}
   trace(video.x+video.w<=paid.x&&video.h>=48&&paid.h>=48?"PASS separate advertisement and reduced gold buttons":"FAIL bronze button overlap");
   capture("07-bronze-ad-and-gold");phase=11;return true;
  }
  if(phase==11){trace(ProgressionBronzeAdReviewChecks()?"PASS ad completed once; cancel failure stale and duplicate callbacks grant nothing":"FAIL bronze ad settlement");capture("08-ad-reward");trace("DONE shop return ad review");ended=true;return true;}
  return true;
 }
 if(getenv("CS_QA_NAMED_ROOM_GUIDE")){
  static int phase=0,pause=0;static bool ended=false,clockLogged=false;static long long gold=0,paidGold=0,paidUntil=0,materials[2]={};static std::string assets;static Box acknowledge;
  if(ended||pending)return true;
  if(phase==0){
   NewGame();CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;
   robin.castle=0;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=1;robin.castleConstruction={};
   robin.gold=480;for(int m=0;m<2;++m){const auto need=CastleUpgradeMaterial(0,0,0,m);if(need.count>0)GetItem(need.type,1,need.detail,0,need.count,false);}
   robin.railStoryDeferredSupplies=false;robin.railStoryRoomLevel=1;RailStory::set(RailStoryModel::Castle);phase=1;return true;
  }
  if(phase<9){if(++pause<60)return true;pause=0;}
  if(phase==1){
   const char *title="",*text="";RailStory::words(&title,&text);
   trace(std::strstr(text,CastleRoomGrowth::Room(0,0).name)?"PASS lobby instruction names the actual kitchen":"FAIL unnamed lobby room instruction");
   if(!tap(TOUCH_FUNC_POPUP_CASTLEMENU)){trace("FAIL named room menu entry");ended=true;return true;}phase=2;return true;
  }
  if(phase==2){
   const char *title="",*text="";RailStory::words(&title,&text);
   const auto& room=CastleRoomGrowth::Room(0,0);
   trace(robin.railStory==RailStoryModel::Castle&&RailStory::reaction==0&&std::strstr(title,room.name)&&std::strstr(text,CastleRoomGrowth::Description(room.effect))?"PASS kitchen explanation uses actual castle gold production":"FAIL generic or incorrect room explanation");
   const float zoom=1.35f*DX/640.f;trace(UiWrappedTextHeight(text,DX-64*DX/640,zoom)<=2*UiTextLineHeight(zoom)+1?"PASS named room explanation fits two lines":"FAIL room explanation wraps past two lines");
   capture("named-room-01-explanation");phase=3;return true;
  }
  if(phase==3){
   gold=robin.gold;assets=QAAccountSnapshot();acknowledge=RailStory::nextBox;
   if(!tap(1900000600)){trace("FAIL named room acknowledgement");ended=true;return true;}phase=4;return true;
  }
  if(phase==4){
   int row[4];Box action,confirm;
   const bool focused=CastleMenuRoomBounds(0,row)&&row[3]>=142&&RailStory::find(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE,&action)&&action.x>=row[0]&&action.y<=row[1]&&action.x+action.w<=row[0]+row[2]&&action.y-action.h>=row[1]-row[3];
   trace(robin.railStory==RailStoryModel::CastlePart&&focused&&!CastleMenuBlockPending(0)&&!RailStory::find(TOUCH_FUNC_CASTLE_NEW_CONFIRM,&confirm)?"PASS acknowledgement reveals the whole kitchen row without opening upgrade":"FAIL acknowledgement skipped room focus");
   trace(robin.gold==gold&&assets==QAAccountSnapshot()&&!CastleConstructionBusy()&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==0?"PASS explanation acknowledgement preserves gold materials and saved level zero":"FAIL explanation spent or upgraded");
   capture("named-room-02-focused");phase=5;return true;
  }
  if(phase==5){tapBox(acknowledge);phase=6;return true;}
  if(phase==6){
   trace(!CastleMenuBlockPending(0)&&!CastleConstructionBusy()&&robin.gold==gold?"PASS repeated acknowledgement location cannot open or pay upgrade":"FAIL stale acknowledgement triggered upgrade");
   if(!tap(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE)){trace("FAIL separate named room action");ended=true;return true;}phase=7;return true;
  }
  if(phase==7){
   trace(robin.railStory==RailStoryModel::CastleConfirm&&CastleMenuBlockPending(0)&&!CastleConstructionBusy()&&robin.gold==gold&&assets==QAAccountSnapshot()?"PASS separate actual room tap opens only its unpaid comparison":"FAIL named room quote flow");
   capture("named-room-03-comparison");phase=8;return true;
  }
  if(phase==8){
   if(!getenv("CS_QA_ROOM_COMPLETION_HIGHLIGHT")){trace("DONE named room guide review");ended=true;return true;}
   for(int m=0;m<2;++m){const auto need=CastleUpgradeMaterial(0,0,0,m);materials[m]=GetItemCount(need.type,need.detail,0);}
   paidGold=robin.gold-CastleMenuModel::ActualRoomCost(0,0);
   if(!tap(TOUCH_FUNC_CASTLE_NEW_CONFIRM)){trace("FAIL actual construction start input");ended=true;return true;}
   paidUntil=robin.castleConstruction.until;
   trace(CastleConstructionBusy()&&!robin.castleConstruction.committed&&robin.gold==paidGold&&paidUntil-robin.castleConstruction.started==CastleConstruction::quotedSeconds(CastleConstruction::Room,0,0,robin.castleProgress)?"PASS actual paid construction keeps its quoted deadline":"FAIL construction payment or clock");
   phase=9;return true;
  }
  if(phase==9){capture("named-room-04-working");phase=10;return true;}
  if(phase==10){
   if(AccountUpgradeActive()){
    if(getenv("CS_QA_BACK_MODAL")){capture("named-room-growth-modal");trace(RailStory::nextBox.w==0?"PASS growth modal owns presentation before back guidance":"FAIL tutorial overlaps growth modal");}
    if(tap(1900001180))trace("OBS actual growth confirmation before back spotlight");
    return true;
   }
   if(robin.castleConstruction.until!=paidUntil)trace("FAIL shortened construction deadline");
   else if(!clockLogged){trace("PASS paid construction deadline remains unchanged");clockLogged=true;}
   if(!robin.castleConstruction.committed){
    if(MC_knlCurrentTimeStamp()<paidUntil&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)!=0){trace("FAIL room applied before real deadline");ended=true;}
    return true;
   }
   bool exact=robin.gold==paidGold&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==1&&RailStory::completeRoom();
   for(int m=0;m<2;++m){const auto need=CastleUpgradeMaterial(0,0,0,m);exact=exact&&GetItemCount(need.type,need.detail,0)==materials[m]-need.count;}
   trace(exact?"PASS elapsed construction applies once with exact gold and materials":"FAIL duplicate completion charge or level");
   const char *title="",*text="";RailStory::words(&title,&text);
   if(!getenv("CS_QA_COMPLETION_BEFORE"))trace(std::strstr(title,u8"주방")&&std::strstr(text,"0%")&&std::strstr(text,"6%")?"PASS completed kitchen explanation shows actual zero to six percent":"FAIL missing completion effect delta");
   int row[4];const bool visible=CastleMenuRoomBounds(0,row);Box back;
   trace(visible&&row[3]>=142&&RailStory::target()==TOUCH_FUNC_POPUP_CLOSE&&RailStory::find(TOUCH_FUNC_POPUP_CLOSE,&back)?"PASS complete room and back target are visible":"FAIL completion room or back visibility");
   if(visible){FILE* f=fopen((std::string(directory)+"completion-row-bounds.txt").c_str(),"w");if(f){fprintf(f,"%d %d %d %d\n",row[0],row[1],row[2],row[3]);fclose(f);}}
   capture("named-room-05-completed");phase=11;return true;
  }
  if(phase==11){
   if(AccountUpgradeActive()){if(tap(1900001180))trace("OBS earned growth popup acknowledged through actual Core input");return true;}
   if(!tap(TOUCH_FUNC_POPUP_CLOSE)){trace("FAIL actual completed room back input");ended=true;return true;}
   phase=12;return true;
  }
  if(phase==12){if(popUpCnt>0)return true;trace(robin.gold==paidGold&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==1?"PASS explicit back preserves the paid completed room":"FAIL completion back changed progression");phase=13;return true;}
  if(phase==13){if(CastleCompletionScene::age<1.6f)return true;capture("named-room-06-completion-scene");phase=14;return true;}
  if(phase==14){trace("DONE room completion highlight review");ended=true;return true;}
  return true;
 }
 if(getenv("CS_QA_STAGED_FEATURES")){
  static int phase=0,pause=0;static bool ended=false;static long long energy=0,gold=0;static int preset=0;
  if(ended||pending)return true;
  if(phase>=3&&AccountUpgradeActive()){
   if(++pause>=90){pause=0;tap(1900001180);trace("OBS actual stage growth confirmation precedes companion guidance");}
   return true;
  }
  if(phase==0){
   NewGame();CastleTutorialLoad(CastleTutorial::Done);robin.railStory=RailStoryModel::Complete;robin.heroUnlockSeen=6;robin.heart=35;
   GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;energy=robin.heart;gold=robin.gold;preset=robin.progression[CrewPreset::StateIndex];phase=1;return true;
  }
  if(phase==20){
   if(SupplyScene::open){for(const auto& t:SupplyScene::targets)if(t.command==2){tapBox(t.box);return true;}return true;}
   if(gCastleTutorialStep==CastleTutorial::Done){
    trace(active&&(gCastleTutorialHints&CastleTutorial::HintCrewSkill)&&!run.pendingTutorial?"PASS late companion skill completes without ending normal sortie":"FAIL late crew completion");
    capture("staged-late-crew-complete");phase=21;return true;
   }
   MergeTutorialReviewDrive(trace,capture,-1);return true;
  }
  if(++pause<90)return true;pause=0;
  if(phase==1){
   trace(!CrewFeatureUnlocked()&&!EarlyModeUnlocked(EarlyProgression::Expedition)?"PASS initial crew and expedition are locked":"FAIL initial feature gate");
   capture("staged-locked-lobby");tap(TOUCH_FUNC_POPUP_CREWLIST);tapBox(lobbyModeBox(layout(),1));phase=2;return true;
  }
  if(phase==2){
   touchFunc(TOUCH_FUNC_POPUP_CREWLIST);const bool direct=!MergeRouletteContinueNormalExpedition();
   trace(direct&&popUpCnt==0&&!entryChoiceOpen&&robin.heart==energy&&robin.gold==gold&&robin.progression[CrewPreset::StateIndex]==preset?"PASS locked Core and command entries preserve menus wallet and preset":"FAIL locked entry side effect");
   bool gearOnly=true;for(int tier=0;tier<6;++tier)for(const auto& c:ShopBoxCandidates(tier))gearOnly&=c.type!=ITEM_CREW;
   for(int wave=0;wave<15;++wave)for(int n=0;n<8;++n){GenerateEncounterBoxReward(BOX_REWARD0+EncounterLoot::skin(wave),0,wave);for(int i=0;i<boxCardItemCnt[0];++i)gearOnly&=boxCardItem[0][i].type!=ITEM_CREW;}
   SupplyScene::begin();for(const auto& c:SupplyScene::catalogue)gearOnly&=c.block.family>=Roles;SupplyScene::open=SupplyScene::ready=false;
   trace(gearOnly?"PASS locked warehouse and new chest loot contain equipment only":"FAIL early companion generation");
   CastleTutorialLoadSaved(8,CastleTutorial::CrewSkill,0);trace(gCastleTutorialStep==CastleTutorial::Goal?"PASS old early crew guide migrates to gear practice":"FAIL old crew migration");CastleTutorialLoad(CastleTutorial::Done);
   const bool begun=MergeRouletteContinueNormalSortie();bool poolGear=begun;for(int family:run.families)poolGear&=family>=Roles;
   trace(poolGear?"PASS fresh normal roulette uses equipment-only families":"FAIL fresh early roulette pool");
   SupplyScene::open=SupplyScene::ready=SupplyScene::admitted=false;
   // Prepared native receipt fixture: no time advance or real-account mutation.
   review=false;active=true;siegeActive=false;hero=ao[PLAYER];run=Run();run.roster=&roster;run.choosing=false;run.drafted=true;
   bool receipts=true;
   for(int wave=0;wave<14;++wave){run.attacking=true;run.enemyHp=0;run.damageDone=run.enemyMax;finishCombatTurn();receipts&=!CrewFeatureUnlocked()&&robin.mergeStageCleared==0;RewardPopup::onClose=nullptr;RewardPopup::closeNow();waveTransition=MergeCombat::WaveTransition();}
   trace(receipts?"PASS first fourteen native encounter receipts keep features locked":"FAIL pre-boss stage gate");
   run.attacking=true;run.enemyHp=0;run.damageDone=run.enemyMax;finishCombatTurn();
   trace(CrewFeatureUnlocked()&&EarlyModeUnlocked(EarlyProgression::Expedition)&&robin.mergeStageCleared==1&&run.pendingRegionClear?"PASS fifteenth native boss receipt unlocks both features":"FAIL regular clear unlock");
   RewardPopup::onClose=nullptr;RewardPopup::closeNow();active=false;run.pendingRewards.clear();robin.mergeRouletteRun[0]=0;waveTransition=MergeCombat::WaveTransition();GotoLobby();RailStory::update();phase=3;return true;
  }
  if(phase==3){
   int crews=0;for(const auto& e:RewardPopup::entries)crews+=e.type==ITEM_CREW;
   trace(robin.railStory==RailStoryModel::AfterBattle&&RewardPopup::open()&&crews==1&&(gCastleTutorialHints&CastleTutorial::HintCrewReward)?"PASS regular clear presents companion recruitment after the stage reward":"FAIL delayed recruitment");
   capture("staged-crew-unlock-reward");phase=30;return true;
  }
  if(phase==30){
   std::vector<RewardPopup::Entry> repeat;const auto assets=QAAccountSnapshot();const bool ok=RailStoryGrantGuidedSupplies(true,repeat);
   trace(ok&&repeat.empty()&&assets==QAAccountSnapshot()?"PASS recruitment receipt is granted once":"FAIL duplicate recruitment");
   bool crewPool=false;for(const auto& c:ShopBoxCandidates(0))crewPool|=c.type==ITEM_CREW;trace(crewPool?"PASS loot cache refreshes companion eligibility on unlock":"FAIL stale loot cache");
   RewardPopup::closeNow();phase=4;return true;
  }
  if(phase==4){const bool hit=tap(TOUCH_FUNC_POPUP_CREWLIST);trace(hit?"OBS actual crew entry pointer sent":"FAIL crew entry target unavailable");phase=5;return true;}
  if(phase==5){trace(popUpCnt>0&&curMenu==MENU_CREW?"PASS unlocked crew opens its actual menu":"FAIL unlocked crew entry");capture("staged-crew-menu");tap(TOUCH_FUNC_CREW_PRESET);phase=6;return true;}
  if(phase==6){tap(RailStory::target());phase=7;return true;}
  if(phase==7){trace(RailStory::crewAssigned()?"PASS acquired companion is registered through Core slot and card input":"FAIL delayed crew assignment");tap(TOUCH_FUNC_POPUP_CLOSE);phase=8;return true;}
  if(phase==8){
   trace(robin.railStory==RailStoryModel::Complete&&(gCastleTutorialHints&CastleTutorial::HintCrewMenu)?"PASS delayed crew guide returns to lobby without repeating equipment tutorial":"FAIL delayed crew return");
   tapBox(lobbyModeBox(layout(),1));phase=9;return true;
  }
  if(phase==9){
   const auto b=entryChoiceBox(2),p=entryChoiceBox(0);const float z=DX/640.f;
   trace(entryChoiceOpen&&p.h==(int)(460*z)&&b.w==(int)(304*z)&&b.h==(int)(72*z)&&b.y-b.h>p.y-p.h?"PASS unlocked expedition uses compact reward and cost dialog":"FAIL compact expedition geometry");
   capture("staged-expedition-unlocked");phase=90;return true;
  }
  if(phase==90){energy=robin.heart;gold=robin.gold;tapBox(entryChoiceBox(3));phase=10;return true;}
  if(phase==10){trace(!entryChoiceOpen&&robin.heart==energy&&robin.gold==gold?"PASS expedition cancel preserves wallet":"FAIL expedition cancel");tapBox(lobbyModeBox(layout(),1));phase=11;return true;}
  if(phase==11){tapBox(entryChoiceBox(2));phase=12;return true;}
  if(phase==12){
   trace(RewardPopup::open()&&robin.heart==energy-MergeExpedition::Cost&&robin.gold>gold?"PASS unlocked expedition confirms and charges once":"FAIL expedition transaction");RewardPopup::closeNow();
   MergeTutorial::reviewRestart();MergeRouletteContinueNormalSortie();phase=20;return true;
  }
  if(phase==21){const int hints=gCastleTutorialHints;const int packed=robin.progression[CrewPreset::StateIndex];const bool roundtrip=NetCastleRepairRoundtripSelfTest();trace(roundtrip&&gCastleTutorialHints==hints&&robin.progression[CrewPreset::StateIndex]==packed?"PASS staged hints and companion preset survive table serialization":"FAIL staged tutorial persistence");trace("DONE staged feature review");ended=true;return true;}
  return true;
 }
 if(getenv("CS_QA_LARGE_EXPEDITION_ACTION")){
  static int phase=0,pause=0;static bool ended=false;static long long energy=0,gold=0;
  if(ended||pending)return true;
  if(phase==0){
   NewGame();CastleTutorialLoad(CastleTutorial::Done);robin.railStory=RailStoryModel::Complete;robin.heroUnlockSeen=6;robin.mergeStageCleared=1;gCastleTutorialHints|=CastleTutorial::HintCrewReward|CastleTutorial::HintCrewMenu|CastleTutorial::HintCrewSkill;robin.heart=35;robin.gold=1000;
   GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;energy=robin.heart;gold=robin.gold;phase=1;return true;
  }
  if(++pause<30)return true;pause=0;
  if(phase==1){tapBox(lobbyModeBox(layout(),1));phase=2;return true;}
  if(phase==2){
   const auto b=entryChoiceBox(2),p=entryChoiceBox(0),hero=entryChoiceBox(4);const float s=DX/640.f;
   trace(entryChoiceOpen&&lobbyExpeditionMode&&b.w==(int)(304*s)&&b.h==(int)(72*s)&&b.x==(DX-b.w)/2&&b.y+(int)(32*s)<p.y-(int)(259*s)&&b.y-b.h>p.y-p.h+(int)(32*s)?"PASS expedition action is centered 304x72 with footer clearance":"FAIL expedition action bounds");
   capture("expedition-large-ready");phase=3;return true;
  }
  if(phase==3){tapBox(entryChoiceBox(3));phase=4;return true;}
  if(phase==4){
   trace(!entryChoiceOpen&&robin.gold==gold&&robin.heart==energy?"PASS expedition cancel preserves wallet":"FAIL expedition cancel");
   tapBox(lobbyModeBox(layout(),1));phase=5;return true;
  }
  if(phase==5){const auto b=entryChoiceBox(2);tapBox({b.x+8,b.y-8,16,b.h-16});phase=6;return true;}
  if(phase==6){
   trace(!entryChoiceOpen&&RewardPopup::open()&&!active&&robin.heart==energy-MergeExpedition::Cost&&robin.gold>gold?"PASS enlarged expedition left edge confirms and charges once":"FAIL enlarged expedition input");
   const auto paid=robin.heart;tapBox(entryChoiceBox(2));trace(robin.heart==paid?"PASS repeated pointer cannot charge expedition twice":"FAIL duplicate expedition cost");
   RewardPopup::closeNow();robin.heart=9;gold=robin.gold;phase=7;return true;
  }
  if(phase==7){tapBox(lobbyModeBox(layout(),1));phase=8;return true;}
  if(phase==8){tapBox(entryChoiceBox(2));phase=9;return true;}
  if(phase==9){
   trace(entryChoiceOpen&&!RewardPopup::open()&&robin.heart==9&&robin.gold==gold?"PASS enlarged expedition retains insufficient-energy guard":"FAIL expedition affordability");
   capture("expedition-large-insufficient");phase=10;return true;
  }
  trace("DONE large expedition action review");ended=true;return true;
 }
 if(getenv("CS_QA_EARLY_BUILD_SUPPORT")){
  static int phase=0,pause=0;static bool ended=false;static std::string inventory;
  if(ended||pending)return true;
  if(phase==0){
   NewGame();CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;
   robin.railStory=RailStoryModel::Battle;std::vector<RewardPopup::Entry> gifts;
   if(!RailStoryGrantSupplies(gifts)){trace("FAIL initial support receipt");ended=true;return true;}
   bool deferred=true;for(int m=0;m<2;++m){const auto need=CastleUpgradeMaterial(robin.castle,0,0,m);deferred=deferred&&GetItemCount(need.type,need.detail,0)==0;}
   trace(deferred&&robin.railStoryDeferredSupplies?"PASS construction materials are not an initial support grant":"FAIL premature material grant");
   std::vector<RewardPopup::Entry> boss;
   if(!RailStoryGrantGuidedSupplies(false,boss,true)){trace("FAIL boss clear material receipt");ended=true;return true;}
   const auto committed=QAAccountSnapshot();std::vector<RewardPopup::Entry> repeat;
   trace(RailStoryGrantGuidedSupplies(false,repeat,true)&&repeat.empty()&&QAAccountSnapshot()==committed?"PASS repeated boss clear cannot duplicate materials":"FAIL duplicate boss materials");
   SaveGame();RewardPopup::drawButton=rewardButton;RewardPopup::onClose=nullptr;RewardPopup::show(u8"전리품",boss,u8"확인");RewardPopup::finishReveal();
   phase=1;return true;
  }
  if(++pause<90)return true;pause=0;
  if(phase==1){
   int crews=0;bool materials=true;
   for(const auto& e:RewardPopup::entries)if(e.type==ITEM_CREW)++crews;
   for(int m=0;m<2;++m){const auto need=CastleUpgradeMaterial(robin.castle,0,0,m);bool shown=need.count<=0;
    for(const auto& e:RewardPopup::entries)if(e.type==need.type&&e.detail==need.detail&&e.count>=need.count)shown=true;
    materials=materials&&shown&&GetItemCount(need.type,need.detail,0)>=need.count;
   }
   trace(RewardPopup::open()&&!RewardPopup::collection&&RewardPopup::title==u8"전리품"&&crews==0&&materials&&!robin.railStoryDeferredSupplies&&robin.railStory==RailStoryModel::Battle?"PASS construction materials are guaranteed boss chest rewards":"FAIL boss chest materials");
   capture("early-support-reward");inventory=QAAccountSnapshot();phase=2;return true;
  }
  if(phase==2){
   std::vector<RewardPopup::Entry> gifts;const bool repeat=RailStoryGrantGuidedSupplies(false,gifts,true);
   RewardPopup::closeNow();RailStory::set(RailStoryModel::AfterBattle);RailStory::update();
   trace(repeat&&gifts.empty()&&!RewardPopup::open()&&QAAccountSnapshot()==inventory?"PASS repeated and resumed support does not duplicate rewards":"FAIL repeated early support");
   RailStory::set(RailStoryModel::Castle);phase=3;return true;
  }
  if(phase==3){tap(TOUCH_FUNC_POPUP_CASTLEMENU);phase=4;return true;}
  if(phase==4){
   trace(robin.railStory==RailStoryModel::Castle&&curMenu==MENU_CASTLE&&!RewardPopup::open()?"PASS facility guide follows the earlier reward":"FAIL facility guide interruption");
   capture("facility-after-early-support");phase=5;return true;
  }
  if(phase==5){tap(1900000600);phase=6;return true;}
  if(phase==6){
   trace(robin.railStory==RailStoryModel::CastlePart&&!RewardPopup::open()&&QAAccountSnapshot()==inventory?"PASS facility confirmation continues without another reward":"FAIL facility support replay");
   capture("facility-continues-without-reward");phase=7;return true;
  }
  if(phase==7){
   while(popUpCnt)ClosePopUp();NewGame();CastleTutorialLoad(CastleTutorial::Done);GotoLobby();LoadoutSetOpen(false);titleLobbyClock=-1;
   robin.railStoryDeferredSupplies=true;robin.railStoryRoomLevel=1;RailStory::set(RailStoryModel::Castle);RailStory::update();
   const auto saved=QAAccountSnapshot();bool enough=true;
   for(int m=0;m<2;++m){const auto need=CastleUpgradeMaterial(robin.castle,0,0,m);enough=enough&&GetItemCount(need.type,need.detail,0)>=need.count;}
   RailStory::update();trace(enough&&!robin.railStoryDeferredSupplies&&RewardPopup::open()&&RewardPopup::title==u8"스테이지 클리어 보상"&&QAAccountSnapshot()==saved?"PASS older pending clear is shown once as stage-clear reward":"FAIL pending clear migration");
   RewardPopup::closeNow();RailStory::update();trace(!RewardPopup::open()&&QAAccountSnapshot()==saved?"PASS acknowledging legacy clear never grants again":"FAIL duplicate migrated clear");
   trace("DONE early build support review");ended=true;return true;
  }
  return true;
 }
 if(getenv("CS_QA_LARGE_GUIDE_ACTION")){
  static int phase=0,pause=0;static bool ended=false;
  if(ended||pending)return true;
  if(phase==0){
   NewGame();CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;
   RailStory::set(RailStoryModel::Castle);phase=1;return true;
  }
  if(++pause<90)return true;pause=0;
  if(phase==1){
   if(!tap(TOUCH_FUNC_POPUP_CASTLEMENU)){trace("FAIL facility entry input");ended=true;return true;}
   phase=2;return true;
  }
  if(phase==2){
   Box face;const float s=DX/640.f;
   const bool found=RailStory::find(1900000600,&face);
   const Box expected={DX/2-(int)(152*s),(int)(184*s)+AdaptiveUi::portraitBottomInset(DX,DY),(int)(304*s),(int)(72*s)};
   const bool exact=found&&face.x==expected.x&&face.y==expected.y&&face.w==expected.w&&face.h==expected.h&&RailStory::nextBox.x==face.x&&RailStory::nextBox.y==face.y&&RailStory::nextBox.w==face.w&&RailStory::nextBox.h==face.h;
   trace(exact&&face.y-face.h>=MergeRouletteBottomNavHeight()+8*s?"PASS large guide face and input are 304x72 above the dock":"FAIL large guide bounds");
   Box skip;trace(!RailStory::find(1900000601,&skip)?"PASS later remains absent":"FAIL later restored");
   capture("facility-large-confirm");phase=3;return true;
  }
  if(phase==3){
   const Box face=RailStory::nextBox;
   tapBox({face.x+8,face.y-8,16,face.h-16});phase=4;return true;
  }
  if(phase==4){
   trace(robin.railStory==RailStoryModel::CastlePart||(robin.railStory==RailStoryModel::Castle&&RailStory::reaction==1)?"PASS newly enlarged left edge accepts real Core confirmation":"FAIL enlarged guide edge input");
   trace("DONE large guide action review");ended=true;return true;
  }
  return true;
 }
 if(getenv("CS_QA_EQUIPMENT_READABLE")){
  static int phase=0,pause=0;static bool ended=false;static long long gold=0,damage=0,power=0;static int inventoryCount=0;
  if(ended||pending)return true;
  if(phase==0){
   NewGame();GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;
   robin.railStory=RailStoryModel::Battle;std::vector<RewardPopup::Entry> gifts;
   if(!RailStoryGrantSupplies(gifts)){trace("FAIL readable equipment fixture");ended=true;return true;}
   CastleTutorialLoad(CastleTutorial::Done);RailStory::set(RailStoryModel::Equipment);phase=1;return true;
  }
  if(++pause<100)return true;pause=0;
  if(phase==1){tap(TOUCH_FUNC_COLLECTIONS);phase=2;return true;}
  if(phase==2){
   trace(curMenu==MENU_COLLECTIONS&&menuDepth==0?"PASS equipment menu opens through Core input":"FAIL equipment menu entry");
   capture("equipment-before-glove");tap(RailStory::target());phase=3;return true;
  }
  if(phase==3){
   trace(menuDepth==1&&robin.railStory==RailStoryModel::Equip?"PASS real glove detail opens":"FAIL glove detail");
   damage=ao[PLAYER].ps[PS_DMG];power=GetCombatPower(&ao[PLAYER]);gold=robin.gold;
   inventoryCount=GetItemCount(ITEM_GUNTLET,0,0);tap(RailStory::target());phase=4;return true;
  }
  if(phase==4){
   if(RailStory::reaction!=1||RailStory::reactionAge()<2.6f){pause=80;return true;}
   int panel[4],button[4],stats[4];EquipmentTutorialGuideBounds(panel,button,stats);
   const bool separated=panel[1]<=stats[1]-stats[3]-4&&panel[1]-panel[3]>=button[1]+8;
   trace(separated?"PASS lower glove guide and confirmation do not overlap hero stats":"FAIL equipment guide obscures stats");
   trace(RailStory::nextBox.x==button[0]&&RailStory::nextBox.y==button[1]&&RailStory::nextBox.w==button[2]&&RailStory::nextBox.h==button[3]?"PASS lower confirm paint and touch bounds match":"FAIL lower confirm bounds");
   trace(RailStory::beforeDamage==damage&&RailStory::beforePower==power&&ao[PLAYER].ps[PS_DMG]>damage&&GetCombatPower(&ao[PLAYER])>power?"PASS equipment delta uses actual before and after hero totals":"FAIL equipment delta");
   trace(robin.gold==gold&&GetItemCount(ITEM_GUNTLET,0,0)==inventoryCount?"PASS equipping guide preserves ownership and gold":"FAIL equipment guide grants or spends");
   capture("equipment-lower-guide");phase=5;return true;
  }
  if(phase==5){tap(1900000600);phase=6;return true;}
  if(phase==6){
   trace(RailStory::reaction==2&&robin.railStory==RailStoryModel::Equip&&curMenu==MENU_COLLECTIONS?"PASS lower confirmation proceeds to actual back practice":"FAIL lower confirmation");
   capture("equipment-back-practice");trace("DONE readable equipment review");ended=true;return true;
  }
  return true;
 }
 if(getenv("CS_QA_CREW_EQUIPMENT_GUIDE")){
  static int phase=0,pause=0,priorPreset=0,lessonCrew=-1;static bool ended=false;static std::string inventory;
  if(ended)return true;
  if(pending)return true;
  if(phase==0){
   NewGame();GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;
   robin.railStory=RailStoryModel::Battle;std::vector<RewardPopup::Entry> gifts;
   if(!RailStoryGrantSupplies(gifts)){trace("FAIL guided equipment receipt");ended=true;return true;}
   CastleTutorialLoad(CastleTutorial::Done);RailStory::set(RailStoryModel::AfterBattle);phase=1;return true;
  }
  if(RewardPopup::open()){
   if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});
   if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});
   return true;
  }
  if(++pause<90)return true;pause=0;
  if(phase==1){
   if(robin.railStory!=RailStoryModel::AfterBattle||RailStory::target()!=TOUCH_FUNC_POPUP_CREWLIST||RailStory::nextBox.w){trace("FAIL crew inspection did not precede equipment");ended=true;return true;}
   inventory=QAAccountSnapshot();priorPreset=robin.progression[CrewPreset::StateIndex];capture("guide-01-crew-entry");phase=10;return true;
  }
  if(phase==2){
   if(curMenu!=MENU_CREW||popUpCnt==0||robin.railStory!=RailStoryModel::AfterBattle||RailStory::target()!=TOUCH_FUNC_CREW_PRESET){trace("FAIL real crew slot lesson entry");ended=true;return true;}
   trace("PASS real crew menu is inspected before equipment");capture("guide-02-crew-menu");phase=20;return true;
  }
  if(phase==3){
   if(robin.railStory!=RailStoryModel::Equipment||RailStory::target()!=TOUCH_FUNC_COLLECTIONS||RailStory::nextBox.w){trace("FAIL separate equipment guide after crew back");ended=true;return true;}
   const char *title="",*text="";RailStory::words(&title,&text);
   trace(std::string(title)==u8"장비 확인"?"PASS equipment has its own correctly named guide":"FAIL equipment terminology");
   capture("guide-03-equipment-entry");phase=30;return true;
  }
  if(phase==4){
   if(curMenu!=MENU_COLLECTIONS||robin.railStory!=RailStoryModel::EquipmentCard||RailStory::gear()<0){trace("FAIL equipment item target");ended=true;return true;}
   capture("guide-04-equipment-menu");phase=40;return true;
  }
  if(phase==5){
   trace(menuDepth==1&&robin.railStory==RailStoryModel::Equip?"PASS actual equipment detail follows crew inspection":"FAIL equipment detail navigation");
   trace(QAAccountSnapshot()==inventory?"PASS inspecting menus does not duplicate recruitment or spend assets":"FAIL inspection mutated ownership");
   phase=50;return true;
  }
  if(phase==10){tap(TOUCH_FUNC_POPUP_CREWLIST);phase=2;return true;}
  if(phase==20){tap(TOUCH_FUNC_CREW_PRESET);phase=21;return true;}
  if(phase==21){
   const int n=RailStory::crewCard();
   if(n<0||CrewPresetSelectedSlot()!=0||RailStory::target()!=TOUCH_FUNC_ITEMDETAIL+n){trace("FAIL crew slot did not select a real owned card");ended=true;return true;}
   lessonCrew=robin.inven[n].detail;trace("PASS real Core input selects the first unlocked companion slot");
   capture("guide-02b-crew-slot-selected");phase=22;return true;
  }
  if(phase==22){tap(RailStory::target());phase=23;return true;}
  if(phase==23){
   const int packed=robin.progression[CrewPreset::StateIndex];
   trace(menuDepth==0&&CrewPreset::get(packed,0)==lessonCrew&&CrewPresetSelectedSlot()<0&&RailStory::target()==TOUCH_FUNC_POPUP_CLOSE?"PASS real Core card input registers the acquired companion":"FAIL companion assignment");
   robin.progression[CrewPreset::StateIndex]=priorPreset;const bool unchanged=QAAccountSnapshot()==inventory;robin.progression[CrewPreset::StateIndex]=packed;
   trace(unchanged?"PASS assignment changes only the saved companion preset":"FAIL companion assignment spends or grants assets");inventory=QAAccountSnapshot();
   Run draft;std::vector<Block> weapons,crew;SupplyScene::defaults(draft,weapons,crew);
   trace(crew.size()==1&&crew[0].crew==lessonCrew?"PASS assigned companion becomes the next sortie default":"FAIL assigned companion missing from sortie");
   capture("guide-02c-crew-assigned");phase=24;return true;
  }
  if(phase==24){tap(TOUCH_FUNC_POPUP_CLOSE);phase=3;return true;}
  if(phase==30){tap(TOUCH_FUNC_COLLECTIONS);phase=4;return true;}
  if(phase==40){tap(RailStory::target());phase=5;return true;}
  if(phase==50){tap(RailStory::target());phase=51;return true;}
  if(phase==51){phase=52;return true;}
  if(phase==52){
   if(!RailStory::worn()||RailStory::reaction!=1||RailStory::nextBox.w<=0){trace("FAIL equipment confirmation guide");ended=true;return true;}
   capture("guide-05-confirmation");phase=53;return true;
  }
  if(phase==53){tap(1900000600);phase=54;return true;}
  if(phase==54){
   trace(RailStory::reaction==2&&RailStory::target()==TOUCH_FUNC_POPUP_CLOSE?"PASS concise confirmation keeps the existing guide action":"FAIL confirmation action");
   if(getenv("CS_QA_NO_LATER")){phase=60;return true;}
   trace("DONE crew equipment guide review");ended=true;return true;
  }
  if(phase==60){tap(TOUCH_FUNC_POPUP_CLOSE);phase=61;return true;}
  if(phase==61){
   if(robin.railStory!=RailStoryModel::Castle){trace("FAIL facility guidance after equipment");ended=true;return true;}
   tap(TOUCH_FUNC_POPUP_CASTLEMENU);phase=62;return true;
  }
  if(phase==62){
   Box box;const int before=robin.railStory;
   const bool hidden=RailStory::skipBox.w==0&&!RailStory::find(1900000601,&box);
   RailStoryCommand(1900000601);
   trace(hidden&&before==RailStoryModel::Castle&&robin.railStory==before&&RailStory::nextBox.w>0?"PASS facility has no later button or hidden skip action":"FAIL facility later action");
   capture("guide-06-facility-no-later");phase=63;return true;
  }
  if(phase==63){tap(1900000600);phase=64;return true;}
  if(phase==64){
   trace(robin.railStory==RailStoryModel::CastlePart?"PASS facility confirmation continues existing tutorial":"FAIL facility confirmation progression");
   trace("DONE crew equipment guide review");ended=true;return true;
  }
  return true;
 }
 if(done)return true;
 if(pending){mustRefresh=true;return true;}
 if(started&&getenv("CS_QA_CASTLE_SMOKE_DEMO")){
  static int frame=0;++frame;
  if(frame==1){const char* account=getenv("CS_QA_ACCOUNT_PATH");
   if(!account||std::string(account).find("debug-smoke-account")==std::string::npos){trace("FAIL smoke demo requires isolated account");done=true;return true;}
   trace("OBS smoke visual fixture: temporary room damage only; no currency or ownership grants");
  }
  if(frame==60)capture("qa-healthy-chimney-smoke");
  if(frame==120){CastleRepairUpdate();robin.castleRepair.damage[6]=75;robin.castleRepair.damage[8]=75;robin.castleRepair.until[6]=robin.castleRepair.until[8]=0;trace("OBS smoke fixture damaged steam control and magic laboratory");}
  if(frame==180)capture("qa-damaged-room-smoke-a");
  if(frame==300){capture("qa-damaged-room-smoke-b");trace("DONE smoke visual demo");done=true;}
  return true;
 }
 if(getenv("CS_QA_SETTINGS")){if(settingsTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_LOCALIZATION")){if(localizationTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_GRID_CATALOG")){if(gridCatalogTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_SCROLL_PROBE")){if(scrollProbeTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_MODE_HANDOFF")){if(modeHandoffTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_PVP_CANNON")){if(pvpCannonTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_PVP_GUIDE_EARLY")){if(pvpGuideStartTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_PVP_PARTY")){if(pvpPartyTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_PVP_MELEE")){if(pvpMeleeTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_PVP_FALLEN_PROFILE")||getenv("CS_QA_PVP_FORECAST_PROFILE")){if(pvpFallenReplayTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_PVP_PLAY")){if(pvpPlayTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_ECONOMY_OBSERVE")){if(economyObservationTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_PVP_CAPTAIN")){if(pvpCaptainTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_HERO_GRID")){if(heroGridTour()){trace("DONE rail story review");done=true;}return true;}
 if(getenv("CS_QA_HERO_ACQUISITION")){if(heroAcquisitionTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&AccountUpgradeActive()&&!CastleConstructionPresentationActive()){tap(1900001180);return true;}
 if(started&&HeroUnlockPresentation::open()){
  if(HeroUnlockPresentation::age==90)capture(HeroUnlockPresentation::hero==DIANA?"qa-gunner-unlocked":"qa-hunter-unlocked");
  if(HeroUnlockPresentation::age>=100)tap(HeroUnlockPresentation::Confirm);return true;
 }
 // The final entry tick still clears touch targets after advancing its clock.
 // Wait for the shared dock's actual rendered input, not only clock completion.
 if(started&&getenv("CS_QA_MENUS")&&!active&&robin.railStory==RailStoryModel::Complete&&curMenu==MENU_PLAY&&popUpCnt==0){
  Box dock;
  if(lobbyUiEntryClock>=0||titleLobbyClock>=0||(MergeRouletteLobbyDockVisible()&&!RailStory::find(TOUCH_FUNC_LOBBY_ADVENTURE,&dock)))return true;
 }
 if(started&&getenv("CS_QA_RAID_PARTY")){if(raidPartyTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_ATTACK_RESTART")){if(attackRestartTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_EARLY_CLOCK")&&robin.railStory>=18){if(earlyClockTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_EARNED_EXPEDITION")){if(earnedExpeditionTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_EARNED_LOADOUT")){if(earnedLoadoutTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_FREE_CLAIMS")){if(freeClaimsTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_PARTY_PROJECTILES")){if(partyProjectileTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_MARATHON")){if(marathonTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_ECONOMIC_BOUNDARIES")){if(economicBoundariesTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_CHEST_ECONOMY")){if(chestEconomyTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_SALVAGE")){if(salvageTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_GROWTH")){if(castleGrowthTour()){trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_DECLINE_PENDING_REGION")){
  static int phase=0,attempts=0,level=0;static long long experience=0;static std::string assets;
  if(++attempts>600){trace("FAIL pending regional decline input timed out");done=true;return true;}
  if(phase==0){Run saved;if(!saved.decode(robin.mergeRouletteRun)||!saved.pendingRegionClear){trace("FAIL decline fixture lacks a paid regional presentation");done=true;return true;}assets=QAAccountSnapshot();level=robin.lv;experience=robin.exps;tapBox(lobbyStart(layout()));phase=1;return true;}
  if(phase==1){if(entryChoiceOpen){tapBox(entryChoiceBox(1));return true;}if(!resumePromptOpen)return true;tapBox(resumeChoiceBox(0));phase=2;return true;}
  if(active||resumePromptOpen||robin.mergeRouletteRun[0]||QAAccountSnapshot()!=assets||robin.lv!=level||robin.exps!=experience){trace("FAIL pending regional decline changes owned assets or retains the run");done=true;return true;}
  NetSuspend();{std::ofstream expected(std::string(directory)+"declined-account.txt");expected<<QAAccountSnapshot()<<'\n';}
  trace("PASS decline paid regional presentation preserves all owned assets and clears only the run");trace("DONE rail story review");done=true;return true;
 }
 if(started&&getenv("CS_QA_INSPECT")){if(++wait==30){char line[220];snprintf(line,sizeof(line),"OBS saved account gold=%lld castle=%d unlocked_stage=%d story=%d saved_run=%d",robin.gold,robin.castle,robin.mergeStageCleared,robin.railStory,robin.mergeRouletteRun[0]!=0);trace(line);capture("qa-account-reloaded");}if(wait==570){trace(CastleTutorialLive()?"FAIL completed tutorial still gates lobby":"PASS completed tutorial releases normal lobby gates");trace(CastleConstructionBusy()?"OBS construction receipt remains pending":"OBS construction receipt acknowledged");capture("qa-lobby-settled");}if(wait>=600&&!CastleConstructionPresentationActive()){trace("PASS actual account inspection without reward input");trace("DONE rail story review");done=true;}return true;}
 if(started&&getenv("CS_QA_STARTUP_CHECKPOINT")){if(++wait>=180){trace(starterOnly()?"PASS startup inventory remains one identified club with zero companions":"FAIL startup ownership changed without reward");trace("DONE startup checkpoint");done=true;}return true;}
 if(started&&getenv("CS_QA_MENUS")){if(equipmentTour()){trace("DONE rail story review");done=true;}return true;}
 if(!started&&getenv("CS_QA_RESUME_OPENING")){GotoLobby();if(robin.railStory==0)trace(starterOnly()?"PASS startup reload retains one identified club and no companions":"FAIL startup reload loses initial inventory or identity");else trace("OBS resuming saved tutorial progress without NewGame or injected rewards");while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;started=true;return true;}
 if(!started&&getenv("CS_QA_RESUME")){
  if(robin.railStory!=RailStoryModel::Complete){trace("FAIL QA resume account has not completed onboarding");done=true;return true;}
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;started=true;completionChecked=true;
  trace("OBS resumed actual saved account without NewGame or injected progression");return true;
 }
 if(!started){if(const char* path=getenv("CS_QA_ACCOUNT_PATH"))cocos2d::FileUtils::getInstance()->setWritablePath(path);if(!NetServerUrl()[0])NetInit();NewGame();GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;
  if(!getenv("CS_RAIL_STORY_LEGACY")){
   int owned=0,companions=0;for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type!=EMPTY&&robin.inven[n].count>0){if(robin.inven[n].type==ITEM_CREW)companions+=robin.inven[n].count;else ++owned;}
   const auto& weapon=ao[PLAYER].equip[EQUIP_WEAPON];bool clean=owned==1&&companions==0&&weapon.type==ITEM_SWORD&&weapon.detail==ITEM_SWORD_STICK&&weapon.id>0;
   for(int slot=0;slot<TOTALEQUIP;++slot)if(slot!=EQUIP_WEAPON&&ao[PLAYER].equip[slot].type!=EMPTY)clean=false;
   trace(clean?"PASS fresh account owns only the equipped wooden club and no combat companion":"FAIL fresh starting inventory");
  }
  if(getenv("CS_RAIL_STORY_LEGACY")){
   robin.railStory=RailStoryModel::Legacy;CastleTutorialLoad(CastleTutorial::Done);robin.gold=2000;CastleMenuModel::ActualRoomSlot(robin.castleProgress,0)=1;
   auto before=std::unique_ptr<ROBINDATA>(new ROBINDATA(robin));
   Run pending;pending.choosing=false;pending.drafted=true;Block block;block.family=Sword;block.level=1;block.x=block.y=0;pending.board.push_back(block);const auto encoded=pending.encode();
   snprintf(robin.mergeRouletteRun,sizeof(robin.mergeRouletteRun),"%s",encoded.c_str());robin.railStory=RailStoryModel::Warning;RailStory::set(RailStoryModel::Battle);
   trace(robin.railStory==RailStoryModel::Complete&&encoded==robin.mergeRouletteRun?"PASS returning player keeps an unfinished battle after the event":"FAIL saved battle overwritten by opening");
   robin=*before;
   const auto gold=robin.gold;const auto castle=robin.castle;const auto count=robin.count;
   RailStoryUpdate();
   trace(robin.railStory==RailStoryModel::Ruins&&gCastleTutorialStep==CastleTutorial::Done&&robin.gold==gold&&robin.castle==castle&&robin.count==count&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)==1?"PASS existing account starts synopsis on first lobby without losing progress":"FAIL legacy opening migration");
   trace(NetCastleRepairRoundtripSelfTest()&&robin.railStory==RailStoryModel::Ruins?"PASS migrated opening persists across account reload":"FAIL migrated story persistence");
  }
  bool loot=true;for(int c=0;c<19;++c)for(int hero=0;hero<3;++hero)for(int trial=0;trial<8;++trial){const int type=ITEM_SWORD+hero;const int d=StageClearWeaponDetail(type,c);loot=loot&&GetItemStar(type,d,0)==BalancePacing::clearWeaponStar(c);}
  trace(loot?"PASS stage-clear weapon quality follows nineteen castle bands without direct six-star drops":"FAIL stage-clear weapon curve");
  started=true;return true;}
 const int step=robin.railStory;
 if(preparationPending){
  if(step==RailStoryModel::Battle&&SupplyScene::open&&!active){trace("PASS first guide starts real preparation through Core pointer");preparationPending=false;}
  else {if(++preparationWait>1800){trace("FAIL first guide did not open actual preparation");done=true;}return true;}
 }
 if(Nickname::qaPending())return true;
 if(step!=previous){previous=step;wait=0;char line[64];snprintf(line,sizeof(line),"INFO story step %d",step);trace(line);}++wait;
 if(step==RailStoryModel::Complete&&completionChecked&&getenv("CS_QA_NORMAL_ENCOUNTER")){
  if(normalEncounter()){trace("DONE rail story review");done=true;}return true;
 }
 if(step==RailStoryModel::Battle){
  if(run.wave==1&&gCastleTutorialStep==CastleTutorial::Energy&&!captured.count(101)){
   if(RewardPopup::open()){
    trace(RewardPopup::entries.size()==3?"PASS first monster chest contains exactly three entries including gold and glove":"FAIL first monster chest exceeds three entries");
    captured.insert(101);bool noEntryEnergy=true,gold=false;
    for(const auto& e:RewardPopup::entries){if(e.type==ITEM_HEART)noEntryEnergy=false;if(e.type==ITEM_GOLD&&e.count==BalancePacing::encounterGold(robin.castle)+10*(robin.castle+1))gold=true;}
    trace(noEntryEnergy&&gold?"PASS encounter uses paced gold without legacy entry-energy refill":"FAIL encounter economy");
   }
  }
  MergeTutorialReviewDrive(trace,capture,-1);return true;
 }
 if(RewardPopup::open()){
  if(RewardPopup::collection&&wait==90){char state[160];snprintf(state,sizeof(state),"OBS guided collection age=%d end=%d ready=%d box=%d,%d,%d,%d draw=%d",RewardPopup::age,RewardPopup::endFrame(),RewardPopup::ready(),RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh,drawHandle);trace(state);capture("guided-support-input-state");return true;}
  if(RewardPopup::collection&&RewardPopup::age>20){const int shot=step==RailStoryModel::CastlePart?114:113;
   if(!captured.count(shot)){captured.insert(shot);capture(shot==114?"separate-construction-support":"separate-recruitment");trace("PASS earned clear or recruitment receipt is explicitly presented");return true;}}
  if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});
  else if(RewardPopup::waitingForNext())tapBox({DX/2-20,DY/2+20,40,40});else if(RewardPopup::ready()){const bool guided=RewardPopup::collection;tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});if(guided)trace(!RewardPopup::open()?"PASS guided support confirmation owns Core release during camera return":"FAIL guided support confirmation swallowed");}
  return true;
 }
 const bool dialogue=RailStoryModel::dialogue(step);
 if(step==RailStoryModel::Evening&&!captured.count(99)&&std::chrono::duration<float>(std::chrono::steady_clock::now()-RailStory::openingEntered).count()>=14.6f){
  captured.insert(99);capture("opening-parked");return true;
 }
 if(step==RailStoryModel::Evening&&!captured.count(100)&&std::chrono::duration<float>(std::chrono::steady_clock::now()-RailStory::openingEntered).count()>=16.5f){
  captured.insert(100);capture("opening-disembark");trace(campStoryNpc==-1?"PASS only captain disembarks before gameplay guide":"FAIL opening still spawns guide NPC");return true;
 }
 if(!captured.count(step)&&RailStory::shown==step&&(RailStoryModel::intro(step)||std::chrono::duration<float>(std::chrono::steady_clock::now()-RailStory::entered).count()>=.25f)){captured.insert(step);char name[64];snprintf(name,sizeof(name),"story-%02d",step);capture(name);
  const char *title="",*text="";RailStory::words(&title,&text);const float scale=DX/640.f,zoom=(RailStoryModel::intro(step)?1.2f:1.35f)*scale;
  trace(UiWrappedTextHeight(text,DX-(int)(64*scale),zoom)<=2*UiTextLineHeight(zoom)+1?"PASS story caption fits two lines":"FAIL story caption wraps past two lines");
  if(step==RailStoryModel::Warning||RailStoryModel::notice(step))trace(campStoryNpc==-1&&RailConversationCamera::zoom==1.f&&!RailStoryConversationActive()?"PASS gameplay guide keeps normal camera without NPC":"FAIL guide still stages a conversation");
  if(RailStoryModel::intro(step)){
   Box box;
   trace(!RailStory::find(TOUCH_FUNC_GOTOBATTLE,&box)?"PASS synopsis precedes lobby controls":"FAIL lobby shown behind synopsis");
   trace(!RailStory::find(1900000600,&box)&&!RailStory::find(1900000601,&box)?"PASS opening controls hidden without invisible touch targets":"FAIL opening controls remain interactive");
  }
  return true;
 }
 if(wait<24)return true;
 if(step==RailStoryModel::Complete){
  if(RailConversationCamera::visible())return true;
  if(!completionChecked){
  trace(campStoryNpc==-1&&RailConversationCamera::zoom==1.f?"PASS gameplay guide finishes without conversation camera or NPC":"FAIL guide changed camera or cast");
  const auto id=robin.railStoryGear;const int day=robin.progression[Progression::ChestDay];
  bool ok=RailStory::worn()&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)>0&&day==Progression::day(MC_knlCurrentTimeStamp());
  const int target=robin.railStoryRoomLevel;ok=ok&&target==(getenv("CS_RAIL_STORY_LEGACY")?2:1)&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)==target;
  ok=ok&&robin.railStory==RailStoryModel::Complete&&robin.railStoryGear==id&&robin.railStoryRoomLevel==target;
  RailStoryUpdate();ok=ok&&robin.railStory==RailStoryModel::Complete;
  trace(ok?"PASS real equip room upgrade free chest and story persistence":"FAIL story completion state");
  int companions=0;bool firstCompanion=false;
  for(int i=0;i<GetMaxInven();++i){const auto& item=robin.inven[i];if(item.type==ITEM_CREW&&item.count>0&&item.lv>0){companions+=(int)item.count;firstCompanion|=item.detail==CREW_GRANDFA||item.detail==CREW_UNCLE;}}
  trace(CrewFeatureUnlocked()&&firstCompanion?"PASS first tutorial boss companion joins permanently through its clear receipt":"FAIL companion recruitment gate");
  trace(detailCrewStats(CREW_GRANDFA,1,20,ROBIN).heroSkill&&MergeTrees::Star(CREW_GRANDFA)==1?"PASS starter hero caller uses actual one-star native skill":"FAIL starter hero caller metadata");
  const auto assets=QAAccountSnapshot();std::vector<RewardPopup::Entry> repeated;
  const bool once=RailStoryGrantSupplies(repeated)&&repeated.empty()&&QAAccountSnapshot()==assets;
  trace(once?"PASS completed starter receipt cannot recruit twice":"FAIL repeated starter grant");
  const Box siege=lobbyPvp(layout()),boss=BossRaidScene::lobbyBox();trace(boss.x==siege.x&&boss.y<siege.y-siege.h?"PASS boss badge below siege with aligned hitbox":"FAIL boss badge layout");
  completionChecked=true;}
  if(getenv("CS_QA_NORMAL_ENCOUNTER")&&!normalEncounter())return true;
  trace("DONE rail story review");done=true;return true;
 }
 if(RailStoryModel::intro(step))return true; // Hidden opening controls advance by narration time.
 if(RailStoryModel::notice(step)){if(!tap(1900000600))trace("FAIL gameplay notice confirm input");wait=0;return true;}
 if(step==RailStoryModel::Warning){
  if(!RailStory::guideReady())return true;
  tapBox({0,DY,2,2});trace(robin.railStory==step?"PASS first guide ignores unrelated touches":"FAIL first guide advances without action");
  tapBox(lobbyStart(layout()));preparationPending=true;preparationWait=0;wait=0;return true;
 }
 if(step==RailStoryModel::Equip&&RailStory::worn()&&RailStory::reaction==1){
  if(RailStory::reactionAge()>.6f&&!captured.count(110)){captured.insert(110);capture("equipment-stat-reaction");}
  if(RailStory::reactionAge()<2.6f)return true;
  trace(popUpCnt>0?"PASS equipment reaction retains menu until explicit back":"FAIL equipment reaction closed menu");
  tapBox(RailStory::nextBox);wait=0;return true;
 }
 if(step==RailStoryModel::Castle&&popUpCnt>0&&RailStory::reaction==0){tapBox(RailStory::nextBox);wait=0;return true;}
 if(step==RailStoryModel::CastleConfirm&&CastleConstructionBusy()&&!RailStory::completeRoom()){
  if(!captured.count(111)){captured.insert(111);capture("first-room-construction");trace("PASS tutorial waits for real paid construction timer");}return true;
 }
 if(step==RailStoryModel::CastleConfirm&&popUpCnt==0){
  if(CastleCompletionScene::age>1.5f&&!captured.count(112)){captured.insert(112);capture("tutorial-room-completion-focus");trace("PASS tutorial shows actual completed room zoom and effects before shop");}
  wait=0;return true;
 }
 if(step==RailStoryModel::FreeChest){
  if(RailStory::shopTourActive()){wait=0;return true;}
  if(RailStory::reaction==1){
   if(RailStory::nextBox.w>0&&RailStory::shown==step&&std::chrono::duration<float>(std::chrono::steady_clock::now()-RailStory::entered).count()>=.7f){
    tapBox(RailStory::nextBox);trace("PASS actual free chest reminder acknowledgement precedes back practice");wait=0;
   }
   return true;
  }
 }
 const int command=RailStory::target();Box box;if(!command||!RailStory::find(command,&box)){
  if(wait>240){trace("FAIL story target absent");done=true;}return true;}
 const int before=robin.railStory;const auto gold=robin.gold;
 tapBox({0,DY,2,2});
 trace(robin.railStory==before&&robin.gold==gold?"PASS wrong tutorial target cannot advance or spend":"FAIL story input gate");
 if(!tap(command))trace("FAIL real story action input");else trace("PASS actual story target action");wait=0;return true;
}
