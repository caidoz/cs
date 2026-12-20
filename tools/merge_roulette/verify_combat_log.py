"""Isolated native log bridge and upward-scroll captures; not campaign victories."""
import argparse,ctypes
from pathlib import Path
import sys,time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',default='cs.combat-log.exe');a=p.parse_args()
k=ctypes.windll.kernel32;k.GetCurrentProcess.restype=ctypes.c_void_p
k.SetPriorityClass.argtypes=[ctypes.c_void_p,ctypes.c_ulong]
k.SetProcessAffinityMask.argtypes=[ctypes.c_void_p,ctypes.c_size_t]
k.SetPriorityClass(k.GetCurrentProcess(),0x40);k.SetProcessAffinityMask(k.GetCurrentProcess(),20480)
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
 folder=f'combat-log-{height}-{time.time_ns()}';account=ROOT/'output/item-series/runtime'/folder/'account';account.mkdir(parents=True)
 runtime.run(height,{'CS_COMBAT_LOG_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE combat log presentation review',2)
 checks=(account.parent/'checks.log').read_text(encoding='utf-8')
 assert 'PASS event feed coalesces delivered hits and leaves combat and ownership unchanged' in checks
 assert 'PASS new result moves previous log lines upward' in checks
 print(f'PASS {height}: result feed, cumulative hits, upward scroll, unchanged combat and ownership',flush=True)
