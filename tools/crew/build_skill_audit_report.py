"""Mechanical report composition from native captures and the authored icon atlas."""
from pathlib import Path
import argparse,csv,html,json
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('result');a=p.parse_args();path=Path(a.result).resolve();report=json.loads(path.read_text(encoding='utf-8'));dest=path.parent
skills={int(r['id']):r for r in csv.DictReader((x for x in (ROOT/'content/skill.tsv').read_text(encoding='utf-8-sig').splitlines() if not x.startswith('#')),delimiter='\t')}
rows=report['rows'];by_case={}
for r in rows:by_case.setdefault((int(r['captain']),int(r['case'])),[]).append(r)
icons=dest/'icons';icons.mkdir(exist_ok=True);atlas=Image.open(ROOT/'Resources/res/sIcon.png')
parts=['<!doctype html><html lang="ko"><meta charset="utf-8"><title>Native skill audit</title><style>body{background:#101722;color:#eee;font:16px system-ui;margin:24px}h1{margin-bottom:6px}.cases{display:grid;grid-template-columns:repeat(auto-fill,minmax(420px,1fr));gap:18px}article{background:#1b2838;padding:14px;border-radius:8px}.screens{display:flex;overflow:auto;gap:5px}.screens img{width:205px;height:auto;object-fit:contain}.icon{width:64px;image-rendering:pixelated;vertical-align:middle}small{color:#bdd}code{color:#ffdf91}</style><h1>Actual native Debug skill audit</h1>']
parts.append(f"<p>{report['cases']} cases / {report['actions']} card actions / {len(report['issues'])} issues. Isolated diagnostic fixtures; not acquisition or physical-device evidence.</p>")
if report.get('presentation'):
 parts.append('<p>카메라 대상·줌, 화면의 실제 HIT와 누적 데미지, 연타·마무리 유지 시간을 전 동작에서 검사했습니다. 시간은 60Hz 동작 시계 기준입니다. 단일 충돌과 회복·버프에 가짜 연타는 추가하지 않습니다.</p>')
 parts.append('<input id="filter" placeholder="히어로 / case / 스킬 이름 검색" style="font:inherit;padding:12px;width:min(720px,90%)">')
 parts.append('<style>table{border-collapse:collapse;font-size:14px;width:100%}td,th{padding:5px;border-bottom:1px solid #48576a;text-align:left}.issues{color:#ffb7a3}</style>')
parts.append('<p>Direct legacy buffs: event/state refresh checked; full downstream balance and expiry are outside this report.</p><div class="cases">')
for (hero,case),events in sorted(by_case.items()):
 first=events[0];sid=int(first['skill']);source=skills[sid if sid>=0 else int(first['request'])];title=html.escape(source['label'] or source['enum_name'])
 parts.append(f'<article><h3>Hero {hero} / Case {case}: {title}</h3>')
 if sid>=0:
  icon=int(source['icon']);target=icons/f'skill-{sid}.png';atlas.crop((icon%16*64,icon//16*64,icon%16*64+64,icon//16*64+64)).save(target)
  parts.append(f'<img class="icon" src="icons/skill-{sid}.png"> Authored icon {icon}; rendered {first["icon"]}')
 parts.append('<p>'+html.escape(' / '.join(f"shot {r['shot']}: skill {r['skill']}, damage {r['damage']}, contacts {r['contacts']}, summons {r['summons_before']}->{r['summons_after']}, {r['status']}" for r in events))+'</p>')
 if report.get('presentation'):
  parts.append('<table><tr><th>동작</th><th>유효 타격 / 표시 HIT / 원본 상한</th><th>실제 / 표시 데미지</th><th>연타 / 마무리(초)</th><th>최대 줌</th><th>표시·시간·카메라</th></tr>')
  for event in events:
   window=(int(event['last_contact'])-int(event['first_contact']))/60
   hold=(int(event['end_frame'])-int(event['last_contact']))/60
   parts.append(f"<tr><td>{event['shot']}</td><td>{event['contacts']} / {event.get('rendered_hits',event['visible_hits'])} / {event.get('hit_cap','—')}</td><td>{event['damage']} / {event.get('rendered_damage',event['shown_damage'])}</td><td>{window:.2f} / {hold:.2f}</td><td>{float(event['max_zoom']):.2f}×</td><td>{event['display_ok']} / {event['timing_ok']} / {event['camera_ok']}</td></tr>")
  parts.append('</table><small>공격형은 타격·데미지를 대조합니다. 회복·버프형의 표시 HIT/공격 데미지는 0이며 실제 회복·버프와 수혜자 포커스를 검사합니다.</small>')
 parts.append(f'<small>Replay: <code>tools/crew/run_skill_audit.ps1 -Hero {hero} -Case {case}</code></small><div class="screens">')
 for shot in sorted((dest/f'hero-{hero}').glob(f'audit-h{hero}-case-{case:03d}-*.png')):
  rel=shot.relative_to(dest).as_posix();parts.append(f'<a href="{rel}"><img loading="lazy" src="{rel}" title="{shot.name}"></a>')
 parts.append('</div></article>')
parts.append('</div>')
if report.get('presentation'):parts.append('<script>document.querySelector("#filter").oninput=function(){for(const item of document.querySelectorAll("article"))item.hidden=!item.textContent.toLowerCase().includes(this.value.toLowerCase());};</script>')
parts.append('</html>');(dest/'report.html').write_text('\n'.join(parts),encoding='utf-8')
print(dest/'report.html')
