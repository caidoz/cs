"""Read-only public endpoint checks; no account creation, tokens or console access."""
from pathlib import Path
import hashlib,json,urllib.error,urllib.request
root=Path(__file__).resolve().parents[2];report=[]
for name,url in [('terms','https://cdn.bigpixel.kr/terms.html'),('privacy','https://cdn.bigpixel.kr/privacy.html'),('rates','https://cdn.bigpixel.kr/rates.html'),('account-deletion','https://cdn.bigpixel.kr/account-deletion.html'),('health','https://api.bigpixel.kr/healthz')]:
 row=dict(name=name,url=url)
 try:
  request=urllib.request.Request(url,headers={'User-Agent':'CastleSurvivor-Review-QA/1.0'})
  with urllib.request.urlopen(request,timeout=20) as reply:
   body=reply.read(4*1024*1024);row.update(status=reply.status,https=reply.geturl().startswith('https://'),bytes=len(body),sha256=hashlib.sha256(body).hexdigest())
  local=root/f'server/web/{name}.html'
  if local.exists():row['matches_current_local']=row['sha256']==hashlib.sha256(local.read_bytes()).hexdigest()
 except urllib.error.HTTPError as e:row.update(status=e.code,error='HTTP error')
 except Exception as e:row.update(status=0,error=type(e).__name__)
 report.append(row)
(root/'output/store-review/public-links.json').write_text(json.dumps(dict(scope='Public read-only network check. No deployment performed.',results=report),indent=2)+'\n',encoding='utf-8')
for row in report:print(row['name'],row['status'],'current='+str(row.get('matches_current_local','n/a')))
