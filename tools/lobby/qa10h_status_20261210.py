"""Read-only current-session QA status, including failures without hiding them."""
from pathlib import Path
import argparse,datetime,json,time
parser=argparse.ArgumentParser();parser.add_argument('--brief',action='store_true');args=parser.parse_args()
root=Path(__file__).resolve().parents[2];out=root/'output/qa10h-20261210'
def read(p,default):
 for attempt in range(5):
  try:return json.loads(p.read_text(encoding='utf-8'))
  except (OSError,ValueError):
   if attempt<4:time.sleep(.02)
 return default
s=read(out/'state.json',{});rows=read(out/'results.json',[])
now=datetime.datetime.now(datetime.timezone.utc)
report=dict(status=s.get('status'),active=(s.get('active') or {}).get('name'),completed=len(rows),passed=sum(r['exit_code']==0 for r in rows),failures=[dict(name=r['name'],log=r['log'],exit_code=r['exit_code']) for r in rows if r['exit_code']!=0],remaining_minutes=round(max(0,(datetime.datetime.fromisoformat(s['end_utc'])-now).total_seconds())/60,1),production=read(out/'production-monitor.json',{}))
latest={r['name']:r for r in rows}
report['unique_cases']=len(latest)
report['latest_passed']=sum(r['exit_code']==0 for r in latest.values())
report['unresolved_latest_failures']=[dict(name=r['name'],log=r['log'],exit_code=r['exit_code']) for r in latest.values() if r['exit_code']!=0]
prefix=s.get('current_matrix_prefix','postfix2-')
current={name:r for name,r in latest.items() if name.startswith(prefix)}
report['current_build_cases_completed']=len(current)
report['current_build_latest_passed']=sum(r['exit_code']==0 for r in current.values())
report['historical_latest_failures']=report['unresolved_latest_failures']
report['unresolved_latest_failures']=[dict(name=r['name'],log=r['log'],exit_code=r['exit_code']) for r in current.values() if r['exit_code']!=0]
steam=current.get('verified-steam-release-launch')
if steam and steam['exit_code']==0 and (out/'steam-render-capture-invalid.json').exists():
 lines=Path(steam['log']).read_text(encoding='utf8').splitlines()
 evidence=[]
 for line in lines:
  if line.startswith('{"passed":'):
   try:evidence.append(json.loads(line))
   except ValueError:pass
 if not evidence or not evidence[-1].get('capture_ownership_verified'):
  report['current_build_latest_passed']-=1
  report['unresolved_latest_failures'].append(dict(name=steam['name'],log=steam['log'],exit_code=0,evidence_invalidated=True,reason='Desktop capture belongs to IDE; owner-verified render retest required'))
if (out/'starter-fixture-label-invalid.json').exists():
 for name in ('verified-long10-asan-starter-850','verified-long10-debug-starter-1408'):
  case=current.get(name)
  if case and case['exit_code']==0:
   provenance=read(out/(name+'-state.json'),{})
   if provenance.get('source_sha256')!=s.get('fixture_source_sha256') or provenance.get('exit_code')!=0 or provenance.get('expected_castle_stage')!=0:
    report['current_build_latest_passed']-=1
    report['unresolved_latest_failures'].append(dict(name=name,log=case['log'],exit_code=0,evidence_invalidated=True,reason='Starter label used castle 18; repeat on the actual castle-0 source'))
report['count_scope']='Cumulative history includes superseded incremental Windows builds. Current matrix prefix '+prefix+' uses only fresh intermediate directories and binary-verified changed includes.'
build=read(out/'emulator-build.json',{})
report['emulator']=dict(booted=read(out/'emulator-state.json',{}).get('booted',False),build_exit=build.get('exit_code'),original_release_preserved=build.get('original_arm64_release_unchanged'),installed=read(out/'emulator-install.json',{}).get('installed',False))
report['emulator']['pipeline_error']=any('Traceback' in p.read_text(encoding='utf8',errors='replace') for p in (root/'reports').glob('qa10h-emulator-*-controller.log'))
vm36=read(out/'emulator36-state.json',{});install36=read(out/'api36/install.json',{})
report['emulator36']=dict(booted=vm36.get('booted',False),api=vm36.get('api'),
 installed=install36.get('installed',False),arm64_release=install36.get('release_native_code',False),
 native_bridge=vm36.get('native_bridge'),gpu=vm36.get('gpu'),physical_phone=False)
active=(s.get('active') or {}).get('name','')
if active.startswith(('postfix2-long-','postfix2-long10-','verified-long10-')):
 soak=read(out/(active+'-state.json'),{})
 parent=root/'output/rail-story'/('pvp-play-auto5h-'+active+'-'+str(soak.get('height','')))
 runs=list(parent.glob('run-*')) if parent.is_dir() else []
 if runs:
  run=max(runs,key=lambda p:p.stat().st_mtime);trace=run/'phases.log'
  report['long_soak']=dict(completed_matches=trace.read_text(errors='replace').count('PASS actual PVP match finishes') if trace.exists() else 0,
   target_matches=soak.get('target_matches'),watcher_attached=soak.get('watcher_attached'),game_source_asan=soak.get('game_source_asan'))
if args.brief:
 brief={k:report[k] for k in ('status','active','current_build_cases_completed','current_build_latest_passed','unresolved_latest_failures')}
 expected=read(out/'verified-expected-cases.json',{})
 brief['expected_current_cases']=expected.get('expected_count')
 brief['production']={k:report['production'].get(k) for k in ('requests','failures','last_utc')}
 if 'long_soak' in report:brief['long_soak']=report['long_soak']
 report=brief
print(json.dumps(report,ensure_ascii=False))
