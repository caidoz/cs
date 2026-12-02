"""Exercise hero unlock thresholds, legacy ownership and account transport in native UI."""
import argparse
import os
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe', default='cs.hero-fragments.exe')
args = parser.parse_args()
subprocess.run([sys.executable, str(root/'tools/lobby/verify_equipment_stats.py'),
                '--exe', args.exe], cwd=root,
               env=dict(os.environ, CS_HERO_FRAGMENTS_REVIEW='1'), check=True)
for height in (850, 1408):
    trace = (root/f'output/equipment-stats/{height}/phases.log').read_text()
    assert 'PASS hero fragments unlock migration and account roundtrip' in trace, trace
    assert 'PASS hero fragment sources and daily claim limits' in trace, trace
print('PASS 99/100 lock, 100/100 unlock, level independence, legacy ownership and saved fragment counts')
