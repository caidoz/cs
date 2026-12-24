"""Native lobby release -> one detail -> one back, including full reward scroll."""
from pathlib import Path
import argparse,subprocess,os,time,json
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/shop-single-page-20261222'

def main():
    p=argparse.ArgumentParser();p.add_argument('--before',action='store_true');p.add_argument('--height',type=int,default=850);a=p.parse_args()
    tag='before' if a.before else 'after';folder=OUT/f'native-{tag}-{a.height}';folder.mkdir(exist_ok=True);account=folder/'account';account.mkdir(exist_ok=True)
    trace=folder/'phases.log';trace.unlink(missing_ok=True)
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_SHOP_SINGLE_REVIEW='1',CS_CASTLE_REVIEW_PATH=folder.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='')
    if a.before:env['CS_SHOP_SINGLE_BEFORE']='1'
    exe=ROOT/'proj.win32/Debug.win32'/f'cs-shop-single-{tag}-20261222.frozen.exe'
    si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
    with (folder/'native.log').open('w') as log:
        proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
        try:
            end=time.monotonic()+180
            while time.monotonic()<end:
                text=trace.read_text(encoding='utf-8') if trace.exists() else ''
                assert 'FAIL' not in text,text
                if 'DONE shop single page review' in text:
                    if not a.before:
                        assert text.count('PASS one lobby release opens one live detail')==6,text
                        assert text.count('PASS only one back action is registered')==6,text
                        assert text.count('PASS one back returns directly to lobby')==6,text
                        assert text.count('PASS monthly scroll reaches day thirty')==2,text
                        assert text.count('PASS pass scroll reaches its final authored reward tier')==3,text
                        assert text.count('PASS preview and scrolling preserve owned assets and receipts')==6,text
                        assert 'PASS catalog back restores product list and scroll' in text,text
                        assert 'PASS catalog exit preserves account and returns to lobby' in text,text
                    shots=list(folder.glob('detail-*.png'));assert len(shots)==(1 if a.before else 11),shots
                    if not a.before:assert (folder/'catalog-restored.png').is_file()
                    for shot in shots:
                        with Image.open(shot) as im:assert im.size==(640,a.height)
                    (folder/'summary.json').write_text(json.dumps({'passed':True,'before':a.before,'height':a.height,'screenshots':len(shots),'checks':text.splitlines()},ensure_ascii=False,indent=2),encoding='utf-8')
                    print('PASS',tag,a.height,folder,flush=True);return
                assert proc.poll() is None,f'Native exit {proc.returncode}: {folder}'
                time.sleep(.2)
            raise TimeoutError(folder)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=30)

if __name__=='__main__':main()
