"""Read-only public endpoint checks; no account creation, tokens or console access."""
from pathlib import Path
import hashlib,json,urllib.error,urllib.request
from public_document_bytes import canonical
root=Path(__file__).resolve().parents[2];report=[]
targets=[]
for host in ('cdn.bigpixel.kr','bigpixel.kr','www.bigpixel.kr'):
 for filename in ('index.html','terms.html','privacy.html','rates.html','account-deletion.html','terms.tsv'):
  local=root/'server/terms.tsv' if filename=='terms.tsv' else root/'server/web'/filename
  targets.append((host+'/'+filename,'https://'+host+'/'+filename,local))
 if host!='cdn.bigpixel.kr':targets.append((host+'/','https://'+host+'/',root/'server/web/index.html'))
targets.append(('health','https://api.bigpixel.kr/healthz',None))
for name,url,local in targets:
 row=dict(name=name,url=url)
 try:
  request=urllib.request.Request(url,headers={'User-Agent':'CastleSurvivor-Review-QA/1.0'})
  with urllib.request.urlopen(request,timeout=20) as reply:
   body=reply.read(4*1024*1024);row.update(status=reply.status,https=reply.geturl().startswith('https://'),bytes=len(body),sha256=hashlib.sha256(body).hexdigest())
  if local is not None:row['matches_current_local']=canonical(body)==canonical(local.read_bytes());row['comparison']='Cloudflare email protection decoded and CRLF normalized'
 except urllib.error.HTTPError as e:row.update(status=e.code,error='HTTP error')
 except Exception as e:row.update(status=0,error=type(e).__name__)
 report.append(row)
passed=all(row.get('status')==200 and row.get('https') and row.get('matches_current_local',True) for row in report)
(root/'output/store-review').mkdir(parents=True,exist_ok=True)
(root/'output/store-review/public-links.json').write_text(json.dumps(dict(passed=passed,scope='Public read-only network check. No deployment performed.',results=report),indent=2)+'\n',encoding='utf-8')
for row in report:print(row['name'],row['status'],'current='+str(row.get('matches_current_local','n/a')))
raise SystemExit(0 if passed else 1)
