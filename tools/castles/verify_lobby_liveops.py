"""Run real native lobby input and castle menus at both requested ratios."""
from pathlib import Path
import os, subprocess, time, json, re
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'asset_library/work/lobby-liveops-20261129'
EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
events=(ROOT/'Classes/Data/LobbyLiveOps.h').read_text(encoding='utf-8-sig').split('static const Entry Events[]={',1)[1].split('};',1)[0]
EVENT_COUNT=len(re.findall(r'^\s*\{"',events,re.M))
assert '"siege"' not in events

def run(height, mode):
    dest=WORK/f'{mode}-{height}';dest.mkdir(parents=True,exist_ok=True)
    # A unique trace directory also isolates concurrent manual native reviews.
    dest=dest/time.strftime('%H%M%S');dest.mkdir(parents=True,exist_ok=True)
    trace=dest/'phases.log'
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_ASSET_AUDIT=str(dest/'loads.log'),CS_CASTLE_INTERIOR_PARTS_REVIEW='1')
    done='DONE lobby liveops review'
    if mode=='lobby':env['CS_LOBBY_LIVEOPS_REVIEW']='1'
    elif mode=='castle':
        env.update(CS_CASTLE_INTERIOR_PARTS_REVIEW='1',CS_CASTLE_TURRET_PROGRESSION_REVIEW='1')
        done='DONE turret progression menu review'
    else:
        env['CS_CASTLE_INTERIOR_PARTS_REVIEW']='1';done='DONE castle interior parts review'
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (dest/'stdout.log').open('w') as log:
        p=subprocess.Popen([str(EXE)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+240
            while time.monotonic()<deadline:
                text=trace.read_text(encoding='utf-8') if trace.exists() else ''
                assert 'FAIL' not in text,text
                if done in text:break
                assert p.poll() is None,f'Native exited: {dest}'
                time.sleep(.3)
            else:raise TimeoutError(str(dest))
        finally:
            if p.poll() is None:p.terminate()
            p.wait(timeout=10)
    if mode=='lobby':
        assert 'PASS both lobby rails render painted 64px atlases' in text
        assert text.count('PASS liveops icon opens correct detail')==EVENT_COUNT+18
        assert text.count('PASS liveops related menu navigation')==EVENT_COUNT+18
        # Verify artwork in every package popup, not merely that its atlas loaded.
        modal_top=(height+530)//2
        for entry in range(18):
            monthly=entry in (3,4)
            left=66 if monthly else 272
            upper=height-modal_top+(92 if monthly else 54)
            with Image.open(dest/f'liveops-{entry+EVENT_COUNT:02}.png') as im:
                art=im.convert('RGB').crop((left,upper,left+96,upper+96))
                colored=sum(max(p)-min(p)>45 and max(p)>85 for p in art.getdata())
                assert colored>200,(entry,height,'package art absent',colored)
    if mode=='castle':assert text.count('PASS castle drag bounds footer and fixed header')==19
    shots=list(dest.glob('*.png'))
    for shot in shots:
        with Image.open(shot) as im:assert im.size==(640,height);im.verify()
    assert 'MISSING' not in (dest/'loads.log').read_text(encoding='utf-8')
    print(f'PASS {mode} 640x{height}: {len(shots)} native captures',flush=True)
    return {'mode':mode,'size':[640,height],'captures':len(shots),'directory':str(dest.relative_to(ROOT))}

if __name__=='__main__':
    rows=[run(h,m) for h in (851,1408) for m in ('lobby','castle','rooms')]
    (WORK/'validation.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
