"""Native costume screenshots for every boomerang, both sides and four motion families."""
from pathlib import Path
import os,sys,time,json,argparse
root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/'tools/items'))
import verify_runtime as runtime
runtime.EXE=root/'proj.win32/Debug.win32/cs.exe'
parser=argparse.ArgumentParser();parser.add_argument('--height',type=int,choices=(850,1408),default=850);parser.add_argument('--exe',default='cs.exe');args=parser.parse_args()
runtime.EXE=root/'proj.win32/Debug.win32'/args.exe
folder='boomerang-hand-20261218-'+str(args.height)+'-'+str(time.time_ns())
out=root/'output/item-series/runtime'/folder
account=out/'isolated-account';account.mkdir(parents=True)
os.environ['CS_DEBUG_LOCAL_SAVE']='1';os.environ['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
runtime.run(args.height,{'CS_BOOMERANG_HAND_REVIEW':'1'},folder,'DONE boomerang hand review',70)
(out/'summary.json').write_text(json.dumps({'height':args.height,'boomerangs':35,'directions':2,'motion_families':['idle','walk','run','throw'],'native_captures':70,'scope':'isolated visual fixture, no natural account changes'},indent=2))
print(out,flush=True)
