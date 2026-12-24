"""Install the tested main-menu binary after the current cs.exe exits normally."""
from pathlib import Path
import argparse,ctypes,hashlib,json,os,shutil,time
from ctypes import wintypes

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--candidate',required=True);p.add_argument('--wait-pid',type=int);p.add_argument('--review-root',default='output/main-menu-dock-20261224');a=p.parse_args()
folder=ROOT/'proj.win32/Debug.win32';target=folder/'cs.exe';candidate=folder/a.candidate
assert candidate.parent.resolve()==folder.resolve() and candidate.suffix=='.exe' and candidate!=target
out=ROOT/a.review_root;out.mkdir(parents=True,exist_ok=True)
def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()
expected=digest(candidate)
tested=json.loads((out/'tested-build-final.json').read_text(encoding='utf-8'))
assert tested['exe_sha256']==expected,'Only the frozen, tested executable may replace cs.exe'
record=dict(candidate=str(candidate),candidate_sha256=expected,target=str(target),wait_pid=a.wait_pid)
def status(value):
 record['status']=value;(out/'default-install.json').write_text(json.dumps(record,indent=2),encoding='utf-8')
backup=out/'previous-cs.exe'
if not backup.exists():shutil.copy2(target,backup)
record['previous_sha256']=digest(backup)
kernel=ctypes.windll.kernel32;kernel.OpenProcess.restype=wintypes.HANDLE
kernel.OpenProcess.argtypes=(wintypes.DWORD,wintypes.BOOL,wintypes.DWORD)
kernel.QueryFullProcessImageNameW.argtypes=(wintypes.HANDLE,wintypes.DWORD,wintypes.LPWSTR,ctypes.POINTER(wintypes.DWORD))
kernel.QueryFullProcessImageNameW.restype=wintypes.BOOL
kernel.WaitForSingleObject.argtypes=(wintypes.HANDLE,wintypes.DWORD)
kernel.CloseHandle.argtypes=(wintypes.HANDLE,)
handle=kernel.OpenProcess(0x1000|0x100000,False,a.wait_pid) if a.wait_pid else None
if handle:
 name=ctypes.create_unicode_buffer(32768);length=wintypes.DWORD(len(name))
 assert kernel.QueryFullProcessImageNameW(handle,0,name,ctypes.byref(length)) and Path(name.value).resolve()==target.resolve()
 status('waiting_for_normal_game_exit')
 while kernel.WaitForSingleObject(handle,0)==258:time.sleep(.25)
 kernel.CloseHandle(handle)
assert digest(candidate)==expected
pending=folder/'cs.main-menu-update.pending.exe';shutil.copy2(candidate,pending)
status('installing_after_game_exit')
deadline=time.monotonic()+86400
while True:
 try:os.replace(pending,target);break
 except PermissionError:
  if time.monotonic()>deadline:status('blocked_by_running_game');raise
  time.sleep(.25)
assert digest(target)==expected
record['installed_sha256']=digest(target);status('installed')
print('Installed tested main menu as cs.exe; no account file or process was changed.')
