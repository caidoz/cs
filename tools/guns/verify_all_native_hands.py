"""Audit all 35 guns through every native CMF motion and capture both directions."""
from pathlib import Path
from collections import defaultdict
import json, os, re, subprocess, time
from PIL import Image, ImageOps, ImageDraw

root=Path(__file__).resolve().parents[2]
out=root/'output/item-series/runtime/all-gun-hands'/str(time.time_ns())
account=out/'isolated-account';account.mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_SOCIAL_REVIEW_URL='',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
    CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='850',CS_MERGE_REVIEW_PATH=out.as_posix()+'/',
    CS_GUN_HAND_REVIEW='1',CS_GUN_HAND_ALL_REVIEW='1')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'stdout.log').open('w') as log:
    proc=subprocess.Popen([str(root/'proj.win32/Debug.win32/cs.exe')],cwd=root/'Resources',env=env,
        startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
    try:
        end=time.monotonic()+900
        while time.monotonic()<end:
            trace=(out/'checks.log').read_text() if (out/'checks.log').exists() else ''
            if 'FAIL ' in trace:raise RuntimeError(str(out)+'\n'+trace[-2000:])
            if 'DONE all gun hand review' in trace and trace.count('PASS capture ')==70:break
            if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}: {out}')
            time.sleep(.5)
        else:raise TimeoutError(str(out))
    finally:
        if proc.poll() is None:proc.terminate()
        proc.wait(timeout=20)

expected={(gun,direction) for gun in range(35) for direction in range(2)}
exhaustive=re.findall(r'PASS exhaustive gun=(\d+) dir=(\d+) native_motions=(\d+)',trace)
assert {(int(g),int(d)) for g,d,n in exhaustive}==expected
groups=defaultdict(set);motions=defaultdict(set);contacts=0
pattern=r'GUN motion=(\d+) detail=(\d+) dir=(\d+) part=(\d+) local=([\d.-]+),([\d.-]+) hand=([\d.-]+),([\d.-]+).*zoom=([\d.-]+)'
for line in (out/'gun-hand.log').read_text().splitlines():
    match=re.fullmatch(pattern,line);assert match,line
    motion,gun,direction,part=map(int,match.groups()[:4])
    lx,ly,hx,hy,zoom=map(float,match.groups()[4:])
    assert abs(abs(hx)-abs(lx*zoom))<.01 and abs(hy-ly*zoom)<.01,line
    # Some authored poses legitimately place the hand at the actor origin.
    groups[gun,direction].add((hx,hy));motions[gun,direction].add(motion);contacts+=1
assert set(groups)==expected
assert all(len(positions)>1 for positions in groups.values())
rendered=(out/'gun-render.log').read_text().splitlines()
assert len(rendered)==contacts
assert all(line.startswith('PASS ') for line in rendered),[s for s in rendered if not s.startswith('PASS ')][:20]
for gun,direction in expected:
    with Image.open(out/f'gun-all-{gun+1:02d}-{direction}.png') as image:
        assert image.size==(640,850);image.verify()
# Reviewable native screenshots, with no gameplay pixels fabricated.
shots=sorted(out.glob('gun-all-*.png'))
for page in range(7):
    sheet=Image.new('RGB',(1280,720),'#182226');draw=ImageDraw.Draw(sheet)
    for slot,path in enumerate(shots[page*10:(page+1)*10]):
        x=(slot%5)*256;y=(slot//5)*360
        with Image.open(path) as image:sheet.paste(ImageOps.contain(image.convert('RGB'),(256,340)),(x,y+20))
        draw.text((x+4,y+3),path.stem,fill='white')
    sheet.save(out/f'contact-sheet-{page+1}.png')
summary=dict(passed=True,guns=35,directions=2,native_motions_per_direction=int(exhaustive[0][2]),
    native_gun_part_draws=contacts,captures=70,groups=[dict(gun=g+1,direction=d,
    weapon_motions=len(motions[g,d]),hand_positions=len(groups[g,d])) for g,d in sorted(expected)])
(out/'summary.json').write_text(json.dumps(summary,indent=2))
print('PASS all 35 guns / both directions / all authored native motions / actual rendered anchors and texture bounds',out,flush=True)
print(json.dumps({k:v for k,v in summary.items() if k!='groups'}),flush=True)
