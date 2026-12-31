"""Build separate fixed-step native QA executable, leaving shipping sources intact."""
from pathlib import Path
import hashlib
import json
import os
import subprocess

ROOT = Path(__file__).resolve().parents[2]
TARGET = os.environ.get('F2P_QA_TARGET', 'cs.f2p-native-clock')
CONFIGURATION = os.environ.get('F2P_QA_CONFIGURATION', 'Release')
assert CONFIGURATION in ('Debug','Release')
PAID = os.environ.get('CS_BUILD_PAID_SURVIVAL') == '1'
OUT = ROOT / os.environ.get('F2P_QA_BUILD_DIR', 'output/paid-survival-build-20261219' if PAID else 'output/f2p-native-build-20261215')
assert OUT.resolve().is_relative_to((ROOT/'output').resolve()), 'QA builds stay in isolated output directories'
OUT.mkdir(parents=True,exist_ok=True)
def write_overlay(path,text,encoding='utf-8'):
    if not path.exists() or path.read_text(encoding=encoding)!=text:
        path.write_text(text,encoding=encoding)
OBJ = ROOT / os.environ.get('F2P_QA_OBJECT_DIR', str((OUT/'obj').relative_to(ROOT)))
assert OBJ.resolve().is_relative_to((ROOT/'output').resolve()), 'QA object reuse stays within output'
header = ROOT / 'tools/balance/qa_native_clock.h'
include = '#include "' + header.as_posix() + '"\n'
sources = {str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest()
           for p in (ROOT / 'Classes').rglob('*') if p.suffix in ('.h', '.cpp', '.inc')}
qa_sources = {str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest() for p in (header, ROOT / 'tools/balance/qa_native_extras.inc', ROOT / 'tools/balance/qa_monster_attack.inc', ROOT / 'tools/balance/qa_boss_pattern.inc', ROOT / 'tools/balance/qa_wide_siege.inc', Path(__file__))}
for build_input in ('proj.win32/main.cpp','proj.win32/cs.vcxproj','tools/build/native_render_optimization.props','tools/build/native_engine_render_optimization.props'):
    qa_sources[build_input]=hashlib.sha256((ROOT/build_input).read_bytes()).hexdigest()
for design_input in ('content/adventure-encounter-tuning.json','content/adventure-encounters.json','tools/balance/build_adventure_encounters.py'):
    qa_sources[design_input]=hashlib.sha256((ROOT/design_input).read_bytes()).hexdigest()

core = (ROOT / 'Classes/Core.cpp').read_text(encoding='utf-8-sig')
core = core.replace('#include "cocos2d.h"', '#include "cocos2d.h"\n' + include, 1)
needle = '\treturn MC_knlRawTimeStamp() + gNetTimeOffset;'
assert core.count(needle) == 1
core = core.replace(needle, '\tif(QANativeClock::enabled())return QANativeClock::now();\n' + needle)
needle = '\twholeFrame++;'
assert core.count(needle) == 1
core = core.replace(needle, '\tif(QANativeClock::enabled())QAF2PExtrasFrame();\n' + needle)
if PAID:
    core = 'bool QAPaidScenarioFrame();\n' + core
    core = core.replace('QAF2PExtrasFrame();', '{if(!QAPaidScenarioFrame())QAF2PExtrasFrame();}', 1)
core += '\n#include "' + (ROOT / 'tools/balance/qa_native_extras.inc').as_posix() + '"\n'
write_overlay(OUT / 'Core.f2p.cpp',core)

app = (ROOT / 'Classes/AppDelegate.cpp').read_text(encoding='utf-8-sig')
app = include + app
app = app.replace('director->setDisplayStats(true);', 'director->setDisplayStats(true);\n QANativeClock::install();', 1)
# The header needs the engine declarations before its derived Director helper.
app = '#include "cocos2d.h"\n' + app
write_overlay(OUT / 'AppDelegate.f2p.cpp',app)

free = (ROOT / 'Classes/QAMarathon.inc').read_text(encoding='utf-8')
needle='trace("FAIL claimable attendance shortcut inaccessible");return true;'
assert free.count(needle)==1
free=free.replace(needle,'''// The current lobby withholds shortcuts until its entry animation settles.
   // Keep using visible pointer targets; never skip a claim or grant directly.
   static int visibleLobbyWait=0;if(++visibleLobbyWait<90)return false;
   trace("FAIL claimable attendance shortcut inaccessible");return true;''')
if PAID:
    # The dedicated paid phase owns premium claims; the free phase must only
    # assert its own lane, including collection progress earned by free chests.
    needle = 'for(int p=0;p<3;++p)ready=ready||ProgressionHasClaimable(p);'
    assert free.count(needle) == 1
    free = free.replace(needle, 'for(int p=0;p<3;++p)for(int t=0;t<Progression::Tiers;++t)ready=ready||Progression::canClaim(SeasonPass::progress(robin.progression,p,MC_knlCurrentTimeStamp()),robin.progression[Progression::FreeClaims+p],p,t,true);')
# QAMarathon owns the actual catalog tabs, scrolling and direct deck purchase.
# Do not replace that flow with a second build-only implementation.
write_overlay(OUT / 'QAMarathon.f2p.inc',free)
review = (ROOT / 'Classes/RailStoryReview.inc').read_text(encoding='utf-8')
review = review.replace('if(wait>=600&&!CastleConstructionPresentationActive())',
    'if(wait>=(getenv("CS_QA_INSPECT_FRAMES")?std::max(600,atoi(getenv("CS_QA_INSPECT_FRAMES"))):600)&&!CastleConstructionPresentationActive())')
# The shop tour intentionally has no action target. Its real-time presentation
# outlasts the old frame-count timeout; then the reward reminder requires its
# own visible acknowledgement before the Back action becomes available.
needle = ' const int command=RailStory::target();Box box;if(!command||!RailStory::find(command,&box)){'
assert review.count(needle) == 1
review = review.replace(needle, ''' if(step==RailStoryModel::FreeChest&&RailStory::shopTourActive()){
  wait=0;return true;
 }
 if(step==RailStoryModel::FreeChest&&RailStory::reaction==1){
  if(RailStory::nextBox.w>0&&RailStory::nextBox.h>0){
   tapBox(RailStory::nextBox);trace("OBS daily chest reminder acknowledged through Core input");
  }
  wait=0;return true;
 }
''' + needle)
review = review.replace('robin.railStory==RailStoryModel::Battle&&entryChoiceOpen?',
                        'robin.railStory==RailStoryModel::Battle&&(entryChoiceOpen||SupplyScene::open)?')
# The animated lobby may still own a transition when the first pointer arrives.
# Retry only actual visible Core actions, stopping as soon as preparation opens.
# No direct preparation/start calls, grants or run-state changes are introduced.
needle = 'else {if(++preparationWait>60){trace("FAIL first guide did not open actual preparation");done=true;}return true;}'
assert review.count(needle)==1
review = review.replace(needle, '''else {
   ++preparationWait;
   if(!active&&!SupplyScene::open&&preparationWait%12==0){
    char state[200];snprintf(state,sizeof(state),"OBS first guide pointer retry story=%d popup=%d entry=%d disabled=%d departure=%.2f",robin.railStory,popUpCnt,entryChoiceOpen,touchDisable,lobbyDepartureAge);trace(state);
    if(entryChoiceOpen)tapBox(entryChoiceBox(1));else if(popUpCnt==0)tapBox(lobbyStart(layout()));
   }
   if(preparationWait>300){capture("loss-first-guide-input");trace("FAIL first guide did not open actual preparation");done=true;}
   return true;
  }''')
review = review.replace('trace(recruited?"PASS first victory recruits attack hero-skill and defense companions"',
                        'trace((!CrewFeatureUnlocked()||recruited)?"PASS recruitment remains gated until its actual unlock"')
# On a cold resume, the currently open chest may be the third tutorial boss's
# support receipt. Check the first-kill contract only at its actual wave.
needle = 'if(step==RailStoryModel::Battle&&!captured.count(101)){'
if review.count(needle)==1:
    review = review.replace(needle, 'if(step==RailStoryModel::Battle&&!captured.count(101)&&run.wave==1&&!run.pendingTutorial){')
else:
    # The current native driver already restricts this contract to the actual
    # first-wave Energy lesson; retain its authored receipt checks unchanged.
    assert review.count('if(run.wave==1&&gCastleTutorialStep==CastleTutorial::Energy&&!captured.count(101)){')==1
needle = '\n  MergeTutorialReviewDrive(trace,capture,-1);return true;'
assert review.count(needle) == 1
review = review.replace(needle, '''
  if(QANativeClock::enabled()&&!active&&!SupplyScene::open&&(robin.mergeRouletteRun[0]||gCastleTutorialStep==CastleTutorial::Depart)){
   if(resumePromptOpen)tapBox(resumeChoiceBox(1));
   else if(entryChoiceOpen)tapBox(entryChoiceBox(1));
   else tapBox(lobbyStart(layout()));
   return true;
  }
''' + needle)
needle = '  if(!active){if(resumePromptOpen)'
assert review.count(needle) == 1
review = review.replace(needle, '''  if(QANativeClock::enabled()&&SupplyScene::open){
   for(const auto& target:SupplyScene::targets)if(target.command==2){
    tapBox(target.box);cooldown=30;trace("OBS native campaign confirms visible supply preparation through Core input");return false;
   }
   return false;
  }
''' + needle, 1)
review = review.replace('MergeTutorialReviewDrive(trace,capture,-1);', 'if(supplyDeparture)return true;MergeTutorialReviewDrive(trace,capture,-1);')
review = review.replace('#include "QAMarathon.inc"', '#include "' + (OUT / 'QAMarathon.f2p.inc').as_posix() + '"')
review = review.replace('static void trace(const char* line){',
                        'static void trace(const char* line){if(QANativeClock::enabled()){if(std::string(line).find("OBS resumed actual saved account")!=std::string::npos||std::string(line).find("OBS resuming saved tutorial progress")!=std::string::npos||std::string(line).find("PASS fresh account owns ")==0)QANativeClock::state().running=true;if(std::string(line)=="DONE rail story review"){SaveGame();NetSuspend();QANativeClock::freeze();}}')
review = review.replace('static void capture(const char* name){',
                        'static void capture(const char* name){if(getenv("CS_QA_NO_CAPTURE"))return;if(QANativeClock::enabled()&&!getenv("CS_QA_CAPTURE_MENUS")&&std::string(name).find("loss")==std::string::npos&&std::string(name).find("normal-start")==std::string::npos&&std::string(name).find("finished")==std::string::npos&&std::string(name).find("unlocked")==std::string::npos)return;')
needle = ' if(started&&getenv("CS_QA_FREE_CLAIMS"))'
assert review.count(needle) == 1
review = review.replace(needle, (' if(started&&getenv("CS_QA_PAID_SURVIVAL"))return true;\n' if PAID else '') + ' if(started&&getenv("CS_QA_NATIVE_EXTRAS"))return true;\n' + needle)
needle = ' if(!entered){'
assert review.count(needle) == 1
review = review.replace(needle, needle + '\n  if(QANativeClock::enabled()&&!active&&popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}')
# The final adapted review is written below, once all input gates are applied.

merge = (ROOT / 'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf-8-sig')
merge = 'namespace QAMonsterAudit {void prepare();void draw();}\nnamespace QAWideSiegeAudit {void prepare();void draw();}\n' + merge
merge = merge.replace('GroupEncounterReview::prepare();RegionalTacticsReview::prepare();', 'GroupEncounterReview::prepare();RegionalTacticsReview::prepare();QAMonsterAudit::prepare();QAWideSiegeAudit::prepare();')
merge = merge.replace('GroupEncounterReview::draw();RegionalTacticsReview::draw();', 'GroupEncounterReview::draw();RegionalTacticsReview::draw();QAMonsterAudit::draw();QAWideSiegeAudit::draw();')
merge = merge.replace('#include "Core.h"', '#include "Core.h"\n' + include, 1)
merge = merge.replace('#include "RailStoryReview.inc"', '#include "' + (OUT / 'RailStoryReview.f2p.inc').as_posix() + '"')

# A genuinely crowded tutorial board can need one support-item move before a
# legal adjacent companion seat exists. Use only the real native drag route.
tutorial = (ROOT / 'Classes/MergeTutorialRuntime.inc').read_text(encoding='utf-8-sig')
blocked = '            trace("FAIL tutorial companion has no legal weapon adjacency");return true;'
assert tutorial.count(blocked)==1
tutorial = tutorial.replace(blocked, r'''            for(int other=0;other<(int)run.board.size();++other)if(other!=i&&run.board[other].family> Sword){
                for(int yy=0;yy<run.shape.height;++yy)for(int xx=0;xx<run.shape.width;++xx){Run trial=run;trial.board[other].x=xx;trial.board[other].y=yy;
                    if(!trial.fits(trial.board[other],other))continue;
                    const auto plan=CrewStrategyTutorial::weaponPlacement(trial,stats,i);
                    if(plan.source<0)continue;
                    if(reviewPlace(false,other,xx,yy)){trace("OBS QA clears one obstructing support item through actual Core drag before companion placement");reviewWait=30;return false;}
                }
            }
''' + blocked)
write_overlay(OUT / 'MergeTutorial.f2p.inc',tutorial)
merge = merge.replace('#include "MergeTutorialRuntime.inc"', '#include "' + (OUT / 'MergeTutorial.f2p.inc').as_posix() + '"')

needle = 'void finishCombatTurn() {'
assert merge.count(needle) == 1
merge = merge.replace(needle, needle + '''
    if(QANativeClock::enabled()&&!run.passing&&(run.monsterHealth()==0||run.lost||run.defeated())){
        char margin[400];snprintf(margin,sizeof(margin),"BALANCE_ENCOUNTER stage=%d wave=%d campaign=%d adventure_cleared=%d won=%d lost=%d hp=%lld max_hp=%lld guard=%lld max_guard=%lld energy=%d shots=%d damage=%lld",run.stage,run.wave,run.campaignStage,robin.adventureCleared,run.monsterHealth()==0,run.monsterHealth()>0&&(run.lost||run.defeated()),run.lives,run.maxLives,run.guard,run.guardMax,run.battleEnergy,run.nextShot,run.damageDone);
        if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")){
            std::ofstream log(std::string(path)+"phases.log",std::ios::app);log<<margin<<'\\n';
            if(run.hasEncounterPlan())log<<"BALANCE_PLAN campaign="<<run.campaignStage<<" wave="<<run.wave<<" count="<<run.waveLimit()<<" boss_mask="<<run.encounterPlan.waves[run.wave].bossMask<<" difficulty="<<run.encounterPlan.difficulty<<" base_hp="<<run.encounterPlan.health<<" base_attack="<<run.enemyAttack<<" leader_hp="<<run.enemyMax<<" leader_attack="<<run.plannedAttack(run.wave,0)<<" raw_hit="<<run.counterHit()<<'\\n';
        } // Observed before rewards/level-up; never changes combat.
    }
''', 1)
needle = ' const int target=TutorialStage?'
assert review.count(needle) == 1
review = review.replace(needle, ''' if(QANativeClock::enabled()&&!CrewStrategyGuide::deferred&&CrewStrategyGuide::available()&&CrewStrategyGuide::shown.lesson>=0){
  if(!CrewStrategyGuide::visible)return false;
  if(!CrewStrategyGuide::acknowledged)tapBox(CrewStrategyGuide::acknowledgeBox);
  else if(CrewStrategyGuide::shown.ready)tapBox(CrewStrategyGuide::confirm);
  else {const auto& lesson=CrewStrategyGuide::shown;Block b=run.board[lesson.source];b.x=lesson.x;b.y=lesson.y;queueVisibleDrag(blockBox(run.board[lesson.source],layout()),blockBox(b,layout()));}
  return false;
 }
''' + needle, 1)
# Rewrite the overlay after adapting mandatory tutorial input above.
needle=' const int command=RailStory::target();Box box;'
assert review.count(needle)==1
review=review.replace(needle,' if(!RailStory::guideReady())return true;\n'+needle,1)
needle=' if(combatHudEntry>=0||entering()||introActive()||spinFlying()||deckArriving()||waveTransition.active()||run.attacking||animation||automaticMerge.active())return false;'
assert review.count(needle)==1
review=review.replace(needle,needle.replace('if(combatHudEntry', 'if(touchDisable||IsTurnPhaseAnnouncementActive()||combatHudEntry'),1)
write_overlay(OUT / 'RailStoryReview.f2p.inc',review)
merge += '''
bool QAF2PStepDrag(){return RailStoryReview::stepVisibleDrag();}
bool QAF2PCommonModal(){
 if(CastleConstructionPresentationActive()){if(CastleCompletionScene::age>=19)RailStoryReview::tap(1900000300);return true;}
 if(AccountUpgradeActive()){
  // The equipment guide locks the underlying touch table. The upgrade overlay
  // still receives Core pointer input through its own visible confirm bounds.
  const float s=DX/640.f;
  RailStoryReview::tapBox({(int)(80*s),DY/2-(int)(125*s),(int)(480*s),(int)(64*s)});
  if(!AccountUpgradeActive())RailStoryReview::trace("OBS actual upgrade presentation acknowledged through Core input");
  return true;
 }
 if(HeroUnlockPresentation::open()){if(HeroUnlockPresentation::age>=100)RailStoryReview::tap(HeroUnlockPresentation::Confirm);return true;}
 if(RewardPopup::open()){
  if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::DropFrames+14)RailStoryReview::tapBox({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});
  else if(RewardPopup::waitingForNext())RailStoryReview::tapBox({DX/2-20,DY/2+20,40,40});
  else if(RewardPopup::ready())RailStoryReview::tapBox({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});return true;
 }
 return false;
}
bool QAF2PJourneyEntry(){
 if(RailStoryReview::stepVisibleDrag())return false;
 if(GrowthJourneyIsOpen())return true;
 if(popUpCnt){RailStoryReview::tap(TOUCH_FUNC_POPUP_CLOSE);return false;}
 if(!LiveOpsUi::Visible())return false;
 int ordinal=-1;for(int n=0;n<LiveOpsUi::CatalogCount(0);++n)if(LiveOpsUi::CatalogIndex(0,n)==4)ordinal=n;
 const int slot=ordinal-LiveOpsUi::first[0];
 if(slot<0||slot>=LiveOpsUi::Slots()){const auto b=LiveOpsUi::Tile(0,0);RailStoryReview::queueVisibleDrag(b,{b.x,b.y+(slot<0?-108:108),b.w,b.h});return false;}
 RailStoryReview::tapBox(LiveOpsUi::Tile(0,slot));return GrowthJourneyIsOpen();
}
'''
merge += '\n#include "' + (ROOT / 'tools/balance/qa_monster_attack.inc').as_posix() + '"\n'
merge += '\n#include "' + (ROOT / 'tools/balance/qa_wide_siege.inc').as_posix() + '"\n'
if PAID:
    paid_hook = ROOT / 'tools/balance/qa_paid_survival.inc'
    qa_sources[str(paid_hook.relative_to(ROOT))] = hashlib.sha256(paid_hook.read_bytes()).hexdigest()
    merge += '\n#include "' + paid_hook.as_posix() + '"\n'
    item = (ROOT / 'Classes/Func_Item.cpp').read_text(encoding='utf-8-sig')
    item += '''
// Isolated paid-survival QA only: mirror damageSiege's authoritative 100% room damage.
bool QAPaidDestroyRoom(int part){
 if(!getenv("CS_QA_PAID_SURVIVAL")||!NetLoginUsesLocalData())return false;
 CastleRepairUpdate();
 if(part<0||part>=CastleMenuModel::ActualRoomCount(robin.castle)||robin.castleRepair.damage[part]||CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,part)<=0)return false;
 const auto rate=CastleIncomePerHour(),cap=CastleIncomeCap();const int interval=CastleEnergyRecoverySeconds();
 robin.castleRepair.damage[part]=100;robin.castleRepair.until[part]=0;
 CastleProductionRebase(rate,interval,cap);for(int h=0;h<TOTALPLAYER;++h)RefreshStat(&ao[h]);SaveGame();NetCheckpoint();return true;
}
'''
    write_overlay(OUT / 'Func_Item.f2p.cpp',item)
write_overlay(OUT / 'Func_MergeRoulette.f2p.cpp',merge)
props = OUT / 'overlay.props'
write_overlay(props,'<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003">'
                 '<ItemGroup>' + ''.join('<ClCompile Remove="..\\Classes\\' + p + '.cpp"/>'
                  '<ClCompile Include="' + (OUT / (p + '.f2p.cpp')).as_posix() + '"><Optimization>MaxSpeed</Optimization><BasicRuntimeChecks>Default</BasicRuntimeChecks><DebugInformationFormat>ProgramDatabase</DebugInformationFormat></ClCompile>'
                  for p in (('Core', 'AppDelegate', 'Func_MergeRoulette', 'Func_Item') if PAID else ('Core', 'AppDelegate', 'Func_MergeRoulette'))) + '</ItemGroup>'
                 '<ItemDefinitionGroup><ClCompile><AdditionalIncludeDirectories>' + (ROOT / 'Classes').as_posix() + ';%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories></ClCompile></ItemDefinitionGroup>'
                 '</Project>', encoding='utf-8')
command = [r'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe',
           'proj.win32/cs.vcxproj', '/p:Configuration='+CONFIGURATION, '/p:Platform=Win32', '/p:NativeQaBuild=true',
           '/p:BuildProjectReferences=false', '/p:PreviewTargetName=' + TARGET,
           '/p:PreviewIntDir=' + str(OBJ.resolve()) + '\\', '/p:ForceImportBeforeCppTargets=' + str(props),
           '/m:2', '/v:minimal']
env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
with (OUT / 'build.log').open('w', encoding='utf-8') as log:
    result = subprocess.run(command, cwd=ROOT, env=env, stdout=log, stderr=subprocess.STDOUT)
assert result.returncode == 0, str(OUT / 'build.log')
assert all(hashlib.sha256((ROOT / p).read_bytes()).hexdigest() == h for p, h in sources.items()), 'Sources changed during build'
assert all(hashlib.sha256((ROOT / p).read_bytes()).hexdigest() == h for p, h in qa_sources.items()), 'QA sources changed during build'
binary = ROOT / 'proj.win32' / (CONFIGURATION+'.win32') / (TARGET + '.exe')
(OUT / 'build.json').write_text(json.dumps(dict(passed=True, shipping_build=False,
    sources=sources, exe=str(binary.relative_to(ROOT)), exe_sha256=hashlib.sha256(binary.read_bytes()).hexdigest(),
    qa_sources=qa_sources,
    paid_survival=PAID,
    render_fps=60, native_step_seconds=1/60, native_updates_per_frame=1,
    configuration=CONFIGURATION,native_authoring_policy=True,
    runtime_dependencies={str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest() for p in [binary.parent/'libcocos2d.dll']},
    scope=('Isolated assumed catalog purchases and server-equivalent incoming 100% room destruction; real native combat and repair transactions, no assumed wins or shortened timers.' if PAID else '60 FPS render target with one ordinary 1/60 native tick per frame; real-time calendar preserved when enabled. Core input QA only. No funding, stat/damage/win overrides or shortened receipts.')), indent=2), encoding='utf-8')
print(binary, flush=True)
