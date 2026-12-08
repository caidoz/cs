"""Capture the hero reward cards and daily supply at both supported review sizes."""
from pathlib import Path
import os
import argparse
import subprocess
import time

root=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs.fragment-rewards.exe');parser.add_argument('--label',default='');args=parser.parse_args()
assert all(c.isalnum() or c=='-' for c in args.label)
for height in (850,1408):
    out=root/f'output/hero-reward-cards/{args.label}/{height}'
    out.mkdir(parents=True,exist_ok=True)
    trace=out/'phases.log'
    trace.write_text('')
    account=root/f'output/reward-restart/hero-cards-{args.label or "review"}-{height}'/('account-'+str(time.time_ns()));account.mkdir(parents=True)
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_HERO_REWARD_CARDS_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1')
    startup=subprocess.STARTUPINFO()
    startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow=0
    with (out/'run.log').open('w') as log:
        process=subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+120
            while time.monotonic()<deadline:
                result=trace.read_text()
                if 'FAIL' in result:raise RuntimeError(result)
                if 'DONE hero reward card review' in result:
                    assert result.count('PASS hero reward capture') == 3, result
                    for check in ('daily free supply grants two or three cards and preserves claim guards',
                                  'paid chest loot tables remain unchanged',
                                  'hero fragment is first valuable complete cached card',
                                  'second hero shares the two card reward layout'):
                        assert 'PASS '+check in result, result
                    print(f'PASS {height}: hero cards, live rainbow, gold front and daily supply',flush=True)
                    break
                if process.poll() is not None:raise RuntimeError(f'Exited {process.returncode}')
                time.sleep(.1)
            else:raise RuntimeError('Capture timed out')
        finally:
            if process.poll() is None:process.terminate()
            process.wait(timeout=10)
    from PIL import Image, ImageChops
    with Image.open(out/'hero-rewards-a.png') as first, Image.open(out/'hero-rewards-b.png') as second:
        # Shared reveal layout: three 100.8x139.44 fronts in a centered row.
        left=int((640-(3*100.8+2*12))/2);top=int(132+((height-242)-139.44)/2)
        a=first.convert('RGB').crop((left,top,left+101,top+140))
        b=second.convert('RGB').crop((left,top,left+101,top+140))
        diff=ImageChops.difference(a,b)
        assert sum(max(p)>12 for p in diff.getdata())>100, ('rainbow border is frozen',height)
        assert ImageChops.difference(a.crop((20,20,81,120)),b.crop((20,20,81,120))).getbbox() is None, ('cached hero body changed',height)
        print(f'PASS {height}: border animates independently of cached card front',flush=True)
