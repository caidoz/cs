"""Apply small, idempotent Xcode fixes to the separately supplied engine tree."""
import argparse
from pathlib import Path
from apply_webview_fix import prepare as prepare_webview
ROOT=Path(__file__).resolve().parents[2]
def prepare(write=False):
 p=ROOT/'cocos2d/build/cocos2d_libs.xcodeproj/project.pbxproj'
 if not p.is_file():raise SystemExit('Missing cocos2d engine checkout: '+str(p))
 old=p.read_text(encoding='utf-8');new=old.replace('IPHONEOS_DEPLOYMENT_TARGET = 6.0;','IPHONEOS_DEPLOYMENT_TARGET = 15.0;').replace('CLANG_CXX_LANGUAGE_STANDARD = "c++0x";','CLANG_CXX_LANGUAGE_STANDARD = "c++14";').replace('OTHER_LDFLAGS = "-llibsql3";','OTHER_LDFLAGS = "-lsqlite3";')
 if new!=old:
  if not write:raise SystemExit('Engine project needs preparation: python3 tools/ios/prepare_engine.py --write')
  p.write_text(new,encoding='utf-8',newline='\n');print('Updated engine Xcode deployment/C++/SQLite settings')
 else:print('PASS engine Xcode settings prepared')
 prepare_webview(write)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--write',action='store_true');a=p.parse_args();prepare(a.write)
