"""Verify the real lobby choice, cancellation, expedition and combat input."""
import argparse
import os
from pathlib import Path
import subprocess
import time
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe', default='cs.exe')
args = parser.parse_args()
for height in (850, 1408):
    dest = ROOT / f'output/entry-choice/{height}'
    dest.mkdir(parents=True, exist_ok=True)
    trace = dest / 'phases.log'
    trace.write_text('')
    account=dest/('account-'+str(time.time_ns()))
    account.mkdir()
    env = dict(os.environ, CS_ENTRY_CHOICE_REVIEW='1',
               CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
               CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(height))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest / 'run.log').open('w') as log:
        process = subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],
                                   cwd=ROOT/'Resources', env=env, startupinfo=startup,
                                   stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+60
            while time.monotonic()<deadline:
                checks = trace.read_text()
                if 'FAIL' in checks:
                    raise RuntimeError(checks)
                if 'DONE entry choice review' in checks:
                    assert checks.count('PASS entry choice input and accounting')==7, checks
                    assert checks.count('PASS entry capture')==5, checks
                    print(f'PASS {height}: choose, cancel, expedition, energy guard, combat', flush=True)
                    break
                if process.poll() is not None:
                    raise RuntimeError(f'Game exited: {process.returncode}')
                time.sleep(.2)
            else:
                raise TimeoutError(checks)
        finally:
            if process.poll() is None:
                process.terminate()
            process.wait(timeout=10)
    with Image.open(dest/'lobby.png') as lobby:
        # Header gear scales uniformly inside its 56px button, including its outline.
        strip=lobby.convert('RGB').crop((630,10,640,66))
        assert all(max(strip.getpixel((x,y)))<70 for y in range(strip.height) for x in range(strip.width)), 'settings art escaped its header button'
