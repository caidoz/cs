"""Read-only aggregation; partial runs and QA-controller failures stay explicit."""
from pathlib import Path
import datetime,hashlib,json,re
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
def read(p):return p.read_text(encoding='utf-8',errors='replace') if p.exists() else ''
def js(p,default=None):return json.loads(read(p)) if p.exists() else default
state=js(out/'state.json');source=Path(state['source'])
queue=js(out/'queue-results.json',[])
clock_base=out/'clock-four-hours/1796582489510687700';clock=read(clock_base/'phases.log')
samples=re.findall(r'OBS early clock (\S+) wall=([\d.]+) seconds=(\d+) initial=(\d+)',clock)
pvps=[]
for name in ('auto5h-850','auto5h-1408','auto5h-asan-soak-1408','auto5h-policy-fixed-1408','auto5h-policy-fixed-850','auto5h-rebuild-unforced-1408','auto5h-asan-final-1408','auto5h-fallen-unforced-1408','auto5h-asan-fallen-1408'):
 parent=root/'output/rail-story'/('pvp-play-'+name)
 runs=sorted(parent.glob('run-*')) if parent.exists() else []
 if not runs:continue
 run=runs[-1];trace=read(run/'phases.log')
 finished=trace.count('PASS actual PVP match finishes and returns through Core result button')
 native=read(run/'native.log')
 pvps.append(dict(name=name,path=str(run),completed_matches=finished,
   full_tour_passed='PASS real PVP play tour' in trace,
   native_fail='FAIL ' in trace,asan_error='ERROR: AddressSanitizer' in native,
   last_trace=trace.splitlines()[-1] if trace else ''))
binaries={}
for name in ('cs.exe','cs.qa5h.clock.exe','cs.qa5h.boundary.exe','cs.qa5h.fallen.exe','cs.qa5h.asan-final.exe','cs.qa5h.asan-fallen.exe','libcocos2d.dll'):
 p=root/'proj.win32/Debug.win32'/name
 if p.exists():binaries[name]=dict(sha256=hashlib.sha256(p.read_bytes()).hexdigest(),bytes=p.stat().st_size)
summary=dict(updated_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),start_utc=state['start_utc'],requested_end_utc=state['requested_end_utc'],status='running',
 source_unchanged=hashlib.sha256(source.read_bytes()).hexdigest()==state['source_sha256'],
 scope=state['scope'],queue=dict(completed=len(queue),passed=sum(r['exit_code']==0 for r in queue),failures=[r['name'] for r in queue if r['exit_code']]),
 clock=dict(path=str(clock_base),last_sample=samples[-1] if samples else None,finished='DONE early clock QA' in clock,fail='FAIL ' in clock),
 idle=js(out/'clock-idle/1796582499700632100/summary.json'),
 cold=js(out/'clock-four-hours/1796582777877872000/cold-summary.json'),sql=js(out/'clock-sql-state.json'),
 earned=js(out/'earned-route-state.json'),pvp=pvps,binaries=binaries,
 boundary=js(out/'boundary-state.json'),region_fragments=js(out/'region-fragment-route-summary.json'),region_atomic=js(out/'region-fragment-atomic-summary.json'),region_sql=js(out/'region-sql-state.json'),final_checks=js(out/'final-checks.json'),asan_final=js(out/'asan-final-state.json'),asan_fallen=js(out/'asan-fallen-state.json'),frozen_native=js(out/'frozen-native-checks.json'),
 additional_checks={name:read(root/'reports'/name).splitlines()[-2:] for name in ('qa5h-early-core-ko.log','qa5h-early-core-en.log','qa5h-early-core-de.log','qa5h-cadence-validation.log')},
 limitations=['Native Windows viewports are not physical-phone/inset certification.','PVP is local practice, not online matchmaking or observed user win rate.','New day-based modes/rewards remain design/simulation only.','ASAN instruments game sources; shared Cocos DLL and leak detection are excluded.','QA controller/fixture failures are retained separately from product defects.'])
(out/'summary-live.json').write_text(json.dumps(summary,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(dict(queue=summary['queue'],clock=summary['clock']['last_sample'],sql=summary['sql']['status'] if summary['sql'] else None,pvp=[dict(name=p['name'],completed=p['completed_matches'],fail=p['native_fail'],asan=p['asan_error']) for p in pvps],source_unchanged=summary['source_unchanged']),ensure_ascii=True))
