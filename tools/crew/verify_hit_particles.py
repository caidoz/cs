"""Prove that real contact particles change pixels in the battle framebuffer."""
from pathlib import Path
import argparse, os, re, subprocess, time
from PIL import Image, ImageChops

ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser()
parser.add_argument('--exe',default='proj.win32/Debug.win32/cs_hit_particles.exe')
parser.add_argument('--height',type=int,default=1408)
parser.add_argument('--label',default='fixed')
parser.add_argument('--guard',action='store_true')
parser.add_argument('--skill',type=int,default=80)
args=parser.parse_args()
out=ROOT/f'output/hit-particle-visibility/{args.label}{"-guard" if args.guard else ""}-{args.height}'
out.mkdir(parents=True,exist_ok=True)
account=out/'isolated-account';account.mkdir(exist_ok=True)
trace=out/'checks.log';trace.write_text('')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(args.height),
 CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_CREW_SKILL_SAMPLE='hero',
 CS_COMBAT_FX_REVIEW='1',CS_HIT_PARTICLE_REVIEW='1')
env['CS_HIT_PARTICLE_SKILL']=str(args.skill)
if args.guard:env['CS_HIT_PARTICLE_GUARD_REVIEW']='1'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'stdout.log').open('w') as log:
    p=subprocess.Popen([str((ROOT/args.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
    try:
        deadline=time.monotonic()+60
        while time.monotonic()<deadline:
            text=trace.read_text(encoding='utf-8')
            assert 'FAIL' not in text,text
            if 'DONE hit particle visibility review' in text:break
            assert p.poll() is None,p.returncode
            time.sleep(.2)
        else:raise RuntimeError('Particle review timeout')
    finally:
        if p.poll() is None:p.terminate()
        p.wait(timeout=5)
on=Image.open(out/'particles-on.png').convert('RGB')
off=Image.open(out/'particles-off.png').convert('RGB')
assert on.size==off.size==(640,args.height)
diff=ImageChops.difference(on,off)
diff.save(out/'particle-difference.png')
match=re.search(r'PARTICLE_FRAME x=([\d.]+) y=([\d.]+)',text)
assert match,text
x,y=map(float,match.groups());cy=args.height-y
region=(max(0,int(x-110)),max(0,int(cy-110)),min(640,int(x+110)),min(args.height,int(cy+110)))
changed=sum(max(pixel)>12 for pixel in diff.crop(region).get_flattened_data())
print(text.strip())
print(f'PARTICLE_PIXELS {changed} bounds={diff.getbbox()}',flush=True)
assert changed>=600,f'Invisible or unreadable hit particles: {changed} changed pixels'
assert 'PASS hitstop holds actor clock while particles advance' in text,text
if args.guard:assert 'PASS guard-only real counterattack emits hit particles' in text
print(f'PASS {args.height}: frozen real contact produces visible particle pixels',flush=True)
