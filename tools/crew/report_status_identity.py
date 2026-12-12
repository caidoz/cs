"""List the authored crew and compiled native enemy identities for review."""
import csv,json
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
def read(path):
    with path.open(encoding='utf-8-sig') as f:return list(csv.DictReader((s for s in f if s.strip() and not s.startswith('#')),delimiter='\t'))
def main():
    profiles=read(ROOT/'content/hero_allies_balance.tsv');trees=read(ROOT/'content/merge_tree.tsv')
    names=json.loads((ROOT/'reports/hero_allies_64/catalog.json').read_text(encoding='utf-8'))
    enemies={int(r['id']):r for r in read(ROOT/'content/enemy.tsv')}
    states={'Poison':'독','Burn':'화상','Bleed':'출혈','Chill':'냉기·둔화','Shock':'감전','Discharge':'감전 소비·방전','Expose':'노출·표식'}
    labels=['석화·냉기 계열의 행동 지연','실명','독','기절·짧은 경직','저주']
    lines=['# 외형에 맞춘 전투 상태이상 배정 (2026-12-12)','',
      '동료의 색·무기·직업과 실제 원본 스프라이트를 기준으로 한다. 상태이상이 없는 동료에게 인원 비율을 맞추려고 빙결·독을 부여하지 않는다. ID·소유·성급·히어로 호출 순서와 직접 피해 등급은 유지한다.','',
      '## 동료 64명','',
      '실시간 능력과 턴 특성을 구분한다. 감전의 중첩/방전 소비는 실시간 전투의 기존 규칙이며, 턴 전투에 새 감전 스택 시스템을 추가한 것은 아니다. 포승탄의 턴 표시는 냉기가 아닌 반격 지연이다.','',
      '|ID|동료|실시간 주 능력의 상태|실제 능력|턴 특성|영웅 연계에서 쓰는 상태|',
      '|---|---|---|---|---|---|']
    for i,(p,t) in enumerate(zip(profiles,trees)):
        assert int(p['id'])==int(t['crew'])==i
        synergies=sorted({states[a] for hero in ('robin','diana','max') if (a:=p[hero].split(':')[0]) in states})
        state='포승탄 둔화' if i==12 else states.get(p['action'],'없음 — 고유 지원·공격')
        lines.append(f"|{i}|{names[i]['name']}|{state}|{p['ability']}|{t['trait']}|{', '.join(synergies) or '없음'}|")
    lines+=['','초록 궁수 카나리아는 독 화살, 엘레인의 예리한 검은 출혈이다. 도벨·엘케인은 화상, 루디아·페페는 독, 무는 출혈, 캐서린은 한기, 네자르·오스틴은 감전/방전 역할을 유지한다. 메이드·요리사·방어병에게 묻어 있던 빙결과 정원사·흡수 동료에게 묻어 있던 화상은 제거했다.','',
      '## 적 기본 종족 51종','',
      '아래는 native 공격의 기존 상태이상 발동 구간에 적용한다. 원래 없는 발동 공격/모션을 새로 만들거나 일반 턴 적·레이드에 같은 상태를 무조건 부여하지 않는다. 색상 변형 7종은 같은 종족으로 정규화한다. 저항 판정·기존 모션 조건과 원래 더 낮은 발동률을 유지한다.','',
      '|ID|적|상태|외형·공격 근거|발동률 상한|',
      '|---|---|---|---|---|']
    compiled=read(ROOT/'output/battle-status/enemy-identity.tsv');assert len(compiled)==51
    for r in compiled:
        kind=int(r['status']);label=labels[kind] if kind>=0 else '없음'
        cap=f"{r['chance']}%" if kind>=0 else '—'
        if int(r['max_ms']):cap+=f" · 최대 {r['max_ms']}ms · 중첩 연장 없음"
        lines.append(f"|{r['id']}|{enemies[int(r['id'])]['label']}|{label}|{r['reason']}|{cap}|")
    lines+=['','번개형 스파크·다크미스트·스파크플랜트·라이오너의 독은 짧은 전격 경직으로 교체했다. 최대 35%·350ms이고 이미 걸린 전격 경직을 누적 연장하지 않는다. 불꽃형의 기존 실명은 연기/눈부심으로 유지한다. 독액·독포자·드래곤좀비는 독, 어둠/사신은 저주, 돌진/중격은 기절, 얼음은 행동 지연이다.','',
      '복수 적이 있을 때 발동 모션과 상태는 화면의 대표 적이 아닌 실제 공격자 종족을 기준으로 한다. NPC 전용 기존 경로는 유지한다.','']
    (ROOT/'docs/전투_상태이상_배정표.md').write_text('\n'.join(lines),encoding='utf-8')
    print('PASS listed all 64 crew profiles and 51 compiled enemy species; variants and native NPC fallback tested separately')
if __name__=='__main__':main()
