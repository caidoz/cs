"""Rebuild, pack, validate and stage the final theme-specific room parts."""
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
steps = [
    ['tools/castles/build_room_level_atlases.py', '--generation-manifest', 'output/castle-room-facilities-20261227/generation-final.json'],
    ['tools/castles/pack_themed_room_parts.py'],
    ['tools/castles/pack_themed_room_parts.py', 'front-farm'],
    ['tools/castles/rebuild_visible_room_upgrades.py', 'review'],
    ['tools/castles/rebuild_visible_room_upgrades.py', 'install'],
    ['tools/castles/check_room_level_boundaries.py', '--verify-only'],
    ['tools/assets/runtime_assets.py', 'stage'],
    ['tools/assets/runtime_assets.py', 'stage', '--output', 'proj.win32/Debug.win32/Resources'],
    ['tools/assets/runtime_assets.py', 'check'],
    ['tools/assets/runtime_assets.py', 'check', '--output', 'proj.win32/Debug.win32/Resources'],
]

if __name__ == '__main__':
    for args in steps:
        print('RUN', ' '.join(args), flush=True)
        subprocess.run([sys.executable, *args], cwd=ROOT, check=True)
    print('PASS final room parts installed and both native resource trees verified.', flush=True)
