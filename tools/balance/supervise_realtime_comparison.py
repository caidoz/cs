"""Continue frozen comparison accounts after the diagnostic action-count guard only."""
import argparse,ctypes,json,os,subprocess,sys,time
import datetime as dt
from pathlib import Path
from native_session_report import study_report
from qa_state_io import write_json
ROOT=Path(__file__).resolve().parents[2]
def alive(pid):
 k=ctypes.windll.kernel32;k.OpenProcess.restype=ctypes.c_void_p;k.CloseHandle.argtypes=[ctypes.c_void_p]
 k.WaitForSingleObject.argtypes=[ctypes.c_void_p,ctypes.c_ulong]
 h=k.OpenProcess(0x100000,False,int(pid))
 if not h:return False
 result=k.WaitForSingleObject(h,0)==258;k.CloseHandle(h);return result
def main():
 p=argparse.ArgumentParser();p.add_argument('--study',type=Path,required=True);p.add_argument('--original-pid',type=int,required=True);a=p.parse_args()
 while alive(a.original_pid):time.sleep(2)
 study=json.loads(a.study.read_text(encoding='utf-8'));out=a.study.parent
 if not (out/'original-driver-ended.json').exists():write_json(out/'original-driver-ended.json',study)
 study['original_driver_ended_kst']=study.pop('completed_kst',study.get('original_driver_ended_kst'))
 if 'return_codes' in study:study['original_return_codes']=study.pop('return_codes')
 study['status']='running_with_diagnostic_guard_recovery';study.setdefault('recoveries',[])
 recovery=json.loads((out/'recovery.json').read_text(encoding='utf-8-sig'))
 pids={'free':recovery['free_recovery_pid'],'paid':study['process_ids']['paid']}
 for record in study['recoveries']:
  if alive(record.get('pid',0)):pids[record['lane']]=record['pid']
 deadline=study['started_unix']+study['hours']*3600;logs=[]
 env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))};env['PYTHONIOENCODING']='utf-8'
 si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
 tracked={(r['lane'],r['phase']) for r in study['recoveries']};checkpoints=[15,30,60,90,120,150,180]
 try:
  while True:
   states={lane:json.loads((ROOT/folder/'state.json').read_text(encoding='utf-8')) for lane,folder in study['lanes'].items()}
   for lane,state in states.items():
    if alive(pids[lane]):continue
    if state['status']=='comparison_session_horizon_completed':continue
    row=state['phases'][-1] if state['phases'] else {}
    guard=row.get('errors')==['FAIL normal encounter cannot make progress within 120 actual actions']
    if not guard or time.time()>=deadline:continue
    key=(lane,row['path'])
    if key in tracked:continue
    tracked.add(key)
    before=json.loads((ROOT/row['path']/'before.json').read_text(encoding='utf-8'))['run']
    after=json.loads((ROOT/row['path']/'after.json').read_text(encoding='utf-8'))['run']
    if not after or before==after:continue
    record=dict(lane=lane,phase=row['path'],at_unix=time.time(),reason='120-action diagnostic guard; preserve the saved fight and unchanged executable; no win/loss/stat/clock override')
    study['recoveries'].append(record);index=len(study['recoveries'])
    args=[sys.executable,'-u',str(ROOT/'tools/balance/run_f2p_native_campaign.py'),'--fresh','--resume','--frozen-build',
      '--output',str(ROOT/study['lanes'][lane]),'--days','1','--minutes','180','--visits','1','--session-minutes','180',
      '--wall-start-unix',str(study['started_unix']),'--epoch',str(state['base_epoch']),
      '--build-manifest',str(ROOT/f'output/balance-comparison-20261219/build-{"paid" if lane=="paid" else "f2p"}/build.json'),
      '--phase-timeout','1200','--purchase-set','starter-growth']
    if lane=='paid':args.append('--paid-survival')
    log=(out/f'{lane}-guard-recovery-{index}.log').open('w',encoding='utf-8');logs.append(log)
    child=subprocess.Popen(args,cwd=ROOT,env=env,startupinfo=si,stdout=log,stderr=subprocess.STDOUT,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
    pids[lane]=child.pid;record['pid']=child.pid
   study['supervised_process_ids']=pids
   data=study_report(study)
   elapsed=(time.time()-study['started_unix'])/60
   for target in checkpoints:
    path=out/f'checkpoint-{target:06.2f}.json'
    if elapsed>=target and not path.exists():write_json(path,dict(target_wall_minutes=target,observed_wall_minutes=elapsed,lanes=data))
   done=all(s['status']=='comparison_session_horizon_completed' for s in states.values())
   no_process=not any(alive(pid) for pid in pids.values())
   if done or (no_process and time.time()>deadline) or time.time()>deadline+1500:
    study['status']='completed_with_diagnostic_guard_recoveries' if done else 'incomplete_requires_review'
    study['completed_kst']=dt.datetime.now(dt.timezone(dt.timedelta(hours=9))).isoformat()
    study['final_account_status']={lane:state['status'] for lane,state in states.items()}
    study_report(study)
    break
   time.sleep(10)
  with (out/'comparison.md').open('a',encoding='utf-8') as f:
   f.write('\n## 자동 조작 제한과 재개\n\n120회 행동 진단 제한은 게임 패배가 아니다. 원래 실패 단계와 전후 저장을 남기고 같은 실행 파일·같은 전투 저장에서 재개했다. 실제 승패와 검사 오류는 표에서 분리되어 있다. 초기 중단·재시작 시간도 실제 관찰 시간에 포함된다. 이 비교를 오류 없는 연속 플레이 측정으로 해석하지 않는다.\n')
  write_json(out/'recovery-supervisor-result.json',dict(status=study['status'],recoveries=study['recoveries']))
 finally:
  for log in logs:log.close()
if __name__=='__main__':main()
