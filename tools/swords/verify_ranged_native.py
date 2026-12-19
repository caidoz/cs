"""Serial isolated actual-game galleries and attachment/throw pose reviews."""
from pathlib import Path
import sys,time,json
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
reports=[]
for flag,done,count in [('CS_RANGED_GROWTH_REVIEW','DONE ranged growth native review',36),('CS_GUN_HAND_ALL_REVIEW','DONE all gun hand review',70),('CS_BOOMERANG_HAND_REVIEW','DONE boomerang hand review',70)]:
 folder='ranged-final-'+flag.lower()+'-'+str(time.time_ns())
 account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
 runtime.run(850,{flag:'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,done,count)
 trace=ROOT/'output/item-series/runtime'/folder/'gun-render.log'
 if trace.exists():
  lines=trace.read_text().splitlines();assert lines and not any('FAIL' in l for l in lines)
 reports.append(dict(flag=flag,folder=folder,captures=count))
 (ROOT/'output/ranged-growth-20261219/native-final.json').write_text(json.dumps(dict(reviews=reports,scope='isolated native render; no natural campaign grants/resets',complete=len(reports)==3),indent=2))
