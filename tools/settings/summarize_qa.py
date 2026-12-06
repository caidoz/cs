"""Collect completed settings and subsequent QA evidence, never pending claims."""
from pathlib import Path
from datetime import datetime,timedelta,timezone
import hashlib,json,sys
root=Path(__file__).resolve().parents[2]
out=root/'output/qa-settings-20261206'
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def text(p):
 data=(root/p).read_bytes();return data.decode('utf-16' if data[:2] in (b'\xff\xfe',b'\xfe\xff') else 'utf-8')
def completed(p,marker='DONE rail story review'):
 s=text(p);assert marker in s and not any(line.startswith('FAIL') for line in s.splitlines()),p;return s
settings=[]
for h,label in [(850,'settings-finalcheck'),(1069,'settings-finalcheck'),(1408,'settings-pass')]:
 p=f'output/rail-story/{label}-{h}/phases.log';s=completed(p)
 assert s.count('PASS language selection applies through Core')==24
 settings.append(dict(height=h,path=p,passed=True,real_core_language_selections=24,scope='Windows native viewport; no physical-device/inset certification'))
cold={name:json.loads((out/name/'result.json').read_text()) for name in ('reload','corrupt','fresh')}
assert all(v['passed'] and v['source_unchanged'] for v in cold.values())
normal=completed('output/rail-story/settings-followup-normal-850/phases.log')
growth=completed('output/rail-story/settings-followup-growth-850/phases.log')
assert 'PASS earned expansion completes through real timer and Core input' in growth
reload=completed('output/rail-story/settings-followup-reload-850/phases.log')
assert 'PASS actual account inspection without reward input' in reload
sys.path.insert(0,str(root/'server/tools'))
from split_dump import parse
_,tables=parse(root/'output/rail-story/settings-followup-earned/account-session/serverdb.dat')
player=next(dict(zip(cols,rows[0].split('\t'))) for name,cols,rows in tables if name=='player')
assert player['castle']=='1' and player['gold']=='5566',player
pvpdir=root/'output/rail-story/pvp-play-settings-followup-850/run-1796555794012042200'
completed((pvpdir/'phases.log').relative_to(root))
reels=json.loads((root/'output/pvp-red-reel/run-1796555824046394900/results.json').read_text())
assert len(reels)==6 and all(r['status']=='passed' and r['friendly_reel_checked'] for r in reels)
sources={
 'output/rail-story/auto2h-late-growth-ready-850/account-session/serverdb.dat':'bb0c370e41b3375358a916d4685deaf4063d063e0660fa4abc6b09d45e454080',
 'output/rail-story/auto3h-late-earned-growth/account-session/serverdb.dat':'9ff19e45cabe7fbcc877b879972ad1b961c5625f1c7df75ea3f59b2b789daa91'}
assert all(digest(root/p)==v for p,v in sources.items())
for p in ('output/qa-settings-android-final.log','output/qa-settings-android-bundle.log'):assert 'BUILD SUCCESSFUL' in text(p)
result=dict(completed_at=datetime.now(timezone(timedelta(hours=9))).isoformat(),settings=settings,cold=cold,catalog=json.loads((out/'catalog.json').read_text(encoding='utf-8')),source_sha256=sources,source_unchanged=True,
 builds={p:digest(root/p) for p in ['proj.win32/Debug.win32/cs.qa-settings.exe','proj.android/app/build/outputs/apk/debug/cs-debug.apk','proj.android/app/build/outputs/bundle/debug/cs-debug.aab']},
 followup=dict(normal_victories=[s for s in normal.splitlines() if s.startswith('OBS normal victory')],normal_loss=[s for s in normal.splitlines() if s.startswith('OBS first normal encounter lost')],growth_completed=True,growth_cold_reload_passed=True,growth_final_castle=int(player['castle']),growth_final_gold=int(player['gold']),growth_trace='output/rail-story/settings-followup-growth-850/phases.log',pvp=json.loads((pvpdir/'matches.json').read_text()),reels=reels),
 limitations=['Only settings/common navigation/reminders translated, not the complete game; native-language editorial review outstanding.','No Android emulator system image; permission UI/delivery and physical-device/inset behavior not certified.','No Apple SDK/Objective-C++ build on Windows; NDK LP64 shared-source checks only.','PVP is local practice; fixtures/QA observations are not real-user win-rate or retention evidence.'])
(out/'summary.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
print('PASS completed settings and follow-up QA; frozen source accounts unchanged; '+str(out/'summary.json'))
