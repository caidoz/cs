"""Run one isolated actual game at a time; inspect native stress assertions."""
from pathlib import Path
import argparse
import json
import os
import subprocess
import time

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs_input_stress.exe')
parser.add_argument('--height', type=int, nargs='+', default=[850, 1067, 1408])
parser.add_argument('--max-castle', action='store_true')
parser.add_argument('--camera-only', action='store_true')
args = parser.parse_args()
results = []
for height in args.height:
    out = ROOT / f'output/input-stress/{height}-{time.time_ns()}'
    out.mkdir(parents=True)
    env = dict(os.environ, CS_DEBUG_LOCAL_SAVE='1', CS_INPUT_STRESS_REVIEW='1',
        CS_QA_ACCOUNT_PATH=out.as_posix()+'/account/', CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
        CS_MERGE_REVIEW='1', CS_MERGE_REVIEW_HEIGHT=str(height),
        CS_CASTLE_INTERIOR_PARTS_REVIEW='1')
    (out/'account').mkdir()
    if args.max_castle:
        env['CS_INPUT_STRESS_MAX_CASTLE']='1'
    if args.camera_only:
        env['CS_INPUT_STRESS_CAMERA_ONLY']='1'
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out/'stdout.log').open('w') as log:
        process = subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],
            cwd=ROOT/'Resources', env=env, stdout=log, stderr=log, startupinfo=startup,
            creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
        began = time.monotonic()
        try:
            while time.monotonic()-began < 240:
                trace = out/'phases.log'
                text = trace.read_text(encoding='utf-8') if trace.exists() else ''
                if 'DONE input stress' in text:
                    failures = [line for line in text.splitlines() if line.startswith('FAIL')]
                    result = dict(height=height, seconds=round(time.monotonic()-began, 2),
                        output=str(out.relative_to(ROOT)), failures=failures,
                        summary=[s for s in text.splitlines() if s.startswith('DONE')][-1])
                    results.append(result)
                    print(json.dumps(result, ensure_ascii=False), flush=True)
                    break
                if process.poll() is not None:
                    raise RuntimeError(f'Game exited {process.returncode}: {out}')
                time.sleep(.25)
            else:
                raise RuntimeError(f'Stress deadline exceeded: {out}')
        finally:
            if process.poll() is None:
                process.terminate()
            process.wait(timeout=10)
(ROOT/'output/input-stress/summary.json').write_text(json.dumps(results, ensure_ascii=False, indent=2), encoding='utf-8')
raise SystemExit(1 if any(r['failures'] for r in results) else 0)
