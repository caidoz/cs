"""Compact read-only progress for the user's eight-hour QA session."""
from pathlib import Path
import datetime,json,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa8h-20261209'
def read(p):
 for attempt in range(6):
  try:return json.loads(p.read_text(encoding='utf8'))
  except (FileNotFoundError,PermissionError,json.JSONDecodeError):
   if attempt<5:time.sleep(.025)
 return {}
state=read(out/'state.json');now=datetime.datetime.now(datetime.timezone.utc)
elapsed=int((now-datetime.datetime.fromisoformat(state['start_utc'])).total_seconds())
results=read(out/'results.json') or [];natural=read(out/'natural-state.json');records=natural.get('records',[])
report=dict(elapsed_minutes=round(elapsed/60,1),remaining_minutes=round(max(0,(datetime.datetime.fromisoformat(state['end_utc'])-now).total_seconds())/60,1),active=(state.get('active') or {}).get('name'),passed=sum(r['exit_code']==0 for r in results),failed=[r['name'] for r in results if r['exit_code']!=0],natural_phase=(natural.get('active') or {}).get('name'),natural_paused=natural.get('paused'),natural_completed=len(records),natural_last=records[-1].get('after') if records else None)
for p in sorted(out.glob('*-state.json')):
 if 'asan' in p.name:report[p.stem]=read(p)
stress=[p for p in (root/'output/social-hub').glob('sql-*/concurrency-stress.log') if p.stat().st_mtime>=datetime.datetime.fromisoformat(state['start_utc']).timestamp()]
for p in stress:
 text=p.read_text(encoding='utf8');report['social_stress']=dict(path=str(p),passed=text.count('--- PASS: TestSocialConcurrentSendBudgetAndHelpSlots'),failed=text.count('--- FAIL:'),tail=text.splitlines()[-2:])
if '--brief' in sys.argv:
 resolved=set(read(out/'fixture-resolutions.json').get('resolved',[]))
 brief=dict(elapsed_minutes=report['elapsed_minutes'],remaining_minutes=report['remaining_minutes'],active=report['active'],passed=report['passed'],unresolved_failures=[name for name in report['failed'] if name not in resolved],fixture_failures_retested=[name for name in report['failed'] if name in resolved],natural_phase=report['natural_phase'],natural_paused=report['natural_paused'],natural_completed=report['natural_completed'],natural_last=report['natural_last'])
 if 'social_stress' in report:brief['latest_stress']=report['social_stress']
 print(json.dumps(brief,ensure_ascii=False))
else:print(json.dumps(report,ensure_ascii=False,indent=2))
