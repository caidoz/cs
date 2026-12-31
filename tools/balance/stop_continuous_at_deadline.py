"""Stop the named local QA campaign at its authorized wall-clock deadline.

Requests the existing saved-phase STOP mechanism; never kills a native battle,
resets an account, changes the game clock or replaces another STOP request.
"""
from pathlib import Path
import argparse, datetime as dt, json, os, time

ROOT=Path(__file__).resolve().parents[2]

def read(path):
    try:return json.loads(path.read_text(encoding='utf-8-sig'))
    except (OSError,ValueError):return {}

def write(path,data):
    temp=path.with_suffix('.tmp')
    temp.write_text(json.dumps(data,ensure_ascii=False,indent=2),encoding='utf-8')
    os.replace(temp,path)

def now():return dt.datetime.now(dt.timezone.utc).isoformat()

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--keep-awake',action='store_true',help='Keep this visible overnight native test awake until its stop is recorded')
    args=parser.parse_args();out=args.output.resolve()
    assert out.is_relative_to(ROOT/'output/rail-story') and out.name.startswith('f2p-native-reset-')
    request=out/'duration-request.json';config=read(request)
    assert config['output']==str(out) and config['duration_seconds']>0
    deadline=dt.datetime.fromisoformat(config['deadline_utc']).timestamp()
    status=out/'duration-timer.json';stop=out/'STOP'
    meta=dict(timer_pid=os.getpid(),request_id=config['request_id'],output=str(out),deadline_utc=config['deadline_utc'],started_utc=now())
    while True:
        if read(request).get('request_id')!=config['request_id']:
            return # A newer user request owns the schedule.
        if stop.exists():
            write(status,{**meta,'status':'stopped_early','updated_utc':now()});return
        remaining=deadline-time.time()
        if remaining<=0:break
        write(status,{**meta,'status':'waiting_for_deadline','remaining_seconds':round(remaining,1),'updated_utc':now()})
        time.sleep(min(15,remaining))
    try:
        with stop.open('x',encoding='utf-8') as file:
            json.dump(dict(reason='completed_authorized_timed_test',request_id=config['request_id'],requested_utc=config['requested_utc'],deadline_utc=config['deadline_utc'],stop_requested_utc=now()),file,indent=2)
    except FileExistsError:
        write(status,{**meta,'status':'existing_stop_preserved','updated_utc':now()});return
    while True:
        supervisor=read(out/'supervisor.json')
        if supervisor.get('status')=='stopped_by_user':break
        write(status,{**meta,'status':'waiting_for_native_phase_save','updated_utc':now()})
        time.sleep(5)
    from summarize_close_wins import write_report
    margins=write_report(out);state=read(out/'state.json')
    report={**meta,'status':'completed','stopped_utc':now(),'phase_count':len(state.get('phases',[])),
            'completed_phase_count':sum(p.get('status')=='complete' for p in state.get('phases',[])),
            'natural_wins':margins['wins'],'natural_losses':margins['losses'],'close_wins':margins['close_wins'],
            'account_reset':False,'stop_file':str(stop)}
    if 'baseline_phase_count' in config:
        session=state.get('phases',[])[config['baseline_phase_count']:]
        report.update(baseline_phase_count=config['baseline_phase_count'],
                      session_phase_count=len(session),
                      session_native_wins=sum(p.get('victories',0) for p in session),
                      session_native_losses=sum(p.get('defeats',0) for p in session),
                      session_failed_phases=sum(p.get('status')!='complete' for p in session))
    write(out/('three-hour-result.json' if config['duration_seconds']==10800 else 'duration-result.json'),report);write(status,report)

if __name__=='__main__':
    awake=os.name=='nt' and '--keep-awake' in __import__('sys').argv
    if awake:
        import ctypes
        ctypes.windll.kernel32.SetThreadExecutionState(0x80000003)
    try:main()
    finally:
        if awake:ctypes.windll.kernel32.SetThreadExecutionState(0x80000000)
