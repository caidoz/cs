"""Publish only authored service documents, retaining previous public bytes.

Does not upload game assets, change version.txt, prune objects or read user data.
Credentials are consumed in-process and never included in reports or errors.
"""
from pathlib import Path
import argparse,hashlib,json,sys,time,urllib.request
root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/'tools/content'))
from upload_r2 import read_env,PUBLIC_WEB_FILES,CACHE_SHORT
from public_document_bytes import canonical
p=argparse.ArgumentParser();p.add_argument('--env',type=Path,default=root/'tools/content/r2.env');p.add_argument('--apply',action='store_true');a=p.parse_args()
files={name:root/'server/web'/name for name in PUBLIC_WEB_FILES}
files['terms.tsv']=root/'server/terms.tsv'
assert all(p.is_file() for p in files.values())
if not a.apply:
 print(json.dumps({'apply':False,'files':list(files),'game_assets_changed':False}));raise SystemExit(0)
import boto3
from botocore.config import Config
from botocore.exceptions import ClientError
cfg=read_env(a.env)
s3=boto3.client('s3',endpoint_url='https://'+cfg['R2_ACCOUNT_ID']+'.r2.cloudflarestorage.com',aws_access_key_id=cfg['R2_ACCESS_KEY_ID'],aws_secret_access_key=cfg['R2_SECRET_ACCESS_KEY'],region_name='auto',config=Config(retries={'max_attempts':3,'mode':'standard'}))
bucket=cfg['R2_BUCKET'];out=root/'output/public-docs'/str(time.time_ns());out.mkdir(parents=True)
report={'scope':'Authored public HTML and terms metadata only; game assets/version unchanged','public_comparison':'Cloudflare email protection decoded and CRLF normalized; origin bytes verified exactly','backup':str(out),'before':{},'after':{}}
def digest(data):return hashlib.sha256(data).hexdigest()
def public(name,bypass=True):
 url='https://cdn.bigpixel.kr/'+name+('?qa-document='+str(time.time_ns()) if bypass else '')
 req=urllib.request.Request(url,headers={'Cache-Control':'no-cache','User-Agent':'CastleSurvivor-Document-QA/1.0'})
 with urllib.request.urlopen(req,timeout=25) as response:
  assert response.status==200 and response.geturl().startswith('https://')
  return response.read(),response.headers.get('Content-Type','')
try:
 # Confirm the configured bucket is the one currently served by the public CDN.
 matching=0
 for name in files:
  try:
   obj=s3.get_object(Bucket=bucket,Key=name);body=obj['Body'].read()
   (out/name).write_bytes(body)
   report['before'][name]={'sha256':digest(body),'bytes':len(body),'content_type':obj.get('ContentType'),'cache_control':obj.get('CacheControl')}
   if name in ('terms.html','privacy.html','rates.html'):
    remote,_=public(name);matching+=canonical(remote)==canonical(body)
  except ClientError as error:
   if error.response.get('Error',{}).get('Code') not in ('NoSuchKey','404'):raise
   report['before'][name]={'missing':True}
 assert matching>=2,'Configured bucket/public CDN identity check failed'
 (out/'report.json').write_text(json.dumps(report,indent=2))
 for name,path in files.items():
  body=path.read_bytes();ctype='text/html; charset=utf-8' if name.endswith('.html') else 'text/plain; charset=utf-8'
  s3.put_object(Bucket=bucket,Key=name,Body=body,ContentType=ctype,CacheControl=CACHE_SHORT)
  assert s3.get_object(Bucket=bucket,Key=name)['Body'].read()==body
  remote,served_type=public(name);assert canonical(remote)==canonical(body),'CDN content mismatch: '+name
  report['after'][name]={'sha256':digest(body),'bytes':len(body),'public_raw_sha256':digest(remote),'content_type':served_type,'public_verified':True}
 report['passed']=True
 print('PASS six public documents published and verified; '+str(out),flush=True)
except Exception as error:
 report.update(passed=False,error_type=type(error).__name__,error_code=error.response.get('Error',{}).get('Code') if isinstance(error,ClientError) else None)
 print('Public document deployment failed; inspect safe report at '+str(out),file=sys.stderr)
 raise SystemExit(1)
finally:
 (out/'report.json').write_text(json.dumps(report,indent=2))
