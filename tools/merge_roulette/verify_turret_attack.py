"""Exercise artillery themes using real rendering and damage timelines."""
import os
import argparse
from pathlib import Path
import subprocess
import time
import re
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser()
parser.add_argument('--exe',default='cs_bars.exe')
parser.add_argument('--height',type=int,nargs='*',default=[850,1408])
parser.add_argument('--details',action='store_true')
parser.add_argument('--level',type=int,choices=range(6))
parser.add_argument('--start',type=int,choices=range(19),default=0)
parser.add_argument('--count',type=int,choices=range(1,20),default=10)
parser.add_argument('--output-dir',type=Path)
options=parser.parse_args()
assert options.start<options.count
cases=options.count-options.start
turrets=(ROOT/'Classes/Data/CastleTurretProgression.h').read_text(encoding='utf-8-sig')
starter=re.search(r'^MERGE_STARTER_CANNON_PCT\t(\d+)\t',(ROOT/'content/balance.tsv').read_text(encoding='utf-8-sig'),re.M).group(1)
profiles=[tuple(map(int,p)) for p in re.findall(r'TurretAttack::\w+,\d+,\d+,\d+,(\d+),(\d+),\d+,\{\{',turrets.replace('MERGE_STARTER_CANNON_PCT',starter))]
assert len(profiles)==19
for height in options.height:
    base=options.output_dir if options.output_dir is not None else Path('output/turret-attack-review' if options.level is None else f'output/turret-upgrade-fx/lv-{options.level}')
    dest = ROOT / base / str(height)
    dest.mkdir(parents=True, exist_ok=True)
    trace = dest / 'checks.log'
    trace.unlink(missing_ok=True)
    for name in ('loads.log','draws.log'):(dest/name).unlink(missing_ok=True)
    env = os.environ.copy()
    account=dest/('debug-turret-account-'+str(time.time_ns()));account.mkdir()
    env['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
    env.update(CS_MERGE_REVIEW='1', CS_MERGE_TURRET_REVIEW='1',
               CS_MERGE_REVIEW_HEIGHT=str(height), CS_MERGE_REVIEW_PATH=dest.as_posix() + '/',
               CS_ASSET_AUDIT=str(dest/'loads.log'),CS_ASSET_DRAW_AUDIT=str(dest/'draws.log'))
    if options.details:env['CS_TURRET_DETAIL_REVIEW']='1'
    if options.level is not None:env['CS_TURRET_REVIEW_LEVEL']=str(options.level)
    env['CS_TURRET_REVIEW_COUNT']=str(options.count)
    env['CS_TURRET_REVIEW_START']=str(options.start)
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest / 'stdout.log').open('w') as log:
        process = subprocess.Popen([str(ROOT / 'proj.win32/Debug.win32'/options.exe)],
                                   cwd=ROOT / 'Resources', env=env, startupinfo=startup,
                                   stdout=log, stderr=log)
        try:
            deadline = time.monotonic() + 240
            while time.monotonic() < deadline:
                text = trace.read_text() if trace.exists() else ''
                if 'FAIL' in text:
                    raise RuntimeError(text)
                if 'DONE turret attack review' in text:
                    assert text.count('PASS turret native type muzzle and burst') == cases
                    assert text.count('PASS turret damage commits exactly once') == cases
                    energy_types=re.findall(r'TurretAttack::(\w+),\d+,\d+,\d+,\d+,\d+,\d+,\{\{',turrets.replace('MERGE_STARTER_CANNON_PCT',starter))
                    extra=2*sum(k in ('Laser','Magnetic','Composite') for k in energy_types[options.start:options.count]) if options.details else 0
                    assert text.count('PASS capture ') == cases*4+extra
                    power=re.findall(r'DETAIL turret stage=(\d+) grade=(\d+) raw=(\d+) final=(\d+)',text)
                    assert len(power)==cases
                    for stage,grade,raw,final in map(lambda row:tuple(map(int,row)),power):
                        assert grade==(options.level if options.level is not None else 5)
                        entry,maximum=profiles[stage-1]
                        percent=entry+(maximum-entry)*(0,80,180,300,450,650)[grade]//650
                        assert raw==percent*10,(stage,grade,raw,percent)
                    assert 'MISSING' not in (dest/'loads.log').read_text(encoding='utf-8')
                    drawn=(dest/'draws.log').read_text(encoding='utf-8')
                    assert all(f'res/portrait-turret-{c:02}.png' in drawn for c in range(options.start+1,options.count+1))
                    for castle in range(options.start+1, options.count+1):
                        for phase in ('prepare', 'launch', 'flight', 'impact'):
                            with Image.open(dest / f'turret-{castle:02}-{phase}.png') as image:
                                image.verify()
                    print(f'PASS 640x{height}: {cases} turret types, burst timing, damage, and {cases*4+extra} captures', flush=True)
                    break
                if process.poll() is not None:
                    raise RuntimeError('preview exited')
                time.sleep(.2)
            else:
                raise RuntimeError('turret review timeout')
        finally:
            if process.poll() is None:
                process.terminate()
            try:process.wait(timeout=5)
            except subprocess.TimeoutExpired:
                process.kill();process.wait(timeout=10)
