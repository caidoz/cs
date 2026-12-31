"""Verify UI-only changes on disposable accounts with actual native Core input."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import argparse,hashlib,json,os,subprocess,time
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/ui-polish-20261228'
EXE=ROOT/'proj.win32/Debug.win32/cs-ui-polish-20261228.exe'
def verify(height):
    dest=OUT/f'core-{height}'
    account=dest/('account-'+str(time.time_ns()));account.mkdir(parents=True,exist_ok=True)
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
    trace=dest/'interaction.log';trace.write_text('',encoding='utf-8')
    env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',
        CS_PHONE_CAPTURE_PATH=dest.as_posix()+'/',CS_UI_POLISH_REVIEW='1',
        CS_MERGE_REVIEW_HEIGHT=str(height),CS_ADAPTIVE_WIDTH='640',
        CS_ADAPTIVE_HEIGHT=str(height),CS_FREEZE_LOBBY_UI_MOTION='1',CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='')
    if args.button_colors:env['CS_BUTTON_COLOR_REVIEW_PATH']=dest.as_posix()+'/'
    if getattr(args,'hero_unlock_status',False):env['CS_HERO_UNLOCK_STATUS_REVIEW']='1'
    with (dest/'native.log').open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(EXE)],cwd=ROOT/'Resources',env=env,stdout=log,stderr=log)
        try:
            end=time.monotonic()+140
            while time.monotonic()<end:
                status=trace.read_text(encoding='utf-8',errors='replace')
                if 'FAIL ' in status:raise RuntimeError(status)
                if 'DONE UI polish native Core review' in status and (dest/'entry-preparation.png').exists():
                    try:
                        with Image.open(dest/'entry-preparation.png') as frame:frame.verify()
                    except (OSError,ValueError):pass
                    else:break
                if proc.poll() is not None:raise RuntimeError(f'exit {proc.returncode}: {dest}')
                time.sleep(.2)
            else:raise TimeoutError(status)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=15)
    for path in dest.glob('*.png'):
        with Image.open(path) as im:assert im.size==(640,height),(path,im.size)
    result=dict(height=height,passed=True,checks=status.splitlines())
    (dest/'results.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(f'PASS native Core UI: 640x{height}',flush=True)
    return result
if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--height',type=int,choices=[1069,1408])
    parser.add_argument('--exe',default='cs-ui-polish-20261228.exe')
    parser.add_argument('--output',default='output/ui-polish-20261228')
    parser.add_argument('--hero-unlock-status',action='store_true')
    parser.add_argument('--button-colors',action='store_true');args=parser.parse_args()
    EXE=ROOT/'proj.win32/Debug.win32'/args.exe;OUT=ROOT/args.output
    heights=[args.height] if args.height else [1069,1408]
    with ThreadPoolExecutor(max_workers=2) as pool:results=list(pool.map(verify,heights))
    results=[json.loads((OUT/f'core-{h}'/'results.json').read_text()) for h in [1069,1408] if (OUT/f'core-{h}'/'results.json').exists()]
    protected=json.loads((ROOT/'output/ui-polish-20261228/protected-before.json').read_text())
    changed=[p for p,h in protected.items() if not Path(p).is_file() or hashlib.sha256(Path(p).read_bytes()).hexdigest()!=h]
    assert not changed,changed
    manifest=dict(passed=True,exe=str(EXE),sha256=hashlib.sha256(EXE.read_bytes()).hexdigest(),protectedFilesUnchanged=len(protected),results=results)
    (OUT/'verification.json').write_text(json.dumps(manifest,indent=2),encoding='utf-8')
    print(f'PASS {len(protected)} protected background/art/model inputs unchanged')
