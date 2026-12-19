"""Resume one explicitly named local campaign only between complete native phases.

Never terminate a game process or touch a live account. Pause the Python runner,
re-check its committed state and child list, then archive/replace that runner.
"""
from pathlib import Path
import argparse,hashlib,json,os,shutil,subprocess,time
import psutil

ROOT=Path(__file__).resolve().parents[2]


def main():
    p=argparse.ArgumentParser();p.add_argument('--pid',type=int,required=True);p.add_argument('--campaign',type=Path,required=True);p.add_argument('--evidence',type=Path,required=True);a=p.parse_args()
    campaign=a.campaign.resolve();evidence=a.evidence.resolve()
    assert campaign.is_relative_to(ROOT/'output/rail-story') and evidence.is_relative_to(ROOT/'output')
    state_path=campaign/'state.json';account=campaign/'account'
    build=json.loads((ROOT/'output/paid-survival-build-20261219/build.json').read_text())
    h=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    assert build['passed'] and build['paid_survival'] and h(ROOT/build['exe'])==build['exe_sha256']
    assert all(h(ROOT/name)==sha for name,sha in build['sources'].items())
    runner=psutil.Process(a.pid);born=runner.create_time();command=runner.cmdline()
    assert 'tools/balance/run_f2p_native_campaign.py' in ' '.join(command).replace('\\','/')
    assert str(campaign).lower() in ' '.join(command).lower() and '--resume' in command and '--paid-survival' in command
    evidence.mkdir(parents=True,exist_ok=False)
    deadline=time.monotonic()+600
    while time.monotonic()<deadline:
        try:state=json.loads(state_path.read_text())
        except (OSError,json.JSONDecodeError):time.sleep(.05);continue
        if state.get('active') is not None:time.sleep(.05);continue
        assert runner.create_time()==born
        runner.suspend()
        safe=False
        try:
            state=json.loads(state_path.read_text())
            safe=state.get('active') is None and not runner.children(recursive=True) and state['phases'] and state['phases'][-1]['status']=='complete'
            if safe:
                shutil.copytree(account,evidence/'account-before')
                shutil.copy2(state_path,evidence/'state-before.json')
                checkpoint={p.name:h(p) for p in account.iterdir() if p.is_file()}
                runner.terminate();runner.wait(timeout=10)
                break
        finally:
            if not safe and runner.is_running():runner.resume()
        time.sleep(.05)
    else:raise TimeoutError('No safe complete phase boundary; original runner kept running')
    original_phases=len(state['phases'])
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
    log=(evidence/'resumed-runner.log').open('w')
    resumed=subprocess.Popen(command,cwd=ROOT,env=env,startupinfo=startup,stdout=log,stderr=subprocess.STDOUT,creationflags=0x08000000)
    deadline=time.monotonic()+90
    while time.monotonic()<deadline:
        if resumed.poll() is not None:raise RuntimeError('Resume failed; preserved account and old state available in evidence')
        try:new=json.loads(state_path.read_text())
        except (OSError,json.JSONDecodeError):time.sleep(.1);continue
        if new.get('executable')==build['exe'] and new.get('active'):
            first=ROOT/new['active']['phase']/'before.dat'
            if first.exists():
                assert h(first)==checkpoint['serverdb.dat'],'Resume must start from the exact checkpoint'
                break
        time.sleep(.1)
    else:raise TimeoutError('Resume process remains running; no first phase observed')
    proof=dict(passed=True,old_runner_pid=a.pid,new_runner_pid=resumed.pid,phase_count_at_handoff=original_phases,
               last_complete_phase=state['phases'][-1]['path'],checkpoint_sha256=checkpoint,
               resumed_before_dat_sha256=h(first),new_executable=build['exe'],new_executable_sha256=build['exe_sha256'],
               no_native_process_terminated=True,scope='Existing isolated paid-survival account; no reset, grants, victory assumptions or clock changes.')
    (evidence/'proof.json').write_text(json.dumps(proof,indent=2))
    print('PASS safe completed-phase handoff, identical saved checkpoint, continued same account:',evidence,flush=True)


if __name__=='__main__':main()
