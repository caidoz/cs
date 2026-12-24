"""Record ordinary native lobby frames and measure the actual moving cloud pixels."""
from pathlib import Path
import argparse, os, subprocess, time, json, hashlib
import numpy as np
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',required=True)
p.add_argument('--out',required=True)
p.add_argument('--height',type=int,default=850)
p.add_argument('--expected-speed',type=float,default=-8.)
p.add_argument('--parallax-preview',action='store_true')
p.add_argument('--layer',type=int,choices=[0,1],default=0)
a=p.parse_args();exe=(ROOT/a.exe).resolve();out=(ROOT/a.out).resolve()
out.mkdir(parents=True,exist_ok=True);(out/'account').mkdir(exist_ok=True)
for name in ('capture.log','motion-frames.log'):(out/name).unlink(missing_ok=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_HOME_MOTION_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_PHONE_CAPTURE_PATH=out.as_posix()+'/',CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='',CS_ADAPTIVE_WIDTH='640',CS_ADAPTIVE_HEIGHT=str(a.height))
if a.parallax_preview:env['CS_LOBBY_PARALLAX_PREVIEW']='1'
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+180
  while time.monotonic()<deadline:
   captures=(out/'capture.log').read_text() if (out/'capture.log').exists() else ''
   frames=(out/'motion-frames.log').read_text() if (out/'motion-frames.log').exists() else ''
   if 'FAIL' in captures+frames:raise RuntimeError(captures+frames)
   if 'DONE native home motion recording' in captures:break
   if proc.poll() is not None:raise RuntimeError('Native recording exited: '+str(proc.returncode))
   time.sleep(.2)
  else:raise TimeoutError(str(out))
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=30)
assert frames.count('PASS')==40
images=[np.asarray(Image.open(out/f'motion-{i:03d}.png').convert('RGB')).astype(float) for i in range(40)]
times=np.array([float(line.split()[2]) for line in frames.splitlines()]);centers=[];masks=[]
for im in images:
 s=im.shape[1]/640
 # On tall phones the attendance icon occludes the first cloud as it exits.
 # Track the unobstructed middle layer there rather than relaxing registration.
 c=im[int(a.height*.30):int(a.height*.40),int(120*s):int(480*s)] if a.layer==1 else im[int(110*s):int(400*s),:int(280*s)]
 mask=(c[:,:,0]>=35)&(c[:,:,0]<=65)&(c[:,:,1]>=45)&(c[:,:,1]<=75)&(c[:,:,2]>=65)&(c[:,:,2]<=105)&(c[:,:,1]>c[:,:,0]+4)&(c[:,:,2]>c[:,:,1]+12)
 y,x=np.where(mask);assert len(x)>50,'No actual first cloud pixels'
 centers.append(float(x.mean()/s))
 masks.append(mask)
# Register actual silhouettes rather than centroids: an exiting leftward cloud
# is clipped by the screen edge, which biases its remaining-pixel centroid.
peak=int(np.argmax(np.count_nonzero(masks[0],axis=1)))
band=slice(max(0,peak-int(35*s)),min(masks[0].shape[0],peak+int(35*s)))
masks=[mask[band] for mask in masks]
base=masks[0];shifts=[]
for mask in masks:
 best=None
 for shift in range(-130,131):
  if shift<0:ref,cur=base[:,-shift:],mask[:,:shift]
  elif shift>0:ref,cur=base[:,:-shift],mask[:,shift:]
  else:ref,cur=base,mask
  union=np.count_nonzero(ref|cur)
  score=np.count_nonzero(ref&cur)/max(1,union)
  if best is None or score>best[0]:best=(score,shift)
 assert best[0]>.65,('Cloud registration lost',best)
 shifts.append(best[1]/s)
speed=float(np.polyfit(times,np.array(shifts),1)[0])
assert times[-1]-times[0]>=8
assert abs(speed-a.expected_speed)<1.2,('Actual first-cloud speed',speed)
result={'exe':str(exe),'sha256':hashlib.sha256(exe.read_bytes()).hexdigest(),'ordinary_lobby_path':True,'parallax_preview':a.parallax_preview,'measured_cloud_layer':a.layer,'frames':40,'duration_seconds':float(times[-1]-times[0]),'measured_cloud_logical_px_per_second':speed,'cloud_displacement_px':shifts[-1]-shifts[0]}
(out/'measurements.json').write_text(json.dumps(result,indent=2))
subprocess.run(['ffmpeg','-y','-loglevel','error','-framerate','4','-i',str(out/'motion-%03d.png'),'-c:v','libx264','-pix_fmt','yuv420p','-vf','pad=ceil(iw/2)*2:ceil(ih/2)*2','-movflags','+faststart',str(out/'motion.mp4')],check=True)
print('PASS ordinary native lobby: measured cloud speed',round(speed,3),'logical px/s;',out,flush=True)
