"""Isolated damage fixture; actual Core repair controls, not a live defense feed."""
import argparse,os,subprocess,time
from pathlib import Path
from PIL import Image

p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');p.add_argument('--crash',action='store_true');p.add_argument('--label',default='qa-current');a=p.parse_args()
root=Path(__file__).resolve().parents[2]
for height in [850,1408]:
    out=root/f'output/castle-damage/{a.label}-{height}';out.mkdir(parents=True,exist_ok=True)
    account=out/('account-'+str(time.time_ns()));account.mkdir()
    trace=out/'phases.log';trace.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_DAMAGE_REVIEW='1',
               CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
    if a.crash:env['CS_REPAIR_CRASH']='1'
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (out/'run.log').open('w') as stream:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=stream,stderr=stream)
        try:
            deadline=time.monotonic()+100
            while time.monotonic()<deadline:
                text=trace.read_text()
                if 'FAIL' in text:raise RuntimeError(text)
                if ('DONE repair claim checkpoint' if a.crash else 'DONE castle damage review') in text:
                    assert text.count('PASS damage capture')==(3 if a.crash else 6),text
                    for name in (['damaged-lobby','repair-popup','repair-shortage'] if a.crash else ['damaged-lobby','repair-popup','repair-shortage','repair-progress','repair-lobby-progress','repaired-lobby']):
                        with Image.open(out/(name+'.png')) as image:assert image.size==(640,height)
                    print(height,text,flush=True);break
                if proc.poll() is not None:raise RuntimeError(f'Native process exited {proc.returncode}')
                time.sleep(.2)
            else:raise TimeoutError(text)
        finally:
            if proc.poll() is None:
                if not a.crash:time.sleep(3)
                proc.terminate()
            proc.wait(timeout=10)
    if a.crash:
        (out/'claim-checks.log').write_text(trace.read_text());trace.write_text('');env['CS_REPAIR_RELOAD']='1'
        with (out/'reload.log').open('w') as stream:
            proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=stream,stderr=stream)
            try:
                deadline=time.monotonic()+100
                while time.monotonic()<deadline:
                    text=trace.read_text()
                    if 'FAIL' in text:raise RuntimeError(text)
                    if 'DONE repair restart review' in text:print(height,text,flush=True);break
                    if proc.poll() is not None:raise RuntimeError('Reload process exited')
                    time.sleep(.1)
                else:raise TimeoutError(text)
            finally:
                if proc.poll() is None:proc.terminate()
                proc.wait(timeout=10)
