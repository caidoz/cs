"""Capture edge-margin comparisons and every menu on isolated local accounts."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import argparse, json, os, subprocess, time

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/ui-frame-review-20261220'
OUT.mkdir(parents=True,exist_ok=True)

def capture(kind,height,before=False):
    key=f'{"before" if before else "after"}-{kind}-{height}'
    dest=OUT/key;dest.mkdir(exist_ok=True)
    account=dest/'menu-qa-account';account.mkdir(exist_ok=True)
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),
        CS_HIDE_DEBUG='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
        CS_QA_SINGLE_VIEW='1',CS_ADAPTIVE_WIDTH='640',CS_ADAPTIVE_HEIGHT=str(height),
        CS_SOCIAL_REVIEW_URL='')
    if kind=='phone':env['CS_PHONE_CAPTURE_PATH']=dest.as_posix()+'/'
    else:env.update(CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_CASTLE_INTERIOR_PARTS_REVIEW='1',CS_ALL_MENU_REVIEW='1',CS_ALL_MENU_ONCE='1')
    exe=ROOT/'proj.win32/Debug.win32'/('cs.exe' if before else 'cs.safe-frame-review.exe')
    archived=OUT/'cs.before-safe-insets.exe'
    if before and archived.exists():
        exe=archived
        env['PATH']=str(ROOT/'proj.win32/Debug.win32')+os.pathsep+env.get('PATH','')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    done='DONE phone viewport captures' if kind=='phone' else 'DONE all-menu native review'
    trace=dest/('capture.log' if kind=='phone' else 'phases.log')
    trace.write_text('')
    with (dest/'native.log').open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+(240 if kind=='menus' else 100)
            while time.monotonic()<deadline:
                content=trace.read_text(encoding='utf-8',errors='replace') if trace.exists() else ''
                if '\nFAIL ' in '\n'+content:raise RuntimeError(key+': '+content[-2000:])
                if done in content:break
                if proc.poll() is not None:raise RuntimeError(f'{key}: exit {proc.returncode}')
                time.sleep(.25)
            else:raise TimeoutError(key)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=15)
    result=dict(key=key,captures=len(list(dest.glob('*.png'))),findings=[s for s in content.splitlines() if s.startswith('FINDING')])
    print(json.dumps(result),flush=True)
    return result

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--after-only',action='store_true');args=parser.parse_args()
    jobs=[('phone',h,before) for h in (851,1069,1280,1408) for before in ((False,) if args.after_only else (True,False))]
    jobs += [('menus',h,False) for h in (851,1408)]
    with ThreadPoolExecutor(max_workers=3) as pool:
        results=list(pool.map(lambda args:capture(*args),jobs))
    (OUT/'capture-manifest.json').write_text(json.dumps(dict(scope='Actual Windows rendering, isolated prepared QA accounts; not physical notch certification.',results=results),indent=2),encoding='utf-8')
