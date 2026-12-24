"""Compile exact before/after shop UI copies with an isolated Core input driver."""
from pathlib import Path
import argparse,subprocess,shutil

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/shop-single-page-20261222'

def main():
    p=argparse.ArgumentParser();p.add_argument('--before',action='store_true');a=p.parse_args();tag='before' if a.before else 'after'
    folder=OUT/('build-'+tag);folder.mkdir(exist_ok=True)
    source=(ROOT/'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf-8-sig')
    source='namespace ShopSpec {extern int monthlyFirstVisibleDay,monthlyLastVisibleDay;}\nnamespace ProgressionUi {extern int lastVisibleTier;}\n'+source
    needle='#include "LobbyLiveOpsReview.inc"';assert source.count(needle)==1
    # Definitions must be visible before the inserted Core driver.
    base=(ROOT/'Classes/LobbyLiveOpsReview.inc').read_text(encoding='utf-8-sig')
    needle2='bool MergeRouletteLiveOpsReview(const char* path){';assert base.count(needle2)==1
    base=base.replace(needle2,'#include "'+(ROOT/'tools/lobby/shop_single_page_review.inc').as_posix()+'"\n'+needle2+'\n if(ShopSinglePageReview(path))return true;')
    (folder/'LobbyLiveOpsReview.inc').write_text(base,encoding='utf-8')
    source=source.replace(needle,'#include "'+(folder/'LobbyLiveOpsReview.inc').as_posix()+'"')
    merge=folder/'Func_MergeRoulette.review.cpp';merge.write_text(source,encoding='utf-8')
    replacements={'Func_MergeRoulette':merge}
    if a.before:
        old=(OUT/'before/Classes/Func_Menu.cpp').read_text(encoding='utf-8-sig')
        for name in ['ProgressionRuntime.inc','ShopRuntime.inc']:
            needle='#include "'+name+'"';assert old.count(needle)==1
            old=old.replace(needle,'#include "'+(OUT/'before/Classes'/name).as_posix()+'"')
        old+='\nnamespace ShopSpec {int monthlyFirstVisibleDay=0,monthlyLastVisibleDay=0;}\n'
        menu=folder/'Func_Menu.before.cpp';menu.write_text(old,encoding='utf-8');replacements['Func_Menu']=menu
    props=folder/'overlay.props'
    props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup>'+''.join('<ClCompile Remove="..\\Classes\\'+n+'.cpp"/><ClCompile Include="'+p.as_posix()+'"/>' for n,p in replacements.items())+'</ItemGroup><ItemDefinitionGroup><ClCompile><AdditionalIncludeDirectories>'+(ROOT/'Classes').as_posix()+';%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories></ClCompile></ItemDefinitionGroup></Project>')
    name='cs-shop-single-'+tag+'-20261222'
    cmd=['C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe','proj.win32/cs.vcxproj','/p:Configuration=Debug','/p:Platform=Win32','/p:BuildProjectReferences=false','/p:PreviewTargetName='+name,'/p:PreviewIntDir=Debug.crew-vanguard/','/p:ForceImportBeforeCppTargets='+str(props),'/m:2','/v:minimal','/nologo']
    with (folder/'build.log').open('w',encoding='utf-8') as log:proc=subprocess.run(cmd,cwd=ROOT,stdout=log,stderr=subprocess.STDOUT)
    assert proc.returncode==0,'See '+str(folder/'build.log')
    exe=ROOT/'proj.win32/Debug.win32'/(name+'.exe');shutil.copy2(exe,exe.with_name(exe.stem+'.frozen.exe'));print(exe.with_name(exe.stem+'.frozen.exe'))

if __name__=='__main__':main()
