"""Reproduce only the previous action caption with current native QA checks."""
from pathlib import Path
import json, hashlib, subprocess

root = Path(__file__).resolve().parents[2]
out = root/'output/tutorial-tabs-flow-20261225/before-caption-build'
out.mkdir(parents=True, exist_ok=True)
current = (root/'Classes/MergeTutorialRuntime.inc').read_text(encoding='utf-8-sig')
original = (out.parent/'MergeTutorialRuntime.inc.before').read_text(encoding='utf-8-sig')
old_caption = next(line for line in original.splitlines() if '*title=heading;*text=' in line)
start = current.index('        const bool caller=stats.crew[crew].heroSkill;')
end = current.index('return true;', start)+len('return true;')
before = current[:start]+old_caption+current[end:]
inc = out/'MergeTutorialRuntime.before.inc'
inc.write_text(before, encoding='utf-8')
cpp = (root/'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf-8-sig')
needle = '#include "MergeTutorialRuntime.inc"'
assert cpp.count(needle) == 1
cpp = cpp.replace(needle, '#include "'+inc.as_posix()+'"')
source = out/'Func_MergeRoulette.before.cpp'
source.write_text(cpp, encoding='utf-8')
props = out/'overlay.props'
props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup>'
                '<ClCompile Remove="..\\Classes\\Func_MergeRoulette.cpp"/>'
                '<ClCompile Include="'+source.as_posix()+'"/></ItemGroup><ItemDefinitionGroup>'
                '<ClCompile><AdditionalIncludeDirectories>'+str(root/'Classes')+
                ';%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories></ClCompile>'
                '</ItemDefinitionGroup></Project>', encoding='utf-8')
manifest = {p.relative_to(root).as_posix():hashlib.sha256(p.read_bytes()).hexdigest()
            for p in (inc, source, props)}
(out/'inputs.json').write_text(json.dumps(manifest, indent=2), encoding='utf-8')
command = ['C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe',
           'proj.win32/cs.vcxproj', '/p:Configuration=Debug', '/p:Platform=Win32',
           '/p:BuildProjectReferences=false', '/p:PreviewTargetName=cs-tutorial-caption-before-20261225',
           '/p:PreviewIntDir=Debug.crew-vanguard/', '/p:ForceImportBeforeCppTargets='+str(props),
           '/m:2', '/v:minimal', '/nologo']
with (out/'build.log').open('w', encoding='utf-8') as log:
    result = subprocess.run(command, cwd=root, stdout=log, stderr=subprocess.STDOUT)
assert result.returncode == 0, out/'build.log'
print('Built isolated previous-caption reference; production files unchanged', flush=True)
