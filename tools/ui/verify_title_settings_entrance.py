"""Isolated native title settings entrance and settled input regression."""
from pathlib import Path
import argparse,json,os,subprocess,time
import numpy as np
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);args=p.parse_args()
results=[]
for height in (850,1408):
    dest=ROOT/'output/title-brand-20261221'/f'settings-{height}-{time.time_ns()}'
    account=dest/'account';account.mkdir(parents=True)
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_DEBUG_LOCAL_SAVE='1',
               CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_TITLE_BRAND_REVIEW_PATH=dest.as_posix()+'/',
               CS_TITLE_SETTINGS_ENTRANCE_REVIEW='1',CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (dest/'native.log').open('w') as log:
        proc=subprocess.Popen([str((ROOT/args.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+120
            while time.monotonic()<deadline:
                check=dest/'checks.log';text=check.read_text() if check.exists() else ''
                if 'FAIL' in text:raise AssertionError(text)
                if 'DONE settings entrance review' in text:break
                if proc.poll() is not None:raise RuntimeError(str(dest))
                time.sleep(.1)
            else:raise TimeoutError(str(dest))
            edges=[]
            images=[np.asarray(Image.open(dest/f'settings-entrance-{i}.png').convert('RGB')) for i in range(5)]
            for im in images:
                assert im.shape[:2]==(height,640)
                crop=im[16:72,560:640].astype(int)
                cyan=(crop[:,:,2]>120)&(crop[:,:,1]>90)&(crop[:,:,0]<70)
                yy,xx=np.where(cyan);edges.append(int(xx.min()+560) if len(xx) else 640)
            assert edges[0]==640 and edges[0]>edges[1]>edges[2]>edges[3],edges
            assert edges[3]==edges[4] and 568<=edges[4]<=572,edges
            assert np.array_equal(images[3][16:72,568:624],images[4][16:72,568:624])
            results.append({'height':height,'captures':str(dest.relative_to(ROOT)),'cyan_left_edges':edges})
            print(f'PASS {height}: gear slides in, settles unchanged, and input waits for entrance',flush=True)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=15)
(ROOT/'output/title-settings-entrance-20261222/captures.json').write_text(json.dumps(results,indent=2))
