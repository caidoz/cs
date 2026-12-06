"""Terminate native receipt recovery at the journal replacement boundary.

Two synthetic receipts are seeded. The disposable real server has a previous
rejection for the first; the second remains retryable and must never disappear.
No real purchase, paid entitlement, or physical power-cut test is involved.
"""
import argparse
import json
import os
from pathlib import Path
import subprocess
import time
import urllib.parse

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs.exe')
p.add_argument('--upstream',required=True)
p.add_argument('--container',required=True)
p.add_argument('--height',type=int,default=850)
p.add_argument('--label',default='iap-publish')
a=p.parse_args()
root=Path(__file__).resolve().parents[2]
url=urllib.parse.urlsplit(a.upstream)
assert url.scheme=='http' and url.hostname=='127.0.0.1' and url.port and url.path in ('','/') and not url.username
assert a.label and all(c.isalnum() or c=='-' for c in a.label)
info=json.loads(subprocess.check_output(['docker','inspect',a.container]))[0]
assert info['Config']['Labels'].get('com.castle-survivor.qa')=='three-hour-20261205'
assert info['NetworkSettings']['Ports']['3306/tcp'][0]['HostIp']=='127.0.0.1'
out=root/'output/reward-restart'/f'{a.label}-{a.height}'/('run-'+str(time.time_ns()))
out.mkdir(parents=True)
account=out/'account-journal';account.mkdir()
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_REWARD_RESTART='iap-rewrite',CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL=a.upstream.rstrip('/'),CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_IAP_PUBLISH_BOUNDARY='1')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
for reload in (False,True):
    if reload:
        env['CS_QA_REWARD_RELOAD']='1'
        del env['CS_QA_IAP_PUBLISH_BOUNDARY']
    trace=out/'phases.log';trace.write_text('')
    with (out/('reload.log' if reload else 'first.log')).open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            end=time.monotonic()+150
            while time.monotonic()<end:
                marker=out/'iap-owner.txt'
                if not reload and marker.exists() and not (out/'iap-ready.txt').exists():
                    lines=marker.read_text().splitlines()
                    if len(lines)==2 and lines[0].isdecimal():
                        owner=int(lines[0]);platform=lines[1]
                        assert owner>0 and platform in ('test','android','ios')
                        sql=f"INSERT INTO purchase(user_id,platform,product_id,order_id,state,reason,receipt) VALUES({owner},'{platform}','grid_32','qa-rejected-{owner}','rejected','qa_terminal_fixture','not-a-store-receipt');"
                        subprocess.run(['docker','exec','-i',a.container,'mariadb','-uroot','cs_qa'],input=sql,text=True,capture_output=True,check=True)
                        (out/'iap-ready.txt').write_text('1')
                checks=trace.read_text()
                if 'FAIL' in checks:raise RuntimeError(checks)
                if not reload and (account/'iap-publish-boundary.txt').exists():
                    proc.terminate();proc.wait(timeout=5)
                    exists=(account/'purchase.dat').is_file()
                    (out/'boundary.json').write_text(json.dumps(dict(live_journal_exists=exists,staged_journal_exists=(account/'purchase.dat.new').is_file()),indent=2))
                    assert exists,'Live receipt journal disappeared before replacement; unrelated pending receipt is lost on cold boot'
                    raw=(account/'purchase.dat').read_text()
                    assert f'qa-unconfigured-{owner}' in raw and f'qa-rejected-{owner}' in raw
                    print('PASS original live receipt journal survives forced termination before atomic replacement',flush=True)
                    break
                if reload and 'DONE reward cold restart' in checks:
                    raw=(account/'purchase.dat').read_text()
                    assert f'qa-unconfigured-{owner}' in raw and f'qa-rejected-{owner}' not in raw
                    (out/'reload-checks.log').write_text(checks,encoding='utf-8')
                    print(checks,flush=True)
                    break
                if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
                time.sleep(.05)
            else:raise TimeoutError(checks)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=5)
(out/'summary.json').write_text(json.dumps(dict(height=a.height,real_server=True,synthetic_receipts=True,unrelated_receipt_preserved=True,atomic_rewrite=True,power_cut_test=False),indent=2),encoding='utf-8')
print('PASS real native IAP journal publication and cold recovery',out,flush=True)
