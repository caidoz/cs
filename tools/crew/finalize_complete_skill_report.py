"""Publish a local review only after every final native result is complete."""
from pathlib import Path
import csv,hashlib,html,json,shutil
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/skill-complete-20261224'
def read(name):return json.loads((OUT/name).read_text(encoding='utf-8'))
single=read('final-regression/results.json');area=read('area/final/results.json');area_summary=read('area/summary.json');calls=read('complete-strength/results.json');basic=read('complete-basic/results.json');frozen=read('final-all-target-source-resources.json')
assert single['cases']==341 and single['actions']==347 and not single['issues'] and single['height']==1408
assert area['passed'] and area['cases']==210 and area_summary['passed']
assert calls['passed'] if 'passed' in calls else not calls['before']
assert len(calls['rows'])==19 and len(basic)==3 and all(r['damage']==99 for r in basic)
digest=frozen['exe_sha256'];assert single['exe_sha256']==area['exe_sha256']==calls['exe_sha256']==digest
assert hashlib.sha256((ROOT/frozen['exe']).read_bytes()).hexdigest()==digest
assert all(hashlib.sha256((ROOT/name).read_bytes()).hexdigest()==value for name,value in frozen['files'].items())
audio_bytes=(OUT/'complete-sfx.log').read_bytes()
audio=audio_bytes.decode('utf-16' if audio_bytes.startswith((b'\xff\xfe',b'\xfe\xff')) else 'utf-8-sig');assert 'DONE portrait review' in audio and audio.count('PASS decoded native cue ')==43
assert 'Traceback' not in audio and 'FAIL' not in audio
before={r['skill']:r for r in read('strength-before/results.json')['rows']};comparison=[]
skills={int(r['id']):r for r in csv.DictReader((l for l in (ROOT/'content/skill.tsv').read_text(encoding='utf-8-sig').splitlines() if not l.startswith('#')),delimiter='\t')}
heroes=['검사 로빈','거너 다이애나','부메랑 헌터 맥스']
for row in calls['rows']:
 old=before[row['skill']]['damage'];assert row['damage']>old
 comparison.append(dict(hero=row['hero'],skill=row['skill'],before=old,after=row['damage'],contacts=row['contacts']))
summary=dict(passed=True,width=640,height=1408,aspect='1:2.2',offensive_skills=27,support_skills=14,companions=64,single_scenarios=341,single_actions=347,multi_entity_scenarios=210,total_final_scenarios=551,total_final_active_actions=557,native_effect_cues=43,basic_damage_at_attack_100=[r['damage'] for r in basic],area_coverage=area_summary['coverage'],all_19_actual_callers_stronger=True,exe=frozen['exe'],exe_sha256=digest,comparison=comparison)
(OUT/'summary.json').write_text(json.dumps(summary,ensure_ascii=False,indent=2),encoding='utf-8')
if (OUT/'index.html').exists() and not (OUT/'index-stage-one.html').exists():shutil.copy2(OUT/'index.html',OUT/'index-stage-one.html')
cards=[]
for title,path in [('광역 수정 전: 피해가 한 적에게 먼저 몰림','area/before/hero-1/area-006-first.png'),('최종 광역: 세 적에게 동시에 180 / 99 / 99','area/final/hero-1/area-006-first.png'),('회복: 공유 HP에 한 번 적용','area/final/hero-1/area-018-final.png'),('대상 제외: 죽은 적은 맞지 않음','area/final/hero-1/area-007-first.png'),('헌터 내려찍기: 작은 적 실제 명중','area/final/hero-2/area-002-first.png'),('거너 폭탄: 실제 접촉 후 폭발','area/final/hero-1/area-010-first.png')]:
 assert (OUT/path).is_file(),path;cards.append(f'<article><h3>{title}</h3><a href="{path}"><img loading="lazy" src="{path}"></a></article>')
rows=''.join(f'<tr><td>{heroes[r["hero"]]}</td><td>{html.escape(skills[r["skill"]]["label"])}</td><td>{r["before"]}</td><td>{r["after"]}</td><td>{r["contacts"]}</td></tr>' for r in comparison)
page='''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>스킬 수정·실제 시뮬레이터 검증</title><style>body{background:#0e1720;color:#e5edf4;font:16px system-ui;max-width:1300px;margin:32px auto;padding:0 20px}a{color:#9dd9ff}p{line-height:1.75}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(290px,1fr));gap:20px}article{background:#1b2a37;padding:16px}img{width:100%;height:auto}h3{font-size:15px}table{border-collapse:collapse;width:100%}td,th{padding:9px;border-bottom:1px solid #3a4d5d;text-align:left}code{overflow-wrap:anywhere}small{color:#afc0ce}</style><h1>스킬 수정과 실제 시뮬레이터 검증</h1><p><b>640 × 1408 · 1:2.2 · 최종 551개 시나리오 통과</b><br>공격형 27개 + 보조형 14개, 동료 64종을 실제 Core 입력과 게임 렌더링으로 검사했습니다. 다중 대상 210건은 적별 접촉 시점·HP·실제 그려진 피해/HIT·화면 경계·표시 겹침과 아군 공유 회복을 검사합니다. 일반공격은 세 영웅 모두 공격력 100 → 실제 피해 99이며, 기존 레이드의 별도 300% 규칙은 유지합니다.</p>'''
page+=f'<p>최종 파일: <code>{frozen["exe"]}</code><br>SHA256: <code>{digest}</code></p><p><a href="summary.json">최종 집계</a> · <a href="area/summary.json">독립 다중 대상 판정</a> · <a href="final-regression/results.json">최종 341건 원시 결과</a> · <a href="area/final/results.json">최종 다중 대상 210건 원시 결과</a> · <a href="index-stage-one.html">이전 단일 대상 41개 전체 캡처</a></p><main>'+''.join(cards)+'</main><h2>실제 호출 스킬 전후 비교</h2><p>공격력 100, 같은 적·시설 조건. 방어·관통에 따라 실제 피해가 다릅니다. 모든 19개 실제 호출 조합이 이전보다 강해졌습니다.</p><table><tr><th>영웅</th><th>스킬</th><th>수정 전</th><th>최종</th><th>실제 타격 수</th></tr>'+rows+'</table><p><small>모든 캡처는 Windows 실제 게임의 격리된 진단 계정입니다. 대형 진단 HP는 전체 타격을 관찰하기 위한 조건이며 자연 성장이나 실기기 성능 인증이 아닙니다. 아군은 기존 공유 HP·방어 체계를 사용하고, 원래 단일 대상인 버프를 광역으로 바꾸지 않았습니다. 강제 비활성 밴드는 호환성 검증이며 실제 획득 경로가 아닙니다. 이전 실패·중간 빌드 자료와 연속 F2P 계정/STOP는 보존했습니다.</small></p></html>'
(OUT/'index.html').write_text(page,encoding='utf-8')
print(json.dumps({k:summary[k] for k in ('passed','total_final_scenarios','native_effect_cues','exe_sha256')},indent=2))
