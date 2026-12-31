"""Opt-in isolated render timings; compare fresh and accumulated combat text caches."""
import argparse
import os
from pathlib import Path
import subprocess
import time

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--label', required=True)
parser.add_argument('--exe', default='proj.win32/Debug.win32/cs_bars.exe')
parser.add_argument('--height', type=int, default=1408)
parser.add_argument('--texts', type=int, nargs='+', default=[0, 512])
parser.add_argument('--legacy', action='store_true')
parser.add_argument('--capture', action='store_true')
parser.add_argument('--details', action='store_true')
args = parser.parse_args()
for texts in args.texts:
    dest = ROOT / 'output/merge-performance' / f'{args.label}-{texts}'
    dest.mkdir(parents=True, exist_ok=True)
    timing = dest / 'timing.txt'
    timing.unlink(missing_ok=True)
    env = os.environ.copy()
    env.update(CS_MERGE_REVIEW='1', CS_MERGE_REVIEW_HEIGHT=str(args.height),
               CS_MERGE_REVIEW_PATH=dest.as_posix()+'/', CS_MERGE_PROFILE_PATH=str(timing),
               CS_MERGE_PROFILE_TEXTS=str(texts))
    if args.details:
        env['CS_UI_PROFILE_PATH'] = str(dest / 'core-timing.txt')
    if args.legacy:
        env.update(CS_MERGE_CELL_CARD_FRAMES='1', CS_UI_SLOW_CARD_SURFACE='1', CS_MERGE_SLOW_TILE_MESH='1')
    if args.capture:
        env['CS_MERGE_PROFILE_CAPTURE']='1'
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest/'stdout.log').open('w') as log:
        proc = subprocess.Popen([str(ROOT/args.exe)],
                                cwd=ROOT/'Resources', env=env, stdout=log, stderr=log, startupinfo=startup)
        try:
            deadline = time.monotonic()+90
            while time.monotonic()<deadline:
                if timing.exists():
                    print(f'{args.label} cached_texts={texts} {timing.read_text().strip()}', flush=True)
                    break
                if proc.poll() is not None:
                    raise RuntimeError(f'Profiler exited {proc.returncode}')
                time.sleep(.2)
            else:
                raise RuntimeError('Render profiler timed out')
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=5)
