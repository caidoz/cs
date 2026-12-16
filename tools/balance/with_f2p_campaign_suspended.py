"""Pause only the named isolated QA controller/game while running one serial audit."""
import ctypes
from ctypes import wintypes
import json
from pathlib import Path
import subprocess
import sys
import time

ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'output/rail-story/f2p-native-full-20261215'
kernel=ctypes.WinDLL('kernel32',use_last_error=True)
kernel.OpenProcess.argtypes=[wintypes.DWORD,wintypes.BOOL,wintypes.DWORD]
kernel.OpenProcess.restype=wintypes.HANDLE
kernel.CloseHandle.argtypes=[wintypes.HANDLE]
nt=ctypes.WinDLL('ntdll')
for name in ('NtSuspendProcess','NtResumeProcess'):
    getattr(nt,name).argtypes=[wintypes.HANDLE]
    getattr(nt,name).restype=ctypes.c_long
handles=[]
def suspend(pid):
    handle=kernel.OpenProcess(0x800,False,pid)
    if not handle:raise ctypes.WinError(ctypes.get_last_error())
    code=nt.NtSuspendProcess(handle)
    if code:kernel.CloseHandle(handle);raise RuntimeError(('suspend',pid,code))
    handles.append(handle)

try:
    suspend(int(sys.argv[1]))
    state=json.loads((out/'state.json').read_text(encoding='utf-8'))
    active=state.get('active')
    assert state['status']=='running' and active and 'output\\rail-story\\f2p-native-' in active['phase']
    suspend(active['pid'])
    evidence=dict(controller_pid=int(sys.argv[1]),game_pid=active['pid'],phase=active['phase'],audit=sys.argv[2:],started=time.time())
    (out/'serial-audit-pause.json').write_text(json.dumps(evidence,indent=2))
    result=subprocess.run(sys.argv[2:],cwd=ROOT,timeout=600)
finally:
    for handle in reversed(handles):
        nt.NtResumeProcess(handle)
        kernel.CloseHandle(handle)
    if 'evidence' in globals():
        evidence.update(resumed=time.time())
        (out/'serial-audit-pause.json').write_text(json.dumps(evidence,indent=2))
if result.returncode:sys.exit(result.returncode)
