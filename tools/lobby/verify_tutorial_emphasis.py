"""Inspect actual tutorial captures: visible colored border, animation and stable progress."""
from pathlib import Path
import os
import subprocess
import time
import numpy as np
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
for height in (850,1408):
    out=ROOT/'output/tutorial-emphasis'/str(height)
    out.mkdir(parents=True,exist_ok=True)
    account=out/('account-'+str(time.time_ns()));account.mkdir()
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n')
    trace=out/'phases.log';trace.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_TUTORIAL_REVIEW='style',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
    si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
    with (out/'native.log').open('w') as log:
        proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs_guide_emphasis.exe')],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
        try:
            end=time.monotonic()+80
            while time.monotonic()<end:
                text=trace.read_text();assert 'FAIL' not in text,text
                if 'PASS tutorial emphasis complete' in text:break
                assert proc.poll() is None,proc.returncode
                time.sleep(.2)
            else:raise TimeoutError(trace.read_text())
            arrays=[]
            for suffix in ('a','b'):
                with Image.open(out/('style-emphasis-'+suffix+'.png')) as im:
                    assert im.size==(640,height)
                    arrays.append(np.array(im.convert('RGB')).astype(np.int16))
            rgb=arrays[0][:,20:620]
            chroma=rgb.max(axis=2)-rgb.min(axis=2)
            colored=(chroma>35)&(rgb.min(axis=2)>45)&(rgb.max(axis=2)>90)
            rows=np.where(colored.sum(axis=1)>460)[0]
            rows=rows[(rows>100)&(rows<height-150)]
            assert len(rows)>=4,('No broad colored guide border',rows)
            changes=np.abs(arrays[0][rows,20:620]-arrays[1][rows,20:620]).max(axis=2)>12
            assert changes.mean()>.60,('Border did not flow',float(changes.mean()))
            print(f'PASS {height}: colored border rows={len(rows)}, animated pixels={changes.mean():.1%}, lesson unchanged',flush=True)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=10)
