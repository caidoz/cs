"""Cross-component release label check; no bundle, store or save mutation."""
from pathlib import Path
import argparse,json,plistlib,re
p=argparse.ArgumentParser();p.add_argument('--output',type=Path);a=p.parse_args()
root=Path(__file__).resolve().parents[2]
shown=re.search(r'"ver ([^"]+)",//TEXT_VERSION',(root/'Classes/Text.h').read_text(encoding='utf-8-sig'))[1]
android=re.search(r'versionName "([^"]+)"',(root/'proj.android/app/build.gradle').read_text(encoding='utf-8'))[1]
ios=plistlib.loads((root/'proj.ios_mac/ios/Info.plist').read_bytes())['CFBundleShortVersionString']
if ios=='$(MARKETING_VERSION)':
 versions=set(re.findall(r'MARKETING_VERSION = ([^;]+);',(root/'proj.ios_mac/cs.xcodeproj/project.pbxproj').read_text(encoding='utf-8')))
 assert len(versions)==1,versions
 ios=versions.pop().strip('"')
report=dict(ui=shown,android=android,ios=ios,matches=shown==android==ios)
if a.output:
 target=a.output.resolve();assert target.is_relative_to(root/'output');target.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print(json.dumps(report))
raise SystemExit(0 if report['matches'] else 1)
