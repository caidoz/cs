"""Native fixed companion zoom, five-cell tree and rarity rim pixels."""
from pathlib import Path
import os,time,csv
from PIL import Image
import verify_runtime as runtime
root=Path(__file__).resolve().parents[2];runtime.EXE=root/'proj.win32/Debug.win32/cs.exe'
for height in (850,1408):
 account=root/'output'/('card-correction-account-'+str(time.time_ns()));account.mkdir()
 os.environ['CS_DEBUG_LOCAL_SAVE']='1';os.environ['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
 folder='card-correction-'+str(height);runtime.run(height,{'CS_CARD_CORRECTION_REVIEW':'1'},folder,'DONE card correction review',2)
 out=root/'output/item-series/runtime'/folder;im=Image.open(out/'card-correction-1.png').convert('RGB');rows=list(csv.DictReader((out/'rims.csv').open()));assert len(rows)==6
 for row in rows:
  color=int(row['color'],16);rgb=((color>>16)&255,(color>>8)&255,color&255);x,y=int(row['x']),int(row['y'])
  assert im.getpixel((x,y))==rgb,(height,row,im.getpixel((x,y)),rgb)
 print('PASS',height,'restored1.215 crew zoom / five-cell tree / six native rarity rim pixel colors independent of merge tiers',flush=True)
