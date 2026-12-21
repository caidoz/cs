"""Drive expedition lobby touch dispatch in an isolated offline QA account."""
from pathlib import Path
import argparse, os, subprocess, time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs_expedition_review.exe');args=p.parse_args()
for height in (850,1408):
    out=ROOT/'output/entry-choice'/f'expedition-{height}'
    account=out/'output/async-siege'/f'account-{time.time_ns()}';account.mkdir(parents=True)
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
    logpath=out/'expedition.log';logpath.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_EXPEDITION_ENTRY_REVIEW='1',CS_QA_NET_POINTER_BOOT='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_SOCIAL_REVIEW_URL='')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (out/'native.log').open('w') as log:
        proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+90
            while time.monotonic()<deadline:
                text=logpath.read_text()
                assert 'FAIL' not in text,text
                if 'PASS expedition encounter review complete' in text:break
                assert proc.poll() is None,proc.returncode
                time.sleep(.2)
            else:raise TimeoutError(text)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=10)
    print(f'PASS {height}: expedition button, normal reward fallback, surprise practice and no double costs',flush=True)
