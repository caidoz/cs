"""Verify the paired twentieth castle with actual raid pointer input."""
import sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
runtime.EXE=ROOT/'proj.win32/Debug.win32/cs_castle20_interior.exe'
for height in (850,1408):
 folder=f'castle20-interior-{height}'
 runtime.run(height,{'CS_DEMON_REALM_REVIEW':'1','CS_CASTLE20_INTERIOR_REVIEW':'1'},folder,'DONE castle20 interior review',3)
 trace=(ROOT/'output/item-series/runtime'/folder/'checks.log').read_text(encoding='utf8')
 for check in ('castle tap opens interior','exterior and interior share native canvas','second tap restores exterior','closing raid clears interior state'):
  assert 'PASS '+check in trace,trace
 print(f'PASS {height}: native open/close input, paired canvas and cleanup',flush=True)
