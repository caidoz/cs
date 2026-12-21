"""Native framebuffer/audio cues in separate atmosphere-only QA accounts."""
from pathlib import Path
import argparse,json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
def main():
 p=argparse.ArgumentParser();p.add_argument('--exe',default='cs-swamp-atmosphere-20261221.exe');p.add_argument('--height',type=int,action='append');a=p.parse_args()
 base=ROOT/'output/swamp-atmosphere-20261221'/str(time.time_ns());results=[]
 for height in a.height or (850,1408):
  out=base/str(height);account=out/'account';account.mkdir(parents=True)
  (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
  env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL='',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_ATMOSPHERE_CAPTURE=out.as_posix()+'/',CS_HIDE_DEBUG='1')
  if height==850:env['CS_ATMOSPHERE_STORY_FIXTURE']='1'
  startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
  with (out/'native.log').open('w') as f:
   proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=f,stderr=f)
   try:
    deadline=time.monotonic()+110
    while time.monotonic()<deadline:
     trace=out/'checks.log';text=trace.read_text() if trace.exists() else ''
     assert 'FAIL' not in text,(out,text)
     if 'DONE atmosphere sample' in text:
      assert text.count('PASS capture')==7,text
      assert 'PASS account assets unchanged' in text,text
      for crew in (0,2):assert f'PASS authored walk animated crew {crew}' in text,text
      assert 'PASS replay resets presentation only' in text and 'PASS close releases sample sounds and overlay' in text,text
      assert text.count('PASS SFX')==7,text
      assert text.count('PASS sample BGM decoded')==3,text
      print('PASS native atmosphere',height,out,flush=True);results.append(dict(height=height,path=out.relative_to(ROOT).as_posix()));break
     assert proc.poll() is None,(out,proc.returncode)
     time.sleep(.1)
    else:raise TimeoutError((out,text))
   finally:
    if proc.poll() is None:proc.terminate()
    proc.wait(timeout=10)
 (base/'summary.json').write_text(json.dumps(results,indent=2));print(base,flush=True)
if __name__=='__main__':main()
