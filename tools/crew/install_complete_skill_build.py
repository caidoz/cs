"""Install the frozen local build only after the complete native report passes."""
from pathlib import Path
import hashlib,json,shutil,subprocess,sys
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/skill-complete-20261224'
for script in ('report_skill_area.py','finalize_complete_skill_report.py'):
    subprocess.run([sys.executable,str(ROOT/'tools/crew'/script)],cwd=ROOT,check=True)
summary=json.loads((OUT/'summary.json').read_text(encoding='utf-8'))
assert summary['passed'] and summary['total_final_scenarios']==551
digest=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
source=ROOT/'proj.win32/Debug.win32/cs-skills-complete-20261224.frozen.exe'
assert digest(source)==summary['exe_sha256']
stop=json.loads((OUT/'preserved-continuous-stop.json').read_text(encoding='utf-8'))
assert digest(Path(stop['stop_file']))==stop['sha256']
archive=OUT/'installed-aliases-before';archive.mkdir(exist_ok=True)
aliases=['test-pc-lobby.cmd','test-pc-skill-presentation.cmd','proj.win32/Debug.win32/cs.exe']
for name in aliases:
    old=ROOT/name;backup=archive/name
    if old.exists() and not backup.exists():
        backup.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(old,backup)
launcher='@echo off\nsetlocal\nset CS_WINDOW_HEIGHT=1408\nset CS_MERGE_REVIEW_HEIGHT=1408\npushd "%~dp0Resources"\n"%~dp0proj.win32\\Debug.win32\\cs-skills-complete-20261224.frozen.exe"\npopd\n'
for name in aliases[:2]:(ROOT/name).write_text(launcher,encoding='ascii')
shutil.copy2(source,ROOT/aliases[2])
record=dict(passed=True,exe=source.relative_to(ROOT).as_posix(),exe_sha256=digest(source),width=640,height=1408,scenarios=551,actions=557,issues=0,installed={name:digest(ROOT/name) for name in aliases},source_resource_manifest='final-all-target-source-resources.json',continuous_stop_preserved=True,platform='Windows native simulator; no mobile certification or subjective listening claim')
record['dll_sha256']={p.name:digest(p) for p in source.parent.glob('*.dll')}
(OUT/'validated-build.json').write_text(json.dumps(record,indent=2),encoding='utf-8')
doc=ROOT/'docs/qa-complete-skill-strength-20261224.md'
marker='## Final completed native validation'
if marker not in doc.read_text(encoding='utf-8'):
    with doc.open('a',encoding='utf-8') as f:
        f.write('\n\n'+marker+'\n\nThe final frozen Windows build passed 551 scenarios / 557 active actions with zero issues at 640 x 1408 (1:2.2): 341 existing regression scenarios and 210 multi-entity scenarios. All 19 real caller combinations increased against the preserved before fixture; all three basic attacks remain 100% (99 damage at attack 100 against the fixture armor). The separate Raid 300% rule remains. All 43 native effect cues passed decoding and native playback checks. Sound was not subjectively listened to. The existing continuous account and STOP hash were preserved.\n\nBoth root local launchers now use the frozen validated executable and 1408px height; the default Debug cs.exe is an identical copy. Previous aliases are archived under installed-aliases-before. Final SHA256: `'+record['exe_sha256']+'`. See output/skill-complete-20261224/index.html and validated-build.json. Previous failed and intermediate evidence remains separately retained.\n')
print(json.dumps(record,indent=2))
