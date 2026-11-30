"""Exercise actual heart charge, C122 projectile, contact damage and hit stop."""
import sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as r
r.EXE=ROOT/'proj.win32/Debug.win32/cs_demon_heart_cannon.exe'
for height in (850,1408):
 folder=f'demon-heart-cannon-{height}'
 r.run(height,{'CS_DEMON_REALM_REVIEW':'1','CS_DEMON_HEART_CANNON_REVIEW':'1'},folder,'DONE demon heart cannon review',6)
 trace=(ROOT/'output/item-series/runtime'/folder/'checks.log').read_text(encoding='utf8')
 for check in ('heart charges before damage','heart launches without early damage','native energy ball flies before damage','contact synchronizes damage particles and hit stop','pause holds cannon simulation','one shot applies damage exactly once'):
  assert 'PASS '+check in trace,trace
 print(f'PASS {height}: charge, recoil, native projectile, timed contact, hit stop and pause',flush=True)
