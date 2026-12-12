"""Isolated native mailbox checks using actual Core pointer callbacks."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import time
import re
from PIL import Image

p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs.mailbox-review.exe')
p.add_argument('--height', type=int, default=0)
p.add_argument('--label',default='')
p.add_argument('--energy-reload',action='store_true')
args = p.parse_args()
root = Path(__file__).resolve().parents[2]
for height in ([args.height] if args.height else [850, 1408]):
    out = root / 'output/mailbox' / ((args.label+'-' if args.label else '')+str(height))
    out.mkdir(parents=True, exist_ok=True)
    account = out / ('account-' + str(time.time_ns()))
    account.mkdir()
    # Explicit local consent fixture; this review does not exercise consent UI.
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n')
    fixture = out / 'fixture.json'
    now = int(time.time())
    mail = [dict(key='maintenance-test', title='정기 점검 보상',
                 body='점검을 기다려 주셔서 감사합니다.\n안정적인 서비스로 보답하겠습니다.\n아래 보상을 기한 안에 수령해 주세요.',
                 sender='캐슬서바이버 운영팀', issued_at=now-3600,
                 expires_at=now+7*86400, read_at=0, claimed_at=0,
                 rewards=[dict(kind='gold', amount=1200), dict(kind='coin', amount=30)]),
            dict(key='event-test', title='이벤트 참여 보상', body='이벤트에 참여해 주셔서 감사합니다.',
                 sender='캐슬서바이버 운영팀', issued_at=now-7200,
                 expires_at=now+3*86400, read_at=0, claimed_at=0,
                 rewards=[dict(kind='gold', amount=1000)]),
            dict(key='energy-test', title='모험 응원 보급', body='새로운 모험을 응원합니다.',
                 sender='캐슬서바이버 운영팀', issued_at=now-10800,
                 expires_at=now+86400, read_at=0, claimed_at=0,
                 rewards=[dict(kind='heart', amount=100 if args.energy_reload else 10)])]
    # Exact expiry is exclusive. These unclaimed letters must never enter the inbox.
    for key, expiry in [('expired-test',now-60),('expiry-equality-test',now)]:
        mail.append(dict(key=key,title='Expired QA fixture',body='Not claimable',sender='QA',
                         issued_at=now-3600,expires_at=expiry,read_at=0,claimed_at=0,
                         rewards=[dict(kind='gold',amount=999)]))
    fixture.write_text(json.dumps(dict(mail=mail), ensure_ascii=False), encoding='utf-8')
    trace = out / 'phases.log'
    trace.write_text('')
    env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MAILBOX_REVIEW='1', CS_MAILBOX_DEV_PATH=str(fixture),
               CS_SOCIAL_REVIEW_URL='',
               CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
               CS_MAILBOX_ACCOUNT_PATH=account.as_posix()+'/',
               CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(height))
    if args.energy_reload:env['CS_MAILBOX_ENERGY_BOUNDARY']='1'
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out / 'run.log').open('w') as log:
        proc = subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],
                                cwd=root/'Resources', env=env, startupinfo=startup,
                                stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+90
            while time.monotonic()<deadline:
                checks = trace.read_text()
                if 'FAIL' in checks:
                    raise RuntimeError(checks)
                if 'DONE mailbox review' in checks:
                    assert checks.count('PASS capture') == (7 if args.energy_reload else 6), checks
                    for name in ['mailbox-lobby', 'mailbox-list', 'mailbox-detail',
                                 'mailbox-reward', 'mailbox-received', 'maintenance']:
                        with Image.open(out/(name+'.png')) as image:
                            assert image.size == (640, height), (name, image.size)
                    print(height, checks, flush=True)
                    break
                if proc.poll() is not None:
                    raise RuntimeError(f'Game exited: {proc.returncode}')
                time.sleep(.2)
            else:
                raise TimeoutError(checks)
        finally:
            if proc.poll() is None:
                time.sleep(3)
                proc.terminate()
            proc.wait(timeout=5)
    if args.energy_reload:
        expected=re.search(r'OBS mailbox energy_expected=(\d+)',trace.read_text()).group(1)
        reload=out/'reload';reload.mkdir(exist_ok=True);restart_trace=reload/'phases.log';restart_trace.write_text('')
        second=dict(env,CS_MAILBOX_RELOAD_REVIEW='1',CS_MAILBOX_EXPECT_ENERGY=expected,CS_CASTLE_REVIEW_PATH=reload.as_posix()+'/')
        with (reload/'run.log').open('w') as log:
            proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],cwd=root/'Resources',env=second,startupinfo=startup,stdout=log,stderr=log)
            try:
                deadline=time.monotonic()+90
                while time.monotonic()<deadline:
                    checks=restart_trace.read_text()
                    if 'FAIL' in checks:raise RuntimeError(checks)
                    if 'DONE mailbox energy reload' in checks:
                        print(height,checks,flush=True);break
                    if proc.poll() is not None:raise RuntimeError('Cold mailbox process exited '+str(proc.returncode))
                    time.sleep(.2)
                else:raise TimeoutError(checks)
            finally:
                if proc.poll() is None:time.sleep(3);proc.terminate()
                proc.wait(timeout=5)
