"""Native draw-command checks for original equipment and held weapon proportions."""
from pathlib import Path
import os,sys,time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
for height in (850,1408):
 for flag,name,done,count in [('CS_GRID_ITEM_REVIEW','native-aspect-grid','DONE grid item review',8),('CS_SHARED_WEAPON_REVIEW','native-aspect-held','DONE shared weapon review',21)]:
  account=ROOT/'output'/('native-aspect-account-'+str(time.time_ns()));account.mkdir()
  os.environ['CS_DEBUG_LOCAL_SAVE']='1';os.environ['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
  runtime.run(height,{flag:'1'},name+'-'+str(height),done,count)
 print(f'PASS {height}: 225 equipment designs upright/rotated; 105 held weapon designs mirrored; uniform native scales',flush=True)
