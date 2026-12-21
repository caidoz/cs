"""Isolated native menu navigation with captures, geometry and process samples."""
from pathlib import Path
import argparse, ctypes, hashlib, json, os, subprocess, time
from datetime import datetime, timezone

ROOT = Path(__file__).resolve().parents[2]
p = argparse.ArgumentParser()
p.add_argument('--seconds', type=int, default=180)
p.add_argument('--until-utc')
p.add_argument('--once', action='store_true')
p.add_argument('--adaptive', action='store_true', help='Explicit tablet/foldable simulation; default is phone preview')
p.add_argument('--width', type=int, default=640)
p.add_argument('--height', type=int, default=850)
p.add_argument('--exe', default='cs.menu-qa.exe')
p.add_argument('--max-castle', action='store_true')
p.add_argument('--popup-motion', action='store_true')
p.add_argument('--group', choices=('title','events','castle','settings'))
a = p.parse_args()
if a.until_utc: a.seconds=max(1,int((datetime.fromisoformat(a.until_utc)-datetime.now(timezone.utc)).total_seconds()))
out = ROOT / 'output' / ('menu-qa-20261214-' + str(time.time_ns()))
out.mkdir(); (out/'account').mkdir()
exe = ROOT / 'proj.win32/Debug.win32' / a.exe
env = {k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1', CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',
           CS_CASTLE_REVIEW_PATH=out.as_posix()+'/', CS_MERGE_REVIEW='1',
           CS_CASTLE_INTERIOR_PARTS_REVIEW='1', CS_ALL_MENU_REVIEW='1',
           CS_ADAPTIVE_WIDTH=str(a.width), CS_ADAPTIVE_HEIGHT=str(a.height),
           CS_MERGE_REVIEW_HEIGHT=str(a.height), CS_HIDE_DEBUG='1', CS_SOCIAL_REVIEW_URL='')
if a.adaptive: env['CS_PREVIEW_ADAPTIVE']='1'
if a.once: env['CS_ALL_MENU_ONCE']='1'
if a.group: env['CS_ALL_MENU_ONLY_'+a.group.upper()]='1'
if a.max_castle: env['CS_ALL_MENU_MAX_CASTLE']='1'
if a.popup_motion: env['CS_POPUP_MOTION_REVIEW']='1'

class Counters(ctypes.Structure):
    _fields_ = [('cb',ctypes.c_ulong),('faults',ctypes.c_ulong)] + [
        (name,ctypes.c_size_t) for name in ('peakWorking','working','peakPaged','paged',
        'peakNonPaged','nonPaged','pageFile','peakPageFile','private')]

samples=[]; started=time.monotonic(); failures=[]; completed=False
startup=subprocess.STARTUPINFO(); startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow=0
print(out,flush=True)
with (out/'native.log').open('w',encoding='utf-8') as log:
    proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,
                          stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
    try:
        next_sample=0
        while time.monotonic()-started<a.seconds:
            elapsed=time.monotonic()-started
            trace=(out/'phases.log').read_text(encoding='utf-8') if (out/'phases.log').exists() else ''
            failures=[line for line in trace.splitlines() if line.startswith('FAIL')]
            if failures: break
            if proc.poll() is not None:
                failures.append('Unexpected native exit '+str(proc.returncode));break
            if elapsed>=next_sample:
                c=Counters(); c.cb=ctypes.sizeof(c)
                ok=ctypes.windll.psapi.GetProcessMemoryInfo(ctypes.c_void_p(proc._handle),ctypes.byref(c),c.cb)
                samples.append(dict(seconds=round(elapsed,1),workingBytes=c.working if ok else None,
                                    privateBytes=c.private if ok else None,
                                    cases=trace.count('native case sampled'),cycles=trace.count('CYCLE menu-qa')))
                status=dict(seconds=round(elapsed,1),processId=proc.pid,samples=samples,failures=failures,
                            findings=[line for line in trace.splitlines() if line.startswith('FINDING')],
                            output=str(out.relative_to(ROOT)))
                (out/'status.json').write_text(json.dumps(status,indent=2),encoding='utf-8')
                print(json.dumps(samples[-1]),flush=True);next_sample=elapsed+20
            if a.once and 'DONE all-menu native review' in trace:
                completed=True;break
            time.sleep(.25)
        else: completed=not a.once
    finally:
        if proc.poll() is None: proc.terminate()
        proc.wait(timeout=15)
elapsed=time.monotonic()-started
trace=(out/'phases.log').read_text(encoding='utf-8') if (out/'phases.log').exists() else ''
result=dict(scope='Actual Windows native Core input, prepared isolated inventory, no production requests. Not physical mobile certification or economic/balance validation.',
            output=str(out.relative_to(ROOT)),exeSha256=hashlib.sha256(exe.read_bytes()).hexdigest(),
            seconds=round(elapsed,1),completed=completed,failures=failures,
            findings=[line for line in trace.splitlines() if line.startswith('FINDING')],
            cases=trace.count('native case sampled'),cycles=trace.count('CYCLE menu-qa'),samples=samples)
(out/'summary.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
print(json.dumps(result),flush=True)
if failures or not completed: raise SystemExit(1)
