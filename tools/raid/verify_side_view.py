"""Verify raid actor scale and a single side-view floor across all regions."""
import sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
runtime.EXE=ROOT/'proj.win32/Debug.win32/cs_raid_side_view.exe'
for height in (850,1408):
 folder=f'raid-side-view-{height}'
 runtime.run(height,{'CS_RAID_SWARM_REVIEW':'1','CS_RAID_SCALE_REVIEW':'1'},folder,'DONE raid side view review',15)
 trace=(ROOT/'output/item-series/runtime'/folder/'checks.log').read_text(encoding='utf8')
 assert 'PASS all native monsters retain hero pixel scale' in trace
 assert trace.count('PASS reinforcement species exclude all bosses')==15
 assert trace.count('PASS boss begins fully outside the screen')==15
 assert trace.count('PASS every approach lane shares the hero floor')==15
 assert trace.count('PASS boss body is enlarged above hero scale')==15
 print(f'PASS {height}: all native scales, 15 enlarged bosses, common approach floor',flush=True)
