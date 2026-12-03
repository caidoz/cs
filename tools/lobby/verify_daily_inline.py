"""Native inline daily supply exact grant and duplicate claim guard."""
from pathlib import Path
import argparse
import os
import subprocess
import time

root = Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs.daily-supply.exe');args=parser.parse_args()
for height in (850, 1408):
    out = root / f'output/daily-inline/{height}'
    out.mkdir(parents=True, exist_ok=True)
    trace = out / 'phases.log'
    trace.write_text('')
    env = dict(os.environ, CS_DAILY_INLINE_REVIEW='1', CS_BATTLE_MENU_REVIEW='1',
               CS_BATTLE_MENU_HEIGHT=str(height), CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out/'run.log').open('w') as log:
        p = subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],
                             cwd=root/'Resources', env=env, startupinfo=startup, stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+90
            while time.monotonic() < deadline:
                result = trace.read_text()
                assert 'FAIL' not in result, result
                if 'DONE inline supply review' in result:
                    assert result.count('PASS inline supply capture') == 2, result
                    for check in ('inline supply grants exact rewards without navigation',
                                  'inline supply cannot double claim'):
                        assert 'PASS '+check in result, result
                    print(f'PASS {height}: inline supply awards 300 gold and 5 energy once, without navigation', flush=True)
                    break
                assert p.poll() is None, p.returncode
                time.sleep(.1)
            else:
                raise TimeoutError(result)
        finally:
            if p.poll() is None:
                p.terminate()
            p.wait(timeout=10)
