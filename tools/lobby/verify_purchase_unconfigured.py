"""Verify that a loopback QA server cannot grant a cash SKU without a verifier.

Creates only a new synthetic account; never contacts a store or spends money.
"""
import argparse
import json
from pathlib import Path
import re
import urllib.error
import urllib.parse
import urllib.request
import uuid
import zlib

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--base-url',required=True)
p.add_argument('--label',default='unconfigured-purchase')
p.add_argument('--expect-grant',action='store_true',help='Historical repro only; expect the unsafe old server to grant an invented receipt')
a=p.parse_args()
url=urllib.parse.urlsplit(a.base_url)
assert url.scheme=='http' and url.hostname=='127.0.0.1' and url.port and url.path in ('','/') and not url.username
assert a.label and all(c.isalnum() or c=='-' for c in a.label)
root=Path(__file__).resolve().parents[2]
out=root/'output/qa-three-hour-20261205'/a.label
out.mkdir(parents=True,exist_ok=True)
base=a.base_url.rstrip('/')


def request(path,body=None,token=None):
    headers={'Authorization':'Bearer '+token} if token else {}
    req=urllib.request.Request(base+path,data=body.encode() if body is not None else None,headers=headers)
    try:
        with urllib.request.urlopen(req,timeout=15) as reply:
            return reply.status,dict(reply.headers),reply.read().decode()
    except urllib.error.HTTPError as reply:
        return reply.code,dict(reply.headers),reply.read().decode()


def player(dump):
    lines=dump.splitlines();i=lines.index('#table\tplayer')
    return dict(zip(lines[i+1].split('\t')[1:],lines[i+3].split('\t')))


_,_,login=request('/v1/login',str(uuid.uuid4()))
owner=int(re.search(r'^#user\t(\d+)',login,re.M)[1])
token=re.search(r'^#token\t(.+)',login,re.M)[1]
raw=f'#insamdb\t1\n#schema\t11\n#user\t{owner}\n#revision\t0\n#written\t0\n\n#table\tplayer\n#cols\tuser_id\trevision\tgold\theart\tcoin\n#rows\t1\n{owner}\t0\t10000\t35\t0\n'
dump=raw+'#end\t%08x\n'%(zlib.crc32(raw.encode())&0xffffffff)
code,_,answer=request('/v1/save',dump,token)
assert code==200,(code,answer)
code,_,before=request('/v1/save',token=token)
assert code==200
order='qa-unverified-'+str(uuid.uuid4())
results=[]
for attempt in range(2):
    code,headers,answer=request('/v1/purchase',f'#platform\tandroid\n#product_id\tgrid_32\n#order_id\t{order}\n#receipt\tnot-a-store-receipt\n',token)
    (out/f'purchase-{attempt}.txt').write_text(answer,encoding='utf-8',newline='\n')
    results.append(dict(http_status=code,retry_after=headers.get('Retry-After','')))
    if a.expect_grant:
        assert code==200 and '#purchase\tgranted\n' in answer,(code,answer[:300])
    else:
        assert code==503 and headers.get('Retry-After') and '#purchase\trejected' not in answer,(code,answer[:300])
code,_,after=request('/v1/save',token=token)
assert code==200
(out/'server-after.dat').write_text(after,encoding='utf-8',newline='\n')
before_player,after_player=player(before),player(after)
if a.expect_grant:
    assert before_player['own_grid32']=='0' and after_player['own_grid32']=='1'
else:
    assert before_player==after_player,'Unconfigured verification changed account state'
result=dict(user=owner,local_only=True,real_store_transaction=False,requests=results,own_grid32=after_player['own_grid32'],wallet_and_revision_unchanged=before_player==after_player,expected_unsafe_old_grant=a.expect_grant)
(out/'summary.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
print('PASS',json.dumps(result),flush=True)
