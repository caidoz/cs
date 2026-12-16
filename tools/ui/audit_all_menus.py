"""Report measured menu geometry; warnings do not pretend to be device tests."""
from pathlib import Path
import argparse, html, json
p=argparse.ArgumentParser();p.add_argument('directory');a=p.parse_args()
root=Path(a.directory);records=[]
for path in sorted(root.glob('cycle-*.json')):
    try: d=json.loads(path.read_text(encoding='utf-8'))
    except (ValueError, OSError): continue
    dp=d['dpPerLogical'];small=[];partial=[];active=[]
    for b in d['buttons']:
        if not b['enabled'] or min(b['visibleW'],b['visibleH'])<=0:continue
        targets=[t for t in d['targets'] if t[4]==b['command']] if b['command'] else []
        target=max(targets,key=lambda t:t[2]*t[3]) if targets else None
        if target: active.append(b)
        h=(target[3] if target else b['h'])*dp;w=(target[2] if target else b['w'])*dp
        if min(w,h)<47.9:
            small.append(dict(label=b['label'],command=b['command'],widthDp=round(w,1),heightDp=round(h,1),
                              measured='registered target' if target else 'visual only; custom input not instrumented',
                              severity='small' if min(w,h)<44 else 'below project 48dp target'))
        if target and b['visibleH']<b['h']-1 and target[3]<b['h']-1:
            partial.append(dict(label=b['label'],command=b['command'],visibleHeight=target[3]*dp))
    records.append(dict(case=d['case'],cycle=d['cycle'],width=d['width'],height=d['height'],split=d['split'],
                        file=path.name,png=path.with_suffix('.png').name,buttons=len(d['buttons']),
                        smallControls=small,partiallyClippedControls=partial))
report=dict(scope='Windows native draw geometry and registered touch rectangles. A warning is a measurement requiring review, not a physical-device certification failure.',
            cases=len(records),profiles=sorted({(r['width'],r['height'],r['split']) for r in records}),
            smallMeasurements=sum(len(r['smallControls']) for r in records),
            clippedMeasurements=sum(len(r['partiallyClippedControls']) for r in records),records=records)
(root/'geometry-audit.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8')
cards=[]
for r in records:
    if not (root/r['png']).exists():continue
    title=f"Cycle {r['cycle']} · {r['case']} · {r['width']}×{r['height']}"
    warnings=html.escape('; '.join(f"{s['label'] or 'icon'} {s['widthDp']}×{s['heightDp']}dp" for s in r['smallControls']))
    cards.append(f'<article data-cycle="{r["cycle"]}"><h3>{html.escape(title)}</h3><a href="{r["png"]}"><img loading="lazy" src="{r["png"]}"></a><p>{warnings or "No small controls measured"}</p><a href="{r["file"]}">Geometry</a></article>')
(root/'index.html').write_text('''<!doctype html><meta charset="utf-8"><title>Menu layout QA</title>
<style>body{background:#0b1420;color:#edf3f7;font:16px sans-serif;margin:24px}a{color:#88dfff}main{display:grid;grid-template-columns:repeat(auto-fill,minmax(300px,1fr));gap:20px}article{background:#152333;padding:12px}img{width:100%;max-height:700px;object-fit:contain}p{line-height:1.5;font-size:13px;color:#ffcd8b}header{position:sticky;top:0;background:#0b1420;padding:12px}h3{font-size:16px}</style>
<header><h1>전체 메뉴 레이아웃 QA</h1><p>Windows 네이티브 캡처 · 별도 검증 계정 · 실제 단말기 인증 아님. 작은 버튼 수치는 남은 확인 항목이며 모두 통과했다는 뜻이 아닙니다.</p><a href="summary.json">Summary</a> · <a href="status.json">Live status</a> · <a href="geometry-audit.json">Geometry audit</a><br><label>Cycle <select id="cycle"><option value="all">All</option>'''+''.join(f'<option>{i}</option>' for i in sorted({r['cycle'] for r in records}))+'''</select></label></header><main>'''+''.join(cards)+'''</main><script>document.querySelector('#cycle').onchange=e=>document.querySelectorAll('article').forEach(a=>a.hidden=e.target.value!=='all'&&a.dataset.cycle!==e.target.value)</script>''',encoding='utf-8')
print(json.dumps({k:v for k,v in report.items() if k!='records'}),flush=True)
