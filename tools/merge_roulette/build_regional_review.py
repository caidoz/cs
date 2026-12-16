"""Publish a local review of authored rows and actual native QA evidence."""
from pathlib import Path
import argparse,csv,html,json,re,shutil
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--native',action='append',default=[]);p.add_argument('--playthrough');a=p.parse_args()
out=ROOT/'content/regional-tactics-review-20261215';out.mkdir(parents=True,exist_ok=True)
def tsv(path):return list(csv.DictReader([x for x in path.read_text(encoding='utf-8-sig').splitlines() if x and not x.startswith('#')],delimiter='\t'))
names={int(r['id']):r['label'] for r in tsv(ROOT/'content/enemy.tsv')}
crew_rows={int(r['crew']):r for r in tsv(ROOT/'content/merge_tree.tsv')}
raw=(ROOT/'output/regional-tactics-model.csv').read_bytes();lines=raw.decode('utf-16' if raw.startswith(b'\xff\xfe') else 'utf-8-sig').splitlines();start=next(i for i,l in enumerate(lines) if l.startswith('stage,region,'))
rows=list(csv.DictReader(lines[start:]));assert len(rows)==285
with (out/'encounters.csv').open('w',encoding='utf-8-sig',newline='') as f:
 w=csv.DictWriter(f,fieldnames=list(rows[0])+['leader_name','escort1_name','escort2_name']);w.writeheader()
 for r in rows:w.writerow(dict(r,leader_name=names.get(int(r['leader']),''),escort1_name=names.get(int(r['escort1']),''),escort2_name=names.get(int(r['escort2']),'')))
summary=[];gallery=[];sources={};gears={}
for folder in a.native:
 folder=ROOT/folder;log=(folder/'checks.log').read_text(encoding='utf-8')
 summary.append(dict(path=str(folder.relative_to(ROOT)),evidence=json.loads((folder/'summary.json').read_text()) if (folder/'summary.json').exists() else {},completed=(folder/'summary.json').exists(),passed=log.count('PASS regional actual Core'),failures=[x for x in log.splitlines() if x.startswith('FAIL')]))
 for line in log.splitlines():
  if line.startswith('ATTR_SOURCE '):
   fields=dict(re.findall(r'(\w+)=(-?\d+)',line));sources[(fields['hero'],fields['crew'])]=fields
  if line.startswith('ATTR_GEAR '):
   fields=dict(re.findall(r'(\w+)=(-?\d+)',line));gears[(fields['hero'],fields['detail'])]=fields
 for img in sorted(folder.glob('regional-*-ready.png')):
  index=int(img.name.split('-')[1]);target=f'{folder.name}-{index:02d}.webp'
  with Image.open(img) as im:im.thumbnail((360,800));im.save(out/target,quality=85)
  gallery.append(f'<figure><img loading="lazy" src="{target}"><figcaption>{html.escape(folder.name)} · case {index}</figcaption></figure>')
for name,data in [('crew-attributes.csv',sources),('weapon-attributes.csv',gears)]:
 if data:
  values=list(data.values())
  if name=='crew-attributes.csv':
   for r in values:
    crew=crew_rows[int(r['crew'])];r['title']=crew['title'];r['trait']=crew['trait'];r['effective_pierce']='1' if r['pierce']=='1' or crew['trait']=='\ud45c\uc2dd' else '0'
  with (out/name).open('w',encoding='utf-8-sig',newline='') as f:w=csv.DictWriter(f,fieldnames=list(values[0]));w.writeheader();w.writerows(values)
play={}
if a.playthrough:
 folder=ROOT/a.playthrough;log=(folder/'checks.log').read_text(encoding='utf-8');play=dict(completed='DONE continuous regional playthrough' in log,waves=log.count('PLAYTHROUGH_WAVE '),merges=log.count('PASS continuous native merge drag'),path=str(folder.relative_to(ROOT)))
result=dict(authored_encounters=len(rows),regions=15,castle_route=19,native=summary,playthrough=play)
(out/'checks.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
patterns=['일반','껍질','재생','나무·화염 약점','강타 준비','중장갑','노출 주기','호위 조합']
table=[]
for r in rows:
 units=' + '.join(names.get(int(r[k]),r[k]) for k in ('leader','escort1','escort2') if int(r[k])>=0)
 table.append(f'<tr data-region="{r["region"]}"><td>{int(r["stage"])+1}</td><td>{r["region"]}</td><td>{r["wave"]}</td><td>{html.escape(units)}</td><td>{patterns[int(r["pattern"])]}</td><td>{r["forecast"]} / {r["damage"]}</td></tr>')
body='''<!doctype html><meta charset="utf-8"><title>지역 전투 배치·전술 검증</title>
<style>body{margin:28px;background:#101923;color:#e5edf3;font:16px/1.6 system-ui}a{color:#8dd1f2}table{border-collapse:collapse;width:100%}td,th{padding:8px;border-bottom:1px solid #34434e;text-align:left}select{padding:8px}section{margin:36px 0}.gallery{display:flex;flex-wrap:wrap;gap:16px}figure{margin:0;width:300px}img{width:100%}figcaption{font-size:12px;overflow-wrap:anywhere}pre{white-space:pre-wrap;background:#192733;padding:18px}</style>
<h1>지역 전투 배치·전술 검증</h1><p>19개 성 경로 · 15개 지역 · 285개 배치. 실제 기존 몬스터 리소스와 최대 3마리 조합.</p>
<p>네이티브 검증은 격리된 준비 계정의 Windows Core 입력입니다. 자연 획득·성장 속도·실기기 인증이 아닙니다.</p>
<p><a href="encounters.csv">전체 배치 CSV</a> · <a href="crew-attributes.csv">192개 히어로/동료 속성 대조</a> · <a href="weapon-attributes.csv">105개 무기 속성 대조</a> · <a href="checks.json">검증 상태</a></p>'''
body+='<section><h2>검증 기록</h2><pre>'+html.escape(json.dumps(result,ensure_ascii=False,indent=2))+'</pre></section>'
body+='<section><h2>실제 게임 캡처</h2><div class="gallery">'+''.join(gallery)+'</div></section>'
body+='<section><h2>전체 배치</h2><select id="region"><option value="">모든 지역</option>'+''.join(f'<option value="{i}">지역 {i}</option>' for i in range(15))+'</select><table><thead><tr><th>성</th><th>지역 ID</th><th>전투</th><th>몬스터 조합</th><th>전술</th><th>예측 / 실제 모델 피해</th></tr></thead><tbody>'+''.join(table)+'</tbody></table></section>'
body+='<script>document.querySelector("#region").onchange=e=>document.querySelectorAll("tr[data-region]").forEach(r=>r.hidden=e.target.value!==""&&r.dataset.region!==e.target.value)</script>'
(out/'index.html').write_text(body,encoding='utf-8')
print(json.dumps(result,ensure_ascii=False,indent=2))
