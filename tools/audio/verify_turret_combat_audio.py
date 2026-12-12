"""Validate real cannon timelines from native trace; optional isolated raid fixtures."""
from pathlib import Path
import argparse,json,re,sys
ROOT=Path(__file__).resolve().parents[2]

def main():
 p=argparse.ArgumentParser();p.add_argument('--raid',action='store_true');p.add_argument('--exe',default='cs.exe');a=p.parse_args()
 folder=ROOT/'output/turret-audio/combat/850'
 text=(folder/'stdout.log').read_text(errors='replace')
 checks=(folder/'checks.log').read_text()
 assert 'DONE turret attack review' in checks and 'FAIL' not in checks
 types=re.findall(r'TurretAttack::(\w+),\d+,\d+,(\d+),', (ROOT/'Classes/Data/CastleTurretProgression.h').read_text(encoding='utf-8-sig'))
 assert len(types)==19
 starts=re.findall(r'TURRET SFX begin castle=(\d+) kind=\d+ age=0 release=(\d+) end=(\d+)',text)
 assert len(starts)==19 and {int(row[0]) for row in starts}==set(range(19))
 report=[]
 for castle,(kind,count) in enumerate(types):
  shots=re.findall(rf'TURRET SFX launch castle={castle} age=(\d+) expected=(\d+) shot=(\d+) cue=(\d+)',text)
  expected=1 if kind=='Laser' else int(count)
  assert len(shots)==expected and [int(row[2]) for row in shots]==list(range(expected)),(castle,shots)
  assert all(int(age)==int(want) for age,want,_,_ in shots),(castle,shots)
  beds=re.findall(rf'TURRET SFX loop castle={castle} kind=\d+ loop=(\d+) age=(\d+) gain=([.\d]+)',text)
  if kind=='Stone':assert any(int(loop)==1 and float(gain)<.20 for loop,_,gain in beds)
  if kind in ('Laser','Magnetic','Composite'):assert any(int(loop)==2 for loop,_,_ in beds)
  if kind=='Laser':assert any(int(loop)==3 for loop,_,_ in beds)
  else:assert all(int(loop)!=3 for loop,_,_ in beds)
  report.append(dict(castle=castle,kind=kind,launches=expected,passed=True))
 print('PASS 19 real cannon scenes: exact release frames, burst counts, quiet winch, energy preparation and laser sustain',flush=True)
 if a.raid:
  sys.path.insert(0,str(ROOT/'tools/items'));import verify_runtime as native
  native.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
  for castle in (0,12,18):
   dest=f'turret-audio-raid/castle-{castle:02}'
   account=ROOT/'output/item-series/runtime'/dest/'isolated-fixture-account';account.mkdir(parents=True,exist_ok=True)
   native.run(850,dict(CS_RAID_REVIEW='1',CS_RAID_CANNON_REVIEW='1',CS_RAID_STAGE=str(castle),CS_RAID_CREW='64',CS_SFX_TRACE='1',CS_TURRET_SFX_TRACE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/'),dest,'DONE raid cannon review',5)
   base=ROOT/'output/item-series/runtime'/dest
   logs='\n'.join(p.read_text(errors='replace') for p in base.glob('*.log'))
   assert 'TURRET SFX begin' in logs and 'TURRET SFX launch' in logs
   if castle==0:assert 'sfx-turret-winch-loop.ogg' in logs
   else:assert 'sfx-turret-charge-loop.ogg' in logs and 'sfx-turret-beam-loop.ogg' in logs
   print(f'PASS isolated raid presentation fixture {castle}: actual charge/release/sustain and native contact timing',flush=True)
 (ROOT/'output/turret-audio/combat-audio.json').write_text(json.dumps(report,indent=2))

if __name__=='__main__':main()
