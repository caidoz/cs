"""Capture real idle fires and all nineteen source-registered castle doors."""
import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime as runtime

p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs_native_camp.exe')
p.add_argument('--height', type=int, nargs='*', default=[850, 1408])
args = p.parse_args()
runtime.EXE = ROOT / 'proj.win32/Debug.win32' / args.exe
for height in args.height:
    folder = f'native-camp-{height}'
    runtime.run(height, {'CS_PORTRAIT_REVIEW': '1', 'CS_PORTRAIT_LOBBY': '1',
                        'CS_PORTRAIT_STAGE': '0', 'CS_NATIVE_CAMP_REVIEW': '1'},
                folder, 'DONE native campfire and 19 extracted entrances review', 38)
    trace = (ROOT / 'output/item-series/runtime' / folder / 'checks.log').read_text(encoding='utf-8')
    assert trace.count('PASS live lobby fire emits timed randomized embers') == 19, trace
    assert trace.count('PASS extracted entrance follows its own castle artwork') == 19, trace
    assert trace.count('PASS resting party gathers or wanders beside fire') == 19, trace
    print(f'PASS {height}: 19 native entrances, animated fires, randomized embers and patrols')
    departure = f'native-departure-{height}'
    runtime.run(height, {'CS_PORTRAIT_REVIEW': '1', 'CS_PORTRAIT_LOBBY': '1',
                        'CS_PORTRAIT_STAGE': '0', 'CS_BASE_CAMP_REVIEW': '1'},
                departure, 'DONE portrait review', 6)
    trace = (ROOT / 'output/item-series/runtime' / departure / 'checks.log').read_text(encoding='utf-8')
    for check in ('everyone goes through the gate before it closes',
                  'boarding keeps full size', 'actors jump up onto the castle',
                  'departure commits one paid battle', 'battle arrives with compact friendly trio'):
        assert 'PASS ' + check in trace, trace
