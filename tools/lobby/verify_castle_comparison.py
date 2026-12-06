"""Capture the castle comparisons and saved construction at both supported review sizes."""
from pathlib import Path
import os
import argparse
import subprocess
import time

root=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs.castle-comparison.exe');args=parser.parse_args()
for height in (850,1408):
    out=root/f'output/castle-comparison/{height}'
    out.mkdir(parents=True,exist_ok=True)
    trace=out/'phases.log'
    trace.write_text('')
    account=out/('debug-first-construction-'+str(time.time_ns()));account.mkdir()
    env=dict(os.environ,CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_COMPARISON_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
    startup=subprocess.STARTUPINFO()
    startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow=0
    with (out/'run.log').open('w') as log:
        process=subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+120
            while time.monotonic()<deadline:
                result=trace.read_text()
                if 'FAIL' in result:raise RuntimeError(result)
                if 'DONE castle comparison review' in result:
                    assert result.count('PASS castle comparison capture') == 6, result
                    for check in ('compact castle scroll bounds', 'room row opens comparison through native touch',
                                  'popup X closes through native touch', 'unfunded room comparison is read only',
                                  'kitchen timer and exact one time material charge',
                                  'completed kitchen level applies without second charge',
                                  'expansion prerequisites block spending',
                                  'final castle has no expansion and rooms remain reachable'):
                        assert 'PASS '+check in result, result
                    print(f'PASS {height}: {out / "castle-comparison-1.png"}',flush=True)
                    break
                if process.poll() is not None:raise RuntimeError(f'Exited {process.returncode}')
                time.sleep(.1)
            else:raise RuntimeError('Capture timed out')
        finally:
            if process.poll() is None:process.terminate()
            process.wait(timeout=10)
