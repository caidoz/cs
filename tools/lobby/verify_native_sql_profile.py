"""Roundtrip a frozen QA account through real Go/MariaDB and a new native boot.

Migration of this deliberately isolated fixture rebinds only its cloud test owner.
It does not implement or claim a product account-migration feature.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time
import urllib.parse
import urllib.request
import uuid
import zlib
import struct

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs.exe')
p.add_argument('--account',type=Path,required=True)
p.add_argument('--upstream',required=True)
p.add_argument('--height',type=int,default=850)
p.add_argument('--label',default='native-sql-profile')
p.add_argument('--early-clock',action='store_true',help='Require exact preservation of the newly persisted kind-20 clock through SQL and cold native load')
p.add_argument('--journey',action='store_true',help='Require exact kind-21 milestone/receipt and kind-22 challenge journal bytes through SQL and native cold load')
a=p.parse_args()
root=Path(__file__).resolve().parents[2]
url=urllib.parse.urlsplit(a.upstream)
assert url.scheme=='http' and url.hostname=='127.0.0.1' and url.port and url.path in ('','/') and not url.username
source=a.account.resolve()
assert source.is_relative_to(root/'output') and (source/'serverdb.dat').is_file()
assert a.label and all(c.isalnum() or c=='-' for c in a.label)
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
out=root/'output/reward-restart'/f'{a.label}-{a.height}'/('run-'+str(time.time_ns()))
out.mkdir(parents=True)
local=out/'account-local';shutil.copytree(source,local)
# Transport fixtures use explicit test consent metadata. Naturally earned source
# accounts may predate the device-only file; do not mistake its dialog for SQL loss.
if not (local/'terms.txt').exists():
    (local/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
cloud=out/'account-cloud';cloud.mkdir()
sys.path.insert(0,str(root/'server/tools'))
from split_dump import parse

def clock_flags(path):
    _,loaded=parse(path)
    for name,cols,rows in loaded:
        if name!='player_flag':continue
        flags=[dict(zip(cols,row.split('\t'))) for row in rows]
        return sorted((int(f['flag_idx']),int(f['value'])) for f in flags if f['flag_kind']=='20')
    return []

def journey_flags(path):
    _,loaded=parse(path)
    for name,cols,rows in loaded:
        if name!='player_flag':continue
        flags=[dict(zip(cols,row.split('\t'))) for row in rows]
        return sorted((int(f['flag_kind']),int(f['flag_idx']),int(f['value'])) for f in flags if f['flag_kind'] in ('21','22'))
    return []


def native(name,account,expected=None,online=False):
    target=out/name;target.mkdir()
    trace=target/'phases.log';trace.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env['CS_SOCIAL_REVIEW_URL']=''
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_REWARD_RESTART='profile-roundtrip',CS_QA_REWARD_RELOAD='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=target.as_posix()+'/')
    if expected:env['CS_QA_EXPECT_ACCOUNT']=str(expected)
    if online:env.update(CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL=a.upstream.rstrip('/'))
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (target/'native.log').open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            end=time.monotonic()+120
            while time.monotonic()<end:
                checks=trace.read_text()
                if 'FAIL' in checks:raise RuntimeError(checks)
                if 'DONE reward cold restart' in checks:
                    print(name,checks,flush=True)
                    return target/'full-profile.txt'
                if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
                time.sleep(.1)
            raise TimeoutError(checks)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=5)


def post(path,body,token=None):
    headers={'Authorization':'Bearer '+token} if token else {}
    req=urllib.request.Request(a.upstream.rstrip('/')+path,data=body.encode(),headers=headers)
    with urllib.request.urlopen(req,timeout=20) as reply:return reply.read().decode()


try:
    expected=native('local',local)
    key=str(uuid.uuid4())
    login=post('/v1/login',key)
    owner=int(re.search(r'^#user\t(\d+)',login,re.M)[1]);token=re.search(r'^#token\t(.+)',login,re.M)[1]
    header,tables=parse(local/'serverdb.dat')
    body=f'#insamdb\t1\n#schema\t11\n#user\t{owner}\n#revision\t0\n#written\t{header["written"]}\n'
    skipped=[]
    for name,cols,rows in tables:
        if name=='local_mail':skipped.append(name);continue
        converted=[]
        for row in rows:
            values=row.split('\t')
            if 'user_id' in cols:values[cols.index('user_id')]=str(owner)
            if name=='player':values[cols.index('revision')]='0'
            converted.append('\t'.join(values))
        body+='\n#table\t'+name+'\n#cols\t'+'\t'.join(cols)+'\n#rows\t'+str(len(converted))+'\n'
        body+=''.join(row+'\n' for row in converted)
    dump=body+'#end\t%08x\n'%(zlib.crc32(body.encode())&0xffffffff)
    (out/'submitted.dat').write_text(dump,encoding='utf-8',newline='\n')
    answer=post('/v1/save',dump,token)
    assert '#revision\t1\n' in answer,answer
    if a.early_clock or a.journey:
        request=urllib.request.Request(a.upstream.rstrip('/')+'/v1/save',headers={'Authorization':'Bearer '+token})
        with urllib.request.urlopen(request,timeout=20) as reply:server_dump=reply.read()
        server_path=out/'server-before-cold.dat';server_path.write_bytes(server_dump)
        if a.early_clock:
            assert len(clock_flags(local/'serverdb.dat'))==20
            assert clock_flags(local/'serverdb.dat')==clock_flags(server_path),'SQL transport changed clock bytes before native foreground resumed'
        if a.journey:
            assert sum(k==21 for k,i,v in journey_flags(local/'serverdb.dat'))==48
            assert journey_flags(local/'serverdb.dat')==journey_flags(server_path),'SQL transport changed journey bytes'
    (cloud/'guestkey.txt').write_text(key,encoding='utf-8')
    (cloud/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
    actual=native('cloud',cloud,expected,True)
    assert expected.read_bytes()==actual.read_bytes()
    if a.journey:
        assert journey_flags(local/'serverdb.dat')==journey_flags(cloud/'serverdb.dat'),'Native cold load changes journey receipts or its pending journal'
        (out/'journey.json').write_text(json.dumps(dict(passed=True,sql_bytes_exact=True,native_cold_exact=True,flags=len(journey_flags(local/'serverdb.dat'))),indent=2))
    if a.early_clock:
        before=clock_flags(local/'serverdb.dat');after=clock_flags(cloud/'serverdb.dat')
        assert len(after)==20
        first=struct.unpack('<5i',bytes(v for _,v in before));last=struct.unpack('<5i',bytes(v for _,v in after))
        assert first[0]==last[0] and first[2:]==last[2:] and first[1]<=last[1]<=first[1]+3,(first,last)
        (out/'early-clock.json').write_text(json.dumps(dict(passed=True,sql_bytes_exact=True,saved=first,after_native_foreground=last),indent=2))
    def saved_run_flags(account):
        _,loaded=parse(account/'serverdb.dat')
        for name,cols,rows in loaded:
            if name!='player_flag':continue
            flags=[dict(zip(cols,row.split('\t'))) for row in rows]
            return sorted((int(f['flag_idx']),int(f['value'])) for f in flags if f['flag_kind']=='9')
        return []
    assert saved_run_flags(local)==saved_run_flags(cloud),'Cloud roundtrip changes saved battle/contact bytes'
    (out/'summary.json').write_text(json.dumps(dict(source=str(source),source_sha256=digest,cloud_test_user=owner,offline_only_tables_skipped=skipped,height=a.height,full_native_profile_matches=True,product_migration_implemented=False),indent=2),encoding='utf-8')
    print('PASS complete frozen QA profile survives real Go/MariaDB and native cold load',str(out),flush=True)
finally:
    assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Frozen source changed'
