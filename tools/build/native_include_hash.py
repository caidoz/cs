"""Hash native include contents so MSBuild cannot reuse an untracked stale .inc."""
from pathlib import Path
import argparse,hashlib,os
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
source=a.root.resolve();output=a.output.resolve()
assert source.is_dir() and source.is_relative_to(ROOT) and output.is_relative_to(ROOT)
files=sorted((f for f in source.rglob('*') if f.is_file() and f.suffix.lower() in ('.h','.inc')),key=lambda f:f.relative_to(source).as_posix())
assert files,'No native includes found'
h=hashlib.sha256()
for f in files:
 h.update(f.relative_to(source).as_posix().encode('utf8')+b'\0');h.update(hashlib.sha256(f.read_bytes()).digest())
value=h.hexdigest()+'\n';output.parent.mkdir(parents=True,exist_ok=True)
if not output.exists() or output.read_text(encoding='ascii')!=value:
 temp=output.with_suffix(output.suffix+'.tmp');temp.write_text(value,encoding='ascii',newline='\n');os.replace(temp,output)
print(f'Native include content revision {h.hexdigest()} ({len(files)} files)')
