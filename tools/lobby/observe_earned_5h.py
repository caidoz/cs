"""Read-only persisted economic samples from the actual earned QA route."""
from pathlib import Path
import datetime,json,struct,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
account=root/'output/rail-story/auto5h-earned-route/account-session'
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
deadline=datetime.datetime(2026,12,6,23,20,tzinfo=datetime.timezone.utc).timestamp()
while time.time()<deadline:
 try:
  account=Path(json.loads((out/'earned-route-state.json').read_text())['account'])
  _,tables=parse(account/'serverdb.dat');flags={};player={};items=0
  for name,cols,rows in tables:
   if name=='player':player=dict(zip(cols,rows[0].split('\t')))
   if name=='inventory':items=len(rows)
   if name=='player_flag':
    for row in rows:
     d=dict(zip(cols,row.split('\t')));flags[int(d['flag_kind']),int(d['flag_idx'])]=int(d['value'])
  early=struct.unpack('<5i',bytes(flags[20,i] for i in range(20)))
  progression=struct.unpack('<32i',bytes(flags[12,i] for i in range(128)))
  fragments=struct.unpack('<3i',bytes(flags[15,i] for i in range(1,13)))
  castle=int(player['castle'])
  record=dict(sample_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),account=str(account),
   player={k:int(player[k]) for k in ('lv','gold','coin','heart','castle','stage')},
   early_state=early,wave_wins=progression[21],boss_wins=progression[22],hero_fragments=fragments,
   persisted_inventory_rows=items,rooms=[flags.get((5,castle*5+i),0) for i in range(5)],parts=[flags.get((4,castle*5+i),0) for i in range(5)],
   scope='Actual earned Core route; read-only persisted sample, not a retention cohort or injected pacing fixture')
  with (out/'earned-economy-series.jsonl').open('a',encoding='utf-8') as f:f.write(json.dumps(record,ensure_ascii=False)+'\n')
  print(json.dumps(record,ensure_ascii=True),flush=True)
 except Exception as error:
  with (out/'earned-economy-read-errors.log').open('a') as f:f.write(type(error).__name__+' '+str(error)+'\n')
 time.sleep(60)
