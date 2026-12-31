"""Native five-pass artwork, two-column catalog, real drag/back and asset checks."""
from pathlib import Path
import argparse, hashlib, json, os, subprocess, time
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',required=True)
p.add_argument('--height',type=int,default=1408)
p.add_argument('--before',action='store_true')
p.add_argument('--label',default='')
a=p.parse_args()
assert all(c.isalnum() or c=='-' for c in a.label)
out=ROOT/'output/shop-pass-banners-20261225'/((a.label+'-' if a.label else '')+('before' if a.before else 'after')+f'-{a.height}')
out.mkdir(parents=True,exist_ok=False)
account=out/'account';account.mkdir()
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
env.update(CS_SHOP_STOREFRONT_REVIEW='1',CS_SHOP_PASS_BANNER_REVIEW='1',
           CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
           CS_DEBUG_LOCAL_SAVE='1',CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL='',
           CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_HIDE_DEBUG='1',ALSOFT_DRIVERS='null')
if a.before:env['CS_SHOP_PASS_BANNER_BEFORE']='1'
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
exe=ROOT/'proj.win32/Debug.win32'/a.exe
with (out/'native.log').open('w',encoding='utf-8') as log:
    proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
    try:
        deadline=time.monotonic()+300
        while time.monotonic()<deadline:
            trace=out/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
            assert 'FAIL' not in text,text
            if 'DONE pass banners and two-column shop review' in text:
                shots=list(out.glob('*.png'));assert len(shots)==15,shots
                for shot in shots:
                    with Image.open(shot) as im:assert im.size==(640,a.height);im.verify()
                assert text.count('PASS full authored reward list remains reachable')==5,text
                assert text.count('PASS real Core drag scrolls rewards without claiming')==5,text
                if not a.before:assert text.count('PASS selected new banner is rendered with native three-to-one aspect')==5,text
                result=dict(passed=True,before=a.before,height=a.height,captures=len(shots),
                            exe_sha256=hashlib.sha256(exe.read_bytes()).hexdigest(),checks=text.splitlines())
                (out/'results.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
                print('PASS native five-pass / two-column review',out,flush=True)
                break
            assert proc.poll() is None,f'Native exit {proc.returncode}: {out}'
            time.sleep(.2)
        else:raise TimeoutError(str(out)+'\n'+text)
    finally:
        if proc.poll() is None:proc.terminate()
        proc.wait(timeout=20)
