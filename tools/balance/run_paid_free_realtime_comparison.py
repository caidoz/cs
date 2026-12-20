"""Run isolated fresh free/paid native accounts for the same real-time window."""
import argparse
import datetime as dt
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import time
from native_session_report import study_report
from qa_state_io import write_json

ROOT=Path(__file__).resolve().parents[2]

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--hours',type=float,default=3)
    p.add_argument('--output',type=Path)
    p.add_argument('--tag')
    a=p.parse_args();assert 0<a.hours<=12
    tag=a.tag or dt.datetime.now(dt.timezone(dt.timedelta(hours=9))).strftime('%Y%m%d-%H%M%S')
    assert all(c.isalnum() or c=='-' for c in tag)
    out=(a.output or ROOT/'output/balance-comparison-20261219'/tag).resolve()
    assert out.is_relative_to(ROOT/'output')
    out.mkdir(parents=True,exist_ok=False)
    manifests={lane:ROOT/f'output/balance-comparison-20261219/build-{lane}/build.json' for lane in ('f2p','paid')}
    for lane,path in manifests.items():
        b=json.loads(path.read_text(encoding='utf-8'))
        assert b['passed'] and bool(b['paid_survival'])==(lane=='paid')
        assert hashlib.sha256((ROOT/b['exe']).read_bytes()).hexdigest()==b['exe_sha256']
        for kind in ('sources','qa_sources'):
            assert all(hashlib.sha256((ROOT/name).read_bytes()).hexdigest()==digest for name,digest in b[kind].items()),kind
    started=time.time();kst=dt.timezone(dt.timedelta(hours=9))
    epoch=int((dt.datetime.now(kst).replace(tzinfo=None)-dt.datetime(2000,1,1)).total_seconds())
    lanes={'free':f'output/rail-story/f2p-native-comparison-{tag}-free',
           'paid':f'output/rail-story/f2p-native-paid-comparison-{tag}'}
    study=dict(status='running',output=str(out),hours=a.hours,started_unix=started,
        started_kst=dt.datetime.fromtimestamp(started,kst).isoformat(),
        target_end_kst=dt.datetime.fromtimestamp(started+a.hours*3600,kst).isoformat(),
        lanes=lanes,purchases=['starter','captain growth'],passes=False,max_grid=False,
        actual_payment=False,clock='shared real-time calendar; 30fps native render; no calendar skips',
        process_ids={},return_codes={},checkpoints=[])
    write_json(out/'study.json',study)
    processes={};logs={}
    env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
    env['PYTHONIOENCODING']='utf-8'
    si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
    try:
        for lane,folder in lanes.items():
            args=[sys.executable,str(ROOT/'tools/balance/run_f2p_native_campaign.py'),
                '--fresh','--output',str(ROOT/folder),'--days','1','--minutes',str(round(a.hours*60)),
                '--visits','1','--session-minutes',str(a.hours*60),'--wall-start-unix',str(started),
                '--epoch',str(epoch),'--build-manifest',str(manifests['paid' if lane=='paid' else 'f2p']),
                '--phase-timeout','1200','--purchase-set','starter-growth']
            if lane=='paid':args.append('--paid-survival')
            logs[lane]=(out/f'{lane}-runner.log').open('w',encoding='utf-8')
            processes[lane]=subprocess.Popen(args,cwd=ROOT,env=env,startupinfo=si,
                stdout=logs[lane],stderr=subprocess.STDOUT,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
            study['process_ids'][lane]=processes[lane].pid
        checkpoints=[15,30,60,90,120,150,a.hours*60]
        checkpoints=sorted(set(x for x in checkpoints if x<=a.hours*60))
        next_checkpoint=0
        while any(child.poll() is None for child in processes.values()):
            data=study_report(study)
            elapsed=(time.time()-started)/60
            if next_checkpoint<len(checkpoints) and elapsed>=checkpoints[next_checkpoint]:
                checkpoint=dict(target_wall_minutes=checkpoints[next_checkpoint],observed_wall_minutes=elapsed,lanes=data)
                study['checkpoints'].append(checkpoint)
                write_json(out/f'checkpoint-{checkpoints[next_checkpoint]:06.2f}.json',checkpoint)
                next_checkpoint+=1
            for lane,child in processes.items():
                if child.poll() is not None:study['return_codes'][lane]=child.returncode
            # Native phase timeout and finally blocks preserve the last account checkpoint.
            # A parent overrun is classified explicitly instead of inventing completed play.
            if time.time()>started+a.hours*3600+1500:
                study['status']='runner_overrun_requires_review'
                break
            time.sleep(10)
        for lane,child in processes.items():
            if child.poll() is None:
                child.terminate();child.wait(timeout=20)
            study['return_codes'][lane]=child.returncode
        data=study_report(study)
        complete=all(study['return_codes'].get(lane)==0 and data.get(lane,{}).get('status')=='comparison_session_horizon_completed' for lane in lanes)
        study['status']='completed' if complete else 'incomplete_requires_review'
        study['completed_kst']=dt.datetime.now(kst).isoformat()
        study['checkpoints'].append(dict(target_wall_minutes=a.hours*60,observed_wall_minutes=(time.time()-started)/60,lanes=data,final=True))
        study_report(study)
        print(json.dumps(dict(status=study['status'],report=str(out/'comparison.md')),ensure_ascii=True),flush=True)
        return 0 if complete else 1
    finally:
        for log in logs.values():log.close()

if __name__=='__main__':raise SystemExit(main())
