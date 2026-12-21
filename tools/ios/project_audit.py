"""Read OpenStep pbxproj without Xcode; check the actual iOS build graph."""
import argparse,collections,json,re,sys,xml.etree.ElementTree as ET
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
PBX=ROOT/'proj.ios_mac/cs.xcodeproj/project.pbxproj'
def parse(text):
 tokens=re.findall(r'"(?:\\.|[^"\\])*"|/\*.*?\*/|//[^\n]*|[{}()=;,]|[^\s{}()=;,"]+',text,re.S)
 tokens=[t for t in tokens if not t.startswith(('/*','//'))];at=0
 def value():
  nonlocal at
  t=tokens[at];at+=1
  if t=='{':
   out={}
   while tokens[at]!='}':
    k=value();assert tokens[at]=='=';at+=1;out[k]=value();assert tokens[at]==';';at+=1
   at+=1;return out
  if t=='(':
   out=[]
   while tokens[at]!=')':
    out.append(value())
    if tokens[at]==',':at+=1
   at+=1;return out
  if t.startswith('"'):
   return re.sub(r'\\([\\"nrt])',lambda m:{'n':'\n','r':'\r','t':'\t'}.get(m[1],m[1]),t[1:-1])
  return t
 return value()
def inspect():
 project=parse(PBX.read_text(encoding='utf-8'));objects=project['objects'];base=PBX.parent.parent
 parents={child:key for key,obj in objects.items() for child in obj.get('children',[])}
 def path(key):
  o=objects[key];name=o.get('path','');tree=o.get('sourceTree','<group>')
  if tree=='SDKROOT':return Path('$SDKROOT')/name
  if tree=='BUILT_PRODUCTS_DIR':return Path('$BUILT_PRODUCTS_DIR')/name
  if tree=='DEVELOPER_DIR':return Path('$DEVELOPER_DIR')/name
  if tree=='<absolute>':return Path(name)
  parent=path(parents[key]) if tree=='<group>' and key in parents else base
  return parent/name
 target=next(o for o in objects.values() if o.get('isa')=='PBXNativeTarget' and o.get('name')=='cs-mobile')
 phases=[objects[k] for k in target['buildPhases']]
 sources=[(key,path(objects[key]['fileRef']).resolve()) for p in phases if p['isa']=='PBXSourcesBuildPhase' for key in p['files']]
 errors=[];notes=[]
 for p,count in collections.Counter(str(p) for _,p in sources).items():
  if count>1:errors.append('Duplicate compiled source: '+p)
 for _,p in sources:
  if not p.is_file():errors.append('Missing compiled source: '+str(p))
 win=ET.parse(ROOT/'proj.win32/cs.vcxproj').getroot();ns={'m':'http://schemas.microsoft.com/developer/msbuild/2003'}
 expected={(ROOT/'proj.win32'/x.attrib['Include'].replace('\\','/')).resolve() for x in win.findall('.//m:ClCompile',ns) if 'Include' in x.attrib and 'Classes' in x.attrib['Include'] and x.attrib['Include'].endswith('.cpp')}
 actual={p for _,p in sources}
 for p in sorted(expected-actual):errors.append('iOS missing shared source: '+str(p.relative_to(ROOT)))
 cmake=(ROOT/'content/game-sources.cmake').read_text(encoding='utf-8')
 cmake_sources={(ROOT/p).resolve() for p in re.findall(r'\$\{CMAKE_CURRENT_SOURCE_DIR\}/([^"\n]+)',cmake)}
 if cmake_sources!=expected:errors.append('CMake shared source manifest differs from the native source set')
 root=objects[project['rootObject']]
 configs=[objects[k] for k in objects[target['buildConfigurationList']]['buildConfigurations']]
 common={objects[k]['name']:objects[k]['buildSettings'] for k in objects[root['buildConfigurationList']]['buildConfigurations']}
 for config in configs:
  settings={**common[config['name']],**config['buildSettings']}
  if settings.get('CLANG_CXX_LANGUAGE_STANDARD') not in ('c++14','gnu++14','c++17','gnu++17'):errors.append(config['name']+': C++14 or newer is required')
  if 'VALID_ARCHS' in settings:errors.append(config['name']+': obsolete VALID_ARCHS override')
  if float(settings.get('IPHONEOS_DEPLOYMENT_TARGET','0'))<15:errors.append(config['name']+': current Xcode baseline requires iOS 15 or newer')
  if not settings.get('MARKETING_VERSION'):errors.append(config['name']+': MARKETING_VERSION is absent')
 frameworks=[str(path(objects[k]['fileRef'])) for p in phases if p['isa']=='PBXFrameworksBuildPhase' for k in p['files']]
 for f in frameworks:
  if f.endswith('.dylib'):errors.append('Obsolete SDK dylib reference: '+f)
  if f.startswith('$DEVELOPER_DIR'):errors.append('SDK-specific hard-coded framework: '+f)
 scripts=[p.get('shellScript','') for p in phases if p['isa']=='PBXShellScriptBuildPhase']
 if not any('stage_bundle.py' in s for s in scripts):errors.append('iOS bundle does not stage the runtime asset allowlist')
 for p in phases:
  if p['isa']=='PBXResourcesBuildPhase':
   for key in p['files']:
    ref=objects[objects[key]['fileRef']]
    if Path(ref.get('path','')).name in ('res','fonts','sounds','data'):errors.append('Unfiltered runtime resource folder: '+ref['path'])
 if 'UserNotifications.framework' not in '\n'.join(frameworks):notes.append('Local notification bridge has no UserNotifications framework')
 import plistlib
 info=plistlib.loads((ROOT/'proj.ios_mac/ios/Info.plist').read_bytes())
 if not info.get('CFBundleShortVersionString'):errors.append('Empty iOS marketing version')
 if info.get('UISupportedInterfaceOrientations')!=['UIInterfaceOrientationPortrait']:errors.append('iPhone orientation differs from the portrait game layout')
 for contents in (ROOT/'proj.ios_mac/ios/Images.xcassets').rglob('Contents.json'):
  for image in json.loads(contents.read_text(encoding='utf-8')).get('images',[]):
   if image.get('filename') and not (contents.parent/image['filename']).is_file():errors.append('Missing app icon: '+image['filename'])
 scheme=ROOT/'proj.ios_mac/cs.xcodeproj/xcshareddata/xcschemes/cs-mobile.xcscheme'
 if not scheme.is_file():errors.append('No shared cs-mobile scheme for command-line builds')
 else:ET.parse(scheme)
 catalog=json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf-8'))['assets'];approved={a['target']:a for a in catalog}
 for entry in catalog:
  name=entry['target']
  if not name.endswith('.ogg'):continue
  apple='res/ios-'+Path(name).stem+('.wav' if Path(name).name.startswith('sfx-') else '.m4a')
  if apple not in approved:errors.append('Missing Apple audio export: '+apple)
  else:
   signature=(ROOT/approved[apple]['source']).read_bytes()[:12]
   if not (signature.startswith(b'RIFF') if apple.endswith('.wav') else signature[4:8]==b'ftyp'):errors.append('Wrong Apple audio format: '+apple)
 notes+=['Release integration remains separate: the iOS StoreKit bridge requires device purchase/restore checks; rewarded ads have only an Android bridge.',
         'Run webview_audit.py on the prepared engine and built app; this graph audit alone does not certify WebView behavior.',
         'Verify production guest authentication and recovery on device; local debug flags and loopback fixtures do not certify service connectivity.']
 notes+=['Apple SDK / Objective-C++ compilation / code signing / device launch require macOS and Xcode.',
         'This audit does not replace an arm64 device build and a simulator build.']
 return {'source_count':len(sources),'expected_shared_sources':len(expected),'errors':errors,'notes':notes,'frameworks':frameworks}
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('--json',type=Path);ap.add_argument('--audio-routes',type=Path);a=ap.parse_args();report=inspect()
 if a.json:a.json.parent.mkdir(parents=True,exist_ok=True);a.json.write_text(json.dumps(report,indent=2,ensure_ascii=False),encoding='utf-8')
 if a.audio_routes:
  rows=[]
  for entry in json.loads((ROOT/'content/runtime-assets.json').read_text())['assets']:
   source=entry['target']
   if source.endswith('.ogg'):rows.append(source+'\tres/ios-'+Path(source).stem+('.wav' if Path(source).name.startswith('sfx-') else '.m4a'))
  a.audio_routes.parent.mkdir(parents=True,exist_ok=True);a.audio_routes.write_text('\n'.join(rows)+'\n',encoding='utf-8')
 for e in report['errors']:print('ERROR',e)
 for n in report['notes']:print('NOTE',n)
 print('Sources:',report['source_count'],'shared expected:',report['expected_shared_sources'])
 sys.exit(bool(report['errors']))
