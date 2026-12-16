"""Keep the evidence report current while the owned five-hour runner operates."""
from pathlib import Path
import json,subprocess,sys,time
ROOT=Path(__file__).resolve().parents[2];state=ROOT/'output/regional-fivehour-20261215/state.json'
while True:
 try:
  s=json.loads(state.read_text(encoding='utf-8'))
  subprocess.run([sys.executable,'tools/merge_roulette/summarize_regional_fivehour.py'],cwd=ROOT,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  print(f"elapsed={s['elapsed_active_seconds']/60:.1f} min passed={s['passed']} failed={s['failed']} active={(s.get('active') or {}).get('name')} status={s['status']}",flush=True)
  if s['status']=='window_finished':break
 except (FileNotFoundError,json.JSONDecodeError):pass
 time.sleep(30)
