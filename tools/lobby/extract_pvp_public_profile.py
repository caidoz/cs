from pathlib import Path
import argparse,hashlib,json,re
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
p=argparse.ArgumentParser();p.add_argument('--source',type=Path,default=root/'output/rail-story/pvp-play-auto5h-policy-fixed-1408/run-1796588454769695200/phases.log');a=p.parse_args()
source=a.source.resolve();lines=source.read_text().splitlines()
captures=[];turn=0
for i,line in enumerate(lines):
 m=re.search(r'OBS PVP stable turn=(\d+)',line)
 if m:turn=int(m[1])
 if line.startswith('OBS PVP stalled player run '):
  block=lines[i:i+4];assert all(line.startswith('OBS PVP stalled ') for line in block)
  captures.append((turn,block))
turn,block=captures[-1]
dest=out/'pvp-chip-public-profile.txt'
prior=out/'pvp-chip-public-profile-initial-turn10.txt'
if not prior.exists():prior.write_bytes(dest.read_bytes())
text=f'turn\t{turn}\n'
for line in block:
 m=re.match(r'OBS PVP stalled (player|opponent) (run|stats) (.*)',line);assert m
 text+=f'{m[1]}-{m[2]}\t{m[3]}\n'
dest.write_text(text)
(out/'pvp-chip-public-profile.json').write_text(json.dumps(dict(source=str(source.relative_to(root)),source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),turn=turn,profile_sha256=hashlib.sha256(dest.read_bytes()).hexdigest(),scope='Last actual captured public board/Stats; derived siege guard must be restored from the opposite public board. Fixture is not normal acquisition or a completed match.'),indent=2))
print('PASS actual final stalled profile turn',turn)
