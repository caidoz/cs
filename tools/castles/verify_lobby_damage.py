"""Exercise lobby repair through Core pointer callbacks and capture both ratios."""
import argparse
import os
from pathlib import Path
import subprocess
import time
from PIL import Image

parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs.damage-review.exe')
parser.add_argument('--height', type=int, default=0)
args = parser.parse_args()
root = Path(__file__).resolve().parents[2]
for height in ([args.height] if args.height else [850, 1408]):
    out = root / 'output/lobby-damage' / str(height)
    out.mkdir(parents=True, exist_ok=True)
    trace = out / 'phases.log'
    trace.write_text('')
    account = out / ('debug-damage-account-' + str(time.time_ns()))
    account.mkdir()
    env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_CASTLE_DAMAGE_REVIEW='1', CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(height),
               CS_QA_ACCOUNT_PATH=account.as_posix()+'/', CS_SOCIAL_REVIEW_URL='')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out / 'run.log').open('w') as log:
        proc = subprocess.Popen([str(root / 'proj.win32/Debug.win32' / args.exe)],
                                cwd=root/'Resources', env=env, startupinfo=startup,
                                stdout=log, stderr=log)
        try:
            deadline = time.monotonic() + 90
            while time.monotonic() < deadline:
                checks = trace.read_text()
                if 'FAIL' in checks:
                    raise RuntimeError(checks)
                if 'DONE castle damage review' in checks:
                    assert checks.count('PASS damage capture') == 6, checks
                    for path in out.glob('*.png'):
                        with Image.open(path) as image:
                            assert image.size == (640, height), (path, image.size)
                    print(height, checks, flush=True)
                    break
                if proc.poll() is not None:
                    raise RuntimeError(f'Game exited: {proc.returncode}')
                time.sleep(.2)
            else:
                raise TimeoutError(checks)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=5)
