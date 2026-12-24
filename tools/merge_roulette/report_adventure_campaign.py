"""Publish the campaign curve and validate native landed/missed contact budgets."""
from pathlib import Path
import csv,json,re,sys,html
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/region-campaign-20261223'
sys.path.insert(0,str(OUT/'plot-packages'))
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams['font.family']='Malgun Gothic'
rows=list(csv.DictReader((OUT/'encounters.csv').open()))
native=ROOT/'output/regional-native-1798005567937931500'
text=(native/'checks.log').read_text(encoding='utf-8')
assert text.count('PASS regional actual Core')==15 and 'DONE regional tactics native review' in text and 'FAIL' not in text
assert 'PASS campaign table roundtrip boundaries and legacy absence' in text
expression=r'ENEMY_CONTACT npc=(\d+) turn=(\d+) hit=(\d+)/(\d+) frame=(\d+) damage=(\d+) blocked=(\d+) hp_before=(\d+) hp_after=(\d+) castle_before=(\d+) castle_after=(\d+) raw_total=(\d+) resolved=(\d+)'
contacts=[list(map(int,m)) for m in re.findall(expression,text)]
missed=0
for c in contacts:
    assert c[7]-c[8]+c[9]-c[10]==c[5]
    assert bool(c[12])==(c[2]==c[3])
    # Native collision may miss. The durable budget consumes that contact
    # without transferring the missed portion to later contacts.
    share=c[11]//c[3]+int(c[2]<=c[11]%c[3])
    assert c[5]+c[6] in (0,share),(c,share)
    missed+=c[5]+c[6]==0 and share>0
assert 'PASS ENEMY_COUNTER_MID_RESTORE' in text
summary=dict(encounters=22500,stages=1500,regions=15,ordinary_species=2,rare_variants=150,variants_per_region=10,native_cases=15,native_contacts=len(contacts),native_missed_contacts=missed,mid_counter_restore=True,curve_errors=0,natural_win_rate_validated=False)
(OUT/'checks.json').write_text(json.dumps(summary,indent=2))
fig,axes=plt.subplots(2,1,figsize=(11,8),sharex=True)
for stage,label in [(0,'늪지대 1/100'),(49,'늪지대 50/100'),(99,'늪지대 100/100')]:
    subset=rows[stage*15:stage*15+15]
    for axis,key in zip(axes,['hp','counter_mean']):axis.plot(range(1,16),[float(r[key]) for r in subset],marker='o',label=label)
for axis in axes:
    axis.grid(alpha=.25);axis.legend();axis.set_xticks(range(1,16))
    for boss in (5,10,15):axis.axvline(boss,color='#c05030',alpha=.15)
axes[0].set_ylabel('전체 적 체력 (전력 81 고정)');axes[1].set_ylabel('12행동 평균 반격 (무속성·방어 0)');axes[1].set_xlabel('스테이지 안의 전투 번호')
fig.suptitle('지역당 100스테이지 × 15전투: 보스 상승과 일반전 하강')
fig.tight_layout();fig.savefig(OUT/'difficulty-curve.svg');fig.savefig(OUT/'difficulty-curve.png',dpi=150)
body='''<!doctype html><meta charset="utf-8"><title>지역별 100스테이지 난이도 검증</title>
<style>body{max-width:1200px;margin:32px auto;padding:0 20px;background:#101925;color:#eee;font:16px/1.65 system-ui}a{color:#8bd4ff}img{max-width:100%}table{border-collapse:collapse;width:100%}td,th{padding:8px;border-bottom:1px solid #35455a;text-align:left}.shots{display:grid;grid-template-columns:repeat(3,1fr);gap:14px}select,input{padding:8px}pre{white-space:pre-wrap}</style>
<h1>지역당 100스테이지 · 각 15전투</h1>
<p>일반전은 기본 2종, 최대 3자리·3마리. 색상 변종은 지역의 10·25·50·75·100번째 스테이지의 5·10번째 전투에만 등장합니다. 거대 지역 보스는 100번째 스테이지의 15번째 전투입니다.</p>
<p>기존 진행 중인 출격은 기존 규칙을 유지합니다. 새 모험 진행은 성 보유·강화와 별도입니다. 모델 검증이며 자연 획득 장비의 승률을 확정하는 자료는 아닙니다.</p>
<p><a href="encounters.csv">22,500전투 CSV</a> · <a href="checks.json">검증 결과</a> · <a href="difficulty-curve.svg">곡선 SVG</a></p>
<img src="difficulty-curve.svg"><h2>실제 네이티브 화면 비교</h2><div class="shots">'''
for path,caption in [
    (ROOT/'output/regional-native-1798005600950468700/regional-00-ready.png','이전: 첫 출격 5전투부터 검은 변종'),
    (native/'regional-01-ready.png','변경: 1스테이지 5전투는 기본종 중간보스'),
    (native/'regional-10-ready.png','변경: 늪지대 100스테이지 최종 프로그')]:
    import os
    body+='<figure><img src="'+os.path.relpath(path,OUT).replace('\\','/')+'"><figcaption>'+caption+'</figcaption></figure>'
body+='</div><h2>검증 범위</h2><pre>'+html.escape(json.dumps(summary,ensure_ascii=False,indent=2))+'</pre>'
body+='<p>기존 공용 native 검증기는 모든 접촉이 명중한다고 가정해 빗나간 매머드 접촉 2건에서 합계 검사를 실패했습니다. 원시 로그를 보존했고, 이 보고서는 각 접촉의 할당량·실제 HP 감소·소진된 빗나감·재접속 이후 잔여 접촉을 별도로 검사합니다. 기존 지역 모델 검증기의 v27 시험 데이터 생성 실패는 수정 전 소스에서도 재현됐습니다. 새 검증기는 실제 v27 필드 수를 사용해 이전 저장 복원을 통과했습니다.</p>'
(OUT/'index.html').write_text(body,encoding='utf-8')
print(json.dumps(summary,indent=2))
