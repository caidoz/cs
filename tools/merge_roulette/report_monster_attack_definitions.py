"""Read-only report: source definitions, measured native profiles and Core evidence."""
import csv,hashlib,html,json,re
from collections import Counter
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/monster-attack-definitions-20261216';OUT.mkdir(parents=True,exist_ok=True)
source=ROOT/'content/enemy.tsv'
rows=list(csv.DictReader((s for s in source.read_text(encoding='utf-8-sig').splitlines() if not s.startswith('#')),delimiter='\t'))
rows=[r for r in rows if 3<=int(r['id'])<360]
base=[r for r in rows if int(r['id'])<=53]
profiles=json.loads((ROOT/'content/monster_parts/behaviors.json').read_text(encoding='utf-8'))['profiles']
header=(ROOT/'Classes/Data/MonsterPartsData.h').read_text(encoding='utf-8')
mapping=[tuple(map(int,m)) for m in re.findall(r'\{(\d+),(\d+),(\d+)\}',header.split('static const EnemyDef Enemies[]={',1)[1].split('};',1)[0])]
native_file=ROOT/'output/monster-scale-native-1797384965099602300/motion-checks.csv'
native={int(r['npc']):int(r['patterns']) for r in csv.DictReader(native_file.open(encoding='utf-8')) if r['mode']=='realtime'}
core=json.loads((ROOT/'output/boss-pattern-final-20261216.json').read_text(encoding='utf-8'))
observed={r['npc']:r['sequence'] for r in core['rows']}
roster=(ROOT/'Classes/Data/RegionCombatRoster.h').read_text(encoding='utf-8-sig')
boss_names={n for g in re.findall(r'\{\{[^}]*\},\{([^}]*)\}\}',roster) for n in re.findall(r'ENEMY_[A-Z0-9_]+',g)}
def patterns(r):
 return [dict(index=i,approach=r[f'ap{i}_0'],attack=r[f'ap{i}_1'],back=r[f'ap{i}_2'],rest=r[f'ap{i}_3'],hits=r[f'ap{i}_4'],range=r[f'ap{i}_5']) for i in range(3) if r[f'ap{i}_4'].strip() not in ('','0') and r[f'ap{i}_5'].strip() not in ('','0')]
report=[]
for r in rows:
 n=int(r['id']);p=profiles[mapping[n-3][0]];declared=patterns(r);notes=[]
 if n%51==45:notes.append('Current controller cycles laser / body fan / satellite barrage. Independent pattern coefficients are 1000/125/300 percent of the reduced native boss basic budget. See content/boss-attack-patterns.tsv and docs/보스_공격별_최종정의_20261216.md for current strength/status definitions. The profile/cycle measurements below are historical and predate the third controller turn.')
 if n==23:notes.append('SPIDERDRAW native effect callback is not executed by the generic arena CMF renderer; animation is not proof of a working beam/AOE.')
 if n==46:notes.append('Runtime override: BAHAMUT_FIRE / BAHAMUT_BULLET / BAHAMUT_ATTACK, 3; source table alone lists 1.')
 if n==44:notes.append('Unused event controller; actual Core audit found no playable generic attack. Native profile count 1 is an idle fallback, NOT a playable attack.')
 if len(declared)>native.get(n,0):notes.append('Native CMF filtering removes table entries; table count is not the number of playable native clips.')
 item=dict(id=n,name=r['label'],enum=r['enum_name'],registered=len(declared),native_profile_count=native.get(n),
  actual_core_cycle=observed.get(n),active_regional_boss=r['enum_name'] in boss_names,
  idle=r['ap_kind'],legacy_cooldown=r['ap_cnt'],move_handler=r['move_handler'],draw_handler=r['draw_handler'],
  native_patterns=declared,part_actions=p['actions'],notes=notes,source=r)
 report.append(item)
result=dict(scope='Read-only snapshot of the current working tree. Source table definitions are distinct from native CMF profile counts and observed actual Core cycles. Includes 51 base species and 357 palette IDs; not a claim that all effects/controllers work.',
 source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),native_evidence=str(native_file.relative_to(ROOT)),
 base_species=51,palette_ids=len(report),source_count_distribution=dict(Counter(len(patterns(r)) for r in base)),
 damage_semantics='MonsterParts power_pct remains a normalized per-part budget weight. BossAttackRules now applies independent native-pattern power/status from content/boss-attack-patterns.tsv over BOSS_NATIVE_BASIC_PCT. ap*_4 is native-table hit metadata, distinct from one budget settlement and per-part action hits.',rows=report)
(OUT/'definitions.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
with (OUT/'all-357.csv').open('w',encoding='utf-8-sig',newline='') as f:
 writer=csv.DictWriter(f,fieldnames=list(rows[0])+['registered_patterns','native_profile_count','actual_core_cycle','part_action_values']);writer.writeheader()
 for x in report:writer.writerow(dict(x['source'],registered_patterns=x['registered'],native_profile_count=x['native_profile_count'],actual_core_cycle=json.dumps(x['actual_core_cycle']),part_action_values=json.dumps(x['part_actions'],ensure_ascii=False)))
title='# 몬스터별 공격 패턴 정의 현황 — 2026-12-16\n'
lines=[title,'현재 작업 트리의 **정의값** 보고다. 등록 수, 네이티브 CMF 프로파일 수, 실제 전투 검증을 구분한다. 폰트/레이저/HP바의 진행 중 수정 완료를 의미하지 않는다.','',
 '**중요:** `power_pct`는 부위별 피해 예산 배분 가중치다. 보스가 패턴을 바꿀 때 적용되는 독립적인 최종 피해 배율이 아니다. `ap*_4`(원본 타격 횟수), 부위 `hits`, 현재 턴의 피해 정산 1회도 서로 다른 값이다.','',
 '- 원본 표: `content/enemy.tsv` / 부위 행동: `content/monster_parts/behaviors.json`와 `Classes/Data/MonsterPartsData.h`.','- 실제 선택: `nativeEnemyPattern`, `MergeMonsterAttack.inc`, `FograCombatRuntime.inc`.','- 원본 사거리 `_2X=2`. 아래 사거리는 소스 식을 보존한다. 실제 접근 거리는 원본 사거리×최종 표시 줌이며, 발사체 수명/속도와 별개다.','- `ap_cnt`는 원본 컨트롤러 대기값이며 현재 턴 모드에서 그대로 초 단위 쿨다운으로 사용하지 않는다.','- 아래 51종 외 색상 변종 357개 ID의 전체 원본 필드와 부위 정의는 `output/monster-attack-definitions-20261216/all-357.csv`에 있다.','',
 '| ID | 몬스터 | 표 등록 수 | CMF 프로파일 수 | 공격 상태 정의(순서) | 실제 Core 순환 |','|---:|---|---:|---:|---|---|']
for x in report[:51]:
 name=x['name']+(' (포그라)' if x['id']==45 else ' (바하무트)' if x['id']==46 else '')
 native_label='0 (이벤트/중립 대체)' if x['id']==44 else str(x['native_profile_count'])
 seq='→'.join(map(str,x['actual_core_cycle'])) if x['actual_core_cycle'] else '이 보고에 실제 순환 증거 없음'
 states=' / '.join(f"{p['index']}: `{p['attack']}`" for p in x['native_patterns'])
 if x['id']==46:states+=' / 런타임: FIRE→BULLET→ATTACK'
 lines.append(f"| {x['id']} | {name} | {x['registered']} | {native_label} | {states} | {seq} |")
lines+=['','## 몬스터별 전체 정의값','', '각 패턴은 **접근 / 공격 / 복귀 / 휴식 / 원본 타격 수 / 원본 사거리** 순이다. 부위 행동의 배율은 최종 피해 배율로 해석하지 않는다.','']
for x in report[:51]:
 lines += [f"### {x['id']}. {x['name']} — {x['enum']}",'',f"- 기본 상태 `{x['idle']}`, 원본 대기값 `{x['legacy_cooldown']}`.",f"- 이동 `{x['move_handler']}`, 그리기 `{x['draw_handler']}`."]
 for p in x['native_patterns']:lines.append(f"- 패턴 {p['index']}: "+' / '.join(f'`{p[k]}`' for k in ('approach','attack','back','rest','hits','range')))
 for i,a in enumerate(x['part_actions']):lines.append(f"- 부위 행동 {i}: {a['name']}; kind=`{a['kind']}`, native_pattern=`{a['native_pattern']}`, power_pct=`{a['power_pct']}`, hits=`{a['hits']}`.")
 for note in x['notes']:lines.append('- 확인/제한: '+note)
 lines.append('')
lines+=['## 별도 컨트롤러와 현재 미완료 항목','',
 '- 포그라: 상공 레이저 / 본체 방사탄 / 독립 위성 난사를 세 턴으로 순환한다. 기존 프로파일·순환 캡처 수치는 과거 증거이며 현재 세 턴 정의와 구별한다.',
 '- 포그라 레이저: native 빔 접촉 마스크가 있는 경우에만 공통 피해 예산을 한 번 정산한다. 최신 강도와 상태이상은 `boss-attack-patterns.tsv`와 `BossAttackRules.h`, 최신 검증은 `docs/combat-attributes-boss-patterns-20261216.md`를 따른다.',
 '- 위성 몸통을 무조건 공격 판정으로 쓰면 안 된다. 현재 포그라 아레나 경로는 위성 그림 자체를 overlap 대상으로 쓰지 않고 발사탄만 검사한다. 다른 복합 보스의 원본 보조 오브젝트 컨트롤러 전체에 대한 무공격 상태 검증은 별도로 필요하다.',
 '- 스파이더: 표에는 하단 레이저 1개가 등록되어 있다. 다른 자세/원본 SPIDERDRAW 효과가 있다는 사실과 현재 표에서 선택되는 공격 수를 구분해야 한다. 원본 레이저 효과/광역 피해 복구는 별도 미완료 항목이다.',
 '- 바하무트: 일반 표 1개와 달리 런타임 전용 코드가 FIRE/BULLET/ATTACK 3개를 순환한다.',
 '- 고대의 방주: 실제 지역 편성 미사용. 유효 공격 상태가 없는 이벤트 컨트롤러이므로 프로파일의 중립 대체 1개를 공격 패턴 1개라고 보고하면 안 된다.','']
dest=ROOT/'docs/몬스터_공격패턴_정의현황_20261216.md';dest.write_text('\n'.join(lines),encoding='utf-8')
print(json.dumps(dict(report=str(dest.relative_to(ROOT)),json=str((OUT/'definitions.json').relative_to(ROOT)),csv=str((OUT/'all-357.csv').relative_to(ROOT)),base_species=51,palette_ids=len(report),registered_distribution=result['source_count_distribution']),ensure_ascii=False))
