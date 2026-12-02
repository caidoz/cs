"""Capture local-time lighting and check that preview does not advance economy."""
import argparse, math, os, subprocess, time
from pathlib import Path
from PIL import Image, ImageStat

p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs.daylight-fix.exe')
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
                    assert result.count('PASS day cycle capture') == 7
                    assert result.count('PASS title uses the same visual clock') == 2
                    means = {}
                    for name in ('dawn', 'day', 'evening', 'night'):
                        im = Image.open(out/(name+'.png')).convert('L')
                        w, h = im.size
                        means[name] = ImageStat.Stat(im.crop((w*.57, h*.23, w*.79, h*.39))).mean[0]
                    assert means['day'] > means['night']+10, means
                    lower = {}
                    for name, hour in (('day', 12), ('night', 0), ('title-day', 12), ('title-night', 0)):
                        im = Image.open(out/(name+'.png')).convert('RGB')
                        w, h = im.size
                        s = w/640
                        tall = max(0, min(1, (h/s-850)/558))
                        ground = int(336*s)+int(120*s*tall+.5)+int(48*s*tall)
                        arc = (hour-6)/13 if hour == 12 else 5/11
                        x = w*(.58+.30*arc)
                        y = h-ground-(h-ground)*(.22+.30*math.sin(arc*math.pi))
                        radius = (18 if hour == 12 else 16)*s
                        orb = im.crop((int(x-radius), int(y-radius), int(x+radius), int(y+radius)))
                        if hour == 12:
                            visible = sum(r>170 and g>155 and b<200 for r,g,b in orb.getdata())
                        else:
                            visible = sum(r>120 and g>130 and b>r*1.02 for r,g,b in orb.getdata())
                        assert visible>20*s*s, (name, 'Sun/moon hidden behind backdrop', visible)
                        if not name.startswith('title'):
                            forest = im.crop((int(w*.72), int(h-ground-60*s), int(w*.81), int(h-ground-32*s)))
                            holes = sum(r>100 and g>100 for r,g,b in forest.getdata())
                            assert holes < forest.width*forest.height*.01, (name, 'Sky holes inside terrain', holes)
                            valley = im.crop((int(65*s), int(h-ground+80*s), int(120*s), int(h-ground+130*s)))
                            lower[name] = ImageStat.Stat(valley.convert('L')).mean[0]
                    assert lower['day']>30 and lower['day']>lower['night']+15, ('Bridge arches must share world lighting', lower)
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
