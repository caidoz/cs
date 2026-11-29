"""Render every projectile ID with the actual sprite path beside a character."""
from pathlib import Path
import argparse, os, subprocess, time
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser()
parser.add_argument('--exe',default='proj.win32/Debug.win32/cs_icon_paint.exe')
args=parser.parse_args()
for height in (850,1408):
    out=ROOT/f'output/projectile-style-{height}';out.mkdir(parents=True,exist_ok=True)
    trace=out/'checks.log';trace.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),
               CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_PROJECTILE_STYLE_REVIEW='1')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (out/'stdout.log').open('w') as log:
        process=subprocess.Popen([str((ROOT/args.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+60
            while time.monotonic()<deadline:
                text=trace.read_text(encoding='utf-8')
                assert 'FAIL' not in text,text
                shots=[out/f'projectile-style-{i:02d}.png' for i in range(4)]
                if 'DONE projectile style review' in text and all(p.exists() for p in shots):
                    assert text.count('PASS projectile atlas IDs and native render')==4
                    for p in shots:
                        with Image.open(p) as im:assert im.size==(640,height)
                    print(f'PASS {height}: all 134 projectile IDs rendered beside current character',flush=True)
                    break
                assert process.poll() is None,process.returncode
                time.sleep(.2)
            else:raise RuntimeError('Projectile review timed out')
        finally:
            if process.poll() is None:process.terminate()
            process.wait(timeout=5)
