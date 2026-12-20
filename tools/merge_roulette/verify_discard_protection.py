"""Native battle touch-handler trash gestures on isolated sword/gun/boomerang fixtures."""
import argparse
import ctypes
from pathlib import Path
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools/items'))
import verify_runtime as runtime

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe', default='cs.log-panel.exe')
a = p.parse_args()
k = ctypes.windll.kernel32
k.GetCurrentProcess.restype = ctypes.c_void_p
k.SetPriorityClass.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
k.SetProcessAffinityMask.argtypes = [ctypes.c_void_p, ctypes.c_size_t]
k.SetPriorityClass(k.GetCurrentProcess(), 0x40)
k.SetProcessAffinityMask(k.GetCurrentProcess(), 20480)
runtime.EXE = ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850, 1408):
    folder = f'discard-protection-{height}-{time.time_ns()}'
    account = ROOT/'output/item-series/runtime'/folder/'account'
    account.mkdir(parents=True)
    runtime.run(height, {'CS_DISCARD_PROTECTION_REVIEW': '1',
                        'CS_DEBUG_LOCAL_SAVE': '1',
                        'CS_QA_ACCOUNT_PATH': account.as_posix()+'/'},
                folder, 'DONE protected weapon discard review', 6)
    text = (account.parent/'checks.log').read_text(encoding='utf-8')
    assert text.count('PASS battle touch handler rejects protected weapon without changing combat or ownership') == 6
    print(f'PASS {height}: equipped and last sword/gun/boomerang survive native battle touch gestures', flush=True)
