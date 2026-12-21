"""Verify direct attendance opening and automatic claims in an isolated account."""
from pathlib import Path
import os
import subprocess
import time

ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'output/startup-events'
out.mkdir(parents=True,exist_ok=True)
account=out/('account-'+str(time.time_ns()))
account.mkdir()
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n')
trace=out/'phases.log'
trace.write_text('')
env=dict(os.environ,CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',
         CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',
         CS_BATTLE_MENU_HEIGHT='850',CS_STARTUP_EVENTS_REVIEW='1')
startup=subprocess.STARTUPINFO()
startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow=0
with (out/'native.log').open('w') as log:
    process=subprocess.Popen([os.environ.get('CS_STARTUP_REVIEW_EXE', str(ROOT/'proj.win32/Debug.win32/cs.exe'))],cwd=ROOT/'Resources',
                             env=env,startupinfo=startup,stdout=log,stderr=log)
    try:
        deadline=time.monotonic()+90
        while time.monotonic()<deadline:
            text=trace.read_text()
            assert 'FAIL' not in text,text
            if 'PASS startup events complete' in text:
                print(text)
                break
            if process.poll() is not None:
                raise RuntimeError(f'Native exited {process.returncode}: {text}')
            time.sleep(.25)
        else:
            raise TimeoutError(trace.read_text())
    finally:
        if process.poll() is None:
            process.terminate()
        process.wait(timeout=10)
