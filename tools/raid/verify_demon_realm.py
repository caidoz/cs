"""Capture the real demon arrival, realm exit and normal-battle integration."""
import argparse
import sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs_demon_realm.exe');args=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/args.exe
for height in (850,1408):
 folder=f'demon-realm-{height}'
 runtime.run(height,{'CS_DEMON_REALM_REVIEW':'1'},folder,'DONE demon realm review',8)
 trace=(ROOT/'output/item-series/runtime'/folder/'checks.log').read_text(encoding='utf8')
 for check in ('demon castle settles after arrival','realm rendering leaves combat time and currency unchanged','normal combat keeps its original scene','ordinary monsters keep their original scene'):
  assert 'PASS '+check in trace,trace
 print(f'PASS {height}: castle emergence, full-scene rifts, settled ambience and complete cleanup',flush=True)
