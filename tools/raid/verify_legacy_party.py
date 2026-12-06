"""Native BR2/BR5/BR6 compatibility: keep saved party without granting ownership.

Only isolated copies are edited. This is a synthetic version-compatibility
fixture, never normal acquisition, raid victory or balance evidence.
"""
import argparse,hashlib,json,os,shutil,subprocess,time
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa3h.legacy.exe');p.add_argument('--source',type=Path,required=True);p.add_argument('--seed-save',type=Path,required=True);a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.source.resolve();seed=a.seed_save.resolve();assert source.is_relative_to(root/'output') and seed.is_relative_to(root/'output');digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest();lines=seed.read_text(encoding='utf-8').splitlines();assert lines[0]=='BR7' and lines[2]=='7'
for height in [850,1408]:
 for version,removed in [('BR2',{2,3,4}),('BR5',{2,4}),('BR6',{2})]:
  out=root/'output/raid-legacy'/f'{version}-{height}'/('run-'+str(time.time_ns()));account=out/('debug-legacy-raid-'+version);shutil.copytree(source,account)
  converted=[version]+[line for i,line in enumerate(lines[1:],1) if i not in removed]
  (account/'boss_raid.sav').write_text('\n'.join(converted)+'\n',encoding='utf-8')
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_RESUME='1',CS_QA_RAID_PARTY='1',CS_QA_RAID_LEGACY=version,CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
  startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
  with (out/'native.log').open('w',encoding='utf-8') as log:
   proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
   try:
    end=time.monotonic()+180
    while time.monotonic()<end:
     trace=out/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
     if 'FAIL' in text:raise RuntimeError(str(out)+'\n'+text)
     if 'DONE rail story review' in text:
      assert 'PASS legacy raid retains three saved battle heroes' in text and 'PASS legacy resume grants no account heroes equipment or rewards' in text and 'PASS legacy raid suspension and Core resume preserve grandfathered party and elapsed combat' in text,text
      saved=(account/'boss_raid.sav').read_text(encoding='utf-8').splitlines();assert saved[0]=='BR7' and saved[2]=='7'
      (out/'summary.json').write_text(json.dumps(dict(version=version,height=height,synthetic_legacy_fixture=True,grants=False,three_saved_heroes_preserved=True,resaved_BR7_mask=7,source_sha256=digest),indent=2),encoding='utf-8');print('PASS actual legacy party',version,height,out,flush=True);break
     if proc.poll() is not None:raise RuntimeError('Native exit '+str(proc.returncode))
     time.sleep(.1)
    else:raise TimeoutError(text)
   finally:
    if proc.poll() is None:proc.terminate()
    proc.wait(timeout=10)
    assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
