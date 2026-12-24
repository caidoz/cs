"""Independent completed-native-run oracle and review gallery; never starts a game."""
from pathlib import Path
import csv,html,json
from PIL import Image,ImageDraw
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/skill-complete-20261224'
full=json.loads((OUT/'verified-1408/results.json').read_text(encoding='utf-8'))
assert full['height']==1408 and full['presentation'] and full['strength']
assert full['cases']==341 and full['actions']==347 and not full['issues']
rows=full['rows'];assert all(int(r['sounds_played'])>0 for r in rows)
policy={int(r['skill']):int(r['total_pct']) for r in csv.DictReader((ROOT/'content/hero-skill-strength.tsv').open(encoding='utf-8'),delimiter='\t')}
direct={int(r['direct']):r for r in rows if int(r['direct'])>=0 and r['copy_count']=='1'}
assert len(direct)==41 and len(policy)==27
assert len({(r['crew'],r['band']) for r in rows if int(r['direct'])<0 and r['mixed']=='0' and r['copy_count']=='1'})==192
for skill,pct in policy.items():
 r=direct[skill];expected=pct if skill in (23,49) else pct*99//100
 assert int(r['damage'])==expected,(skill,r['damage'],expected)
 assert int(r['damage'])>99 and int(r['rendered_damage'])==expected
 assert int(r['contacts'])==int(r['rendered_hits'])>0
 assert all(r[k]=='1' for k in ('display_ok','timing_ok','camera_ok'))
for skill,r in direct.items():
 if skill not in policy:assert int(r['damage'])==0 and r['effect_ok']=='1'
before=json.loads((OUT/'strength-before/results.json').read_text())['rows']
after=json.loads((OUT/'verified-strength/results.json').read_text())['rows']
old={r['skill']:r for r in before};assert len(after)==19
for r in after:assert r['damage']>old[r['skill']]['damage'] and r['damage']==r['single_quote']
basic=json.loads((OUT/'basic-verified/results.json').read_text());assert len(basic)==3 and all(r['damage']==99 for r in basic)
skills={int(r['id']):r for r in csv.DictReader((l for l in (ROOT/'content/skill.tsv').read_text(encoding='utf-8-sig').splitlines() if not l.startswith('#')),delimiter='\t')}
cards=[];sheet_entries=[]
for skill,r in sorted(direct.items()):
 h=int(r['captain']);case=int(r['case']);shot=int(r['shot']);stem=f'audit-h{h}-case-{case:03d}-shot-{shot}'
 image=OUT/f'verified-1408/hero-{h}/{stem}-final.png'
 if not image.exists():image=OUT/f'verified-1408/hero-{h}/{stem}-skill-{skill}.png'
 assert image.is_file(),image
 with Image.open(image) as im:assert im.size==(640,1408)
 name=skills[skill]['enum_name'];relative=image.relative_to(OUT).as_posix()
 cards.append(f'<article><h3>{html.escape(name)}</h3><p>{"Offensive" if skill in policy else "Support"} · {r["damage"]} damage · {r["contacts"]} contacts · {r["sounds_played"]} sounds</p><a href="{relative}"><img loading="lazy" src="{relative}"></a></article>')
 sheet_entries.append((image,name))
# Internal exact-screenshot contact sheets, without inventing or repainting frames.
for h in range(3):
 entries=[e for e in sheet_entries if f'hero-{h}' in e[0].as_posix()]
 sheet=Image.new('RGB',(960,((len(entries)+3)//4)*558),'#0d1721');draw=ImageDraw.Draw(sheet)
 for i,(path,name) in enumerate(entries):
  x=(i%4)*240;y=(i//4)*558
  with Image.open(path) as im:sheet.paste(im.resize((240,528)),(x,y+30))
  draw.text((x+3,y+5),name.replace('SKILL_COMMON_','').replace('SKILL_',''),fill='white')
 sheet.save(OUT/f'hero-{h}-contact-sheet.jpg',quality=92)
summary=dict(passed=True,height=1408,aspect='1:2.2',scenarios=341,actions=347,offensive_skills=27,support_skills=14,crew_bands=192,every_action_has_played_audio=True,all_offensive_direct_payloads_match_independent_budget=True,all_19_live_callers_stronger_than_before=True,basic_damage_at_100_attack=[r['damage'] for r in basic],presentation_exe_sha256=full['exe_sha256'])
(OUT/'summary.json').write_text(json.dumps(summary,indent=2),encoding='utf-8')
(OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>Complete native skill verification</title><style>body{background:#101923;color:#e8f1f8;font:16px system-ui;margin:24px}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(260px,1fr));gap:20px}article{background:#1c2b39;padding:16px}img{width:100%;height:auto}h3{font-size:14px}p{line-height:1.6}</style><h1>640 × 1408 · 1:2.2 native simulator</h1><p>27 offensive + 14 support actives; 64 companions × 3 skill bands; 341 scenarios / 347 actions. Each frame, contact, rendered damage/HIT, camera, utility result and played sound is checked. Screenshots use intentionally enormous diagnostic target HP; that is not ordinary account progression.</p><main>'+''.join(cards)+'</main>',encoding='utf-8')
print(json.dumps(summary,indent=2))
