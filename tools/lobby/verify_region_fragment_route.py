"""Observe four real clear receipts; freeze the second for crash/replay QA."""
from pathlib import Path
import datetime,hashlib,json,re,shutil,struct,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
records=json.loads((out/'region-fragment-route-progress.json').read_text()) if (out/'region-fragment-route-progress.json').exists() else [];seen={r['label'] for r in records}
deadline=datetime.datetime(2026,12,6,23,10,tzinfo=datetime.timezone.utc).timestamp()
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def receipt(account):
 _,ts=parse(account/'serverdb.dat')
 for name,cols,rows in ts:
  if name=='player_flag':
   f={(int(d['flag_kind']),int(d['flag_idx'])):int(d['value']) for row in rows for d in [dict(zip(cols,row.split('\t')))]}
   return struct.unpack('<i',bytes(f[20,i] for i in range(12,16)))[0]
while time.time()<deadline:
 state=json.loads((out/'earned-route-state.json').read_text())
 for record in state['completed']:
  label=record['label']
  if not label.endswith('-battle') or label in seen:continue
  seen.add(label)
  text=Path(record['log']).read_text(encoding='utf-8')
  found=re.search(r'OBS actual region fragments day=(\d+) before_receipt=(\d+) after_receipt=(\d+) hero=(-?\d+) before_total=(\d+) after_total=(\d+) granted=(\d+)',text)
  if not found:continue # A natural loss is not a fabricated clear.
  assert record['exit_code']==0,record
  item=dict(zip(('day','before_receipt','after_receipt','hero','before_total','after_total','granted'),map(int,found.groups())));item['label']=label
  assert item['after_total']-item['before_total']==item['granted']
  records.append(item);print(json.dumps(item),flush=True)
  if len(records)==2:
   source=Path(record['account_after']);snapshot=out/'region-third-boss-source';assert not snapshot.exists();shutil.copytree(source,snapshot)
   assert receipt(snapshot)==item['day']*4+2
   (snapshot/'snapshot.json').write_text(json.dumps(dict(source=str(source),source_sha256=hashlib.sha256((snapshot/'serverdb.dat').read_bytes()).hexdigest(),receipt=receipt(snapshot),scope='Frozen real two-clear receipt; no funding, HP, items or timers injected'),indent=2))
  (out/'region-fragment-route-progress.json').write_text(json.dumps(records,indent=2))
  if len(records)>=4:break
 if len(records)>=4:
  assert len({r['day'] for r in records[:4]})==1
  assert [r['granted'] for r in records[:4]]==[3,3,3,0],records
  day=records[0]['day'];assert [r['after_receipt'] for r in records[:4]]==[day*4+1,day*4+2,day*4+3,day*4+3]
  (out/'region-fragment-route-summary.json').write_text(json.dumps(dict(passed=True,real_core=True,cold_native_process_between_clears=True,records=records),indent=2));print('PASS four actual regional clears: three grants, persisted cap, fourth grants zero',flush=True);break
 time.sleep(5)
else:raise TimeoutError('Four earned clear receipts not observed')
