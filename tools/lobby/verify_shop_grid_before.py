"""Exercise the unified shop through native Core input on isolated local accounts."""
from pathlib import Path
import argparse
import json
import os
import subprocess
import time
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs-shop-storefront-20261223.exe')
p.add_argument('--height',type=int,default=850)
a=p.parse_args();out=ROOT/'output/shop-grid-20261223/before'/f'native-{a.height}';account=out/'account';account.mkdir(parents=True,exist_ok=True)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
trace=out/'phases.log';trace.write_text('',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_SHOP_STOREFRONT_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL='',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_HIDE_DEBUG='1')
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
with (out/'native.log').open('w') as log:
    proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
    try:
        deadline=time.monotonic()+240
        while time.monotonic()<deadline:
            text=trace.read_text(encoding='utf-8');assert 'FAIL' not in text,text
            if 'DONE unified shop storefront review' in text:
                images=list(out.glob('0*.png'));assert len(images)==9,images
                for path in images:
                    with Image.open(path) as image:assert image.size==(640,a.height)
                (out/'results.json').write_text(json.dumps({'passed':True,'captures':len(images),'checks':text.splitlines()},indent=2),encoding='utf-8')
                print(f'PASS {a.height}: unified categories, merchant art, both recommendation jumps, real scroll, detail/back restoration, unchanged owned assets',flush=True)
                break
            assert proc.poll() is None,f'Native exit {proc.returncode}; see {out}'
            time.sleep(.2)
        else:raise TimeoutError(text)
    finally:
        if proc.poll() is None:proc.terminate()
        proc.wait(timeout=20)

