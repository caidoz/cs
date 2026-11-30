"""Raid castle: battle zoom, companions seated at hero scale, cannon volley and the rising view.

Largest, middle and first castle at both screen ratios.
"""
import argparse
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe', default='cs.tutorial-review.exe')
parser.add_argument('--castles', type=int, nargs='+', default=[18, 15, 9, 0])
args = parser.parse_args()
verify_runtime.EXE = ROOT / 'proj.win32/Debug.win32' / args.exe

for height in (850, 1408):
    for castle in args.castles:
        folder = f'raid-castle/{height}-castle{castle}'
        verify_runtime.run(height, {'CS_RAID_REVIEW': '1', 'CS_RAID_CANNON_REVIEW': '1', 'CS_RAID_STAGE': str(castle), 'CS_RAID_CREW': '64'},
                           folder, 'DONE raid cannon review', 5)
