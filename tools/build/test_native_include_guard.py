"""Actual MSBuild regression: changed .inc contents with an unchanged mtime."""
from pathlib import Path
import datetime,json,os,subprocess,sys,time
ROOT=Path(__file__).resolve().parents[2];out=ROOT/'output/native-include-guard'/('run-'+str(time.time_ns()));out.mkdir(parents=True)
(out/'Classes').mkdir();header=out/'Classes/value.inc';header.write_text('#define VALUE 1\n');stamp=header.stat().st_mtime_ns
(out/'main.cpp').write_text('#include "Classes/value.inc"\nint main(){return VALUE;}\n')
project='''<Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
<ItemGroup Label="ProjectConfigurations"><ProjectConfiguration Include="Debug|Win32"><Configuration>Debug</Configuration><Platform>Win32</Platform></ProjectConfiguration></ItemGroup>
<PropertyGroup Label="Globals"><ProjectGuid>{F1AA7771-29F4-41B7-A9C1-172044CB0181}</ProjectGuid><Keyword>Win32Proj</Keyword><WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion></PropertyGroup>
<Import Project="$(VCTargetsPath)\\Microsoft.Cpp.Default.props" />
<PropertyGroup Label="Configuration"><ConfigurationType>Application</ConfigurationType><PlatformToolset>v143</PlatformToolset><UseDebugLibraries>false</UseDebugLibraries></PropertyGroup>
<Import Project="$(VCTargetsPath)\\Microsoft.Cpp.props" />
<PropertyGroup><OutDir>$(ProjectDir)bin\\</OutDir><IntDir>$(ProjectDir)obj\\</IntDir><TargetName>include-test</TargetName><CsNativeInputRoot>$(ProjectDir)Classes</CsNativeInputRoot></PropertyGroup>
<ItemDefinitionGroup><ClCompile><RuntimeLibrary>MultiThreadedDLL</RuntimeLibrary><Optimization>Disabled</Optimization></ClCompile><Link><SubSystem>Console</SubSystem></Link></ItemDefinitionGroup>
<ItemGroup><ClCompile Include="main.cpp" /></ItemGroup>
<Import Project="GUARD" /><Import Project="$(VCTargetsPath)\\Microsoft.Cpp.targets" /></Project>'''.replace('GUARD',str(ROOT/'tools/build/native_include_guard.props'))
(out/'test.vcxproj').write_text(project)
msbuild=r'C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe'
def build(name):
 with (out/(name+'.log')).open('w',encoding='utf8') as log:
  r=subprocess.run([msbuild,str(out/'test.vcxproj'),'/p:Configuration=Debug','/p:Platform=Win32','/m:2','/v:minimal','/nologo'],cwd=out,stdout=log,stderr=subprocess.STDOUT,timeout=180)
 assert r.returncode==0,str(out/(name+'.log'))
build('first');exe=out/'bin/include-test.exe';obj=out/'obj/main.obj';assert subprocess.run([str(exe)]).returncode==1
first=obj.stat().st_mtime_ns;header.write_text('#define VALUE 2\n');os.utime(header,ns=(stamp,stamp));assert header.stat().st_mtime_ns==stamp
build('changed-include-same-mtime');assert subprocess.run([str(exe)]).returncode==2;second=obj.stat().st_mtime_ns;assert second>first
build('unchanged');assert obj.stat().st_mtime_ns==second,'Unchanged includes must retain incremental compilation'
report=dict(passed=True,utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),real_msbuild=True,changed_include_with_identical_timestamp_recompiled=True,observed_exit_codes=[1,2],unchanged_build_preserves_object_mtime=True,fixture=str(out.relative_to(ROOT)))
(out/'summary.json').write_text(json.dumps(report,indent=2));print(json.dumps(report))
