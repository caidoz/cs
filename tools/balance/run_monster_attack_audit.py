"""Six prepared encounters; actual native Core turns, screenshots and shared HP proof."""
import argparse
import json
import os
import re
from pathlib import Path
import subprocess
import time
ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser()
parser.add_argument('--exe',default='proj.win32/Debug.win32/cs.f2p-monster-audit.exe')
parser.add_argument('--fogra',action='store_true')
parser.add_argument('--hp-bars',action='store_true')
parser.add_argument('--boss-camera',action='store_true')
parser.add_argument('--height',type=int,default=850)
parser.add_argument('--counter-turn',type=int,default=0)
parser.add_argument('--contact-box',action='store_true')
parser.add_argument('--case',type=int,choices=range(6))
args=parser.parse_args()
out=ROOT/'output'/('monster-attack-audit-'+str(time.time_ns()))
(out/'account').mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(args.height),CS_MERGE_REVIEW_PATH=out.as_posix()+'/',
           CS_CREW_SKILL_SAMPLE='hero',CS_QA_MONSTER_ATTACK_AUDIT='1',CS_DEBUG_LOCAL_SAVE='1',
           CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1')
env['ALSOFT_DRIVERS']='null'
if args.fogra:env['CS_QA_FOGRA_REVIEW']='1'
if args.hp_bars:env['CS_QA_HP_BAR_REVIEW']='1'
if args.boss_camera:env['CS_QA_BOSS_CAMERA_REVIEW']='1'
env['CS_QA_MONSTER_COUNTER_TURN']=str(args.counter_turn)
if args.contact_box:env['CS_QA_FOGRA_CONTACT_REVIEW']='1'
if args.case is not None:env['CS_QA_MONSTER_ATTACK_CASE']=str(args.case)
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'stdout.log').open('w',encoding='utf-8') as log:
    proc=subprocess.Popen([str(ROOT/args.exe)],cwd=ROOT/'Resources',
                          env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
    try:
        deadline=time.monotonic()+550
        while time.monotonic()<deadline:
            path=out/'checks.log';trace=path.read_text(encoding='utf-8') if path.exists() else ''
            if 'FAIL' in trace:raise RuntimeError(trace[-3500:])
            if 'DONE actual monster attack audit' in trace:
                time.sleep(2)
                rows=[line for line in trace.splitlines() if line.startswith('MONSTER_AUDIT_RESULT')]
                expected=6-(args.case or 0)
                assert len(rows)==expected
                result=dict(scope='Prepared Windows Debug fixtures, real Core attacks and native counter timelines; not natural F2P timing or physical-device certification',results=rows)
                (out/'summary.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
                if args.boss_camera:
                    assert 'PASS boss body fully framed at unchanged scale' in trace and 'PASS camera restores exactly' in trace
                if args.hp_bars:
                    bars=[dict(zip(('shadow','left','top','width','height','body','gap'),map(float,m))) for m in re.findall(r'HP_BAR shadow=(-?\d+) left=(-?\d+) top=(-?\d+) width=(\d+) height=(\d+) body=(-?[\d.]+) gap=(-?[\d.]+)',trace)]
                    assert bars and all(b['left']==b['shadow']-24 and b['width']==48 and b['height']==8 and 7<=b['gap']<=8.001 for b in bars),bars
                    assert len({round(b['body']) for b in bars})>=2,'Each actor needs its own drawn body top'
                    (out/'hp-bar-proof.json').write_text(json.dumps(dict(passed=True,bars=bars),indent=2),encoding='utf-8')
                if args.fogra:
                    profiles=[dict(frames=int(m[0]),emitted=int(m[1]),mask=int(m[2]),targets=int(m[3]),zoom=float(m[4])) for m in re.findall(r'FOGRA native frames=(\d+).*?emitted=(\d+) mask=(\d+) targets=(\d+).*?zoom=([\d.]+)',trace)]
                    (out/'fogra-proof.json').write_text(json.dumps(profiles,indent=2),encoding='utf-8')
                    assert len(profiles)==expected and all(abs(p['zoom']-(1.5 if n in (1,2,5) else 1.2))<.0001 for n,p in enumerate(profiles,start=args.case or 0)),profiles
                    pattern=args.counter_turn%3;expected_shots=(0,12,36)[pattern];expected_mask=(1,1,2)[pattern]
                    assert all(p['emitted']==expected_shots and p['mask']==expected_mask and p['targets']>0 for p in profiles),profiles
                    if pattern==0:assert all((out/f'fogra-{n}-overhead-laser.png').exists() for n in range(args.case or 0,6))
                    else:assert all((out/f'fogra-{n}-satellite-fire.png').exists() for n in range(args.case or 0,6))
                print(json.dumps(result),flush=True);break
            assert proc.poll() is None,proc.returncode
            time.sleep(.25)
        else:raise TimeoutError(trace[-1500:])
    finally:
        if proc.poll() is None:proc.terminate()
        proc.wait(timeout=10)
