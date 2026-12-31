"""Capture actual room/turret camera focus and verify paid-once lobby resume."""
import argparse
import os
from pathlib import Path
import subprocess
import time
from PIL import Image

parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs.facility-focus-review.exe')
parser.add_argument('--height', type=int, default=0)
parser.add_argument('--stress-input', action='store_true')
parser.add_argument('--body-scale', action='store_true')
parser.add_argument('--menu-deadline', action='store_true', help='Wait for an isolated real-time construction deadline on the open castle menu')
parser.add_argument('--castle',type=int,default=4)
parser.add_argument('--part',type=int,default=2)
args = parser.parse_args()
root = Path(__file__).resolve().parents[2]
for height in ([args.height] if args.height else [850, 1408]):
    out = root/'output/facility-focus'/str(height)/('castle-%d-part-%d-%d'%(args.castle,args.part,time.time_ns()))
    out.mkdir(parents=True, exist_ok=True)
    trace = out/'phases.log'
    trace.write_text('')
    env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
    account=out/('account-'+str(time.time_ns()));account.mkdir()
    env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_SFX_TRACE='1')
    env.update(CS_FACILITY_REVIEW_CASTLE=str(args.castle),CS_FACILITY_REVIEW_PART=str(args.part),CS_FACILITY_COMPLETION_REVIEW='1', CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(height))
    if args.stress_input:
        env.update(CS_FACILITY_INPUT_STRESS='1',CS_DEBUG_LOCAL_SAVE='1',
                   CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),
                   CS_CASTLE_INTERIOR_PARTS_REVIEW='1')
    if args.body_scale:
        env['CS_INTERIOR_BODY_SCALE_REVIEW']='1'
    if args.menu_deadline:
        env.update(CS_FACILITY_MENU_COMPLETION_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_ADAPTIVE_WIDTH='640',CS_ADAPTIVE_HEIGHT=str(height),CS_HIDE_DEBUG='1')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out/'run.log').open('w') as log:
        proc = subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],
                                cwd=root/'Resources', env=env, startupinfo=startup,
                                stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+90
            while time.monotonic() < deadline:
                checks = trace.read_text()
                if 'FAIL' in checks:
                    raise RuntimeError(checks)
                if 'DONE facility completion focus review' in checks:
                    if args.body_scale:
                        assert 'PASS indoor body calibration matches live native catalog' in checks, checks
                        assert 'PASS first upgraded room displays owned residents at shared body scale' in checks, checks
                    assert checks.count('PASS facility focus capture') == 6, checks
                    if args.menu_deadline:
                        assert checks.count('PASS deadline starts completion on visible castle menu without lobby return') == 1, checks
                        assert checks.count('PASS completed reveal returns to the same castle menu') == 1, checks
                        assert 'PASS turret deadline returns to actual lobby for completion' in checks, checks
                        assert 'PASS acknowledged turret summary remains in lobby' in checks, checks
                    assert 'PASS lobby tutorial summary retains paid receipt and actual level gain' in checks, checks
                    assert 'PASS summary waits for acknowledgement without replay or spending' in checks, checks
                    if args.stress_input:
                        assert checks.count('PASS zoom focus blocks 96 Core') == 2, checks
                        assert checks.count('PASS zoom pan transform and fingers remain reset after menu round trip') == 2, checks
                    for path in out.glob('*.png'):
                        with Image.open(path) as im:
                            assert im.size == (640, height), (path, im.size)
                    print(height, checks, flush=True)
                    break
                if proc.poll() is not None:
                    raise RuntimeError(f'Game exited: {proc.returncode}')
                time.sleep(.2)
            else:
                raise TimeoutError(checks)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=5)
