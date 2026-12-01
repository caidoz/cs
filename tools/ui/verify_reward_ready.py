"""Exercise real eligibility/claims and inspect the animated icon rim."""
import argparse, os, subprocess, time
from pathlib import Path
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--exe',required=True);args=parser.parse_args()
for height in (850,1408):
    out=ROOT/f'output/reward-ready/{height}';out.mkdir(parents=True,exist_ok=True)
    log=out/'phases.log';log.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_REWARD_READY_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (out/'run.log').open('w') as stream:
        p=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=stream,stderr=stream)
        try:
            limit=time.monotonic()+60
            while time.monotonic()<limit:
                checks=log.read_text();assert 'FAIL' not in checks,checks
                if 'DONE reward ready review' in checks:break
                assert p.poll() is None,'Native review exited'
                time.sleep(.2)
            else:raise TimeoutError(checks)
            for required in ('claimable attendance passes growth supplies and free chest light up','availability queries do not modify claim state','locked paid pass does not glow','owned premium retroactive reward lights up','real claims immediately turn all reward indicators off'):
                assert 'PASS '+required in checks,checks
            a=Image.open(out/'ready-a.png').convert('RGB');b=Image.open(out/'ready-b.png').convert('RGB');off=Image.open(out/'claimed.png').convert('RGB')
            # Outside the authored 64px icon: only the shared claim frame lives here.
            ring=[(x,y) for y in range(158,231) for x in range(12,85) if x<16 or x>=80 or y<162 or y>=226]
            gold=lambda rgb: rgb[0]>70 and rgb[0]>rgb[1]*1.1 and rgb[1]>rgb[2]*1.2
            assert sum(gold(a.getpixel(pt)) for pt in ring)>80,'Missing visible claim rim'
            assert sum(a.getpixel(pt)!=b.getpixel(pt) for pt in ring)>12,'Rim light does not travel'
            assert sum(gold(off.getpixel(pt)) for pt in ring)<20,'Claimed icon retains reward glow'
            print(f'PASS {height}: moving border pixels, free/paid gating and immediate removal after real claims',flush=True)
        finally:
            if p.poll() is None:p.terminate()
            p.wait(timeout=30)
