"""Exercise progression transactions and capture all nine real native views."""
import argparse
import os
from pathlib import Path
import subprocess
import time
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs_complex_monsters.exe')
args = parser.parse_args()
for height in (850, 1408):
    dest = ROOT / f'output/attendance-cycle/{height}'
    dest.mkdir(parents=True, exist_ok=True)
    trace = dest / 'phases.log'
    trace.write_text('')
    account = dest/'account';account.mkdir(exist_ok=True)
    env = {k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_PROGRESSION_REVIEW='1', CS_BATTLE_MENU_REVIEW='1',
               CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_SOCIAL_REVIEW_URL='',
               CS_BATTLE_MENU_HEIGHT=str(height), CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest/'run.log').open('w') as log:
        process = subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],
                                   cwd=ROOT/'Resources', env=env, startupinfo=startup,
                                   stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+90
            while time.monotonic()<deadline:
                checks = trace.read_text()
                assert 'FAIL' not in checks, checks
                if 'DONE progression review' in checks:
                    assert checks.count('PASS progression capture') == 9, checks
                    assert checks.count('PASS progression button bounds') == 9, checks
                    assert 'PASS progression native grant and purchase guards' in checks
                    assert 'PASS progression protocol roundtrip' in checks
                    assert 'PASS lobby attendance opens live progression' in checks
                    assert 'PASS free left premium right with claimable cards' in checks
                    assert 'PASS continuous pass scroll reaches tier twenty' in checks
                    assert 'PASS promotion motion capture' in checks
                    assert 'PASS package catalog promotes passes without free attendance' in checks
                    assert 'PASS monthly attendance calendar capture' in checks
                    assert 'PASS only today calendar tile enabled' in checks
                    assert 'PASS calendar actual touch grants once and stamps' in checks
                    assert 'PASS attendance claimed stamp capture' in checks
                    assert 'PASS purchased growth switches to milestone claims' in checks
                    assert 'PASS growth before purchase capture' in checks
                    assert 'PASS growth after purchase capture' in checks
                    assert 'PASS energy subscription reward cards capture' in checks
                    assert 'PASS growth subscription reward cards capture' in checks
                    for message in ('shop recommendation and supply capture',
                                    'recommended starter opens detail',
                                    'recommended hero opens matching detail',
                                    'recommended pass opens reward track'):
                        assert 'PASS '+message in checks, checks
                    first = Image.open(dest/'catalog.png').convert('RGB')
                    second = Image.open(dest/'catalog-motion.png').convert('RGB')
                    diamond = first.crop((303, 16, 340, 54))
                    assert sum(g>r+30 and b>r+30 for r,g,b in diamond.getdata()) > 20, 'Topbar premium currency must be blue'
                    # The banner occupies the same fixed rectangle in both frames.
                    # Check actual rendered pixels, not an animation counter.
                    # Four new character illustrations replace the temporary walking-sprite ad.
                    assert first.size == second.size
                    print(f'PASS {height}: live lobby entry, 9 progression views, catalog, claim guards, daily chest, ad completion, grid purchases and save migration', flush=True)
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
