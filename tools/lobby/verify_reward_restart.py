"""Actual Core claims, production NetSuspend cache hook, and a new native process.

Native capacity/repair modes use explicitly synthetic isolated fixtures. This is
not a power-loss test: killing without the production lifecycle hook is separate.
"""
import argparse, os, subprocess, time, shutil
from pathlib import Path

p=argparse.ArgumentParser()
p.add_argument('--exe',default='cs.qa-reward-restart.exe')
p.add_argument('--height',type=int,default=0)
p.add_argument('--source',choices=['supply','attendance','pass','pass-paid','collection-paid','boss-paid','hero-growth','chest','repair','inventory','room-job','turret-job','expansion-job','production','production-cap','expedition','expedition-cap','expedition-gold-cap','hero-seen','battle-reward','rebase-cap','income-job'])
p.add_argument('--reload-account',type=Path)
p.add_argument('--expected-account',type=Path)
p.add_argument('--label',default='verified')
p.add_argument('--crash',action='store_true',help='Force process termination without the production suspend hook')
a=p.parse_args();root=Path(__file__).resolve().parents[2]
if a.source=='battle-reward':
    assert a.reload_account and a.expected_account,'battle-reward requires an actual victory checkpoint and its expected live asset snapshot; use verify_battle_reward_crash.py'
if a.reload_account:
    assert a.source=='battle-reward' and a.expected_account and a.reload_account.resolve().is_relative_to(root/'output') and a.expected_account.resolve().is_relative_to(root/'output')
for height in ([a.height] if a.height else [850,1408]):
    for source in ([a.source] if a.source else ['supply','attendance','pass','chest']):
        out=root/f'output/reward-restart/{a.label}-{source}-{height}'
        out.mkdir(parents=True,exist_ok=True)
        account=out/('account-'+str(time.time_ns()))
        if a.reload_account:shutil.copytree(a.reload_account,account)
        else:account.mkdir()
        (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
        env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
        env['CS_SOCIAL_REVIEW_URL']='' # Isolated local fixtures never use the production URL.
        env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_REWARD_RESTART=source,
                   CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_NET_POINTER_BOOT='1')
        if a.crash:env['CS_QA_REWARD_CRASH']='1'
        if a.expected_account:env['CS_QA_EXPECT_ACCOUNT']=str(a.expected_account.resolve())
        startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
        for reload in ([True] if a.reload_account else [False,True]):
            trace=out/'phases.log';trace.write_text('')
            if reload:env['CS_QA_REWARD_RELOAD']='1'
            with (out/('reload.log' if reload else 'claim.log')).open('w') as stream:
                proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=stream,stderr=stream)
                try:
                    limit=time.monotonic()+100
                    while time.monotonic()<limit:
                        text=trace.read_text()
                        if 'FAIL' in text:raise RuntimeError(text)
                        if ('DONE reward cold restart' if reload else 'DONE reward claim checkpoint') in text:
                            print(height,source,'reload' if reload else 'claim',text,flush=True)
                            (out/('reload-checks.log' if reload else 'claim-checks.log')).write_text(text)
                            break
                        if proc.poll() is not None:raise RuntimeError(f'Native process exited {proc.returncode}')
                        time.sleep(.2)
                    else:raise TimeoutError(text)
                finally:
                    if proc.poll() is None:
                        if not a.crash:time.sleep(3)
                        proc.terminate()
                    proc.wait(timeout=10)
