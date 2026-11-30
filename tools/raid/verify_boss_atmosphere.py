"""Exercise each raid-region atmosphere through the production renderer."""
import sys
import argparse
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs_boss_atmosphere.exe');args=parser.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/args.exe
for height in (850,1408):
 folder=f'boss-atmosphere-{height}'
 runtime.run(height,{'CS_DEMON_REALM_REVIEW':'1','CS_RAID_ATMOSPHERE_REVIEW':'1'},folder,'DONE boss atmosphere review',16)
 trace=(ROOT/'output/item-series/runtime'/folder/'checks.log').read_text(encoding='utf8')
 assert trace.count('PASS atmosphere preserves simulation')==15
 assert trace.count('PASS region atmosphere active')==14
 for check in ('demon keeps exclusive castle','atmosphere fades on defeat','atmosphere clears on close'):
  assert 'PASS '+check in trace,trace
 print(f'PASS {height}: 15 region profiles, demon exclusivity, cleanup and simulation unchanged',flush=True)
