"""Prepared isolated Windows fixture: actual Core interlocking, rotation and native combat."""
from pathlib import Path
import os,sys,time
root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/'tools/items'));import verify_runtime as runtime
runtime.EXE=root/'proj.win32/Debug.win32/cs.exe'
for height in (850,1408):
 account=root/'output'/('irregular-combat-account-'+str(time.time_ns()));account.mkdir()
 os.environ['CS_DEBUG_LOCAL_SAVE']='1';os.environ['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
 runtime.run(height,{'CS_IRREGULAR_COMBAT_REVIEW':'1'},'irregular-combat-'+str(height),'DONE irregular native combat review',4)
 print(f'PASS {height}: actual Core compact-gear/weapon-hole placement and1x2 armor rotation, unchanged free-turn clock and exact native contact damage',flush=True)
