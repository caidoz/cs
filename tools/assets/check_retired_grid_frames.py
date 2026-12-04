"""The retired silhouette frames must not return to the runtime catalog or code."""
from pathlib import Path
import json
import re
root=Path(__file__).resolve().parents[2]
assets=json.loads((root/'content/runtime-assets.json').read_text())['assets']
assert not any(re.fullmatch(r'res/grid[0-9]\.png',a['target']) for a in assets)
for n in range(10):assert not (root/f'Resources/res/grid{n}.png').exists()
for p in (root/'Classes').rglob('*'):
    if p.suffix not in ('.cpp','.h','.inc'):continue
    text=p.read_text(encoding='utf-8')
    for old in ('GRID_FRAME_FIRST_IMG','GRID_FRAME_LAST_IMG','DrawSdInventoryGrid','SceneGridReviewCheck','GridFrameMetrics.inc'):
        assert old not in text,(p,old)
assert not (root/'tools/bag/build_frames.py').exists()
assert 'portraitTile(cell,0)' in (root/'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf-8')
print('PASS old grid0..9 assets, IDs, drawing functions and generator removed; live tile renderer retained')
