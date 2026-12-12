"""Make an explicitly named output-only long-name display fixture, preserving all other data."""
from pathlib import Path
import argparse
import hashlib
import json
import shutil
import time
import zlib

p=argparse.ArgumentParser();p.add_argument('--source',type=Path,required=True);a=p.parse_args()
root=Path(__file__).resolve().parents[2]
source=a.source.resolve();assert source.is_relative_to(root/'output')
out=root/'output/nickname'/('name-display-'+str(time.time_ns()));account=out/'account'
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
shutil.copytree(source,account)
lines=(account/'serverdb.dat').read_bytes().decode('utf-8').splitlines()
for i,line in enumerate(lines):
    if line=='#table\tplayer':
        cols=lines[i+1].split('\t')[1:];assert lines[i+2]=='#rows\t1'
        values=lines[i+3].split('\t');values[cols.index('nickname')]='가나다라마바사아자차카타파하가'
        lines[i+3]='\t'.join(values);break
else:raise AssertionError('No player row')
end=next(i for i,line in enumerate(lines) if line.startswith('#end'))
body='\n'.join(lines[:end])+'\n'
(account/'serverdb.dat').write_bytes((body+'#end\t'+format(zlib.crc32(body.encode('utf-8'))&0xffffffff,'08x')+'\n').encode('utf-8'))
(out/'fixture.json').write_text(json.dumps(dict(source=str(source),source_sha256=digest,changed_only='player.nickname',name='가나다라마바사아자차카타파하가',scope='display-only isolated save fixture, not a claimed online nickname'),ensure_ascii=False,indent=2),encoding='utf-8')
assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
print(account)
