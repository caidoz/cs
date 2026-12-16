"""Honest play observations from unique native phase logs; no subjective fun score."""
from pathlib import Path
import json,re,statistics,html
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/regional-fivehour-20261215'
s=json.loads((OUT/'state.json').read_text());records=json.loads((OUT/'results.json').read_text());waves=[];failures=[];navigation=[];pvp=[]
observation_records=list(records)
if s.get('active'):
 a=s['active'];observation_records.append(dict(name=a['name'],command=a['command'],scope=a['scope'],log=''))
for record in observation_records:
 cmd=record['command'];text=''
 if '--label' in cmd and '--height' in cmd and 'tools/lobby/verify_rail_story.py' in cmd:
  label=cmd[cmd.index('--label')+1];height=cmd[cmd.index('--height')+1];p=ROOT/'output/rail-story'/f'{label}-{height}'/'phases.log'
  if p.exists():text=p.read_text(encoding='utf-8',errors='replace')
 elif record.get('log'):text=(ROOT/record['log']).read_text(encoding='utf-8',errors='replace')
 navigation.append(dict(phase=record['name'],discards=text.count('PASS visible overflow discard'),board_moves=text.count('OBS moved overlapping battle card'),crew_merges=text.count('PASS actual Core battle crew merge')))
 for match in re.findall(r'OBS actual PVP result ([^\n]+)',text):pvp.append(dict(phase=record['name'],raw=match))
 seen=set()
 for line in text.splitlines():
  if line.startswith('OBS normal victory'):
   values=dict(re.findall(r'(\w+)=([\d./-]+)',line));values.update(phase=record['name'],scope=record['scope']);key=(record['name'],line)
   if key not in seen:waves.append(values);seen.add(key)
  if line.startswith('FAIL'):failures.append(dict(phase=record['name'],message=line))
seconds=[float(w['seconds']) for w in waves];actions=[sum(int(w.get(k,0)) for k in ('spins','attacks','cannon')) for w in waves]
risks=[]
if seconds and statistics.median(seconds)>90:risks.append('단일 전투 중앙 시간이 90초 초과: 입력 대기/애니메이션과 실제 판단 시간을 분리해 검토할 것.')
if any(a>10 for a in actions):risks.append('10회 넘는 유료 행동을 쓴 전투가 있음: 반복 공격 피로 및 대응 장비 접근성 확인 필요.')
if len(waves)>=15:
 cannon_total=sum(int(w.get('cannon',0)) for w in waves)
 one_attack=sum(int(w.get('attacks',0))<=1 and int(w.get('cannon',0))==0 for w in waves)
 if cannon_total==0:risks.append('15전투 이상에서 포격 선택 0회: 진형 공격/보급 회복에 비해 대포가 실용적인지 확인 필요. 초반 교육 구간은 별도 해석.')
 if one_attack/len(waves)>.7:risks.append('70% 넘는 전투가 진형 공격 1회 이하: 초반은 빠르지만 반복 구간에서 전략 선택이 사라질 위험.')
 if all(w.get('hp','').split('/')[0]==w.get('hp','').split('/')[-1] for w in waves):risks.append('기록된 승리에서 종료 체력이 모두 최대치: 방어막 소모/패배 표본과 함께 실제 압박 수준 재검토 필요.')
if not waves:risks.append('자연 플레이 전투 표본이 아직 없어 템포/스트레스를 판정할 수 없음.')
result=dict(status=s['status'],elapsed_active_seconds=s['elapsed_active_seconds'],required_seconds=18000,platform=s['platform'],completed_phases=len(records),passed_phases=sum(r['exit_code']==0 for r in records),failed_phases=sum(r['exit_code']!=0 for r in records),child_phase_seconds=sum(r['seconds'] for r in records),natural_victory_records=len(waves),median_encounter_seconds=statistics.median(seconds) if seconds else None,max_encounter_seconds=max(seconds) if seconds else None,median_paid_actions=statistics.median(actions) if actions else None,defeat_records=sum(r.get('defeats',0) for r in records),risk_flags=risks,failures=failures,waves=waves,limits='Windows native automated Core actions and capture review; no physical device connected. Duration and test PASS do not prove subjective fun, broad balance, or human stress.')
memory={}
f=OUT/'memory.jsonl'
if f.exists():
 for line in f.read_text().splitlines():
  try:m=json.loads(line)
  except json.JSONDecodeError:continue
  if 'private_bytes' not in m:continue
  item=memory.setdefault(str(m['pid']),dict(phase=m['phase'],samples=0,first_private=m['private_bytes'],last_private=0,peak_private=0,peak_working=0,peak_gdi=0,peak_user=0))
  item.update(samples=item['samples']+1,last_private=m['private_bytes'],peak_private=max(item['peak_private'],m['private_bytes']),peak_working=max(item['peak_working'],m['working_set_bytes']),peak_gdi=max(item['peak_gdi'],m['gdi_handles']),peak_user=max(item['peak_user'],m['user_handles']))
result.update(navigation=navigation,memory_by_pid=memory,pvp_results=pvp)
(OUT/'assessment.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
report='# 5시간 네이티브 플레이 점검 — 진행 기록\n\n'
report+='현재 상태: '+s['status']+'. 실행 경과 '+str(round(s['elapsed_active_seconds']/60,1))+'분 / 목표 약 300분.\n\n'
report+='연결된 모바일 실기기가 없어 Windows 네이티브로 진행한다. 자연 획득 계정과 지급 장비 기능 검사를 분리한다. 자동 입력 통과만으로 재미나 스트레스가 적절하다고 결론 내리지 않는다.\n\n'
report+='## 수치\n\n'+f"- 완료한 검사 단계: {len(records)}, 실패 단계: {result['failed_phases']}\n- 자연 플레이 승리 표본: {len(waves)}\n- 전투 중앙 시간: {result['median_encounter_seconds']}초\n- 전투당 중앙 유료 행동 수: {result['median_paid_actions']}\n\n"
report+='## 추가 확인할 위험 신호\n\n'+'\n'.join('- '+x for x in risks+([x['message'] for x in failures] or ['현재 완료 단계에 기록된 FAIL 없음.']))+'\n\n'
report+='## 단계별 근거\n\n|단계|결과|초|범위|\n|---|---|---:|---|\n'+'\n'.join(f"|{r['name']}|{'PASS' if r['exit_code']==0 else '실패·검토 필요'}|{r['seconds']}|{r['scope']}|" for r in records)+'\n'
(ROOT/'docs/qa-regional-fivehour-20261215.md').write_text(report,encoding='utf-8')
print(json.dumps({k:v for k,v in result.items() if k not in ('waves','failures','navigation','memory_by_pid','pvp_results')},ensure_ascii=False))
