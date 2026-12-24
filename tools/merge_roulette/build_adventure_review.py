"""Build ordinary source, or an isolated native campaign contact fixture."""
from pathlib import Path
import argparse, subprocess, json, hashlib
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/region-campaign-20261223'
p=argparse.ArgumentParser();p.add_argument('--review',action='store_true');a=p.parse_args()
folder=OUT/('native-review' if a.review else 'production-build');folder.mkdir(exist_ok=True)
name='cs.adventure-campaign'+('-review' if a.review else '')
cmd=['C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe','proj.win32/cs.vcxproj','/p:Configuration=Debug','/p:Platform=Win32','/p:BuildProjectReferences=false','/p:PreviewTargetName='+name,'/p:PreviewIntDir=Debug.adventure-campaign/','/m:2','/v:minimal','/nologo']
if a.review:
    review=(ROOT/'Classes/RegionalTacticsReview.inc').read_text(encoding='utf-8-sig')
    begin=review.index(' const int region=index<45?')
    end=review.index(' Block sword;',begin)
    review=review[:begin]+''' const int stages[]={0,0,0,9,9,14,24,49,74,98,99,100,199,699,1499};
 const int waves[]={3,4,5,4,9,10,14,14,14,14,14,0,14,14,14};
 const int campaign=stages[index],wave=waves[index],stage=RaidRegionScenery::sceneForBiome(campaign/100);
 reviewEnemyNpc=-1;run=Run();run.choosing=false;run.drafted=true;run.stage=0;run.campaignStage=campaign;run.wave=wave;
 run.enemyHp=run.enemyMax=MergeWave::waveHp(0,wave,81,campaign);run.enemyAttack=MergeWave::waveAttack(0,wave,campaign);
 run.setVitals(1000000,0);run.lives=run.maxLives;run.guard=0;run.setBattleShape(0,0);
 run.configureGroup(run.encounterNpc(wave),run.encounterCount());
 // Verify actual table serialization, including an absent legacy field.
 if(index==0&&!NetAdventureCampaignRoundtripSelfTest()){reviewTrace("FAIL campaign table roundtrip");done=true;return;}
 if(index==0)reviewTrace("PASS campaign table roundtrip boundaries and legacy absence");
''' +review[end:]
    # Low real damage keeps every fixture alive through its physical counter.
    review=review.replace('stats.weapon=100;', 'stats.weapon=1;')
    source=(ROOT/'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf-8-sig')
    inc=folder/'RegionalTacticsReview.inc';inc.write_text(review,encoding='utf-8')
    source='bool NetAdventureCampaignRoundtripSelfTest();\n'+source.replace('#include "RegionalTacticsReview.inc"','#include "'+inc.as_posix()+'"')
    cpp=folder/'Func_MergeRoulette.review.cpp';cpp.write_text(source,encoding='utf-8')
    props=folder/'overlay.props'
    props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup><ClCompile Remove="..\\Classes\\Func_MergeRoulette.cpp"/><ClCompile Include="'+cpp.as_posix()+'"/></ItemGroup><ItemDefinitionGroup><ClCompile><AdditionalIncludeDirectories>'+(ROOT/'Classes').as_posix()+';%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories></ClCompile></ItemDefinitionGroup></Project>')
    cmd+=['/p:ForceImportBeforeCppTargets='+str(props)]
with (folder/'build.log').open('w',encoding='utf-8') as log:
    result=subprocess.run(cmd,cwd=ROOT,stdout=log,stderr=subprocess.STDOUT)
assert result.returncode==0,folder/'build.log'
exe=ROOT/f'proj.win32/Debug.win32/{name}.exe'
manifest={'exe':str(exe),'sha256':hashlib.sha256(exe.read_bytes()).hexdigest(),'review':a.review,'files':{p.relative_to(ROOT).as_posix():hashlib.sha256(p.read_bytes()).hexdigest() for base in ('Classes','Resources') for p in (ROOT/base).rglob('*') if p.is_file()}}
(folder/'tested-build.json').write_text(json.dumps(manifest,indent=2))
print(exe,flush=True)
