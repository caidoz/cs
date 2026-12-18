"""Read-only native catalog scale review; isolated local accounts."""
from pathlib import Path
import os,time
import verify_runtime as runtime
root=Path(__file__).resolve().parents[2]
runtime.EXE=root/'proj.win32/Debug.win32/cs.exe'
for height in (850,1408):
 account=root/'output'/('shared-scale-account-'+str(time.time_ns()));account.mkdir()
 os.environ['CS_DEBUG_LOCAL_SAVE']='1'
 os.environ['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
 runtime.run(height,{'CS_SHARED_SCALE_REVIEW':'1'},'shared-scale-'+str(height),'DONE shared reference scale review',19)
