"""Compare actual native skill contacts and committed effects with matched stats."""
import argparse
import csv
import json
import os
from pathlib import Path
import subprocess
import time

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--loadout', action='store_true')
parser.add_argument('--captain', action='store_true', help='Explicit acquired party with Robin kept as captain')
args = parser.parse_args()
DEST = ROOT/'output'/('hero-skill-captain-loadout' if args.captain else 'hero-skill-final-loadout' if args.loadout else 'hero-skill-strength')
children = []
try:
    for hero in range(3):
        folder = DEST/f'hero-{hero}'
        folder.mkdir(parents=True, exist_ok=True)
        account = folder/'account'
        account.mkdir(exist_ok=True)
        (folder/'checks.log').unlink(missing_ok=True)
        env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
        env.update(CS_MERGE_REVIEW='1', CS_MERGE_REVIEW_HEIGHT='1408',
                   CS_MERGE_REVIEW_PATH=folder.as_posix()+'/',
                   CS_CREW_SKILL_MATRIX='1', CS_CREW_SKILL_MATRIX_HERO=str(hero),
                   CS_HERO_SKILL_STRENGTH_AUDIT='1', CS_DEBUG_LOCAL_SAVE='1')
        env['CS_QA_ACCOUNT_PATH'] = account.as_posix()+'/'
        if args.loadout:
            env['CS_HERO_SKILL_LOADOUT_AUDIT'] = '1'
        if args.captain:
            assert args.loadout
            env['CS_HERO_SKILL_CAPTAIN_AUDIT'] = '1'
        startup = subprocess.STARTUPINFO()
        startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
        startup.wShowWindow = 0
        log = (folder/'stdout.log').open('w')
        proc = subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs.exe')],
                                cwd=ROOT/'Resources', env=env, startupinfo=startup,
                                stdout=log, stderr=log)
        children.append((folder, proc, log))
    end = time.monotonic()+600
    while True:
        complete = 0
        for folder, proc, _ in children:
            trace = (folder/'checks.log').read_text(encoding='utf-8') if (folder/'checks.log').exists() else ''
            if 'FAIL' in trace:
                raise RuntimeError(trace)
            if 'DONE hero skill strength audit' in trace:
                complete += 1
            elif proc.poll() is not None:
                raise RuntimeError(f'Unexpected exit: {folder}')
        if complete == 3:
            break
        if time.monotonic() > end:
            raise TimeoutError('Native skill strength audit')
        time.sleep(.5)
    rows = []
    for folder, _, _ in children:
        rows += [{k: int(v) for k, v in row.items()}
                 for row in csv.DictReader((folder/'strength.tsv').open(), delimiter='\t')]
    plan = list(csv.DictReader((ROOT/'content/crew_skill_loadout.tsv').open(encoding='utf-8-sig'), delimiter='\t'))
    assert len(rows) == (len(plan) if args.loadout else 41), len(rows)
    assert all(r['energy'] == 4 for r in rows), rows
    if args.loadout:
        assert all(r['contacts'] > 0 and r['damage'] == r['single_quote'] > 0 for r in rows), rows
        assert all(r['four_target_quote'] >= r['single_quote'] for r in rows), rows
        policy={int(r['skill']):int(r['total_pct']) for r in csv.DictReader((ROOT/'content/hero-skill-strength.tsv').open(encoding='utf-8'),delimiter='\t')}
        traits={int(r['crew']):r['trait'] for r in csv.DictReader((line for line in (ROOT/'content/merge_tree.tsv').read_text(encoding='utf-8-sig').splitlines() if not line.startswith('#')),delimiter='\t')}
        for r in rows:
            piercing=r['skill'] in (23,49) or traits[r['crew']]=='표식'
            expected=policy[r['skill']] if piercing else policy[r['skill']]*99//100
            assert r['damage']==expected and r['damage']>99,(r,expected)
        actual = {r['crew']:r['damage'] for r in rows}
        ratios = []
        for hero in range(3):
            ordered = sorted((c for c in plan if int(c['hero']) == hero), key=lambda c:int(c['rank']))
            for previous, current in zip(ordered, ordered[1:]):
                ratio = actual[int(current['crew'])]/actual[int(previous['crew'])]
                assert ratio>1, (hero, previous, current, ratio)
                ratios.append(dict(hero=hero, rank=int(current['rank']), ratio=ratio))
        (DEST/'tier-ratios.json').write_text(json.dumps(ratios, indent=2), encoding='utf-8')
    (DEST/'results.json').write_text(json.dumps(rows, indent=2), encoding='utf-8')
    print(f'PASS {len(rows)} matched native skills; measurements in {DEST}', flush=True)
finally:
    for _, proc, log in children:
        if proc.poll() is None:
            proc.terminate()
        proc.wait(timeout=30)
        log.close()
