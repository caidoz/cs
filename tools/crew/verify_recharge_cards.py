"""Native recharge uses grid boundaries and never paints over the card rim."""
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
 for phase,fraction in ((4,.5),):
  for x,y,w,h,sideways in ((65,110,96,240,False),(210,110,96,240,False),(355,160,240,96,True)):
   delta=np.max(abs(frames[phase][y:y+h,x:x+w]-frames[1][y:y+h,x:x+w]),axis=2)>3
   yy,xx=np.where(delta);assert len(xx)>50,(height,phase,x)
   if sideways:assert xx.min()<w*.1 and w*(fraction-.08)<xx.max()<w*(fraction+.08),(phase,xx.min(),xx.max())
   else:assert h*(1-fraction-.08)<yy.min()<h*(1-fraction+.08) and yy.max()>h*.9,(phase,yy.min(),yy.max())
 # Neither partial charge nor the completion glow may paint the outer rim.
 for phase in (2,3,4,5):
  for x,y,w,h,sideways in ((65,110,96,240,False),(210,110,96,240,False),(355,160,240,96,True)):
   now=frames[phase][y:y+h,x:x+w];ready=frames[0][y:y+h,x:x+w]
   mask=np.zeros((h,w),dtype=bool);mask[:6,:]=True;mask[-9:,:]=True;mask[:,:6]=True;mask[:,-6:]=True
   assert np.array_equal(now[mask],ready[mask]),(height,phase,x,'recharge touched rim')
 print(f'PASS {height}: half charge on grid midpoint; duplicate/rotated direction and protected rims',flush=True)
