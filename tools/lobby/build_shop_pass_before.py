"""Build the exact pre-edit shop renderer with the current isolated QA driver."""
from pathlib import Path
import hashlib,json,subprocess,shutil
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/shop-pass-banners-20261225'
folder=OUT/'build-before';folder.mkdir(exist_ok=True)
for name in ('ShopRuntime.inc','ProgressionRuntime.inc','ProductPresentation.inc','ProgressionPassView.inc'):
    shutil.copy2(OUT/(name+'.before'),folder/name)
text=(ROOT/'Classes/Func_Menu.cpp').read_text(encoding='utf-8-sig')
for name in ('ProgressionRuntime.inc','ShopRuntime.inc'):
    needle='#include "'+name+'"';assert text.count(needle)==1
    text=text.replace(needle,'#include "'+(folder/name).as_posix()+'"')
cpp=folder/'Func_Menu.before.cpp';cpp.write_text(text,encoding='utf-8')
props=folder/'overlay.props'
props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup><ClCompile Remove="..\\Classes\\Func_Menu.cpp"/><ClCompile Include="'+cpp.as_posix()+'"/></ItemGroup><ItemDefinitionGroup><ClCompile><AdditionalIncludeDirectories>'+(ROOT/'Classes').as_posix()+';%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories></ClCompile></ItemDefinitionGroup></Project>',encoding='utf-8')
inputs={p.relative_to(ROOT).as_posix():hashlib.sha256(p.read_bytes()).hexdigest() for p in folder.iterdir() if p.is_file()}
(folder/'inputs.json').write_text(json.dumps(inputs,indent=2),encoding='utf-8')
name='cs-shop-pass-before-20261225'
command=['C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe',
         'proj.win32/cs.vcxproj','/p:Configuration=Debug','/p:Platform=Win32','/p:BuildProjectReferences=false',
         '/p:PreviewTargetName='+name,'/p:PreviewIntDir=Debug.crew-vanguard/',
         '/p:ForceImportBeforeCppTargets='+str(props),'/m:2','/v:minimal','/nologo']
with (folder/'build.log').open('w',encoding='utf-8') as log:
    result=subprocess.run(command,cwd=ROOT,stdout=log,stderr=subprocess.STDOUT)
assert result.returncode==0,folder/'build.log'
exe=ROOT/'proj.win32/Debug.win32'/(name+'.exe');shutil.copy2(exe,exe.with_name(exe.stem+'.frozen.exe'))
print('Built frozen pre-edit renderer without reverting production files',flush=True)
