"""Capture current presentation on disposable accounts for the density review."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import hashlib, json, os, subprocess, time

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/screen-density-20261227'
EXE=ROOT/'proj.win32/Debug.win32/cs.f2p-monster-contact-v20-20261227.exe'

def capture(job):
    kind,height=job
    dest=OUT/f'{kind}-{height}'
    account=dest/'menu-qa-account'
    account.mkdir(parents=True,exist_ok=True)
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
    trace=dest/('phases.log' if kind in ('menus','populated') else 'capture.log')
    trace.write_text('',encoding='utf-8')
    env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',
        CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='',
        CS_FREEZE_LOBBY_UI_MOTION='1',CS_ADAPTIVE_WIDTH='640',CS_ADAPTIVE_HEIGHT=str(height),
        CS_MERGE_REVIEW_HEIGHT=str(height),ALSOFT_DRIVERS='null')
    if kind=='populated':
        env.update(CS_ALL_MENU_REVIEW='1',CS_ALL_MENU_ONCE='1',CS_MENU_REDESIGN_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
        done='DONE bottom-menu native review'
    elif kind=='menus':
        env.update(CS_CENTERED_LOBBY_NAV_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
        done='DONE centered lobby navigation review'
    else:
        env.update(CS_PHONE_CAPTURE_PATH=dest.as_posix()+'/',CS_MERGE_REVIEW='1',CS_PHONE_MAX_CASTLE='1')
        done='DONE phone viewport captures'
    with (dest/'native.log').open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(EXE)],cwd=ROOT/'Resources',env=env,stdout=log,stderr=log)
        try:
            end=time.monotonic()+160
            while time.monotonic()<end:
                status=trace.read_text(encoding='utf-8',errors='replace')
                if 'FAIL ' in status:raise RuntimeError(status)
                if done in status:break
                if proc.poll() is not None:raise RuntimeError(f'native exit {proc.returncode}: {dest}')
                time.sleep(.2)
            else:raise TimeoutError(str(dest))
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=15)
    result=dict(kind=kind,height=height,exe=str(EXE),sha256=hashlib.sha256(EXE.read_bytes()).hexdigest(),captures=len(list(dest.glob('*.png'))),checks=status.splitlines())
    (dest/'results.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
    print(f'PASS {kind} 640x{height}: {result["captures"]} captures',flush=True)
    return result

if __name__=='__main__':
    with ThreadPoolExecutor(max_workers=3) as pool:
        results=list(pool.map(capture,[(k,h) for k in ['menus','battle'] for h in [1069,1216]]))
    (OUT/'capture-manifest.json').write_text(json.dumps(results,ensure_ascii=False,indent=2),encoding='utf-8')
