"""Native header back, keyboard back, list and catalog exit navigation."""
from pathlib import Path
import os
import subprocess
import time

root = Path(__file__).resolve().parents[2]
for height in (850, 1408):
    out = root / f'output/shop-back/{height}'
    out.mkdir(parents=True, exist_ok=True)
    trace = out / 'phases.log'
    trace.write_text('')
    env = dict(os.environ, CS_SHOP_BACK_REVIEW='1', CS_BATTLE_MENU_REVIEW='1',
               CS_BATTLE_MENU_HEIGHT=str(height), CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out/'run.log').open('w') as log:
        p = subprocess.Popen([str(root/'proj.win32/Debug.win32/cs.shop-back.exe')],
                             cwd=root/'Resources', env=env, startupinfo=startup, stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+90
            while time.monotonic() < deadline:
                result = trace.read_text()
                assert 'FAIL' not in result, result
                if 'DONE shop back review' in result:
                    assert result.count('PASS shop back capture') == 3, result
                    for check in ('back restores package catalog and scroll',
                                  'catalog back exits shop'):
                        assert 'PASS '+check in result, result
                    print(f'PASS {height}: header back, ESC, list preserve catalog and scroll; catalog back exits', flush=True)
                    break
                assert p.poll() is None, p.returncode
                time.sleep(.1)
            else:
                raise TimeoutError(result)
        finally:
            if p.poll() is None:
                p.terminate()
            p.wait(timeout=10)
