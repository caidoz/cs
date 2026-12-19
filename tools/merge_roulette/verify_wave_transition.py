"""Exercise real kills, actor layering, castle travel, and incoming enemies."""
import argparse
import importlib.util
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location('runtime', ROOT / 'tools/items/verify_runtime.py')
runtime = importlib.util.module_from_spec(spec)
spec.loader.exec_module(runtime)
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe',default='cs_wave_transition.exe')
parser.add_argument('--label',default='wave-transition')
args=parser.parse_args()
runtime.EXE = ROOT / 'proj.win32/Debug.win32' / args.exe

for height in (850, 1408):
    folder = f'{args.label}-{height}'
    runtime.run(height, {'CS_WAVE_TRANSITION_REVIEW': '1'}, folder, 'DONE wave transition review', 17)
    checks = (ROOT / 'output/item-series/runtime' / folder / 'checks.log').read_text()
    assert 'PASS monster then allied character and sword then impact effect' in checks
    assert checks.count('PASS defeat travel incoming settle input lock and preserved board') == 3
    assert checks.count('PASS reward acknowledgement holds incoming enemy and health empty for ninety frames') == 3
    print(f'PASS 640x{height}: normal wave, boss arrival, and later encounter; actor/effect order and input lock', flush=True)
