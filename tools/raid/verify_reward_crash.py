"""Actual raid victory -> immediate termination -> a new native account load.

Uses a frozen QA source and its real Core raid battle/shop callbacks. Existing
endpoint funding, if any, is inherited and must not be counted as normal pacing.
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

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs.exe')
p.add_argument('--account',type=Path,required=True)
p.add_argument('--height',type=int,default=850)
p.add_argument('--label',default='raid-reward-crash')
p.add_argument('--equipment',choices=('salvage','enhance'),help='Use a real earned equipment transaction instead of a raid victory')
a=p.parse_args()
root=Path(__file__).resolve().parents[2]
source=a.account.resolve()
assert source.is_relative_to(root/'output') and (source/'serverdb.dat').is_file()
assert a.label and all(c.isalnum() or c=='-' for c in a.label)
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
label=a.label+'-'+str(time.time_ns())
out=root/'output/reward-restart'/f'{a.label}-{a.height}'/label
out.mkdir(parents=True)
try:
    live=out/'account-live' if a.equipment else source
    if a.equipment:shutil.copytree(source,live)
    command=[sys.executable,str(root/'tools/lobby/verify_rail_story.py'),'--exe',a.exe,'--height',str(a.height),'--label',label,'--resume-account',str(live),'--timeout','1000']
    command+=['--salvage','--equipment-crash',a.equipment] if a.equipment else ['--raid-party','--raid-victory','--raid-crash-reward']
    with (out/'battle.log').open('w',encoding='utf-8') as log:
        result=subprocess.run(command,cwd=root,stdout=log,stderr=log)
    text=(out/'battle.log').read_text(encoding='utf-8')
    match=re.search(r'RAID PARTY TEST fork: (.+)',text)
    assert a.equipment or match,text[-2000:]
    account=live if a.equipment else Path(match[1].strip())
    native_out=root/'output/rail-story'/f'{label}-{a.height}'
    checks=(native_out/'phases.log').read_text()
    assert 'FAIL' not in checks,checks[-2500:]
    assert ('PASS actual Core equipment transaction before immediate termination' if a.equipment else 'PASS actual raid reward granted before immediate termination') in checks,checks[-2000:]
    expected=(native_out/('equipment-reward-account.txt' if a.equipment else 'raid-reward-account.txt')).read_text().strip()
    cold=out/'account-cold';shutil.copytree(account,cold)
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_QA_ACCOUNT_PATH=cold.as_posix()+'/',CS_QA_REWARD_RESTART='profile-roundtrip',CS_QA_REWARD_RELOAD='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (out/'cold.log').open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            end=time.monotonic()+120
            while time.monotonic()<end:
                trace=out/'phases.log';actual_checks=trace.read_text() if trace.exists() else ''
                if 'FAIL' in actual_checks:raise RuntimeError(actual_checks)
                if 'DONE reward cold restart' in actual_checks:break
                if proc.poll() is not None:raise RuntimeError(f'Cold native exit {proc.returncode}')
                time.sleep(.05)
            else:raise TimeoutError(actual_checks)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=5)
    actual=(out/'full-profile.txt').read_text().strip().split('|worn=')[0]
    if '|raidproof=' in expected:
        actual+='|raidproof='+(out/'raid-proof.txt').read_text().strip()
    if '|weapon=' in expected:
        actual+='|weapon='+(out/'worn-weapon.txt').read_text().strip()
    (out/'live-reward.txt').write_text(expected)
    summary=dict(height=a.height,actual_core_raid_victory=True,immediate_termination=True,
        source_sha256=digest,raid_account=str(account),battle_runner_exit=result.returncode,
        native_cold_assets_equal=actual==expected,endpoint_fixture=not bool(a.equipment),transaction=a.equipment or 'raid')
    (out/'summary.json').write_text(json.dumps(summary,indent=2))
    assert actual==expected,'Actual reward/progression disappeared between the live transaction and new native process'
    assert result.returncode==0,text[-2500:]
    print('PASS actual Core transaction survives immediate termination and new native process',a.equipment or 'raid',out,flush=True)
finally:
    assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Frozen source changed'
