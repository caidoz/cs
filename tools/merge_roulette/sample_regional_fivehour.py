"""Read-only samples of the runner's own native descendants, grouped by PID."""
from pathlib import Path
import json,sys,time,psutil
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/regional-fivehour-20261215'
sys.path.insert(0,str(ROOT/'tools/lobby'));from native_process_metrics import sample
while True:
 s=json.loads((OUT/'state.json').read_text(encoding='utf-8'))
 try:children=psutil.Process(s['pid']).children(recursive=True)
 except psutil.NoSuchProcess:children=[]
 with (OUT/'memory.jsonl').open('a',encoding='utf-8') as f:
  for p in children:
   try:
    if p.name().lower()==s['exe'].lower():
     value=sample(p.pid);value.update(phase=(s.get('active') or {}).get('name'),exe=p.exe(),cpu_seconds=sum(p.cpu_times()[:2]));f.write(json.dumps(value)+'\n')
   except (psutil.NoSuchProcess,psutil.AccessDenied):pass
 if s['status']=='window_finished':break
 time.sleep(10)
print('Read-only memory sampling finished',flush=True)
