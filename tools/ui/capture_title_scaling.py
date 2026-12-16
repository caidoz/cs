"""Actual small/medium/large classic Windows viewports, isolated local fixtures."""
from pathlib import Path
import json, os, subprocess, time
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/iphone-layout-review-20261214/title-responsive'
OUT.mkdir(exist_ok=True)
exe=ROOT/'proj.win32/Debug.win32/cs.iphone-capture.exe'
records=[]
for width,height in ((640,850),(960,1275),(1280,1700)):
    raw=ROOT/f'output/title-responsive/{width}x{height}-{time.time_ns()}'
    (raw/'account').mkdir(parents=True)
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1',CS_HIDE_DEBUG='1',CS_DEBUG_LOCAL_SAVE='1',
               CS_QA_ACCOUNT_PATH=(raw/'account').as_posix()+'/',
               CS_PHONE_CAPTURE_PATH=raw.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',
               CS_ADAPTIVE_WIDTH=str(width),CS_ADAPTIVE_HEIGHT=str(height),CS_QA_SINGLE_VIEW='1')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (raw/'native.log').open('w') as log:
        proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,
                              stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
        try:
            deadline=time.monotonic()+120
            while time.monotonic()<deadline:
                trace=raw/'capture.log';text=trace.read_text() if trace.exists() else ''
                if 'PASS ' in text and '/title.png' in text:break
                if proc.poll() is not None:raise RuntimeError(f'Exit {proc.returncode}: {raw}')
                time.sleep(.2)
            else:raise TimeoutError(str(raw))
            image=Image.open(raw/'title.png');assert image.size==(width,height),image.size
            name=f'{width}x{height}.png';image.save(OUT/name)
            audit=json.loads((raw/'title-touch.json').read_text())
            assert not [t for t in audit['targets'] if min(t['widthDp'],t['heightDp'])<47.9]
            records.append(dict(width=width,height=height,file=name,raw=str(raw.relative_to(ROOT)),
                                dpPerLogical=audit['dpPerLogical'],targets=audit['targets']))
            print(f'PASS actual classic viewport {width}x{height}',flush=True)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=10)
guest=[next(t for t in r['targets'] if t['command']==5) for r in records]
assert len({(t['w'],t['h']) for t in guest})==1, 'Classic title composition must not change with pixel resolution'
(OUT/'checks.json').write_text(json.dumps(dict(scope='Actual Windows desktop windows; not mobile density/inset certification.',sameLogicalButtonGeometry=True,profiles=records),indent=2),encoding='utf-8')
