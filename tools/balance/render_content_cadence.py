"""Offline Korean cadence review: interactive charts, editable budget workbook."""
from pathlib import Path
import json
from openpyxl import Workbook
from openpyxl.styles import Alignment, Font, PatternFill
from openpyxl.utils import get_column_letter

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/onboarding/content-cadence-v2'
plan=json.loads((OUT/'plan.json').read_text(encoding='utf8'))
report=json.loads((OUT/'simulation.json').read_text(encoding='utf8'))

page='''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>캐슬 서바이버 · 180일 콘텐츠 성장 설계</title>
<style>*{box-sizing:border-box}body{margin:0;background:#0b1428;color:#edf3f5;font:16px/1.75 "Malgun Gothic",sans-serif}main{max-width:1240px;margin:auto;padding:36px 24px}h1{font-size:32px;line-height:1.4;margin:4px 0 16px}h2{font-size:23px;margin:36px 0 12px;color:#ffd277}h3{margin:0 0 8px;font-size:19px}p{margin:10px 0;color:#bbced7}a{color:#7edce1}strong,b{color:#ffd277}table{border-collapse:collapse;width:100%;font-size:14px}th,td{border:1px solid #395466;padding:12px;text-align:left;vertical-align:top}th{background:#1c3243}.flag{border-left:4px solid #ffd277;padding:18px 22px;background:#152637}.controls{display:flex;flex-wrap:wrap;gap:18px;padding:18px;background:#173044;align-items:center}.controls select{background:#0b1428;color:#fff;padding:8px;border:1px solid #688496}.cards{display:grid;grid-template-columns:repeat(3,1fr);gap:14px;margin:16px 0}.card{background:#132637;border:1px solid #3b5667;padding:18px}.large{font-size:26px;color:#7edce1}.meta{font-size:13px;color:#a9c1cd}.plots{display:grid;grid-template-columns:1.5fr 1fr;gap:18px}.plot{padding:16px;background:#101f30;border:1px solid #314b60}.plot svg{width:100%;height:auto}.axis{fill:#aac0cd;font-size:12px}.tick{stroke:#294458;stroke-width:1}#day{width:100%;accent-color:#ffd277}.milestone{display:grid;grid-template-columns:90px 1fr;border-bottom:1px solid #314b60;gap:20px;padding:17px 0}.milestone.future{opacity:.6}.pill{border:1px solid #5e7d90;font-size:12px;padding:3px 6px;margin-left:8px}.mode{margin:16px 0;padding:22px;background:#132637;border:1px solid #425e72}.tag{color:#7edce1}.scroll{overflow:auto}.warning{color:#ffcf8b}.legend{display:flex;gap:20px;font-size:13px}.blue{color:#70d8ee}.yellow{color:#ffd277}li{margin:8px 0}code{color:#81d5de}details{border:1px solid #395466;padding:12px 18px;margin:16px 0}summary{cursor:pointer;color:#ffd277}@media(max-width:800px){.plots,.cards{grid-template-columns:1fr}.milestone{grid-template-columns:64px 1fr}h1{font-size:25px}main{padding:24px 16px}td,th{padding:9px}}
</style><main><p class="tag">캐슬 서바이버 / 콘텐츠·경제 설계 v2 / 2026-12-07</p><h1>매주, 보상이 아니라<br>판단하는 방식이 달라지게.</h1>
<div class="flag"><b>설계·시뮬레이션 결과이며, 게임에 반영되지 않은 v2입니다.</b><br>현재 실행 버전은 누적 플레이 4시간 보호와 20/45/90분 모드 해금(v1)을 사용합니다. 아래 활동일·원정일지·조각 수급·신규 던전은 제안입니다. 실제 계정/재화/소유권/서버에는 쓰지 않았습니다.</div>
<p>첫날 공성전 연습, 3일차 레이드, 5일차 장비 던전, 7일차 진형 확장, 10일차 거너. 이후 동료 전용 원정과 30일차 부메랑헌터가 새 조합을 만듭니다. 캐릭터와 그리드는 날짜만 지나면 지급하는 방식이 아닙니다.</p>
<h2>먼저, 무료 수급으로 도달하는가</h2><div class="controls"><label>기준 <select id="version"><option value="proposed">제안 v2</option><option value="current">현행 보상 예산</option></select></label><label>하루 이용 <select id="minutes"><option>15</option><option selected>30</option><option>60</option></select>분</label><label>다른 곳에 쓰는 다이아 <select id="spend"><option>0</option><option selected>50</option><option>100</option></select>/일</label><label>표시 기간 <select id="horizon"><option selected>56</option><option>90</option><option>180</option></select>일</label></div>
<p class="meta">결제·광고·미구현 도전과제 보상 제외. 비교 모델: 30분 중 일반 전투 15승, 동료 카드 20장/30분은 시나리오 가정. 실제 플레이 속도 관측값이 아닙니다. 달력 출석/월간 패스는 2026-12-07부터 실제 날짜로 계산합니다.</p>
<div class="cards" id="results"></div><div class="plots"><div class="plot"><h3>누적 무료 다이아와 사용</h3><div class="legend"><span class="blue">━ 누적 획득</span><span class="yellow">┄ 확장 + 다른 소비</span></div><div id="gemchart"></div></div><div class="plot"><h3>추가 히어로 조각 / 100</h3><div id="herochart"></div><p class="meta">100조각이 되는 날 실제 해금. 기존 캐릭터나 조각을 회수하지 않습니다.</p></div></div>
<label id="daylabel"></label><input type="range" id="day" min="1" max="56" value="30"><div id="daydetail"></div>
<h2>권장 목표표</h2><div class="scroll"><table><tr><th>시점</th><th>큰 변화</th><th>수급/개방 근거</th></tr><tr><td>1일</td><td>공성전 연습</td><td>기본 안내 + 일반 15승. 실제 온라인 매칭은 아님</td></tr><tr><td>3일</td><td>거대 보스 레이드</td><td>일지 3장 + 30승. 첫 해금 즉시 도전 1회 보장. 개발용 TestAlwaysOpen을 운영 증거로 쓰지 않음</td></tr><tr><td>5일</td><td>장비빨 던전</td><td>동료·자동 합류 영웅을 빼고 장비만으로 빌드</td></tr><tr><td>7일</td><td>16→20칸</td><td>3,000 다이아. 일지 7장 누적 예산으로 가격 충당</td></tr><tr><td>약 10일</td><td>거너 합류</td><td>거너 우선 조각 지급. 30분 모델·365개 달력 시작 위상에서 9~10일</td></tr><tr><td>14일</td><td>동료 원정</td><td>착용 장비는 고정, 새로운 장비 카드 없이 동료만 합성</td></tr><tr><td>약 21일</td><td>20→24칸</td><td>추가 8,000 / 누적 11,000 다이아</td></tr><tr><td>28~30일</td><td>주간 규칙 + 부메랑헌터</td><td>헌터 29~31일 예산. 새 캐릭터는 검사 뒤에 자동 합류</td></tr><tr><td>42일 후보</td><td>성을 조작하는 철도 돌파</td><td>별도 물리/조작 프로토타입 통과 시 제공. 미완성이면 기존 의뢰로 같은 보상 수령</td></tr><tr><td>약 56일</td><td>24→28칸</td><td>추가 15,000 / 누적 26,000. 50다이아/일 다른 소비 시 기본 모델 56일</td></tr><tr><td>70~180일</td><td>주간 규칙·상위 보스·성 완성</td><td>새 재화를 늘리지 않고 빌드/기믹 로테이션. 사자왕의 성은 기존 약 6개월 예산 목표</td></tr></table></div>
<p>1·2·4주에 세 번 확장하려면 28일에 <b>26,000</b> 다이아를 모아야 합니다. 보석을 더 쓰는 성장도 고려해 <b>1·3·8주</b>를 권장합니다. 첫 56장 지원 26,000은 큰 경제 변경이므로 기존 보상을 조금 고쳤다고 표현하지 않습니다.</p>
<h2>콘텐츠 공급 타임라인</h2><div id="timeline"></div>
<h2>새 모드는 이렇게 달라야 합니다</h2><div id="modes"></div>
<h2>보상이 늘어도 숙제는 늘리지 않기</h2><ul><li><b>하루 보상 슬롯 1개</b>: 일반 원정이나 열린 던전 중 선택. 던전 3개를 모두 돌아도 일지 다이아가 3배가 되지 않습니다.</li><li><b>실패·미완료는 소모 없음</b>: 성공 정산 때 슬롯 소비와 지갑/아이템/receipt를 하나의 체크포인트로 확정합니다. 연출은 다시 지급하지 않습니다.</li><li><b>3일치 재료 슬롯 보관</b>: 놓친 날의 재료는 짧게 따라잡을 수 있게 하되 일지 해금 단계는 서버 날짜당 최대 1장입니다. 결석으로 기존 장을 초기화하지 않습니다.</li><li>신규 모드 전체가 공유하는 하루 추가 재료 상한: 철 8 / 가죽 4 / 천 4 / 목재 8. 기존 두 번 수금 기본 생산 대비 각각 <b>4.17%</b>. 골드/증표를 무한 반복 지급하지 않습니다.</li><li>레이드 날은 다른 챌린지를 대체합니다. 30분 안에서 일반 전투·성장 20~25분 + 선택 콘텐츠 3~5분을 목표로 실제 시간을 측정합니다.</li></ul>
<h2>정착 보상 예산 · 중복 계산 없이</h2><div class="scroll"><table><tr><th>구간</th><th>새 일지 예산</th><th>누적</th><th>연결되는 목표</th></tr><tr><td>1~7장</td><td>300/300/400/400/450/500/650</td><td>3,000</td><td>첫 확장 3,000</td></tr><tr><td>8~21장</td><td>500×14 + 21장 추가 1,000</td><td>11,000</td><td>두 번째 확장 추가 8,000</td></tr><tr><td>22~56장</td><td>400×35 + 56장 추가 1,000</td><td>26,000</td><td>세 번째 확장 추가 15,000</td></tr><tr><td>57장 이후</td><td>장당 100 + 7장마다 300</td><td>28장 주기 4,000</td><td>초반 지원은 반복하지 않고 저축 경로 유지</td></tr></table></div>
<p>이 예산은 현재 지급하지 않는 <b>새 성장 일지 제안</b>입니다. 기존 출석·무료 패스는 별도 원장에 더하고, 300다이아/일 성장 월정액은 유료이므로 제외했습니다. 플랫폼 도전과제의 820점은 다이아가 아니며 보상으로 세지 않았습니다.</p>
<h2>히어로 10일/30일을 만드는 방법</h2><p>현재의 ‘조각이 적은 잠긴 영웅’ 선택은 두 명의 해금일을 비슷하게 만듭니다. 제안은 <b>거너 우선 → 부메랑헌터</b>입니다. 일일 무료 2와 기존 달력 조각은 유지하고, 기존 지역 완주 보상만 거너 대상 <b>8개</b>, 이후 헌터 대상 <b>2개</b>로 조정합니다. 현재 3개에서 달라지는 수량이며 새 조각 보상처를 추가하지 않습니다.</p>
<p>지역 한 번 완주/일을 가정하면 365개의 시작 날짜에서 거너 9~10일, 헌터 29~31일입니다. 15분 이용 모델은 FIFTEEN_MINUTE_HERO_DAYS, 60분 모델은 SIXTY_MINUTE_HERO_DAYS입니다. 첫날 4시간을 몰아 하는 모델은 FIRST_FOUR_HOUR_HERO_DAYS입니다. 지역 조각 보상은 하루 첫 3회로 제한합니다. 날짜를 강제로 기다리게 하는 해금이 아닙니다.</p>
<h2>화폐/저장/소유권 계약</h2><ol><li>진형 확장은 기존 구매 로직으로만 완료합니다. 16/20/24/28/32 네 행 모양·단계당 4칸·3,000/8,000/15,000 비용·마지막 grid_32 19,900원 전용은 유지합니다.</li><li>공용 주장 장비 진형과 실제 보유 장비/동료를 사용합니다. 대여·미리보기·신규 모드 진입으로 아이템이나 paid capacity를 주지 않습니다.</li><li>신규 모드는 별도 mode/run ID와 스냅샷/seed/소유 roster/실제 진형 단계를 저장합니다. 기존 일반/PVP/BR7 저장을 재사용해서 덮어쓰지 않습니다.</li><li>승리 proof와 공유 보상 슬롯 receipt, 최종 재화/아이템을 NetCheckpoint 성공 전 함께 확정합니다. 그 뒤에 로컬 run을 지우고 SharedReward를 보여 줍니다.</li><li>레이드 증표 첫 3회 한도, 지역 기반 적 능력치, 실제 자동 합류 보유 마스크를 유지합니다. 신규 던전에서 레이드 증표를 우회 발급하지 않습니다.</li><li>모든 신규 모드 첫 층은 기본 16칸 무과금 장비로 실제 Core 입력 검증합니다. 캐릭터/진형이 늘었다고 적 체력을 따라 올려 성장을 무효화하지 않습니다.</li></ol>
<h2>공식 사례에서 가져온 것</h2><div id="sources"></div><p class="meta">해금 일수와 잔존율 효과는 경쟁사의 공개 자료로 확인할 수 없습니다. 위 날짜는 우리 게임의 수급·플레이 예산으로 세운 가설이며 실사용자 지표로 보정해야 합니다.</p>
<h2>구현 순서와 통과 조건</h2><ol><li><b>일지·수급·해금·저장</b>: 기존 계정 재잠금/재지급 없음, 일자 역행·중복 요청·동시 정산·suspend 재시작 검증.</li><li><b>장비빨 던전</b>: 릴에서 동료 0개, 자동 지원 히어로 없음, 실제 장비로 처음부터 끝까지 플레이 가능, 기본 16칸 클리어 검증.</li><li><b>동료 원정·주간 규칙</b>: 장비 릴 0개, 스냅샷 외부 저장 금지, 실제 소유 동료만, 기존 획득처로 진입 가능.</li><li><b>철도 돌파</b>: 실제 이동·점프·탄막 충돌, 철로 접촉, 패드/터치 취소·화면 비율/안전 영역 검증. 단순 전투 화면의 이름만 바꿔 출시하지 않음.</li></ol>
<details><summary>실측할 지표와 실험 방법</summary><div id="metrics"></div><p>기존 v1과 v2를 같은 유입/플랫폼/과금 상태의 코호트에서 비교합니다. 각 해금 직전/직후의 세션 종료 이유를 함께 보고, 보상이 늘어난 효과와 새 규칙의 효과를 분리합니다. 장비 던전 출시 전에는 ‘같은 보상+기존 의뢰’ 대조 조건도 둡니다. D1/D7/D30 목표 개선 폭이나 표본 수는 현재 실제 기초 데이터 없이 수치로 만들어 내지 않습니다.</p></details>
<p><a href="cadence-budget.xlsx">편집용 Excel</a> · <a href="plan.json">설계 JSON</a> · <a href="simulation.json">180일 시뮬레이션</a> · <a href="live-economy.json">현재 코드의 컴파일 추출값</a> · <a href="validation.txt">검증/적용 범위</a></p></main>
<script>const plan=PLAN_DATA,report=REPORT_DATA;const $=s=>document.querySelector(s);let chosen;function label(d){return d==null?'180일 내 미달':d+'일'}function selected(proposed){return report.scenarios.find(s=>s.proposed===proposed&&s.minutes===+$('#minutes').value&&s.other_spend===+$('#spend').value&&s.first_session===null)}function plot(rows){const W=650,H=300,L=55,R=18,T=22,B=42,n=rows.length,ymax=Math.max(3000,Math.ceil(Math.max(...rows.map(x=>x.earned))/5000)*5000),x=d=>L+(W-L-R)*(d-1)/Math.max(1,n-1),y=v=>H-B-(H-T-B)*v/ymax;let svg=`<svg viewBox="0 0 ${W} ${H}" role="img" aria-label="누적 다이아 획득과 사용 추이"><text class="axis" x="5" y="14">다이아</text>`;for(let i=0;i<=4;i++){let v=ymax*i/4;svg+=`<line class="tick" x1="${L}" x2="${W-R}" y1="${y(v)}" y2="${y(v)}"/><text class="axis" x="${L-8}" y="${y(v)+4}" text-anchor="end">${Math.round(v/1000)}k</text>`}for(const d of [1,Math.round(n/2),n])svg+=`<text class="axis" x="${x(d)}" y="${H-13}" text-anchor="middle">${d}일</text>`;for(const [fn,color,dash]of [[r=>r.earned,'#70d8ee',''],[r=>r.grid_spent+r.other_spent,'#ffd277','7 4']]){let points=rows.map(r=>x(r.day)+','+y(fn(r))).join(' ');svg+=`<polyline points="${points}" fill="none" stroke="${color}" stroke-width="3" stroke-dasharray="${dash}"/>`}return svg+'</svg>'}function draw(){chosen=selected($('#version').value==='proposed');const n=+$('#horizon').value;$('#day').max=n;if(+$('#day').value>n)$('#day').value=n;let d=+$('#day').value,r=chosen.rows[d-1];$('#results').innerHTML=`<div class="card"><h3>20 / 24 / 28칸 구매</h3><div class="large">${chosen.grid_days.map(label).join(' · ')}</div><span class="meta">실제 비용 순서대로 결제한 모델</span></div><div class="card"><h3>거너 / 부메랑헌터</h3><div class="large">${chosen.hero_days.map(label).join(' · ')}</div><span class="meta">각 100조각 기준</span></div><div class="card"><h3>${d}일째 보유 다이아</h3><div class="large">${r.wallet.toLocaleString()}</div><span class="meta">${r.grid_cells}칸 / 누적 획득 ${r.earned.toLocaleString()}</span></div>`;$('#gemchart').innerHTML=plot(chosen.rows.slice(0,n));$('#herochart').innerHTML=`<svg viewBox="0 0 360 240" role="img" aria-label="선택한 날 영웅 조각"><text class="axis" x="14" y="28">${d}일째 · 목표 100개</text>${[['거너',r.gunner,80,'#70d8ee'],['부메랑헌터',r.hunter,160,'#ffd277']].map(([t,v,y,c])=>`<text fill="#fff" x="14" y="${y-18}" font-size="16">${t} ${v}/100</text><rect x="14" y="${y}" width="330" height="22" fill="#23394a"/><rect x="14" y="${y}" width="${3.3*v}" height="22" fill="${c}"/>`).join('')}</svg>`;$('#daylabel').textContent=d+'일 시점';$('#daydetail').textContent=`날짜 ${r.date} / 누적 일반 ${r.waves}승 / 일지 ${r.journal}장 / 확장 소비 ${r.grid_spent.toLocaleString()} / 다른 소비 ${r.other_spent.toLocaleString()}`;$('#timeline').innerHTML=plan.milestones.map(m=>`<div class="milestone ${d<m.day?'future':''}"><b>D${m.day}</b><div><h3>${m.title}</h3>${m.change}<br><span class="meta">${m.gate} / ${m.status}</span></div></div>`).join('')}$('#modes').innerHTML=plan.challenges.map(m=>`<div class="mode"><p class="tag">D${m.day} 후보 · ${m.length_minutes}분 · ${m.effort}</p><h3>${m.title}</h3><p><b>릴 규칙</b> ${m.draw_pool}</p><p><b>판단 변화</b> ${m.decision}</p><ul>${m.rules.map(x=>'<li>'+x+'</li>').join('')}</ul><p><b>보상</b> ${m.reward}</p></div>`).join('');$('#sources').innerHTML=plan.references.map(s=>`<p><a href="${s.url}" target="_blank" rel="noreferrer">${s.title}</a><br>${s.evidence}</p>`).join('');$('#metrics').innerHTML='<ul>'+plan.metrics.map(x=>'<li>'+x+'</li>').join('')+'</ul>';for(const id of ['version','minutes','spend','horizon','day'])$('#'+id).addEventListener('input',draw);draw();</script></html>'''
payload=lambda x:json.dumps(x,ensure_ascii=False,separators=(',',':')).replace('</',r'<\/')
for token,minutes,first in [('FIFTEEN_MINUTE_HERO_DAYS',15,None),('SIXTY_MINUTE_HERO_DAYS',60,None),('FIRST_FOUR_HOUR_HERO_DAYS',30,240)]:
 scenario=next(s for s in report['scenarios'] if s['proposed'] and s['minutes']==minutes and s['other_spend']==0 and s['first_session']==first)
 page=page.replace(token,'/'.join(str(day)+'일' for day in scenario['hero_days']))
page=page.replace('매주, 보상이 아니라<br>판단하는 방식이 달라지게.', '매주 달라지는 전투,<br>이어지는 성장 보상.')
page=page.replace('하루 추가 재료 상한: 철 8 / 가죽 4 / 천 4 / 목재 8.', '기본 재료는 철 8 / 가죽 4 / 천 4 / 목재 8. 21장 이후 난도 II 실제 클리어 시 2배, 56장 이후 난도 III 실제 클리어 시 3배까지 증가합니다.')
page=page.replace('각각 <b>4.17%</b>. 골드/증표', '기본 <b>4.17%</b>, 상위 <b>8.33%</b>, 최상위 <b>12.5%</b>. 골드/증표')
page=page.replace('달력 출석/월간 패스는 2026-12-07부터 실제 날짜로 계산합니다.', '달력 출석/월간 패스는 2026-12-07부터 실제 날짜로 계산합니다. 보스는 두 비교군 모두 3일 운영 주기를 가정하며, 개발용 상시 개방은 운영 수급으로 세지 않습니다.')
small={k:report[k] for k in ('live','scenarios','assumptions')}
(OUT/'index.html').write_text(page.replace('PLAN_DATA',payload(plan)).replace('REPORT_DATA',payload(small)),encoding='utf8')

wb=Workbook();wb.remove(wb.active)
def sheet(name,headers,rows):
 ws=wb.create_sheet(name);ws.append(headers)
 for row in rows:ws.append(row)
 ws.freeze_panes='A2';ws.auto_filter.ref=ws.dimensions
 for cell in ws[1]:cell.fill=PatternFill('solid',fgColor='173044');cell.font=Font(name='맑은 고딕',bold=True,color='FFFFFF');cell.alignment=Alignment(wrap_text=True)
 for row in ws.iter_rows(min_row=2):
  for c in row:c.font=Font(name='맑은 고딕',size=10);c.alignment=Alignment(vertical='top',wrap_text=True)
 for col in ws.columns:
  letter=get_column_letter(col[0].column);ws.column_dimensions[letter].width=min(60,max(16,max(len(str(c.value or '')) for c in col[:50])+2))
 return ws
sheet('읽기',['구분','내용'],[
 ['적용 상태','제안/시뮬레이션. 새 던전·일지 다이아·조각 수량·날짜 해금은 게임 미반영'],
 ['기본 가정','무과금·광고 제외. 하루 30분 중 일반 15승. 나머지는 성장/선택 콘텐츠. 실측 아님'],
 ['목표','거너 10일·부메랑헌터 30일 / 진형 7·21·56일'],
 ['가격','3,000 / 8,000 / 15,000 다이아, 최종 grid_32 19,900원 현금 전용 유지'],
 ['일지예산 편집','일지예산 B열은 편집 가능한 지급안, C열 누적은 Excel 수식. 다른 시트의 시나리오는 재시뮬 필요'],
 ['재실행','tools/balance/cadence_audit.cmd → python tools/balance/simulate_content_cadence.py → python tools/balance/render_content_cadence.py'],
 ['출석 위상','실제 달력 날짜/월말 조각·다이아를 반영. 365개 시작 날짜로 영웅 시점 민감도 계산'],
 ['제외','결제·광고·미구현 도전과제의 보상. 820점은 다이아가 아님'],
 ['보상 계약','최종 지갑·소유 아이템·성공 proof·공유 슬롯 receipt를 NetCheckpoint 후 reveal. 실패/미완료는 보상 슬롯 미소모'],
 ['신규 모드','장비빨 던전 → 동료 원정/주간 규칙 → 철도 돌파 프로토타입 순서'],
 ['잔존율','실사용자 유지율이나 경쟁사 실제 해금 일수를 검증한 데이터가 아님']])
sheet('타임라인',['활동일 목표','변화','플레이 변화','조건','상태'],[[m['day'],m['title'],m['change'],m['gate'],m['status']] for m in plan['milestones']])
sheet('신규모드',['모드','목표일','분','릴/장비 규칙','새 판단','검증 규칙','보상','우선순위'],[[m['title'],m['day'],m['length_minutes'],m['draw_pool'],m['decision'],'\n'.join(m['rules']),m['reward'],m['effort']] for m in plan['challenges']])
sheet('재료_성장',['개방 일지장','철','가죽','천','목재','기본 두 번 수금 대비 %','추가 조건'],[[t['day'],*t['counts'],t['bonus_pct'],'해당 난도 실제 클리어. 모드 전체 공유 슬롯 1개'] for t in report['material_tiers']])
budget=sheet('일지예산',['누적 장','지급안(편집 가능)','누적 일지','확장 구매 계획','확장 누적','일지 예산 잔액'],[])
from simulate_content_cadence import journal_gems
for day in range(1,181):
 row=day+1;cost=3000 if day==7 else 8000 if day==21 else 15000 if day==56 else 0
 budget.append([day,journal_gems(day),f'=SUM(B$2:B{row})',cost,f'=SUM(D$2:D{row})',f'=C{row}-E{row}'])
 budget.cell(row,2).font=Font(name='맑은 고딕',color='0072C6')
budget.auto_filter.ref=budget.dimensions
sheet('시나리오',['현재/제안','분/일','다른 소비/일','첫 세션 분','20칸 도달','24칸 도달','28칸 도달','거너','부메랑헌터'],[
 ['제안' if s['proposed'] else '현행 예산',s['minutes'],s['other_spend'],s['first_session'] or s['minutes'],*[v or '180일 내 미달' for v in s['grid_days']],*[v or '180일 내 미달' for v in s['hero_days']]] for s in report['scenarios']])
reference=next(s for s in report['scenarios'] if s['proposed'] and s['minutes']==30 and s['other_spend']==50 and s['first_session'] is None)
sheet('30분_소비50',['일','달력','출석 다이아','패스 다이아','새 일지 다이아','총획득 누적','확장 누적','다른 소비 누적','남은 다이아','진형칸','거너조각','헌터조각','일지장'],[
 [r['day'],r['date'],r['sources']['attendance'],r['sources']['pass'],r['sources']['journal'],r['earned'],r['grid_spent'],r['other_spent'],r['wallet'],r['grid_cells'],r['gunner'],r['hunter'],r['journal']] for r in reference['rows']])
sheet('달력민감도',['시작일','거너 도달일','헌터 도달일','20칸','24칸','28칸'],[[s['start'],*s['hero_days'],*s['grid_days']] for s in report['calendar_phase']])
native=[]
for month,days in report['live']['attendance'].items():
 for i,reward in enumerate(days,1):native.append([f'{month}일 월 출석',i,reward['gems'],reward['fragments']])
sheet('컴파일_현재보상',['항목','단계/날짜','다이아','조각'],native+[[f'무료 패스 {p}',i+1,t['gems'],0] for p,tiers in enumerate(report['live']['passes']) for i,t in enumerate(tiers)])
sheet('출처',['자료','URL','참고 근거'],[[s['title'],s['url'],s['evidence']] for s in plan['references']])
wb.calculation.fullCalcOnLoad=True
wb.save(OUT/'cadence-budget.xlsx')
print(OUT/'index.html');print(OUT/'cadence-budget.xlsx')
