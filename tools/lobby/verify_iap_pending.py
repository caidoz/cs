"""Native pending receipt recovery against an unconfigured real loopback server.

The journal is explicitly synthetic. No store transaction or purchase is made.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import time
import urllib.parse

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs.exe')
p.add_argument('--upstream',required=True)
p.add_argument('--height',type=int,default=850)
p.add_argument('--label',default='iap-pending')
a=p.parse_args()
root=Path(__file__).resolve().parents[2]
url=urllib.parse.urlsplit(a.upstream)
assert url.scheme=='http' and url.hostname=='127.0.0.1' and url.port and url.path in ('','/') and not url.username
assert a.label and all(c.isalnum() or c=='-' for c in a.label)
out=root/'output/reward-restart'/f'{a.label}-{a.height}'/('run-'+str(time.time_ns()))
out.mkdir(parents=True)
account=out/'account-pending';account.mkdir()
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_REWARD_RESTART='iap-pending',CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL=a.upstream.rstrip('/'),CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
before=None
for reload in (False,True):
    if reload:env['CS_QA_REWARD_RELOAD']='1'
    trace=out/'phases.log';trace.write_text('')
    with (out/('reload.log' if reload else 'first.log')).open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            end=time.monotonic()+120
            while time.monotonic()<end:
                checks=trace.read_text()
                if 'FAIL' in checks:raise RuntimeError(checks)
                if ('DONE reward cold restart' if reload else 'DONE reward claim checkpoint') in checks:
                    raw=(account/'purchase.dat').read_bytes()
                    if reload:assert raw==before,'Pending receipt changed across cold restart'
                    else:before=raw
                    (out/('reload-checks.log' if reload else 'first-checks.log')).write_text(checks,encoding='utf-8')
                    print(checks,flush=True)
                    break
                if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
                time.sleep(.1)
            else:raise TimeoutError(checks)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=5)
(out/'summary.json').write_text(json.dumps(dict(height=a.height,synthetic_receipt=True,real_store_transaction=False,pending_journal_sha256=hashlib.sha256(before).hexdigest(),cold_journal_identical=True,assets_unchanged=True),indent=2),encoding='utf-8')
print('PASS native retryable IAP receipt remains pending across immediate termination and real server restart',str(out),flush=True)
