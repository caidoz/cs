"""Review native pass lanes, stable reward tile dimensions and scrolling."""
from pathlib import Path
import os
import subprocess
import time

root = Path(__file__).resolve().parents[2]
for height in (850, 1408):
    out = root / f'output/pass-fixed-rewards/{height}'
    out.mkdir(parents=True, exist_ok=True)
    trace = out / 'phases.log'
    trace.write_text('')
    env = dict(os.environ, CS_PROGRESSION_REVIEW='1', CS_PASS_FIXED_REVIEW='1',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(height),
               CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out/'run.log').open('w') as log:
        p = subprocess.Popen([str(root/'proj.win32/Debug.win32/cs.pass-fixed-rewards.exe')],
                             cwd=root/'Resources', env=env, startupinfo=startup, stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+90
            while time.monotonic() < deadline:
                result = trace.read_text()
                assert 'FAIL' not in result, result
                if 'DONE fixed pass reward review' in result:
                    for check in ('progression native grant and purchase guards',
                                  'free left premium right with claimable cards',
                                  'continuous pass scroll reaches tier twenty'):
                        assert 'PASS '+check in result, result
                    assert result.count('PASS progression capture') == 9, result
                    assert result.count('PASS progression button bounds') == 9, result
                    print(f'PASS {height}: fixed pass rewards, claim guards, bounds and final tier scroll', flush=True)
                    break
                assert p.poll() is None, p.returncode
                time.sleep(.1)
            else:
                raise TimeoutError(result)
        finally:
            if p.poll() is None:
                p.terminate()
            p.wait(timeout=10)
