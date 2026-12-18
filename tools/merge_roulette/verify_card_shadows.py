"""Serial native pixel audit of 225 gear designs and 64 companions, both orientations."""
from pathlib import Path
import os,subprocess,time,json,re
from PIL import Image
import numpy as np
ROOT=Path(__file__).resolve().parents[2]
base=ROOT/'output'/('card-shadows-'+str(time.time_ns()));base.mkdir()
print(base,flush=True)
def capture(height,hide):
 out=base/(str(height)+('-no-shadow' if hide else '-full'));account=out/'account';account.mkdir(parents=True)
 (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_MERGE_REVIEW='1',CS_CARD_SHADOW_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
 if height==1408:env['CS_CARD_SHADOW_REVIEW_LIMIT']='16'
 if hide:env['CS_CARD_SHADOW_HIDE_REVIEW']='1'
 count=4 if height==1408 else 145
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (out/'run.log').open('w') as log:
  p=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs.exe')],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+180
   while time.monotonic()<deadline:
    trace=out/'checks.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
    assert 'FAIL' not in text,text
    if 'DONE card shadow review' in text and text.count('PASS capture ')==count:break
    assert p.poll() is None,p.returncode
    time.sleep(.2)
   else:raise TimeoutError(text[-1500:])
  finally:
   if p.poll() is None:p.terminate()
   p.wait(timeout=10)
 return out,text
results=[]
for height in (850,1408):
 full,trace=capture(height,False);plain,_=capture(height,True)
 records=[list(map(int,m)) for m in re.findall(r'CARD (-?\d+) (-?\d+) (-?\d+) (-?\d+) (-?\d+) (-?\d+) (-?\d+) (-?\d+) (-?\d+)',trace)]
 for page in range((len(records)+3)//4):
  a=np.asarray(Image.open(full/f'card-shadow-{page:02d}.png').convert('RGB')).astype(int)
  b=np.asarray(Image.open(plain/f'card-shadow-{page:02d}.png').convert('RGB')).astype(int)
  delta=np.max(abs(a-b),axis=2)>2
  for sample,x,top,w,h,sx,sy,sw,sh in records[page*4:page*4+4]:
   mask=delta[height-top:height-top+h,x:x+w]
   yy,xx=np.where(mask)
   assert len(xx)>0,('No visible shadow',height,sample)
   assert xx.min()+x>=sx-1 and xx.max()+x<sx+sw+1 and height-top+yy.min()>=height-sy-1 and height-top+yy.max()<height-sy+sh+1,('Shadow outside expected bounds',height,sample)
   results.append(dict(height=height,sample=sample,visible_pixels=int(len(xx)),shadow=[sx,sy,sw,sh]))
 print(f'PASS {height}: {len(records)} rendered orientations; visible shadow pixels stay inside expected card bounds',flush=True)
(base/'pixels.json').write_text(json.dumps(results,indent=2))
print('PASS '+str(base),flush=True)
