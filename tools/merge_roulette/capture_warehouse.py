"""Open the warehouse scene on an isolated visual fixture; never start combat."""
from pathlib import Path
import argparse
import os
import subprocess
import time

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--height', type=int, default=850)
parser.add_argument('--sizes', action='store_true')
parser.add_argument('--neighbors', action='store_true')
parser.add_argument('--exe', default='cs.exe')
parser.add_argument('--output', type=Path, default=ROOT / 'output' / 'warehouse-restored-20261221')
args = parser.parse_args()
out = args.output.resolve()
account = out / ('account-' + str(time.time_ns()))
account.mkdir(parents=True, exist_ok=True)
(account / 'terms.txt').write_text('#terms\t1\n#age_ok\t1\n', encoding='utf-8')
env = {k: v for k, v in os.environ.items() if not k.startswith(('CS_', 'INSAM_'))}
env.update(CS_BATTLE_SUPPLY_REVIEW='1', CS_WAREHOUSE_SCENE_CAPTURE='1',
           CS_TUTORIAL_REVIEW='1', CS_DEBUG_LOCAL_SAVE='1',
           CS_QA_ACCOUNT_PATH=account.as_posix() + '/', CS_SOCIAL_REVIEW_URL='',
           CS_QA_NET_POINTER_BOOT='1', CS_CASTLE_REVIEW_PATH=out.as_posix() + '/',
           CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(args.height), ALSOFT_DRIVERS='null')
if args.sizes:
    env['CS_WAREHOUSE_SIZE_CAPTURE'] = '1'
if args.neighbors:
    env['CS_GUN_NEIGHBOR_CAPTURE'] = '1'
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = 0
shot = out / ('gun-neighbors.png' if args.neighbors else 'warehouse-card-sizes.png' if args.sizes else 'warehouse-scene.png')
if shot.exists():
    shot.rename(out / ('warehouse-previous-' + str(time.time_ns()) + '.png'))
with (out / 'capture.log').open('w', encoding='utf-8') as log:
    proc = subprocess.Popen([str(ROOT / 'proj.win32/Debug.win32' / args.exe)],
                            cwd=ROOT / 'Resources', env=env, startupinfo=startup,
                            stdout=log, stderr=log)
    try:
        deadline = time.monotonic() + 90
        while time.monotonic() < deadline:
            if shot.exists() and shot.stat().st_size > 0:
                time.sleep(.5)
                print(shot, flush=True)
                break
            if proc.poll() is not None:
                raise RuntimeError('Scene capture exited: ' + str(proc.returncode))
            time.sleep(.2)
        else:
            raise TimeoutError('Warehouse scene did not capture')
    finally:
        if proc.poll() is None:
            proc.terminate()
        proc.wait(timeout=15)
