"""Drive the opening story and all real onboarding actions in the native game."""
import argparse, os, subprocess, time
from pathlib import Path

p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs.rail-story.exe')
p.add_argument('--height', type=int, default=850)
args = p.parse_args()
root = Path(__file__).resolve().parents[2]
out = root / 'output/rail-story' / str(args.height)
out.mkdir(parents=True, exist_ok=True)
trace = out / 'phases.log'
trace.write_text('')
env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_RAIL_STORY_REVIEW='1', CS_TUTORIAL_REVIEW='1',
           CS_CASTLE_REVIEW_PATH=out.as_posix()+'/', CS_BATTLE_MENU_REVIEW='1',
           CS_BATTLE_MENU_HEIGHT=str(args.height))
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = 0
with (out / 'stdout.log').open('w') as log:
    proc = subprocess.Popen([str(root / 'proj.win32/Debug.win32' / args.exe)],
                            cwd=root/'Resources', env=env, startupinfo=startup,
                            stdout=log, stderr=log)
    try:
        end = time.monotonic()+180
        while time.monotonic() < end:
            result = trace.read_text()
            if 'FAIL' in result:
                raise RuntimeError(result)
            if 'DONE rail story review' in result:
                assert 'PASS real equip room upgrade free chest and story persistence' in result
                assert result.count('PASS synopsis precedes lobby controls') == 3
                print(result, flush=True)
                break
            if proc.poll() is not None:
                raise RuntimeError('Review exited '+str(proc.returncode))
            time.sleep(.15)
        else:
            raise RuntimeError('Timeout '+trace.read_text())
    finally:
        if proc.poll() is None:
            proc.terminate()
        proc.wait(timeout=5)
