"""Check shared C++ with real Clang/libc++ on an available LP64 NDK target.

This is an additional portability check, NOT an Apple SDK / Objective-C++ build.
"""
import argparse,concurrent.futures,json,os,re,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
def main():
 ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--ndk',type=Path);ap.add_argument('--only',nargs='*');ap.add_argument('--layout-baseline',type=Path);a=ap.parse_args()
 ndk=a.ndk
 if not ndk:
  choices=list((Path(os.environ.get('LOCALAPPDATA',''))/'Android/Sdk/ndk').glob('*'));ndk=sorted(choices)[-1] if choices else None
 if not ndk:raise SystemExit('No local NDK: supply --ndk; this check needs a real Clang/libc++ sysroot.')
 host='windows-x86_64' if os.name=='nt' else 'darwin-x86_64' if sys.platform=='darwin' else 'linux-x86_64'
 toolchain=ndk/'toolchains/llvm/prebuilt'/host;compiler=toolchain/'bin'/('clang++.exe' if os.name=='nt' else 'clang++')
 dirs=['Classes','cocos2d','cocos2d/cocos','cocos2d/cocos/audio/include','cocos2d/extensions','cocos2d/external','cocos2d/cocos/editor-support',
  'cocos2d/external/chipmunk/include/chipmunk','cocos2d/external/bullet/include','cocos2d/external/bullet/include/bullet',
  'cocos2d/external/Box2D','cocos2d/external/freetype2/include/android','cocos2d/external/curl/include/android','cocos2d/external/uv/include',
  'cocos2d/external/unzip','cocos2d/external/tinyxml2','cocos2d/external/flatbuffers/include']
 flags=['--target=aarch64-linux-android23','--sysroot='+str(toolchain/'sysroot'),'-std=c++14','-fsyntax-only','-fsigned-char','-frtti',
  '-DANDROID','-DUSE_FILE32API','-DCC_ENABLE_CHIPMUNK_INTEGRATION=1','-Wno-deprecated-declarations','-Wno-extern-c-compat',
  '-Werror=return-type','-Werror=array-bounds','-Werror=format','-Werror=fortify-source','-Werror=integer-overflow','-Werror=nonportable-include-path','-ferror-limit=15']
 for d in dirs:
  if (ROOT/d).is_dir():flags+=['-I',str(ROOT/d)]
 sources=[ROOT/n for n in a.only] if a.only else sorted((ROOT/'Classes').glob('*.cpp'))+sorted((ROOT/'Classes/Data').glob('*.cpp'))
 out=ROOT/'output/ios-audit/clang-lp64';out.mkdir(parents=True,exist_ok=True)
 if a.layout_baseline:
  probe=out/'layout.cpp';probe.write_text('#include "Core.h"\n#include <cstddef>\nextern "C" const unsigned long long saved_layout[]={sizeof(ROBINDATA),alignof(ROBINDATA),sizeof(ITEM),alignof(ITEM),sizeof(OBJECT),alignof(OBJECT),offsetof(ROBINDATA,castleConstruction),offsetof(ROBINDATA,heroFragments)};\n',encoding='utf-8')
  values={}
  for name,include in [('before',['-I',str(a.layout_baseline.resolve().parent)]),('after',[])]:
   ir=out/('layout-'+name+'.ll');cmd=[str(compiler)]+include+[f for f in flags if f!='-fsyntax-only']+['-S','-emit-llvm',str(probe),'-o',str(ir)]
   r=subprocess.run(cmd,capture_output=True,text=True,encoding='utf-8',errors='replace');(out/('layout-'+name+'.log')).write_text(r.stderr,encoding='utf-8')
   if r.returncode:raise SystemExit(r.stderr)
   line=next(line for line in ir.read_text().splitlines() if line.startswith('@saved_layout ='))
   values[name]=[int(n) for n in re.findall(r'i64 (\d+)',line)]
  (out/'layout-results.json').write_text(json.dumps(values,indent=2),encoding='utf-8')
  if values['before']!=values['after']:raise SystemExit('FAIL raw save layout changed: '+str(values))
  print('PASS LP64 saved/object layout unchanged:',values['after']);return
 def check(p):
  r=subprocess.run([str(compiler)]+flags+[str(p)],capture_output=True,text=True,encoding='utf-8',errors='replace')
  log=r.stdout+r.stderr;(out/(p.stem+'.log')).write_text(log,encoding='utf-8')
  return {'source':p.relative_to(ROOT).as_posix(),'exit_code':r.returncode,'errors':re.findall(r'^.*(?:fatal )?error:.*$',log,re.M),'warnings':len(re.findall('warning:',log))}
 with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:results=list(pool.map(check,sources))
 report={'target':'aarch64-linux-android23 (LP64 portability only; not iOS SDK)','compiler':str(compiler),'results':results}
 (out/'results.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
 for r in results:
  print(('FAIL' if r['exit_code'] else 'PASS'),r['source'],'warnings='+str(r['warnings']))
  for e in r['errors'][:3]:print(' ',e)
 sys.exit(any(r['exit_code'] for r in results))
if __name__=='__main__':main()
