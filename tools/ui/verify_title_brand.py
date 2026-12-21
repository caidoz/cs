"""Official provider artwork, fixed-English login and title cruise in isolated accounts."""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
from PIL import Image,ImageChops,ImageStat

ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='proj.win32/Debug.win32/cs-title-brand-20261221.exe')
args=parser.parse_args();out=ROOT/'output/title-brand-20261221';out.mkdir(exist_ok=True)
results=[]
for height in (850,1408):
 dest=out/f'{height}-{time.time_ns()}';account=dest/'account';account.mkdir(parents=True)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_DEBUG_LOCAL_SAVE='1',
            CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_TITLE_BRAND_REVIEW_PATH=dest.as_posix()+'/',
            CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='')
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (dest/'native.log').open('w') as log:
  proc=subprocess.Popen([str((ROOT/args.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+150
   while time.monotonic()<deadline:
    p=dest/'checks.log';text=p.read_text(encoding='utf-8') if p.exists() else ''
    if 'FAIL' in text:raise RuntimeError(text)
    if 'DONE title brand review' in text:break
    if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}: {dest}')
    time.sleep(.1)
   else:raise TimeoutError(str(dest))
   assert text.count('PASS capture ')==24,text
   links=[line.split('\t') for line in (dest/'policy-links.tsv').read_text(encoding='utf-8').splitlines()]
   assert {r[0] for r in links}=={'terms','privacy'},links
   assert all(r[1].startswith('https://') for r in links),links
   audit=[line.split('\t') for line in (dest/'buttons.tsv').read_text(encoding='utf-8').splitlines()]
   for row in audit:
    language,command,x,top,w,h,image=map(int,row[:7]);dp=float(row[7])
    assert h*dp>=55.9 and w*dp>=47.9,row
    assert row[9] in ('Sign in with Apple','Sign in with Google','Continue as Guest'),row
    if image:
     native=Image.open(ROOT/'Resources'/row[10])
     assert abs(w/h-native.width/native.height)<.02,row
   shapes={r[9]:tuple(map(int,r[2:6])) for r in audit if r[0]=='0'}
   assert len(shapes)==3,shapes
   for phase in ('arrival','cruise'):
    reference=Image.open(dest/f'title-00-{phase}.png').convert('RGB')
    assert reference.size==(640,height)
    for language in range(1,12):
     image=Image.open(dest/f'title-{language:02}-{phase}.png').convert('RGB')
     for label,(x,top,w,h) in shapes.items():
      box=(x,height-top,x+w,height-top+h)
      error=sum(ImageStat.Stat(ImageChops.difference(reference.crop(box),image.crop(box))).mean)/3
      assert error<.05,(language,label,error)
     footer=(0,height-32,640,height)
     assert ImageChops.difference(reference.crop(footer),image.crop(footer)).getbbox() is None
   results.append({'height':height,'path':str(dest.relative_to(ROOT)),'captures':24,'fixed_english_languages':12})
   print(f'PASS 640x{height}: 12 languages, official aspect/colors, 48dp targets, copyright and non-mutating title cruise',flush=True)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=15)
(out/'summary.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
(out/'build.json').write_text(json.dumps({'exe':args.exe,'sha256':hashlib.sha256((ROOT/args.exe).read_bytes()).hexdigest()},indent=2),encoding='utf-8')
