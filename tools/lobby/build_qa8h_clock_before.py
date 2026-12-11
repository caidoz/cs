"""Freeze the prior raw-server-time UI branch for a black-box regression proof.

MSBuild prunes its previous TargetName in a shared IntDir. Frozen copies are
outside that output list. Restore the current source even if this build fails.
"""
from pathlib import Path
import hashlib,json,shutil,subprocess
root=Path(__file__).resolve().parents[2];out=root/'output/qa8h-20261209'
path=root/'Classes/SocialHubUi.inc';original=path.read_bytes()
needle=b'const auto currentTime=currentServerTime();';assert original.count(needle)==1
before=original.replace(needle,b'const auto currentTime=serverNow;')
try:
 path.write_bytes(before)
 with (out/'clock-before-replay-build.log').open('w',encoding='utf8') as log:
  r=subprocess.run([r'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe','proj.win32/cs.vcxproj','/p:Configuration=Debug','/p:Platform=Win32','/p:BuildProjectReferences=false','/p:PreviewTargetName=cs.qa8h.clock-before','/m:2','/v:minimal'],cwd=root,stdout=log,stderr=log)
 assert r.returncode==0
 frozen=root/'proj.win32/Debug.win32/cs.qa8h.clock-before.frozen.exe'
 shutil.copy2(root/'proj.win32/Debug.win32/cs.qa8h.clock-before.exe',frozen)
 (out/'clock-before-replay-version.json').write_text(json.dumps(dict(exe=frozen.name,exe_sha256=hashlib.sha256(frozen.read_bytes()).hexdigest(),ui_sha256=hashlib.sha256(before).hexdigest(),scope='Pre-fix behavior replay: uses the original raw serverNow comparison only; current UI source restored after build.'),indent=2),encoding='utf8')
finally:path.write_bytes(original)
