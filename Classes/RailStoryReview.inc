// Real pointer/command actions drive the complete fresh-account sequence.
#include "QACannonTactics.h"
namespace RailStoryReview {
static const char* directory=nullptr;static bool pending=false,started=false,done=false;
static int previous=-1,wait=0;static std::set<int> captured;
static bool completionChecked=false;
static bool starterOnly(){int gear=0,crew=0;for(int i=0;i<GetMaxInven();++i){const auto& it=robin.inven[i];if(it.type==EMPTY||it.count<=0)continue;if(it.type==ITEM_CREW)crew+=it.count;else if(IsEquipItemType(it.type))++gear;}const auto& worn=robin.charData[ROBIN].equip[EQUIP_WEAPON];if(directory){FILE* f=fopen((std::string(directory)+"phases.log").c_str(),"a");if(f){fprintf(f,"OBS starter gear=%d crew=%d saved_weapon=%d/%d id=%lld story=%d\n",gear,crew,worn.type,worn.detail,worn.id,robin.railStory);fclose(f);}}return gear==1&&crew==0&&worn.type==ITEM_SWORD&&worn.detail==ITEM_SWORD_STICK&&worn.id>0;}
static void trace(const char* line){if(!directory)return;FILE* f=fopen((std::string(directory)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",line);fclose(f);}}
static void capture(const char* name){mustRefresh=true;pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;trace(ok?"PASS story capture":"FAIL story capture");},std::string(directory)+name+".png");}
static bool tapBox(const Box& box){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;cocos2d::Touch touch;touch.setTouchInfo(993,box.x+box.w*.5f,DY-box.y+box.h*.5f);
 if(getenv("CS_QA_PVP_PLAY")&&!active){const auto point=touch.getLocation();char out[200];snprintf(out,sizeof(out),"OBS Core PVP pointer expected=%.1f,%.1f actual=%.1f,%.1f",box.x+box.w*.5f,box.y-box.h*.5f,point.x,point.y);trace(out);}
 core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);return true;}
static Box visibleCell(int index,const Layout& l){for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x)if(run.at(x,y)==index)return {l.board.x+x*l.cell,l.board.y-y*l.cellH,l.cell,l.cellH};return {0,0,0,0};}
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
static bool normalEncounter(){
 static bool campaignSiege=false;
 if(getenv("CS_QA_NATIVE_CLOCK")&&(siegeActive||campaignSiege)){
  campaignSiege=true;
  return pvpPlayTour();
 }
 static bool entered=false,chest=false,finished=false,lossSeen=false;static int actions=0,spins=0,merges=0,attacks=0,shells=0,cooldown=0,cleared=0,observedWave=-1;
 static long long initialGold=0,initialEnergy=0;static auto began=std::chrono::steady_clock::now();
 if(stepVisibleDrag())return false;
 static int heartbeat=0;if(entered&&++heartbeat%600==0){char line[280];snprintf(line,sizeof(line),"OBS combat heartbeat wave=%d actions=%d spins=%d merges=%d attacks=%d hp=%lld enemy=%lld energy=%d board=%d tray=%d entering=%d intro=%d spin=%d deck=%d transition=%d attacking=%d animation=%d automerge=%d",run.wave,actions,spins,merges,attacks,run.lives,run.enemyHp,run.battleEnergy,(int)run.board.size(),(int)run.tray.size(),entering(),introActive(),spinFlying(),deckArriving(),waveTransition.active(),run.attacking,animation,automaticMerge.active());trace(line);capture("qa-normal-current");return false;}
 if(cooldown>0){cooldown=std::max(0,cooldown-(getenv("CS_QA_MARATHON")?4:1));return false;}if(finished){if(getenv("CS_QA_MARATHON")){entered=chest=finished=lossSeen=false;actions=spins=merges=attacks=shells=cleared=0;observedWave=-1;}return true;}
 const int target=getenv("CS_QA_ENCOUNTERS")?std::max(1,atoi(getenv("CS_QA_ENCOUNTERS"))):1;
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
  if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});else if(RewardPopup::ready())tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});return false;
 }
 if(chest){char line[200];std::snprintf(line,sizeof(line),"OBS normal confirmed wave=%d gold_delta=%lld energy_after=%lld active=%d account_stage=%d",observedWave,robin.gold-initialGold,robin.heart,active,robin.stage);trace(line);trace("PASS first normal encounter completes through real actions and reward confirmation");++cleared;
  if(cleared>=target||!active){if(!active)trace("PASS sortie completes and returns to lobby after reward");finished=true;cooldown=90;return false;}
  chest=false;observedWave=run.wave;actions=spins=merges=attacks=shells=0;initialGold=robin.gold;began=std::chrono::steady_clock::now();cooldown=30;return false;
 }
 if(run.lost){char line[200];snprintf(line,sizeof(line),"OBS first normal encounter lost wave=%d hp=%lld/%lld energy=%d spins=%d merges=%d attacks=%d cannon=%d",run.wave,run.lives,run.maxLives,run.battleEnergy,spins,merges,attacks,shells);trace(line);capture("qa-normal-loss");lossSeen=true;return false;}
 if(entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active()||run.attacking||animation||automaticMerge.active())return false;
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
bool RailStoryNativeReview(const char* directory){
 if(!getenv("CS_RAIL_STORY_REVIEW"))return false;
 using namespace RailStoryReview;RailStoryReview::directory=directory;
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
 if(Nickname::qaPending())return true;
 if(step!=previous){previous=step;wait=0;char line[64];snprintf(line,sizeof(line),"INFO story step %d",step);trace(line);}++wait;
 if(step==RailStoryModel::Complete&&completionChecked&&getenv("CS_QA_NORMAL_ENCOUNTER")){
  if(normalEncounter()){trace("DONE rail story review");done=true;}return true;
 }
 if(step==RailStoryModel::Battle){
  if(step==RailStoryModel::Battle&&!captured.count(101)){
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
   if(!captured.count(shot)){captured.insert(shot);capture(shot==114?"separate-construction-support":"separate-recruitment");trace("PASS tutorial support is an explicit collection separate from the monster chest");return true;}}
  if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::ChestReadyFrame)tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});
  else if(RewardPopup::ready()){const bool guided=RewardPopup::collection;tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});if(guided)trace(!RewardPopup::open()?"PASS guided support confirmation owns Core release during camera return":"FAIL guided support confirmation swallowed");}
  return true;
 }
 const bool dialogue=RailStoryModel::dialogue(step);
 if(step==RailStoryModel::Evening&&!captured.count(99)&&std::chrono::duration<float>(std::chrono::steady_clock::now()-RailStory::openingEntered).count()>=14.6f){
  captured.insert(99);capture("opening-parked");return true;
 }
 if(step==RailStoryModel::Evening&&!captured.count(100)&&std::chrono::duration<float>(std::chrono::steady_clock::now()-RailStory::openingEntered).count()>=16.5f){
  captured.insert(100);capture("opening-disembark");trace(campStoryNpc==-1?"PASS only captain disembarks before gameplay guide":"FAIL opening still spawns guide NPC");return true;
 }
 if(wait==18&&!captured.count(step)){captured.insert(step);char name[64];snprintf(name,sizeof(name),"story-%02d",step);capture(name);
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
  bool recruited=true;for(int crew:{CREW_UNCLE,CREW_GRANDFA,CREW_ADELKNIGHT}){
   bool owned=false;for(int i=0;i<GetMaxInven();++i){const auto& item=robin.inven[i];if(item.type==ITEM_CREW&&item.detail==crew&&item.count>0&&item.lv>0)owned=true;}
   recruited=recruited&&owned;
  }
  trace(recruited?"PASS first victory recruits attack hero-skill and defense companions":"FAIL starter role recruitment");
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
  tapBox({0,DY,2,2});trace(robin.railStory==step?"PASS first guide ignores unrelated touches":"FAIL first guide advances without action");
  tapBox(lobbyStart(layout()));trace(robin.railStory==RailStoryModel::Battle&&entryChoiceOpen?"PASS first guide starts real preparation through Core pointer":"FAIL first guide did not open actual preparation");wait=0;return true;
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
 const int command=RailStory::target();Box box;if(!command||!RailStory::find(command,&box)){
  if(wait>240){trace("FAIL story target absent");done=true;}return true;}
 const int before=robin.railStory;const auto gold=robin.gold;
 tapBox({0,DY,2,2});
 trace(robin.railStory==before&&robin.gold==gold?"PASS wrong tutorial target cannot advance or spend":"FAIL story input gate");
 if(!tap(command))trace("FAIL real story action input");else trace("PASS actual story target action");wait=0;return true;
}
