"""Capture the real opening from an isolated account without buying or granting."""
from pathlib import Path
import argparse, hashlib, json, os, shutil, subprocess, sys, time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'server/tools'))
from split_dump import parse
p=argparse.ArgumentParser()
p.add_argument('--height',type=int,default=1408)
p.add_argument('--exe',default='cs.hero-opening-reviewed.exe')
p.add_argument('--source',type=Path,default=ROOT/'output/castle-final-tone-demo/debug-castle-account')
p.add_argument('--keep-open',action='store_true')
a=p.parse_args()
out=ROOT/'output'/f'hero-opening-{a.height}-{time.time_ns()}';out.mkdir(parents=True)
account=out/'debug-hero-opening-account';shutil.copytree(a.source,account)
def assets(path):
    _,tables=parse(path);result={}
    for name,cols,rows in tables:
        if name=='player':
            fields=('lv','exps','gold','coin','hammer','castle','stage','own_robin','own_diana','own_maxx','own_grid32')
            result[name]=[{k:dict(zip(cols,r.split('\t')))[k] for k in fields} for r in rows]
        elif name.startswith('inventory') or name in ('hero_equip','hero_skill','hero_skill_slot','crew_slot'):
            result[name]=sorted('\t'.join(v for k,v in zip(cols,r.split('\t')) if k!='user_id') for r in rows)
        elif name=='player_flag':
            result[name]=sorted(r for r in rows if int(dict(zip(cols,r.split('\t')))['flag_kind']) in (4,5,6,7,10,14,15,17))
    return result
before=assets(account/'serverdb.dat');source_hash=hashlib.sha256((a.source/'serverdb.dat').read_bytes()).hexdigest()
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
           CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_QA_RESUME='1',CS_QA_NORMAL_ENCOUNTER='1',
           CS_QA_HERO_OPENING='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO()
if not a.keep_open:startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w',encoding='utf-8') as log:
    success=False
    proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
    try:
        end=time.monotonic()+120
        while time.monotonic()<end:
            trace=(out/'phases.log').read_text(encoding='utf-8') if (out/'phases.log').exists() else ''
            if 'FAIL' in trace:raise RuntimeError(trace)
            if 'DONE rail story review' in trace and (out/'qa-hero-weapons-ready.png').exists():break
            if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
            time.sleep(.2)
        else:raise TimeoutError(trace)
        assert 'PASS actual opening has each acquired hero weapon and exactly three total results' in trace
        assert 'PASS hero opening weapons survive MR3 roundtrip' in trace
        assert 'PASS opening reels and grid follow hunter gunner captain left to right' in trace
        assert 'PASS actual idle rear heroes stand 96 and 192 logical pixels behind unchanged captain' in trace
        from PIL import Image
        assert Image.open(out/'qa-hero-weapons-ready.png').size==(640,a.height)
        result=dict(passed=True,height=a.height,pid=proc.pid,source_unchanged=source_hash==hashlib.sha256((a.source/'serverdb.dat').read_bytes()).hexdigest(),owned_assets_unchanged=before==assets(account/'serverdb.dat'))
        assert result['source_unchanged'] and result['owned_assets_unchanged'],result
        (out/'result.json').write_text(json.dumps(result,indent=2));success=True;print(str(out),flush=True)
    finally:
        if (not a.keep_open or not success) and proc.poll() is None:proc.terminate();proc.wait(timeout=15)
