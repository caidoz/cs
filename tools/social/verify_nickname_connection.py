"""Real offline/Core retry plus explicit status callback fixtures for UI recovery.

The two injected success callbacks test UI state only; no online grant is claimed.
"""
from pathlib import Path
import argparse
import os
import subprocess
import time

p=argparse.ArgumentParser()
p.add_argument('--exe',default='cs_nickname_network.exe')
a=p.parse_args()
root=Path(__file__).resolve().parents[2]
for height in (850,1408):
    out=root/'output/nickname'/('connection-'+str(height)+'-'+str(time.time_ns()))
    account=out/'account';account.mkdir(parents=True)
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_NICKNAME_REVIEW='offline',CS_SOCIAL_REVIEW_URL='',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
    si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
    with (out/'native.log').open('w') as log:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
        try:
            end=time.monotonic()+60
            while time.monotonic()<end:
                trace=out/'connection.log'
                text=trace.read_text() if trace.exists() else ''
                assert 'FAIL' not in text,text
                if 'PASS nickname connection review complete' in text:
                    assert (out/'nickname-initial.png').exists()
                    assert (out/'nickname-request-failed.png').exists()
                    print(str(out)+'\n'+text,flush=True)
                    break
                assert proc.poll() is None,proc.returncode
                time.sleep(.2)
            else:
                raise TimeoutError(text)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=10)
