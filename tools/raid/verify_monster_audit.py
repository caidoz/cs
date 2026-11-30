"""Run enlarged native playback of every enemy and export a searchable issue list."""
import argparse
from collections import Counter
import csv
import html
import json
import os
from pathlib import Path
import re
import subprocess
import time
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs_raid_monster_waves.exe');p.add_argument('--report-only',action='store_true');args=p.parse_args()
dest=ROOT/'output/raid-monster-audit';dest.mkdir(parents=True,exist_ok=True)
def capture():
 (dest/'checks.log').write_text('')
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='850',CS_MERGE_REVIEW_PATH=dest.as_posix()+'/',CS_RAID_MONSTER_AUDIT='1')
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (dest/'stdout.log').open('w') as log:
  process=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+600;last=0
   while time.monotonic()<deadline:
    trace=(dest/'checks.log').read_text(encoding='utf-8')
    assert 'FAIL' not in trace,trace[-3000:]
    count=trace.count('PASS capture ')
    if count>=last+32:print(f'Native monster audit: {count} enlarged captures',flush=True);last=count
    if 'DONE raid monster audit' in trace:break
    assert process.poll() is None,f'Native process exited {process.returncode}: {dest}'
    time.sleep(.2)
   else:raise TimeoutError(str(dest))
  finally:
   if process.poll() is None:process.terminate()
   process.wait(timeout=10)
 return trace
trace=(dest/'checks.log').read_text(encoding='utf-8') if args.report_only else capture()
rows=list(csv.DictReader((dest/'monster-audit.csv').open(encoding='utf-8')))
summary=re.search(r'PASS raid audit (\d+) monsters (\d+) native patterns',trace)
assert summary and len(rows)==int(summary[1])==trace.count('PASS capture '),trace[-3000:]
assert len({r['npc'] for r in rows})==len(rows)
counts=Counter()
for row in rows:
 with Image.open(dest/f"monster-{int(row['npc']):03}.png") as image:assert image.size==(640,850)
 counts.update(x for x in row['issues'].split(';') if x)
labels={'SCRIPTED_HANDLER_STATIC':'?? ??? ?? ?? ??', 'FIRST_PATTERN_ONLY':'첫 패턴만 반복','MV_CONTROL_IGNORED':'원본 이동·점프 명령 누락','ATTACK_ROOT_IGNORED':'공격 이동 누락','RETURN_REST_SKIPPED':'복귀·대기 단계 누락','INVALID_MOTION_REFERENCE':'잘못된 모션 참조','FLOOR_PENETRATION':'공격·착지 시 바닥 관통','POSE_BOUNDS_CLIP':'공격 자세가 대기 그림 영역을 벗어남'}
labels.update({'CINEMATIC_ROOT_SCALE':'전체 화면 스킬 좌표 때문에 캐릭터가 과도하게 축소됨'})
fixes={'FIRST_PATTERN_ONLY':'유효한 원본 공격 패턴을 순환', 'MV_CONTROL_IGNORED':'보폭·추적 명령과 점프 곡선 반영', 'ATTACK_ROOT_IGNORED':'공격 이동을 전투 공간에 반영', 'RETURN_REST_SKIPPED':'공격 후 복귀·대기 단계 재생', 'FLOOR_PENETRATION':'공격·착지 시 바닥 충돌 기준 보정', 'POSE_BOUNDS_CLIP':'공격 자세를 포함한 표시 범위 사용', 'SCRIPTED_HANDLER_STATIC':'몸통·목·머리 조립 및 화염/탄환/물기 상태 연결', 'CINEMATIC_ROOT_SCALE':'캐릭터 크기 유지 및 전투 로컬 좌표로 정규화'}
summary_data={'monsters':len(rows),'native_patterns':int(summary[2]),'affected_by_previous_renderer':dict(counts),'repairs':'Native phase adapter, stride/root motion, jump decoding, state validation, fixed floor shadows'}
(dest/'summary.json').write_text(json.dumps(summary_data,ensure_ascii=False,indent=2),encoding='utf-8')
with (dest/'anomalies.csv').open('w',encoding='utf-8-sig',newline='') as file:
 writer=csv.writer(file);writer.writerow(['몬스터 번호','이름','CMF','이전 동작 문제','수정'])
 for row in rows:
  if row['issues']:
   issues='; '.join(labels.get(x,x) for x in row['issues'].split(';') if x)
   repair='; '.join(fixes.get(x,'안전한 모션 참조로 대체') for x in row['issues'].split(';') if x)
   writer.writerow([row['npc'],row['name'],row['cmf'],issues,repair])
waves=list(csv.DictReader((dest/'wave-list.csv').open(encoding='utf-8')))
assert len(waves)==45
for region in range(15):
 selected=[w for w in waves if int(w['region'])==region]
 assert len(selected)==3 and sum(int(w['count']) for w in selected)==int(selected[0]['total'])
 assert 10<=int(selected[0]['total'])<=100
cards=[]
for row in rows:
 issues=' · '.join(labels.get(x,x) for x in row['issues'].split(';') if x)
 name=f"{row['npc']} {row['name']}";src=f"monster-{int(row['npc']):03}.png"
 cards.append(f'<article data-search="{html.escape(name+issues,quote=True)}"><h2>{html.escape(name)}</h2><p>CMF {row["cmf"]} · 패턴 {row["patterns"]} · 원본 프레임 {row["native_frames"]}</p><p>{html.escape(issues or "기본 상태 검증")}</p><a href="{src}"><img loading="lazy" src="{src}" alt="{html.escape(name,quote=True)}"></a></article>')
page='''<!doctype html><meta charset="utf-8"><title>보스전 몬스터 동작 검수</title><style>body{background:#101a25;color:#e7e1d3;font:16px system-ui;margin:24px}input{padding:12px;width:90%;background:#1b2b39;color:white;border:1px solid #91b5c8}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));gap:20px}article{background:#172533;padding:12px;border:1px solid #526978}h2{font-size:18px;color:#f2ce79}p{font-size:13px}img{width:100%;height:auto}header{position:sticky;top:0;background:#101a25;padding:12px;z-index:1}</style><header><h1>보스전 몬스터 동작 검수</h1><p>MONSTER_COUNT종 · PATTERN_COUNT개 패턴 · 각 몬스터 60초 모의 전투 및 원본 상태표 검사. 아래 증상은 이전 렌더러에서 누락되었던 항목이며 현재 어댑터에서 보정합니다. 이미지를 누르면 원본 크기로 열립니다.</p><p><a href="monster-audit.csv">전체 CSV</a> · <a href="summary.json">검수 집계</a></p><input placeholder="몬스터 이름 / 번호 / 증상 검색" oninput="document.querySelectorAll('article').forEach(e=>e.hidden=!e.dataset.search.includes(this.value))"></header><main>CARDS</main>'''
page=page.replace('MONSTER_COUNT',str(len(rows))).replace('PATTERN_COUNT',summary[2]).replace('CARDS',''.join(cards))
table='<section><h2>보스별 일반몹 웨이브</h2><p>지역 몬스터 4종을 섞어 2초 / 18초 / 36초부터 순차 출현. 보스를 먼저 처치하면 남은 출현은 중단합니다. 장기전의 증원 반복은 별도의 전투 주기 설정을 따릅니다.</p><table><tr><th>지역</th><th>보스</th><th>1차</th><th>2차</th><th>3차</th><th>1주기 총합</th></tr>'
for region in range(15):
 selected=[w for w in waves if int(w['region'])==region]
 table+='<tr><td>'+str(region+1)+'</td><td>'+html.escape(selected[0]['boss_name'])+'</td>'+''.join('<td>'+w['count']+'</td>' for w in selected)+'<td>'+selected[0]['total']+'</td></tr>'
table+='</table><p><a href="wave-list.csv">웨이브 원본 CSV</a> · <a href="anomalies.csv">문제 몬스터·수정 목록 CSV</a></p></section>'
page=page.replace('<main>',table+'<main>')
(dest/'index.html').write_text(page,encoding='utf-8')
print(f'PASS {len(rows)} monsters / {summary[2]} native patterns, CSV and enlarged native review: {dest}',flush=True)
