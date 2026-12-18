"""Native card-fill pixels: upright bottom-to-top, rotated left-to-right."""
from pathlib import Path
import os,sys,time
import numpy as np
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
for height in (850,1408):
 account=ROOT/'output'/('recharge-card-account-'+str(time.time_ns()));account.mkdir()
 os.environ['CS_DEBUG_LOCAL_SAVE']='1';os.environ['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
 folder='crew-recharge-cards-'+str(height)
 runtime.run(height,{'CS_CREW_RECHARGE_CARD_REVIEW':'1'},folder,'DONE crew recharge card review',6)
 out=ROOT/'output/item-series/runtime'/folder
 frames=[np.asarray(Image.open(out/f'crew-recharge-{i:02d}.png').convert('RGB')).astype(int) for i in range(6)]
 for phase,fraction in ((2,1/3),(4,2/3)):
  for x,y,w,h,sideways in ((65,110,96,240,False),(210,110,96,240,False),(355,160,240,96,True)):
   delta=np.max(abs(frames[phase][y:y+h,x:x+w]-frames[1][y:y+h,x:x+w]),axis=2)>3
   yy,xx=np.where(delta);assert len(xx)>50,(height,phase,x)
   if sideways:assert xx.min()<w*.1 and w*(fraction-.08)<xx.max()<w*(fraction+.08),(phase,xx.min(),xx.max())
   else:assert h*(1-fraction-.08)<yy.min()<h*(1-fraction+.08) and yy.max()>h*.9,(phase,yy.min(),yy.max())
 print(f'PASS {height}: thirds fill across the complete card; duplicate and rotated directions match',flush=True)
