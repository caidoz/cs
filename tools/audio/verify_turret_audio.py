"""Check original turret loop masters, runtime copies and native phase lifetime."""
from pathlib import Path
import argparse,json,os,subprocess,time,wave
import numpy as np
ROOT=Path(__file__).resolve().parents[2]

def main():
 p=argparse.ArgumentParser();p.add_argument('--native',action='store_true');p.add_argument('--exe',default='cs.exe');a=p.parse_args()
 assets={x['target']:x for x in json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf-8'))['assets']}
 report=[]
 for kind in ('winch','charge','beam'):
  name='sfx-turret-'+kind+'-loop';target='res/'+name+'.ogg'
  master=ROOT/assets[target]['source'];assert master.read_bytes()==(ROOT/'Resources'/target).read_bytes()
  pcm=subprocess.run(['ffmpeg','-v','error','-i',str(master),'-f','f32le','-ac','1','-ar','32000','-'],stdout=subprocess.PIPE,check=True).stdout
  x=np.frombuffer(pcm,dtype='<f4');peak=float(np.max(abs(x)));seam=float(abs(x[-1]-x[0]))
  assert abs(len(x)/32000-1)<.03 and np.isfinite(x).all()
  assert .1<peak<.95 and seam<.15 and abs(float(np.mean(x)))<.01,(name,peak,seam)
  apple='res/ios-'+name+'.wav';assert (ROOT/assets[apple]['source']).read_bytes()==(ROOT/'Resources'/apple).read_bytes()
  with wave.open(str(ROOT/'Resources'/apple),'rb') as w:assert (w.getnchannels(),w.getsampwidth(),w.getframerate(),w.getnframes())==(1,2,32000,32000)
  report.append(dict(kind=kind,peak=peak,seam=seam,seconds=len(x)/32000))
  print('PASS continuous loop, safe peak, seamless wrap, approved OGG/Apple PCM:',name,flush=True)
 out=ROOT/'output/turret-audio';out.mkdir(parents=True,exist_ok=True);(out/'masters.json').write_text(json.dumps(report,indent=2))
 if not a.native:return
 trace=out/'phases.log';trace.write_text('')
 account=out/('account-'+str(time.time_ns()));account.mkdir()
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_SOCIAL_REVIEW_URL='',CS_TURRET_AUDIO_REVIEW='1',CS_TURRET_SFX_TRACE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850')
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (out/'stdout.log').open('w') as log:
  proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   end=time.monotonic()+90
   while time.monotonic()<end:
    text=trace.read_text()
    if 'FAIL' in text:raise RuntimeError(text)
    if 'DONE turret audio review' in text:
     assert text.count('turret bed decoded as exactly one')==3
     print('PASS native winch/charge/beam decode, continuous lifetime, gains, mute, resume, expiry and stop',flush=True);return
    if proc.poll() is not None:raise RuntimeError('Native preview exited')
    time.sleep(.2)
   raise TimeoutError(trace.read_text())
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=10)

if __name__=='__main__':main()
