"""Build the pre-redesign checkpoint with the same isolated visual fixture.

Only the test harness changes inside the exported snapshot. Runtime files are
read from the user's immutable checkpoint, never rolled back in the workspace.
"""
from pathlib import Path
import io, json, shutil, subprocess, tarfile
import xml.etree.ElementTree as ET

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/menu-redesign-20261224/checkpoint-review'
OUT.mkdir(parents=True,exist_ok=True)
archive=subprocess.check_output(['git','archive','9281743b','Classes'],cwd=ROOT)
with tarfile.open(fileobj=io.BytesIO(archive)) as tar:
 for item in tar.getmembers():
  if not item.isfile():continue
  dest=(OUT/item.name).resolve()
  if not dest.is_relative_to(OUT.resolve()):raise RuntimeError('Invalid snapshot path')
  dest.parent.mkdir(parents=True,exist_ok=True);dest.write_bytes(tar.extractfile(item).read())
fixture=(ROOT/'Classes/AllMenuLayoutReview.inc').read_text(encoding='utf-8-sig')
needle='  ++index;'
assert fixture.count(needle)==1
fixture=fixture.replace(needle,needle+'\n  if(getenv("CS_MENU_REDESIGN_REVIEW")&&index==27){finished=true;CastleReviewTrace("DONE checkpoint menu native review");return true;}')
(OUT/'Classes/AllMenuLayoutReview.inc').write_text(fixture,encoding='utf-8')
project=ET.parse(ROOT/'proj.win32/cs.vcxproj')
ns={'m':'http://schemas.microsoft.com/developer/msbuild/2003'}
files=[n.attrib['Include'] for n in project.findall('.//m:ClCompile',ns) if n.attrib.get('Include','').startswith('..\\Classes\\')]
items=''.join('<ClCompile Remove="'+n+'"/><ClCompile Include="'+(OUT/'Classes'/n[len('..\\Classes\\'):].replace('\\','/')).as_posix()+'"/>' for n in files)
props=OUT/'overlay.props'
props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup>'+items+'</ItemGroup><ItemDefinitionGroup><ClCompile><AdditionalIncludeDirectories>'+(OUT/'Classes').as_posix()+';%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories></ClCompile></ItemDefinitionGroup></Project>')
cmd=['C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe','proj.win32/cs.vcxproj','/p:Configuration=Debug','/p:Platform=Win32','/p:BuildProjectReferences=false','/p:PreviewTargetName=cs-menu-checkpoint-20261224','/p:PreviewIntDir=Debug.menu-checkpoint/','/p:CsNativeInputRoot='+str(OUT/'Classes'),'/p:ForceImportBeforeCppTargets='+str(props),'/m:2','/v:minimal','/nologo']
with (OUT/'build.log').open('w',encoding='utf-8') as log:
 subprocess.run(cmd,cwd=ROOT,stdout=log,stderr=subprocess.STDOUT,check=True)
print('PASS checkpoint runtime built with isolated prepared-stock harness',flush=True)
