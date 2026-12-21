"""Validate and atomically update a local server release-switch file."""
from pathlib import Path
import argparse
import json
import os
import tempfile

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser()
p.add_argument('--file',type=Path,default=ROOT/'server/features.json')
for name in ('pvp','shooter','social'):
    p.add_argument('--'+name,choices=('on','off'))
p.add_argument('--product',action='append',default=[],help='Exact store SKU:feature[,feature]; known features only')
p.add_argument('--dry-run',action='store_true')
a=p.parse_args()
config=json.loads(a.file.read_text(encoding='utf-8'))
keys={'pvp','castle_shooter','social_friends'}
assert config.get('schema')==1 and set(config)==keys|{'schema','product_features'}
assert all(type(config[k]) is bool for k in keys)
assert isinstance(config['product_features'],dict) and len(config['product_features'])<=128
for option,key in [('pvp','pvp'),('shooter','castle_shooter'),('social','social_friends')]:
    value=getattr(a,option)
    if value is not None:config[key]=value=='on'
for rule in a.product:
    sku,features=rule.split(':',1)
    config['product_features'][sku]=features.split(',')
for sku,features in config['product_features'].items():
    assert isinstance(sku,str) and 0<len(sku)<=96 and isinstance(features,list) and 0<len(features)<=3
    assert all(isinstance(f,str) and f in keys for f in features)
assert len(config['product_features'])<=128
body=json.dumps(config,ensure_ascii=False,indent=2)+'\n'
if not a.dry_run:
    fd,name=tempfile.mkstemp(prefix=a.file.name+'.',suffix='.next',dir=a.file.resolve().parent)
    try:
        with os.fdopen(fd,'w',encoding='utf-8',newline='\n') as f:
            f.write(body);f.flush();os.fsync(f.fileno())
        os.replace(name,a.file.resolve())
    finally:
        if os.path.exists(name):os.unlink(name)
print(body,end='')
