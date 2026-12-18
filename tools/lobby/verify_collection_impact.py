"""Actual collection sources, rare-card transforms, settled pixels and grant guards."""
import argparse,os,subprocess,time
from pathlib import Path
from PIL import Image,ImageChops
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs.collection-impact.exe');args=parser.parse_args()
root=Path(__file__).resolve().parents[2]
for height in (850,1408):
    out=root/'output/collection-impact'/str(height);out.mkdir(parents=True,exist_ok=True)
    trace=out/'phases.log';trace.write_text('')
    account=out/('isolated-account-'+str(time.time_ns()));account.mkdir()
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_COLLECTION_IMPACT_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (out/'stdout.log').open('w') as log:
        process=subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+60
            while time.monotonic()<deadline:
                result=trace.read_text()
                if 'FAIL' in result:raise RuntimeError(result)
                if 'DONE collection impact review' in result:
                    assert result.count('PASS collection motion state and grant guards')==11,result
                    assert result.count('PASS collection impact capture')==7,result
                    frames={name:Image.open(out/(name+'.png')).convert('RGB') for name in ('rare-right','rare-left','rare-settled','rare-idle')}
                    width,h=frames['rare-right'].size
                    region=(int(width*.37),int(h/2-174*width/640),int(width*.64),int(h/2+54*width/640))
                    assert ImageChops.difference(frames['rare-right'].crop(region),frames['rare-left'].crop(region)).getbbox(),'Rare card must visibly shake'
                    # Isolate this card: neighbouring rewards may still have their
                    # own one-shot border highlight after their later landing.
                    settled=(int(width*.425),int(h/2-128*width/640),int(width*.575),int(h/2-4*width/640))
                    assert ImageChops.difference(frames['rare-settled'].crop(settled),frames['rare-idle'].crop(settled)).getbbox() is None,'Settled cards must stop moving'
                    print(height,result,flush=True);break
                if process.poll() is not None:raise RuntimeError('Review exited '+str(process.returncode))
                time.sleep(.1)
            else:raise RuntimeError('Timeout '+trace.read_text())
        finally:
            if process.poll() is None:process.terminate()
            process.wait(timeout=5)
