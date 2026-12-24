"""Freeze the authorized checkpoint and exact tested build inputs; never refresh a baseline."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import argparse, hashlib, json, subprocess

ROOT=Path(__file__).resolve().parents[2]
BASEOUT=ROOT/'output/menu-redesign-20261224'
OUT=BASEOUT
CHECKPOINT='9281743b'
ALLOW=ROOT/'content/menu-redesign-v2-20261224/allowed-runtime-files.json'
p=argparse.ArgumentParser();p.add_argument('--begin',action='store_true');p.add_argument('--exe');p.add_argument('--revision',default='final');p.add_argument('--output');a=p.parse_args()
if a.output:OUT=ROOT/a.output
OUT.mkdir(parents=True,exist_ok=True)

def digest(data):return hashlib.sha256(data).hexdigest()
def inventory():
 files=sorted(x for x in (ROOT/'Classes').rglob('*') if x.is_file())
 files += [ROOT/'content/runtime-assets.json',ROOT/'Resources/manifest.tsv']
 catalog=json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf-8'))
 files += [ROOT/'Resources'/x['target'] for x in catalog['assets']]
 return {x.relative_to(ROOT).as_posix():digest(x.read_bytes()) for x in files}

baseline=BASEOUT/'checkpoint-9281743b-baseline-verified-raw.json'
if not baseline.exists():
 # User explicitly requested a branch/commit before further work. Derive from that
 # immutable commit, with Git's checkout filters; do not relabel current files as baseline.
 paths=subprocess.check_output(['git','ls-tree','-r','--name-only',CHECKPOINT,'--','Classes','content/runtime-assets.json'],cwd=ROOT).decode().splitlines()
 original_raw=json.loads((BASEOUT/'scope-baseline.json').read_text())['files']
 def original(name):
  blob=subprocess.check_output(['git','show',CHECKPOINT+':'+name],cwd=ROOT)
  filtered=subprocess.check_output(['git','cat-file','--filters',CHECKPOINT+':'+name],cwd=ROOT)
  # Git stores LF and may suggest CRLF even for files that were already LF in
  # the user's workspace. Preserve the recorded raw representation when it
  # represents exactly the committed content; no current edited file is read.
  variants=[blob,filtered]
  if b'\0' not in blob:variants += [blob.replace(b'\r\n',b'\n'),blob.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n')]
  matched=next((digest(v) for v in variants if digest(v)==original_raw.get(name)),None)
  # Some originals contain a mixture of LF and CRLF. Their exact old raw hash
  # remains authoritative only when it still matches AND their normalized
  # content is identical to the immutable checkpoint blob. This does not
  # authorize an edited current file or invent a new expected hash.
  existing=(ROOT/name).read_bytes() if (ROOT/name).exists() else b''
  if digest(existing)==original_raw.get(name) and existing.replace(b'\r\n',b'\n')==blob.replace(b'\r\n',b'\n'):
   matched=original_raw[name]
  return name,matched or digest(filtered)
 with ThreadPoolExecutor(max_workers=4) as pool:files=dict(pool.map(original,paths))
 baseline.write_text(json.dumps(dict(checkpoint=CHECKPOINT,source='immutable user-requested checkpoint; original pre-checkpoint baseline is retained separately',files=files),indent=2),encoding='utf-8')
cmd=['python','tools/build/check_release_scope.py','--baseline',str(baseline)]
for name in json.loads(ALLOW.read_text()):cmd+=['--allow',name]
subprocess.run(cmd,cwd=ROOT,check=True)
now=inventory();began=OUT/(a.revision+'-inputs-before-build.json')
if a.begin:
 if began.exists():raise SystemExit('Build input freeze already exists; keep it and use a new explicitly named review revision')
 began.write_text(json.dumps(dict(checkpoint=CHECKPOINT,files=now),indent=2),encoding='utf-8')
 print('Frozen final inputs',len(now),flush=True)
else:
 old=json.loads(began.read_text())['files']
 changed=[x for x in sorted(old.keys()|now.keys()) if old.get(x)!=now.get(x)]
 if changed:raise SystemExit('Inputs changed after build freeze: '+', '.join(changed))
 if not a.exe:raise SystemExit('--exe is required for final freeze')
 exe=ROOT/'proj.win32/Debug.win32'/a.exe
 result=dict(checkpoint=CHECKPOINT,executable=exe.relative_to(ROOT).as_posix(),exe_sha256=digest(exe.read_bytes()),files=now)
 (OUT/'tested-build-final.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
 print('PASS frozen build and unchanged inputs:',result['exe_sha256'],flush=True)
