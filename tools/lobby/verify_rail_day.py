"""Capture local-time lighting and check that preview does not advance economy."""
import argparse, os, subprocess, time
from pathlib import Path
from PIL import Image, ImageStat

p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs.rail-story.exe')
args = p.parse_args()
root = Path(__file__).resolve().parents[2]
for height in (850, 1408):
    out = root / 'output/rail-day' / str(height)
    out.mkdir(parents=True, exist_ok=True)
    trace = out / 'phases.log'
    trace.write_text('')
    env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_RAIL_DAY_REVIEW='1', CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(height))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out/'stdout.log').open('w') as log:
        proc = subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],
                                cwd=root/'Resources', env=env, startupinfo=startup,
                                stdout=log, stderr=log)
        try:
            end = time.monotonic()+50
            while time.monotonic() < end:
                result = trace.read_text()
                if 'FAIL' in result:
                    raise RuntimeError(result)
                if 'DONE rail day review' in result:
                    assert result.count('PASS visual time leaves game clocks and rewards intact') == 5
                    assert result.count('PASS day cycle capture') == 5
                    means = {}
                    for name in ('dawn', 'day', 'evening', 'night'):
                        im = Image.open(out/(name+'.png')).convert('L')
                        w, h = im.size
                        means[name] = ImageStat.Stat(im.crop((w*.57, h*.23, w*.79, h*.39))).mean[0]
                    assert means['day'] > means['night']+10, means
                    print(height, means, result, flush=True)
                    break
                if proc.poll() is not None:
                    raise RuntimeError('Review exited '+str(proc.returncode))
                time.sleep(.1)
            else:
                raise RuntimeError('Timeout '+trace.read_text())
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=5)
