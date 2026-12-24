"""Validate the complete replacement effect bank; --native exercises both game playback routes."""
from pathlib import Path
import argparse,array,hashlib,json,os,re,subprocess,sys,time,wave
ROOT=Path(__file__).resolve().parents[2]
def main():
 parser=argparse.ArgumentParser();parser.add_argument('--native',action='store_true');parser.add_argument('--exe',default='cs.exe');args=parser.parse_args()
 names=re.findall(r'"(sfx-[a-z-]+\.ogg)"',(ROOT/'Classes/GameSfx.h').read_text())
 assert len(names)==len(set(names))==43
 catalog=json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf8'));assets={a['target']:a for a in catalog['assets']};hashes=set()
 for name in names:
  target='res/'+name;assert target in assets
  source=ROOT/assets[target]['source'];runtime=ROOT/'Resources'/target
  data=source.read_bytes();digest=hashlib.sha256(data).hexdigest();assert digest not in hashes;hashes.add(digest)
  assert runtime.read_bytes()==data
  master=source.with_suffix('.wav')
  if not master.exists():master=source.with_name('ios-'+source.stem+'.wav')
  with wave.open(str(master),'rb') as w:
   assert (w.getnchannels(),w.getsampwidth(),w.getframerate())==(1,2,32000)
   assert .05<=w.getnframes()/w.getframerate()<=1.5
   samples=array.array('h',w.readframes(w.getnframes()))
  assert 1000<max(abs(x) for x in samples)<32767
  assert abs(samples[0])<500 and abs(samples[-1])<500
 ambience={'res/sfx-ambient-'+n+'.ogg' for n in ('wood-fire','castle-steam','distant-birds')}
 turret={'res/sfx-turret-'+n+'-loop.ogg' for n in ('winch','charge','beam')}
 studio={'res/sfx-studio-logo.wav'}
 assert 'res/sfx-studio-logo.wav' in (ROOT/'Classes/StudioSplashRuntime.inc').read_text(encoding='utf-8')
 assert {x for x in assets if x.startswith('res/sfx-')}=={'res/'+n for n in names}|ambience|turret|studio,'Catalog carries a retired or unknown effect'
 print('PASS 43 unique effect masters and OGG runtime cues',flush=True)
 if args.native:
  env=os.environ.copy();env['CS_SFX_REVIEW']='1';env['CS_SOCIAL_REVIEW_URL']=''
  account=ROOT/'output/audio-sfx'/('account-'+str(time.time_ns()));account.mkdir(parents=True)
  env['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
  subprocess.run([sys.executable,str(ROOT/'tools/merge_roulette/verify_portrait.py'),'--exe',args.exe,'--height','1408','--stage','0','--lobby'],env=env,cwd=ROOT,check=True)
  log=(ROOT/'output/portrait-redesign/1408/lobby/checks.log').read_text(encoding='utf8')
  assert len(re.findall('PASS decoded native cue ',log))==43
  for required in ['both effect routes honor mute','duplicate play/effect routes coalesce once','dense effect burst is capped at twelve voices','denied command emits no extra generic click','silent immediate command receives one generic click','deferred command waits for its actual outcome sound','confirm back and denied resolve to distinct shared cues']:assert required in log
if __name__=='__main__':main()
