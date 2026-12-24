"""Isolated native invasion review; never resumes the continuous F2P account."""
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime
verify_runtime.EXE=ROOT/'proj.win32/Debug.win32/cs-boss-invasion-20261222.exe'
for height in (850,1408):
    verify_runtime.run(height,{'CS_RAID_REVIEW':'1','CS_BOSS_INVASION_REVIEW':'1'},
                       f'boss-invasion/{height}','DONE invasion review',10)
