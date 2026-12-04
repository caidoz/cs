"""Native review of shared popup bounds / pixel border and frameless lobby art."""
from pathlib import Path
import os, subprocess, time, json, importlib.util, argparse, hashlib
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'asset_library/work/retro-ui-20261129'
EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
BUTTONS=False

def popups(height):
    dest=WORK/f'popups-{height}'/time.strftime('%H%M%S');dest.mkdir(parents=True,exist_ok=True)
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_CASTLE_INTERIOR_PARTS_REVIEW='1',CS_RETRO_UI_REVIEW='1')
    if BUTTONS:env['CS_RAISED_BUTTON_GALLERY']='1'
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (dest/'stdout.log').open('w') as log:
        p=subprocess.Popen([str(EXE)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+180
            while time.monotonic()<deadline:
                trace=dest/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
                assert 'FAIL' not in text,text
                if 'DONE retro UI review' in text:break
                assert p.poll() is None,str(dest)
                time.sleep(.3)
            else:raise TimeoutError(str(dest))
        finally:
            if p.poll() is None:p.terminate()
            p.wait(timeout=10)
    assert text.count('PASS retro UI capture')==(15 if BUTTONS else 14)
    # Fixed 1:1.33 reference height, centered between the resource bar and nav.
    popup_height=int(640*1.33)-166
    top=height-(height-74+92+popup_height)//2
    for view in range(1,14):
        if view in (3,8,11):continue  # Preparation/detail/comparison are dedicated views.
        with Image.open(dest/f'retro-{view:02}.png') as im:
            im=im.convert('RGB');assert im.size==(640,height)
            for y in (top+120,top+popup_height//2,top+popup_height-30):
                assert im.getpixel((16,y))==(167,175,184),(view,height,y,im.getpixel((16,y)))
                assert im.getpixel((623,y))==(102,113,126),(view,height,y,im.getpixel((623,y)))
    print(f'PASS 10 simple popup types retain reference height at 640x{height}',flush=True)
    return str(dest.relative_to(ROOT))

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe');parser.add_argument('--buttons',action='store_true');parser.add_argument('--popups-only',action='store_true');args=parser.parse_args();EXE=(ROOT/args.exe).resolve();BUTTONS=args.buttons
    rows=[popups(h) for h in (851,1408)]
    spec=importlib.util.spec_from_file_location('liveops',ROOT/'tools/castles/verify_lobby_liveops.py')
    liveops=importlib.util.module_from_spec(spec);spec.loader.exec_module(liveops)
    liveops.EXE=EXE;liveops.WORK=WORK
    reviews=[] if args.popups_only else [liveops.run(h,m) for h in (851,1408) for m in ('lobby','castle','rooms')]
    (WORK/('popup-validation.json' if args.popups_only else 'validation.json')).write_text(json.dumps({'exe':str(EXE),'sha256':hashlib.sha256(EXE.read_bytes()).hexdigest(),'popup_reviews':rows,'other_reviews':reviews},indent=2),encoding='utf-8')
