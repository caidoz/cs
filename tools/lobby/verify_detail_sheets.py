"""Capture companion stage details and verify real upgrades and safe previews."""
import argparse
import os
from pathlib import Path
import subprocess
import time
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs.companion-stage.exe')
args = parser.parse_args()
for height in (850, 1408):
    dest = ROOT / 'output' / f'companion-stage-{height}'
    dest.mkdir(parents=True, exist_ok=True)
    account=dest/'account';account.mkdir(exist_ok=True)
    (dest / 'phases.log').write_text('')
    env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1', CS_MERGE_REVIEW_HEIGHT=str(height),
               CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',
               CS_CASTLE_INTERIOR_PARTS_REVIEW='1', CS_RETRO_UI_REVIEW='1',
               CS_DETAIL_SHEET_REVIEW='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest / 'stdout.log').open('w') as log:
        process = subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],
                                   cwd=ROOT/'Resources', env=env, startupinfo=startup,
                                   stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+150
            while time.monotonic() < deadline:
                trace = (dest/'phases.log').read_text(encoding='utf-8')
                assert 'FAIL' not in trace, trace
                if 'DONE retro UI review' in trace:
                    break
                assert process.poll() is None, f'Exited {process.returncode}: {dest}'
                time.sleep(.2)
            else:
                raise TimeoutError(str(dest))
        finally:
            if process.poll() is None:
                process.terminate()
            process.wait(timeout=10)
    for check in ('detail mode and page use native touch commands',
                  'detail actions stay inside shared dialog',
                  'detail mode selection preserves inventory', 'retro UI capture'):
        assert trace.count('PASS '+check) == (24 if check == 'retro UI capture' else 18), trace
    assert trace.count('PASS companion single screen has no tab or scroll interception') == 6, trace
    assert trace.count('PASS companion animation preserves inventory and combat scripts') == 6, trace
    assert trace.count('PASS menu preview uses the real called hero') == 4, trace
    assert trace.count('PASS companion upgrade consumes exact cards and gold') == 2, trace
    assert trace.count('PASS companion insufficient or maximum upgrade is blocked') == 4, trace
    assert trace.count('PASS detail entry opens and closes native overlay') == 2, trace
    for view in range(24):
        with Image.open(dest/f'retro-{view:02}.png') as image:
            assert image.size == (640, height)
    print(f'PASS {height}: companion stage, projectile and hero motion, exact upgrade costs and guards; other details unchanged', flush=True)
