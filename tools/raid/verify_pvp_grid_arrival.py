"""Exercise opponent panel and active-board arrival with native renderer and AI."""
import sys
import argparse
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as r
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs_pvp_grid_arrival.exe');args=parser.parse_args()
r.EXE=ROOT/'proj.win32/Debug.win32'/args.exe
for h in (850,1408):
 folder=f'pvp-grid-arrival-{h}'
 r.run(h,{'CS_PVP_GRID_ARRIVAL_REVIEW':'1'},folder,'DONE pvp grid arrival review',6)
 trace=(ROOT/'output/item-series/runtime'/folder/'checks.log').read_text(encoding='utf8')
 for check in ('opponent AI waits for grid assembly','opponent AI resumes after assembly','opponent reuses ally flying rotating tile path','grid animation preserves both run snapshots'):
  assert 'PASS '+check in trace,trace
 print(f'PASS {h}: animated opponent inspection and active board, AI timing, unchanged gameplay',flush=True)
