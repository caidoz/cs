"""Actual Core raid entry/resume while Windows denies replacement of its temp file.

Only a copy of an isolated QA account is used. The original save is hashed.
This tests OS publication failure, not a physical device power cut.
"""
import argparse
import ctypes
from ctypes import wintypes
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import time

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs.exe')
p.add_argument('--account',type=Path,required=True)
p.add_argument('--height',type=int,default=850)
p.add_argument('--label',default='raid-save-publication')
a=p.parse_args()
root=Path(__file__).resolve().parents[2]
source=a.account.resolve()
assert source.is_relative_to(root/'output') and (source/'serverdb.dat').is_file()
assert a.label and all(c.isalnum() or c=='-' for c in a.label)
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
out=root/'output/rail-story'/f'{a.label}-{a.height}'/('run-'+str(time.time_ns()))
out.mkdir(parents=True)
account=out/'account-raid';shutil.copytree(source,account)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_RESUME='1',CS_QA_RAID_PARTY='1',
           CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height))
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
kernel=ctypes.WinDLL('kernel32',use_last_error=True)
kernel.CreateFileW.argtypes=[wintypes.LPCWSTR,wintypes.DWORD,wintypes.DWORD,wintypes.LPVOID,wintypes.DWORD,wintypes.DWORD,wintypes.HANDLE]
kernel.CreateFileW.restype=wintypes.HANDLE
kernel.CloseHandle.argtypes=[wintypes.HANDLE]
handle=None

def native(name,reload=False):
    target=out/name;target.mkdir()
    env['CS_CASTLE_REVIEW_PATH']=target.as_posix()+'/'
    if reload:env['CS_QA_RAID_FILE_RELOAD']='1'
    trace=target/'phases.log'
    with (target/'native.log').open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            end=time.monotonic()+150
            while time.monotonic()<end:
                checks=trace.read_text() if trace.exists() else ''
                if 'FAIL' in checks:
                    (target/'failure-evidence.json').write_text(json.dumps(dict(live_save_exists=(account/'boss_raid.sav').is_file(),temp_save_exists=(account/'boss_raid.sav.tmp').is_file(),source_file_locked=handle is not None),indent=2))
                    raise RuntimeError(checks)
                if 'DONE rail story review' in checks and checks.count('PASS story capture') >= (1 if reload else 2):
                    print(name,checks,flush=True)
                    return
                if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
                time.sleep(.05)
            raise TimeoutError(checks)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=5)

try:
    native('prepare')
    live=account/'boss_raid.sav'
    before=live.read_bytes();assert before.startswith(b'BR7')
    before_mtime=live.stat().st_mtime_ns
    (out/'original-raid.sav').write_bytes(before)
    # Permit the game to rewrite .tmp, but deny its rename/delete. The existing
    # live save remains writable/deletable, reproducing delete-before-move loss.
    handle=kernel.CreateFileW(str(account/'boss_raid.sav.tmp'),0x80000000,0x1|0x2,None,4,0x80,None)
    if handle in (None,ctypes.c_void_p(-1).value):raise ctypes.WinError(ctypes.get_last_error())
    native('blocked',True)
    assert live.read_bytes()==before,'Failed publication modified or removed the original raid save'
    kernel.CloseHandle(handle);handle=None
    native('recovered',True)
    assert live.read_bytes().startswith(b'BR7') and live.stat().st_mtime_ns>before_mtime
    (out/'summary.json').write_text(json.dumps(dict(height=a.height,core_raid_entry_and_resume=True,blocked_publication_preserves_original=True,retry_publishes=True,source_sha256=digest,power_cut_test=False),indent=2))
    print('PASS actual Core raid save survives OS publication failure and a new process',out,flush=True)
finally:
    if handle not in (None,ctypes.c_void_p(-1).value):kernel.CloseHandle(handle)
    assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Frozen source changed'
