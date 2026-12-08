"""Check the iOS web-view source/build graph; an Apple SDK run remains separate."""
from pathlib import Path
import argparse,json,plistlib,re,sys
from project_audit import ROOT,PBX,parse

def inspect(binary=None,bundle=None):
    source=ROOT/'cocos2d/cocos/ui/UIWebViewImpl-ios.mm'
    text=source.read_text(encoding='utf8')
    errors=[]
    legacy=r'\bUIWebView\s*\*|\[UIWebView\s+(?:alloc|new)\b|\bUIWebViewDelegate\b|\bUIWebViewNavigationType\b|\bstringByEvaluatingJavaScriptFromString\b'
    for number,line in enumerate(text.splitlines(),1):
        if re.search(legacy,line):errors.append(f'Forbidden UIKit web-view API at line {number}')
    if not re.search(r'\bWKWebView\s*\*',text):errors.append('WKWebView implementation is absent')
    project=parse(PBX.read_text(encoding='utf8'));objects=project['objects']
    target=next(v for v in objects.values()if v.get('isa')=='PBXNativeTarget' and v.get('name')=='cs-mobile')
    refs=[objects[objects[k]['fileRef']] for phase in target['buildPhases']if objects[phase]['isa']=='PBXFrameworksBuildPhase' for k in objects[phase]['files']]
    linked=any(v.get('sourceTree')=='SDKROOT' and v.get('path')=='System/Library/Frameworks/WebKit.framework' for v in refs)
    if not linked:errors.append('Actual iOS application target does not link the SDK WebKit framework')
    static_passed=not errors
    magics=(b'\xcf\xfa\xed\xfe',b'\xce\xfa\xed\xfe',b'\xfe\xed\xfa\xcf',b'\xfe\xed\xfa\xce',b'\xca\xfe\xba\xbe',b'\xca\xfe\xba\xbf')
    binaries=[Path(binary)] if binary else []
    if bundle:
        bundle=Path(bundle).resolve()
        if bundle.suffix!='.app' or not (bundle/'Info.plist').is_file():
            errors.append('Bundle scan requires an actual .app directory with Info.plist')
        else:
            info=plistlib.loads((bundle/'Info.plist').read_bytes())
            executable=info.get('CFBundleExecutable','')
            if not executable or Path(executable).name!=executable or not (bundle/executable).is_file():errors.append('Bundle executable is missing or invalid')
            for path in bundle.rglob('*'):
                if not path.is_file() or path.is_symlink():continue
                with path.open('rb')as stream:magic=stream.read(4)
                if magic in magics:binaries.append(path)
            if not binaries:errors.append('Bundle has no recognized Mach-O files to inspect')
            if executable and bundle/executable not in binaries:errors.append('Main app executable is not a recognized Mach-O file')
    for path in binaries:
        data=path.read_bytes()
        if len(data)<28 or data[:4] not in magics:
            errors.append('Supplied file is not a recognized Mach-O application binary: '+str(path))
        for token in (b'UIWebView\0',b'UIWebViewDelegate\0',b'stringByEvaluatingJavaScriptFromString:\0'):
            if token in data:errors.append('Deprecated UIKit symbol in '+str(path.relative_to(bundle) if bundle else path)+': '+token[:-1].decode())
    return dict(passed=not errors,static_source_passed=static_passed,source=str(source.relative_to(ROOT)),webkit_linked=linked,binary_checked=bool(binary or bundle),binary_count=len(binaries),archive_verified=False,errors=errors,scope='UIKit class/type/selector scan and parsed actual iOS app build graph. A supplied app scans all Mach-O files including embedded frameworks. This cannot certify Apple SDK compilation, code signing, navigation or device behavior.')

if __name__=='__main__':
    p=argparse.ArgumentParser();inputs=p.add_mutually_exclusive_group();inputs.add_argument('--binary',type=Path);inputs.add_argument('--bundle',type=Path);p.add_argument('--json',type=Path);a=p.parse_args()
    report=inspect(a.binary,a.bundle)
    if a.json:a.json.parent.mkdir(parents=True,exist_ok=True);a.json.write_text(json.dumps(report,indent=2)+'\n',encoding='utf8')
    print(json.dumps(report));sys.exit(bool(report['errors']))
