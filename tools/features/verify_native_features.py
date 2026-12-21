"""Native off/on/off entry and product checks; one isolated account, no purchases."""
from pathlib import Path
import json
import os
import subprocess
import time

ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'output/feature-release-20261221'/('native-'+str(time.time_ns()))
account=out/'account';account.mkdir(parents=True)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
env.update(CS_FEATURE_RELEASE_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850',ALSOFT_DRIVERS='null')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'stdout.log').open('w',encoding='utf-8') as log:
    proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs.exe')],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
    try:
        deadline=time.monotonic()+90
        while time.monotonic()<deadline:
            f=out/'phases.log';text=f.read_text(encoding='utf-8') if f.exists() else ''
            if 'FAIL ' in text:raise RuntimeError(text)
            if 'DONE release feature native review' in text:
                time.sleep(.5);assert len(list(out.glob('*.png')))==3
                (out/'summary.json').write_text(json.dumps(dict(passed=True,captures=3,scope='Native closed/reopened/closed entries and merchandise; isolated unchanged account'),indent=2))
                print('PASS native remote release gates',flush=True);break
            if proc.poll() is not None:raise RuntimeError('Native exited '+str(proc.returncode))
            time.sleep(.15)
        else:raise TimeoutError(text)
    finally:
        if proc.poll() is None:proc.terminate()
        proc.wait(timeout=15)
