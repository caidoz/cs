"""Capture real reel stops, emphasized flights, landings and actual merges."""
import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime as runtime

p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs_roulette_quality.exe')
args = p.parse_args()
runtime.EXE = ROOT / 'proj.win32/Debug.win32' / args.exe
for height in (850, 1408):
    folder = f'roulette-quality-{height}'
    runtime.run(height, {'CS_ROULETTE_QUALITY_REVIEW': '1'}, folder,
                'DONE roulette quality review', 12)
    trace = (ROOT / 'output/item-series/runtime' / folder / 'checks.log').read_text(encoding='utf-8')
    for rank in (1, 4, 5, 6):
        assert f'QUALITY rank={rank} ' in trace, trace
    for check in ('quality starts through real roulette input', 'premium-only reel border pulse',
                  'premium flight doubles while normal stays native size', 'landing uses the actual result rank'):
        assert trace.count('PASS ' + check) == 4, trace
    print(f'PASS {height}: normal and three premium ranks, real reel/flight/landing paths', flush=True)
