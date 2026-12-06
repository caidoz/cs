"""Real local server maintenance gate, Core retry, and authenticated cold recovery.

Run only against the labelled disposable QA database, while its other clients
are idle. The previous maintenance configuration is restored in finally.
"""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import time
import urllib.error
import urllib.parse
import urllib.request

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs.exe')
p.add_argument('--upstream',required=True)
p.add_argument('--container',required=True)
p.add_argument('--qa-runtime',type=Path)
p.add_argument('--account',type=Path,required=True)
p.add_argument('--expected',type=Path,required=True)
p.add_argument('--height',type=int,default=850)
p.add_argument('--label',default='maintenance-boot')
a=p.parse_args()
root=Path(__file__).resolve().parents[2]
url=urllib.parse.urlsplit(a.upstream)
assert url.scheme=='http' and url.hostname=='127.0.0.1' and url.port and url.path in ('','/') and not url.username
assert a.label and all(c.isalnum() or c=='-' for c in a.label)
source=a.account.resolve();expected=a.expected.resolve()
assert source.is_relative_to(root/'output/reward-restart') and expected.is_relative_to(root/'output/reward-restart') and expected.is_file()
info=json.loads(subprocess.check_output(['docker','inspect',a.container]))[0]
database='cs_qa'
if a.qa_runtime:
    context_path=a.qa_runtime.resolve();assert context_path==root/'output/qa-six-half-hours-20261205/db-runtime.json'
    context=json.loads(context_path.read_text(encoding='utf-8-sig'))
    assert context['container'] in (info['Id'],info['Name'].lstrip('/'))
    assert info['Name'].lstrip('/').startswith('cs-qa6h-20261205') and context['url']==a.upstream.rstrip('/')
    database=context['database'];assert database=='insam'
else:assert info['Config']['Labels'].get('com.castle-survivor.qa')=='three-hour-20261205'
assert info['NetworkSettings']['Ports']['3306/tcp'][0]['HostIp']=='127.0.0.1'

def sql(text):
    command=['docker','exec','-i',a.container]
    command+=['sh','-c','MYSQL_PWD="${MARIADB_ROOT_PASSWORD:-$MYSQL_ROOT_PASSWORD}" exec mariadb -uroot --batch --skip-column-names "$1"','qa-maintenance',database] if a.qa_runtime else ['mariadb','-uroot','--batch','--skip-column-names',database]
    return subprocess.check_output(command,input=text.encode()).decode().strip()

previous=sql("SELECT JSON_OBJECT('title',title,'message',message,'starts',starts_at,'ends',ends_at,'enabled',enabled) FROM service_maintenance WHERE singleton=1;")
old=json.loads(previous) if previous else None
assert not old or not old['enabled'],'Another QA maintenance case is active'
out=root/'output/reward-restart'/f'{a.label}-{a.height}'/('run-'+str(time.time_ns()))
out.mkdir(parents=True)
account=out/'account-maintenance';shutil.copytree(source,account)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_REWARD_RESTART='server-maintenance',CS_QA_REWARD_RELOAD='1',CS_QA_MAINTENANCE_BOOT='1',CS_QA_EXPECT_ACCOUNT=str(expected),CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL=a.upstream.rstrip('/'),CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
proc=None;released=False
try:
    sql("INSERT INTO service_maintenance(singleton,title,message,starts_at,ends_at,enabled) VALUES(1,'QA maintenance','Isolated real server maintenance test',UNIX_TIMESTAMP()-1,UNIX_TIMESTAMP()+180,1) ON DUPLICATE KEY UPDATE title=VALUES(title),message=VALUES(message),starts_at=VALUES(starts_at),ends_at=VALUES(ends_at),enabled=1;")
    # The real gate runs before auth and must reject even a read of player data.
    for path in ('/v1/save','/v1/mail'):
        try:urllib.request.urlopen(a.upstream.rstrip('/')+path,timeout=10)
        except urllib.error.HTTPError as error:
            assert error.code==503 and json.loads(error.read())['maintenance']['enabled']
        else:raise AssertionError('Maintenance did not gate '+path)
    with (out/'native.log').open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        end=time.monotonic()+180
        while time.monotonic()<end:
            trace=out/'phases.log';checks=trace.read_text() if trace.exists() else ''
            if 'FAIL' in checks:raise RuntimeError(checks)
            marker=out/'maintenance-observed.txt'
            if marker.exists() and not released:
                assert marker.read_text()=='1'
                sql('UPDATE service_maintenance SET enabled=0 WHERE singleton=1;')
                released=True
                (out/'maintenance-disabled.txt').write_text('1')
            if 'DONE reward cold restart' in checks and 'PASS maintenance recovery capture' in checks:
                assert released and 'PASS maintenance bootstrap capture' in checks
                print(checks,flush=True)
                break
            if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
            time.sleep(.1)
        else:raise TimeoutError(checks)
    (out/'summary.json').write_text(json.dumps(dict(height=a.height,real_server=True,maintenance_http503=True,core_retry=True,authenticated_boot_restored=True,account_unchanged=True),indent=2))
    print('PASS real maintenance bootstrap and Core recovery',out,flush=True)
finally:
    if proc and proc.poll() is None:proc.terminate();proc.wait(timeout=5)
    if old:
        title="CONVERT(0x"+old['title'].encode().hex()+" USING utf8mb4)" if old['title'] else "''"
        message="CONVERT(0x"+old['message'].encode().hex()+" USING utf8mb4)" if old['message'] else "''"
        sql(f"UPDATE service_maintenance SET title={title},message={message},starts_at={int(old['starts'])},ends_at={int(old['ends'])},enabled={int(old['enabled'])} WHERE singleton=1;")
    else:sql('DELETE FROM service_maintenance WHERE singleton=1;')
