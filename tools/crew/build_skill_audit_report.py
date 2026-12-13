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
parts.append('<p>Direct legacy buffs: event/state refresh checked; full downstream balance and expiry are outside this report.</p><div class="cases">')
for (hero,case),events in sorted(by_case.items()):
 first=events[0];sid=int(first['skill']);source=skills[sid if sid>=0 else int(first['request'])];title=html.escape(source['label'] or source['enum_name'])
 parts.append(f'<article><h3>Hero {hero} / Case {case}: {title}</h3>')
 if sid>=0:
  icon=int(source['icon']);target=icons/f'skill-{sid}.png';atlas.crop((icon%16*64,icon//16*64,icon%16*64+64,icon//16*64+64)).save(target)
  parts.append(f'<img class="icon" src="icons/skill-{sid}.png"> Authored icon {icon}; rendered {first["icon"]}')
 parts.append('<p>'+html.escape(' / '.join(f"shot {r['shot']}: skill {r['skill']}, damage {r['damage']}, contacts {r['contacts']}, summons {r['summons_before']}->{r['summons_after']}, {r['status']}" for r in events))+'</p>')
 parts.append(f'<small>Replay: <code>tools/crew/run_skill_audit.ps1 -Hero {hero} -Case {case}</code></small><div class="screens">')
 for shot in sorted((dest/f'hero-{hero}').glob(f'audit-h{hero}-case-{case:03d}-*.png')):
  rel=shot.relative_to(dest).as_posix();parts.append(f'<a href="{rel}"><img loading="lazy" src="{rel}" title="{shot.name}"></a>')
 parts.append('</div></article>')
parts.append('</div></html>');(dest/'report.html').write_text('\n'.join(parts),encoding='utf-8')
print(dest/'report.html')
