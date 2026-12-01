"""Check all six original chest openings at compact and tall portrait sizes."""
import argparse
import os
from pathlib import Path
import subprocess
import time

root = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs.gacha-chest-size.exe')
args = parser.parse_args()
for height in (850, 1408):
    out = root / 'output/gacha-chest-size' / str(height)
    out.mkdir(parents=True, exist_ok=True)
    trace = out / 'phases.log'
    trace.write_text('')
    env = dict(os.environ, CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_GACHA_CHEST_SIZE_REVIEW='1', CS_BATTLE_MENU_REVIEW='1',
               CS_BATTLE_MENU_HEIGHT=str(height))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out / 'run.log').open('w') as log:
        process = subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],
                                   cwd=root/'Resources', env=env, startupinfo=startup,
                                   stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+120
            while time.monotonic()<deadline:
                result = trace.read_text(encoding='utf-8')
                assert 'FAIL' not in result, result
                if 'DONE gacha chest size review' in result:
                    assert result.count('PASS opened chest stays below half')==6, result
                    assert result.count('PASS chest reveal and close preserve')==6, result
                    assert result.count('PASS chest capture')==12, result
                    print(f'PASS {height}: six chest sizes, card reveals and no duplicate grants', flush=True)
                    break
                assert process.poll() is None, 'Native review exited'
                time.sleep(.2)
            else:
                raise RuntimeError(result+'\nNative review timeout')
        finally:
            if process.poll() is None:
                process.terminate()
            process.wait(timeout=30)
