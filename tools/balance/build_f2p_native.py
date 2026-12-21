"""Build separate fixed-step native QA executable, leaving shipping sources intact."""
from pathlib import Path
import hashlib
import json
import os
import subprocess

ROOT = Path(__file__).resolve().parents[2]
TARGET = os.environ.get('F2P_QA_TARGET', 'cs.f2p-native-clock')
PAID = os.environ.get('CS_BUILD_PAID_SURVIVAL') == '1'
OUT = ROOT / os.environ.get('F2P_QA_BUILD_DIR', 'output/paid-survival-build-20261219' if PAID else 'output/f2p-native-build-20261215')
assert OUT.resolve().is_relative_to((ROOT/'output').resolve()), 'QA builds stay in isolated output directories'
OUT.mkdir(parents=True,exist_ok=True)
header = ROOT / 'tools/balance/qa_native_clock.h'
include = '#include "' + header.as_posix() + '"\n'
sources = {str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest()
           for p in (ROOT / 'Classes').rglob('*') if p.suffix in ('.h', '.cpp', '.inc')}
qa_sources = {str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest() for p in (header, ROOT / 'tools/balance/qa_native_extras.inc', ROOT / 'tools/balance/qa_monster_attack.inc', ROOT / 'tools/balance/qa_boss_pattern.inc', ROOT / 'tools/balance/qa_wide_siege.inc', Path(__file__))}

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
(OUT / 'Core.f2p.cpp').write_text(core, encoding='utf-8')

app = (ROOT / 'Classes/AppDelegate.cpp').read_text(encoding='utf-8-sig')
app = include + app
app = app.replace('director->setDisplayStats(true);', 'director->setDisplayStats(true);\n QANativeClock::install();', 1)
# The header needs the engine declarations before its derived Director helper.
app = '#include "cocos2d.h"\n' + app
(OUT / 'AppDelegate.f2p.cpp').write_text(app, encoding='utf-8')

free = (ROOT / 'Classes/QAMarathon.inc').read_text(encoding='utf-8')
if PAID:
    # The dedicated paid phase owns premium claims; the free phase must only
    # assert its own lane, including collection progress earned by free chests.
    needle = 'for(int p=0;p<3;++p)ready=ready||ProgressionHasClaimable(p);'
    assert free.count(needle) == 1
    free = free.replace(needle, 'for(int p=0;p<3;++p)for(int t=0;t<Progression::Tiers;++t)ready=ready||Progression::canClaim(SeasonPass::progress(robin.progression,p,MC_knlCurrentTimeStamp()),robin.progression[Progression::FreeClaims+p],p,t,true);')
needle = '  if(tap(TOUCH_FUNC_PROGRESSION+10+pass)){phase=51;scrolls=0;return false;}'
assert free.count(needle) == 1
free = free.replace(needle, '''  if(QANativeClock::enabled()&&LiveOpsUi::Visible()){
   int ordinal=-1;for(int n=0;n<LiveOpsUi::CatalogCount(0);++n)if(LiveOpsUi::CatalogIndex(0,n)==pass+1)ordinal=n;
   const int slot=ordinal-LiveOpsUi::first[0];
   if(slot<0||slot>=LiveOpsUi::Slots()){const auto b=LiveOpsUi::Tile(0,0);queueVisibleDrag(b,{b.x,b.y+(slot<0?-108:108),b.w,b.h});return false;}
   tapBox(LiveOpsUi::Tile(0,slot));phase=51;scrolls=0;return false;
  }
''' + needle)
needle = ' if(phase==80){tap(TOUCH_FUNC_SHOP_MAIN_TAB+1);phase=8;return false;}'
assert free.count(needle) == 1
free = free.replace(needle, ''' if(phase==80){
  Box packageTarget;if(RailStory::find(TOUCH_FUNC_PROGRESSION+10,&packageTarget)){phase=8;scrolls=0;return false;}
  if(++scrolls>40){trace("FAIL actual package tab did not open");return true;}
  tap(TOUCH_FUNC_SHOP_MAIN_TAB+1);return false;
 }''')
(OUT / 'QAMarathon.f2p.inc').write_text(free, encoding='utf-8')
review = (ROOT / 'Classes/RailStoryReview.inc').read_text(encoding='utf-8')
needle = '  if(!active){if(resumePromptOpen)'
assert review.count(needle) == 1
review = review.replace(needle, '''  if(QANativeClock::enabled()&&SupplyScene::open){
   for(const auto& target:SupplyScene::targets)if(target.command==2){
    tapBox(target.box);cooldown=30;trace("OBS native campaign confirms visible supply preparation through Core input");return false;
   }
   return false;
  }
''' + needle, 1)
review = review.replace('#include "QAMarathon.inc"', '#include "' + (OUT / 'QAMarathon.f2p.inc').as_posix() + '"')
review = review.replace('static void trace(const char* line){',
                        'static void trace(const char* line){if(QANativeClock::enabled()){if(std::string(line).find("OBS resumed actual saved account")!=std::string::npos||std::string(line).find("PASS fresh account owns ")==0)QANativeClock::state().running=true;if(std::string(line)=="DONE rail story review"){SaveGame();NetSuspend();QANativeClock::freeze();}}')
review = review.replace('static void capture(const char* name){',
                        'static void capture(const char* name){if(getenv("CS_QA_NO_CAPTURE"))return;if(QANativeClock::enabled()&&std::string(name).find("loss")==std::string::npos&&std::string(name).find("normal-start")==std::string::npos&&std::string(name).find("finished")==std::string::npos&&std::string(name).find("unlocked")==std::string::npos)return;')
needle = ' if(started&&getenv("CS_QA_FREE_CLAIMS"))'
assert review.count(needle) == 1
review = review.replace(needle, (' if(started&&getenv("CS_QA_PAID_SURVIVAL"))return true;\n' if PAID else '') + ' if(started&&getenv("CS_QA_NATIVE_EXTRAS"))return true;\n' + needle)
needle = ' if(!entered){'
assert review.count(needle) == 1
review = review.replace(needle, needle + '\n  if(QANativeClock::enabled()&&!active&&popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}')
(OUT / 'RailStoryReview.f2p.inc').write_text(review, encoding='utf-8')

merge = (ROOT / 'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf-8-sig')
merge = 'namespace QAMonsterAudit {void prepare();void draw();}\nnamespace QAWideSiegeAudit {void prepare();void draw();}\n' + merge
merge = merge.replace('GroupEncounterReview::prepare();RegionalTacticsReview::prepare();', 'GroupEncounterReview::prepare();RegionalTacticsReview::prepare();QAMonsterAudit::prepare();QAWideSiegeAudit::prepare();')
merge = merge.replace('GroupEncounterReview::draw();RegionalTacticsReview::draw();', 'GroupEncounterReview::draw();RegionalTacticsReview::draw();QAMonsterAudit::draw();QAWideSiegeAudit::draw();')
merge = merge.replace('#include "Core.h"', '#include "Core.h"\n' + include, 1)
merge = merge.replace('#include "RailStoryReview.inc"', '#include "' + (OUT / 'RailStoryReview.f2p.inc').as_posix() + '"')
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
    (OUT / 'Func_Item.f2p.cpp').write_text(item, encoding='utf-8')
(OUT / 'Func_MergeRoulette.f2p.cpp').write_text(merge, encoding='utf-8')
props = OUT / 'overlay.props'
props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003">'
                 '<ItemGroup>' + ''.join('<ClCompile Remove="..\\Classes\\' + p + '.cpp"/>'
                  '<ClCompile Include="' + (OUT / (p + '.f2p.cpp')).as_posix() + '"/>'
                  for p in (('Core', 'AppDelegate', 'Func_MergeRoulette', 'Func_Item') if PAID else ('Core', 'AppDelegate', 'Func_MergeRoulette'))) + '</ItemGroup>'
                 '<ItemDefinitionGroup><ClCompile><AdditionalIncludeDirectories>' + (ROOT / 'Classes').as_posix() + ';%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories></ClCompile></ItemDefinitionGroup>'
                 '</Project>', encoding='utf-8')
command = [r'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe',
           'proj.win32/cs.vcxproj', '/p:Configuration=Debug', '/p:Platform=Win32',
           '/p:BuildProjectReferences=false', '/p:PreviewTargetName=' + TARGET,
           '/p:PreviewIntDir=Debug.f2p-native-clock/', '/p:ForceImportBeforeCppTargets=' + str(props),
           '/m:2', '/v:minimal']
env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
with (OUT / 'build.log').open('w', encoding='utf-8') as log:
    result = subprocess.run(command, cwd=ROOT, env=env, stdout=log, stderr=subprocess.STDOUT)
assert result.returncode == 0, str(OUT / 'build.log')
assert all(hashlib.sha256((ROOT / p).read_bytes()).hexdigest() == h for p, h in sources.items()), 'Sources changed during build'
assert all(hashlib.sha256((ROOT / p).read_bytes()).hexdigest() == h for p, h in qa_sources.items()), 'QA sources changed during build'
binary = ROOT / 'proj.win32/Debug.win32' / (TARGET + '.exe')
(OUT / 'build.json').write_text(json.dumps(dict(passed=True, shipping_build=False,
    sources=sources, exe=str(binary.relative_to(ROOT)), exe_sha256=hashlib.sha256(binary.read_bytes()).hexdigest(),
    qa_sources=qa_sources,
    paid_survival=PAID,
    scope=('Isolated assumed catalog purchases and server-equivalent incoming 100% room destruction; real native combat and repair transactions, no assumed wins or shortened timers.' if PAID else 'Fixed 1/30 render delta with two ordinary 1/60 native ticks, virtual offline clock, Core input QA only. No funding, stat/damage/win overrides or shortened receipts.')), indent=2), encoding='utf-8')
print(binary, flush=True)
