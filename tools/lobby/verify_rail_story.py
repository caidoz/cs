"""Drive the opening story and all real onboarding actions in the native game."""
import argparse, os, subprocess, time
from pathlib import Path
from PIL import Image

p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs.opening-cast.exe')
p.add_argument('--height', type=int, default=850)
p.add_argument('--legacy', action='store_true')
p.add_argument('--opening-only', action='store_true')
args = p.parse_args()
root = Path(__file__).resolve().parents[2]
out = root / 'output/rail-story' / (('legacy-' if args.legacy else '')+str(args.height))
out.mkdir(parents=True, exist_ok=True)
trace = out / 'phases.log'
trace.write_text('')
env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_RAIL_STORY_REVIEW='1', CS_TUTORIAL_REVIEW='1',
           CS_CASTLE_REVIEW_PATH=out.as_posix()+'/', CS_BATTLE_MENU_REVIEW='1',
           CS_BATTLE_MENU_HEIGHT=str(args.height))
if args.legacy:
    env['CS_RAIL_STORY_LEGACY'] = '1'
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
            if args.opening_only and 'INFO story step 7' in result:
                assert result.count('PASS synopsis precedes lobby controls') == 3
                assert result.count('PASS opening camp has only hero and minister NPC') == 3
                for name in ('story-03.png', 'opening-parked.png', 'story-04.png'):
                    with Image.open(out/name) as image:
                        assert len(image.convert('RGB').getcolors(image.width*image.height))>128, name+' is blank'
                print(result, flush=True)
                break
            if 'DONE rail story review' in result:
                assert result.count('PASS conversation camera follows visible speaker without spotlight') == 5
                assert 'PASS conversation camera returns and temporary speaker leaves' in result
                assert 'PASS real equip room upgrade free chest and story persistence' in result
                assert result.count('PASS synopsis precedes lobby controls') == 3
                assert result.count('PASS opening camp has only hero and minister NPC') == 3
                if args.legacy:
                    assert 'PASS existing account starts synopsis on first lobby without losing progress' in result
                    assert 'PASS migrated opening persists across account reload' in result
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
