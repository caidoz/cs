"""Native225-design rotation proof; diagnostic crops never modify source resources."""
from pathlib import Path
import os,time,csv,json,argparse
import numpy as np
from PIL import Image
import verify_runtime as runtime
root=Path(__file__).resolve().parents[2];runtime.EXE=root/'proj.win32/Debug.win32/cs.exe'
parser=argparse.ArgumentParser();parser.add_argument("--modes",nargs="+",choices=("normal","projected","half"),default=("normal","projected","half"));args=parser.parse_args()
results=[]
for height in (850,1408):
 for mode in args.modes:
  projected=mode=="projected"
  account=root/'output'/('irregular-art-account-'+str(time.time_ns()));account.mkdir()
  os.environ['CS_DEBUG_LOCAL_SAVE']='1';os.environ['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
  flags={'CS_IRREGULAR_ART_REVIEW':'1'}
  if projected:flags['CS_IRREGULAR_ART_PROJECTED']='1'
  if mode=='half':flags['CS_IRREGULAR_ART_HALF']='1'
  folder=f'irregular-art-{height}-'+mode
  runtime.run(height,flags,folder,'DONE irregular native artwork review',113)
  out=root/'output/item-series/runtime'/folder;rows=list(csv.DictReader((out/'artwork.csv').open()));assert len(rows)==450
  errors=[]
  for id in range(225):
   image=np.array(Image.open(out/f'irregular-art-{id//2:03d}.png').convert('RGB')).astype(float)
   crops=[]
   for row in rows[id*2:id*2+2]:
    x,top,w,h=(int(row[k]) for k in ('x','top','w','h'));crops.append(image[height-top:height-top+h,x:x+w])
   expected=np.rot90(crops[0],-1);actual=crops[1];assert expected.shape==actual.shape,(id,expected.shape,actual.shape)
   best=1e9
   for dy in range(-2,3):
    for dx in range(-2,3):
     h,w=expected.shape[:2];a=expected[max(0,dy):min(h,h+dy),max(0,dx):min(w,w+dx)];b=actual[max(0,-dy):min(h,h-dy),max(0,-dx):min(w,w-dx)]
     best=min(best,float(np.mean(abs(a-b))))
   if best>3:errors.append((id,best))
  (out/'rotation-summary.json').write_text(json.dumps(dict(passed=not errors,designs=225,errors=errors,height=height,projected=projected),indent=2))
  assert not errors,errors
  print(f'PASS {folder}:225 complete original silhouettes match their actual native90deg raster',flush=True)
