"""Build the restored normal source and an isolated original-crew smoke fixture."""
from pathlib import Path
import json,subprocess,hashlib,shutil,argparse
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/crew-art-rollback-20261223'
def main():
    p=argparse.ArgumentParser();p.add_argument('--review',action='store_true');a=p.parse_args();folder=OUT/('review-build' if a.review else 'production-build');folder.mkdir(exist_ok=True);target='cs-crew-restored'+('-review' if a.review else '')+'-20261223'
    cmd=['C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe','proj.win32/cs.vcxproj','/p:Configuration=Debug','/p:Platform=Win32','/p:BuildProjectReferences=false','/p:PreviewTargetName='+target,'/p:PreviewIntDir=Debug.crew-restored/','/m:2','/v:minimal','/nologo']
    if a.review:
        source=(ROOT/'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf-8-sig');review=(ROOT/'Classes/LobbyLiveOpsReview.inc').read_text(encoding='utf-8-sig');needle='bool MergeRouletteLiveOpsReview(const char* path){';assert review.count(needle)==1
        review=review.replace(needle,'#include "'+(ROOT/'tools/crew/restored_crew_review.inc').as_posix()+'"\n'+needle+'\n if(RestoredCrewReview(path))return true;');inc=folder/'LobbyLiveOpsReview.inc';inc.write_text(review,encoding='utf-8');cpp=folder/'Func_MergeRoulette.review.cpp';cpp.write_text(source.replace('#include "LobbyLiveOpsReview.inc"','#include "'+inc.as_posix()+'"'),encoding='utf-8')
        props=folder/'overlay.props';props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup><ClCompile Remove="..\\Classes\\Func_MergeRoulette.cpp"/><ClCompile Include="'+cpp.as_posix()+'"/></ItemGroup><ItemDefinitionGroup><ClCompile><AdditionalIncludeDirectories>'+(ROOT/'Classes').as_posix()+';%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories></ClCompile></ItemDefinitionGroup></Project>');cmd+=['/p:ForceImportBeforeCppTargets='+str(props)]
    with (folder/'build.log').open('w',encoding='utf-8') as log:r=subprocess.run(cmd,cwd=ROOT,stdout=log,stderr=subprocess.STDOUT)
    assert r.returncode==0,'See '+str(folder/'build.log')
    exe=ROOT/f'proj.win32/Debug.win32/{target}.exe';frozen=exe.with_name(exe.stem+'.frozen.exe');shutil.copy2(exe,frozen);(folder/'build.json').write_text(json.dumps({'exe':str(frozen),'sha256':hashlib.sha256(frozen.read_bytes()).hexdigest(),'original_cmf_count':429,'review_fixture_only':a.review},indent=2));print(frozen,flush=True)
if __name__=='__main__':main()
