"""Isolated funded grid purchase guards; read-only Core navigation is tested separately."""
from pathlib import Path
import argparse
import os
import subprocess
import time

root = Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs.formation-ribbon.exe');args=parser.parse_args()
for height in (850, 1408):
    out = root / f'output/formation-shop/{height}'
    out.mkdir(parents=True, exist_ok=True)
    trace = out / 'phases.log'
    trace.write_text('')
    account=out/('synthetic-account-'+str(time.time_ns()));account.mkdir()
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8')
    env = {k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_GRID_OFFER_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),
               CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
    print('SYNTHETIC: 3000-gem purchase fixture; not natural acquisition or Core navigation evidence: '+str(account),flush=True)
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
                if 'DONE grid offer review' in result:
                    assert result.count('PASS grid offer capture') == 5, result
                    for check in ('grid preview never spends currency',
                                  'exact 3000 gems unlock four cells once',
                                  'cash-only final tier requires actual entitlement'):
                        assert 'PASS '+check in result, result
                    print(f'PASS {height}: shop offers, preview, exact purchase and cash guards', flush=True)
                    break
                assert p.poll() is None, p.returncode
                time.sleep(.1)
            else:
                raise TimeoutError(result)
        finally:
            if p.poll() is None:
                p.terminate()
            p.wait(timeout=10)
