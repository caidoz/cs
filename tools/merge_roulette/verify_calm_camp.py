"""Review the actual lobby gathering, slow fire and later castle dispersal."""
import argparse
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime as runtime
p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs_calm_camp.exe')
a = p.parse_args()
runtime.EXE = ROOT / 'proj.win32/Debug.win32' / a.exe
for height, stage in ((850, 0), (1408, 9)):
    folder = f'calm-camp-{height}'
    runtime.run(height, {'CS_PORTRAIT_REVIEW': '1', 'CS_PORTRAIT_LOBBY': '1',
                        'CS_PORTRAIT_STAGE': str(stage), 'CS_CALM_CAMP_REVIEW': '1'},
                folder, 'DONE calm camp review', 3)
    trace = (ROOT / 'output/item-series/runtime' / folder / 'checks.log').read_text(encoding='utf-8')
    for check in ('party initially rests around campfire',
                  'party gradually walks toward castle without position jumps',
                  'authored flame animates over an anchored stone bed',
                  'small sparse embers drift upward'):
        assert 'PASS ' + check in trace, trace
    print(f'PASS {height}: calm fire, sparse embers, camp gathering and smooth castle dispersal', flush=True)
