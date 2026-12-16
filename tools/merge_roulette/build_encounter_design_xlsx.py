"""Build the local encounter design workbook from the native C++ export."""
from pathlib import Path
import csv, re, hashlib, json
from collections import Counter, defaultdict
from PIL import Image, ImageChops
from openpyxl import Workbook, load_workbook
from openpyxl.drawing.image import Image as XLImage
from openpyxl.styles import Font, PatternFill, Alignment
from openpyxl.utils import get_column_letter
from openpyxl.worksheet.pagebreak import Break

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/encounter-design-20261215'
IMG=OUT/'images'; IMG.mkdir(exist_ok=True)
DEST=ROOT/'docs/기획_몬스터_패턴_스테이지_구성.xlsx'
def read(name):
    with (OUT/name).open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f,delimiter='\t'))
enc=read('encounters.tsv'); mons=read('monsters.tsv'); matches={int(r['npc']):r for r in read('matchups.tsv')}
with (ROOT/'content/enemy.tsv').open(encoding='utf-8-sig') as f:
    names={int(r['id']):r['label'] for r in csv.DictReader((l for l in f if not l.startswith('#')),delimiter='\t')}
src=(ROOT/'Classes/RaidRegionScenery.h').read_text(encoding='utf-8-sig')
stage_names=re.findall(r'u8"([^"]+)"',src.split('Names[Count]')[1].split('};')[0])
elements=['물리','화염','냉기','번개','신성','암흑']
statuses={-1:'없음',0:'둔화',1:'실명',2:'중독',3:'기절',4:'저주'}
patterns=['일반','갑각 방어','재생','목질','강공 준비','중장갑','약점 노출','호위 편성']
desc=[
 '기본 공격 및 몬스터 고유 공격을 사용합니다.',
 '4턴 주기: 2턴 닫힘 / 2턴 열림. 닫힘 중 일반 공격 묶음당 피해 1. 관통은 갑각을 우회합니다.',
 '공격 55%, 체력 예산 115%. 대장 체력이 절반 이하이면 반격 후 최대 체력 12% 회복.',
 '대장 기준 체력 예산 140%, 공격 125%. 화염 피해 250%.',
 '3턴 주기: 기본 공격 65% / 65% / 150%.',
 '받는 피해 60%. 관통은 이 감소를 우회합니다.',
 '3턴 주기: 받는 피해 75% / 75% / 170%.',
 '복수 몬스터 편성. 단일 공격은 전열, 광역 공격은 살아 있는 여러 몸체를 공격합니다.'
]
counters=[
 '전열부터 정리하고 공격·대포의 실전 피해를 비교합니다.',
 '열리는 2턴에 집중 공격. 반사 레이저 등 관통이 있으면 닫힌 동안에도 유효합니다.',
 '폭딜로 마무리하거나 중독으로 회복을 절반으로, 저주·기절로 해당 회복을 억제합니다.',
 '화염 무기·스킬이 유리합니다. 미획득 시 일반 공격과 대포로도 돌파할 수 있어야 합니다.',
 '강공 전 기절이나 방어 확보. 약한 반격 턴에 진형을 성장시킵니다.',
 '관통이 유리합니다. 없으면 공격 성장과 대포의 실제 피해를 비교합니다.',
 '노출 턴에 강한 공격·대포를 집중합니다.',
 '광역으로 동시 약화하거나 전열부터 처치해 반격 수를 줄입니다.'
]
strategy=['중격','소모','노출','중장갑','소환','연격','거체','방벽','갑각','복합']
wb=Workbook(); wb.remove(wb.active)
def sheet(title,headers,widths):
    s=wb.create_sheet(title); s.append(headers)
    for i,w in enumerate(widths,1):s.column_dimensions[get_column_letter(i)].width=w
    s.freeze_panes='A2'; s.sheet_view.showGridLines=False
    s.sheet_properties.pageSetUpPr.fitToPage=True
    s.page_setup.orientation='landscape'; s.page_setup.paperSize=s.PAPERSIZE_A3
    s.page_setup.fitToWidth=1; s.page_setup.fitToHeight=0
    s.print_title_rows='1:1'
    return s
def picture(s,npc,cell,pose='idle',w=124,h=92):
    p=IMG/f'{npc}-{pose}.png'
    if not p.exists():
        im=Image.open(ROOT/f'output/raid-monster-audit/monster-{npc:03}.png').convert('RGB')
        im=im.crop((18,112,302,434) if pose=='idle' else (338,112,622,434))
        bg=Image.new('RGB',im.size,im.getpixel((0,0)))
        diff=ImageChops.difference(im,bg).convert('L').point(lambda x:255 if x>18 else 0)
        box=diff.getbbox(); assert box, npc
        im=im.crop(box); im.thumbnail((w-8,h-6),Image.Resampling.NEAREST)
        tile=Image.new('RGB',(w,h),(23,35,45)); tile.paste(im,((w-im.width)//2,(h-im.height)//2));tile.save(p)
    x=XLImage(str(p)); x.width=w; x.height=h;s.add_image(x,cell)

intro=sheet('안내_목차',['항목','내용'],[28,115])
for r in [
 ('문서 기준','2026-12-15 현재 소스에서 추출한 실제 편성. 19개 스테이지 · 285개 전투 · 49개 몬스터 ID.'),
 ('읽는 순서','몬스터도감 → 패턴·상성·상태 → 각 스테이지. 각 전투의 이미지는 전열 → 후열 순서입니다.'),
 ('번호 체계','지역-해당 지역 내 구간 번호. 예: 1-1 / 1-2. 소스 stage 인덱스도 각 시트에 명시합니다.'),
 ('이미지','현재 네이티브 렌더러의 실제 이동/공격 포즈 캡처. 식별용으로 크기를 정규화했으며 실제 몸체 크기 비율은 아닙니다.'),
 ('턴 기준','패턴의 턴은 전투 모델의 반격 턴 기준입니다. 초 단위가 아니며 드래그·합성 횟수가 아닙니다.'),
 ('튜토리얼 예외','초회 튜토리얼은 초기 몬스터·체력·복수 편성을 별도 제어합니다. 스테이지 표는 일반 전투 편성 기준입니다.'),
 ('체력·공격','총 체력은 대장/동료 성장에 따른 보정이 있어 고정 수치가 아닙니다. 원시 데이터의 수치는 power=81 참조값이며 최종 실피해가 아닙니다.'),
 ('보상 구분','5·10번째는 중간 보스, 15번째는 지역 최종 보스. 첫 지역 8번째 붉은 나무는 정예 패턴이나 일반 보상 등급입니다.'),
 ('공략 접근성','화염·관통·상태이상은 유리한 선택입니다. 초반 미획득 장비/미해금 히어로를 필수 조건으로 해석하지 않습니다.'),
 ('복수 편성','총 체력 예산을 몸체별로 나눕니다. 각 몬스터에게 총 체력을 중복 지급하지 않습니다. 모든 몸체를 처치해야 승리합니다.')]:intro.append(r)
rules=sheet('패턴_상성_상태',['분류','이름','작동 규칙','대응 / 주의'],[17,22,74,74])
for i in range(8):rules.append(['패턴',patterns[i],desc[i],counters[i]])
for row in [
 ['속성','화염 ↔ 냉기','서로 반대 속성에 200%','목질의 화염 250%는 별도 우선 규칙이며 200%와 중복 곱하지 않습니다.'],
 ['속성','신성 ↔ 암흑','서로 반대 속성에 175%','물리는 기본 100%.'],
 ['속성','번개 → 해파리·개구리','175%','동일 속성은 75%, 나머지는 100%.'],
 ['관통','반사 레이저 등','갑각·중장갑·일반 방어 감소를 우회','속성 저항/약점까지 무시하는 것은 아닙니다.'],
 ['스킬','히어로별 판정','거너 공격 12: 반사 레이저 관통 / 검사 공격 16: 절대 관통','공격 번호는 히어로별 정의이므로 같은 번호를 전체 히어로 공통으로 해석하지 않습니다.'],
 ['광역','피해 분배','전열 100%, 나머지 몸체 55%','단일 공격은 전열부터. 상태이상은 실제 맞은 몸체에만 적용합니다.'],
 ['상태이상','둔화','2행동 동안 공격 20% 감소','몬스터 고유 상태이상은 HP를 실제 깎은 반격의 주기/확률/내성에 따라 적용됩니다.'],
 ['상태이상','실명','2행동 동안 공격 25% 감소','완전 방어한 공격에는 상태이상을 적용하지 않습니다.'],
 ['상태이상','중독','2행동 동안 최대 체력 3% 지속 피해. 몬스터 회복 절반','각 몸체에 독립적으로 유지됩니다.'],
 ['상태이상','기절','일반 전투에서 1행동. 해당 몬스터 반격 생략','히어로 기절 시 무기 행동 제한; 동료·대포는 가능. 네이티브 시간제 기절과 구분합니다.'],
 ['상태이상','저주','2행동. 히어로 회복 절반·방어 회복 75%; 몬스터 회복 억제','재생 대응에 유리합니다.'],
 ['고유 회복','네이티브 재생','일부 몬스터는 소량 회복 후 장기전에서 회복이 약해져 소진됩니다.','녹색 달팽이 대장 재생(12%)과 별도입니다. 호위에게 대장 재생 규칙을 그대로 적용하지 않습니다.'],
 ['최종 보스','추가 전략','최종 보스에는 지역별 BattleStrategy 규칙이 함께 적용됩니다.','패턴과 배율이 겹칠 수 있습니다. 현재 3마리 편성에서 추가 소환을 또 한다고 해석하지 않습니다.']]:rules.append(row)
catalog=sheet('몬스터도감',['ID','기본 포즈','공격 포즈','이름 / 별칭','속성','고유 상태이상','네이티브 공격 정의','등장 패턴 / 대응','등장 스테이지'],[9,19,19,26,12,20,44,72,32])
usage=defaultdict(list)
for r in enc:
    for m in range(int(r['count'])):
        key=['leader','escort1','escort2'][m]; usage[int(r[key])].append((int(r['stage']),int(r['wave']),int(r[['pattern_leader','pattern_escort1','pattern_escort2'][m]])))
aliases={309:'검은 달팽이',207:'녹색 달팽이',55:'붉은 나무 정예'}
for m in mons:
    npc=int(m['npc']); ps=sorted(set(x[2] for x in usage[npc])); st=sorted(set(x[0]+1 for x in usage[npc]))
    catalog.append([npc,'','',names[npc]+ ('\n'+aliases[npc] if npc in aliases else ''),elements[int(m['element'])],statuses[int(m['status'])]+(f" ({m['status_chance']}%)" if int(m['status'])>=0 else ''),m['actions'], '\n'.join(patterns[p]+': '+counters[p] for p in ps),', '.join(map(str,st))])
    rr=catalog.max_row;catalog.row_dimensions[rr].height=108;picture(catalog,npc,f'B{rr}');picture(catalog,npc,f'C{rr}',pose='attack')

counts=Counter(); stage_titles=[]
for si in range(19):
    rows=[r for r in enc if int(r['stage'])==si];region=int(rows[0]['region']);counts[region]+=1;code=f'{region+1}-{counts[region]}'
    title=f'스테이지{si+1:02}_{stage_names[si]}'[:31];stage_titles.append(title)
    s=sheet(title,['전투','구분','전열 ①','중열 ②','후열 ③','패턴 / 최종 전략','공략 선택','속성 약점·저항','고유 상태이상'],[12,13,19,19,19,57,64,38,30])
    s.insert_rows(1,4);s.merge_cells('A1:I1');s['A1']=f'{code} {stage_names[si]} | 소스 stage={si} | 15개 전투'
    s.merge_cells('A2:I2');s['A2']='이미지: 전열 → 후열 / 보스 대장은 후방. 이미지 크기는 식별용 정규화. 패턴 턴은 전투 모델 기준.'
    s.merge_cells('A3:I3');s['A3']='일반 전투 기준. 초회 튜토리얼 예외·배율 중첩·획득 가능성은 안내 및 규칙 시트 참조.'
    s.freeze_panes='C6';s.print_title_rows='1:5'
    for r in rows:
        wave=int(r['wave']);n=int(r['count']);keys=['leader','escort1','escort2'][:n];order=list(reversed(keys)); ps={k:int(r['pattern_'+k]) for k in keys}
        label='최종 보스' if wave==15 else '중간 보스' if wave in (5,10) else '정예' if si<2 and wave==8 else '일반'
        units=[names[int(r[k])]+('\n대장' if k=='leader' else '\n호위') for k in order]+['—']*(3-n)
        notes='\n'.join(names[int(r[k])]+': '+patterns[ps[k]] for k in order)
        if int(r['strategy'])>=0:notes+='\n최종 전략: '+strategy[int(r['strategy'])]
        tactics='\n'.join(counters[p] for p in sorted(set(ps.values())))
        affin=[]; stat=[]
        for k in order:
            npc=int(r[k]);mat=matches[npc];mm=next(m for m in mons if int(m['npc'])==npc)
            entries=[f'{elements[i]} {mat[col]}%' for i,col in enumerate(['physical','fire','frost','thunder','holy','dark']) if int(mat[col])!=100]
            if ps[k]==3:entries=[e for e in entries if not e.startswith('화염')]+['화염 250%']
            affin.append(names[npc]+': '+(', '.join(entries) or '기본 100%'))
            stat.append(names[npc]+': '+statuses[int(mm['status'])])
        s.append([f'{code}-{wave:02}',label,*units,notes,tactics,'\n'.join(affin),'\n'.join(stat)])
        rr=s.max_row;s.row_dimensions[rr].height=128
        for j,k in enumerate(order,3):picture(s,int(r[k]),f'{get_column_letter(j)}{rr}')
    s.auto_filter.ref=f'A5:I{s.max_row}';s.print_area=f'A1:I{s.max_row}'
    intro.append([f'{code} {stage_names[si]}',f'스테이지 {si+1} · 전투 01~15']);intro.cell(intro.max_row,2).hyperlink=f"#'{title}'!A1"
raw=sheet('데이터_전투',list(enc[0]),[16]*len(enc[0]))
for r in enc:raw.append([int(v) for v in r.values()])
provenance=sheet('출처_검증',['항목','값'],[42,120])
for p in ['Classes/RegionalEncounterPlan.h','Classes/RaidRegionScenery.h','Classes/CombatElementRules.h','Classes/EnemyStatusIdentity.h','Classes/MonsterPartsModel.h','Classes/BattleStrategy.h','content/enemy.tsv']:
    provenance.append([p,hashlib.sha256((ROOT/p).read_bytes()).hexdigest()])
for row in [('추출 도구','tools/merge_roulette/export_encounter_design.cpp — 현재 C++ 모델 직접 실행'),('생성 도구','tools/merge_roulette/build_encounter_design_xlsx.py'),('이미지 출처','output/raid-monster-audit/monster-###.png 네이티브 렌더 캡처'),('검증 개수',f'{len(mons)} 몬스터 ID / {len(enc)} 전투 / {len(stage_titles)} 스테이지'),('원시 열 설명','hp_reference: power=81의 총 체력 참조 / attack_base: 추가 배율 전 공격 기준 / pattern·strategy: C++ enum 값'),('스냅샷 범위','문서 작성 시점 소스 기준. 실기 재미·모바일 성능 인증 결과를 의미하지 않습니다.')]:provenance.append(row)
for s in wb:
    header=5 if s.title in stage_titles else 1
    s.row_dimensions[header].height=30
    for row in s:
        for c in row:
            c.font=Font(name='맑은 고딕',size=11,color='202D3A')
            c.alignment=Alignment(vertical='top',wrap_text=True)
            if c.row==header:
                c.fill=PatternFill('solid',fgColor='203C55');c.font=Font(name='맑은 고딕',size=11,bold=True,color='FFFFFF')
            elif c.row>header and c.row%2==0:c.fill=PatternFill('solid',fgColor='EEF3F7')
    if s.title in stage_titles:
        for rr in range(6,s.max_row+1):
            for col in range(3,6):s.cell(rr,col).alignment=Alignment(vertical='bottom',horizontal='center',wrap_text=True)
        s['A1'].font=Font(name='맑은 고딕',size=18,bold=True,color='203C55');s.row_dimensions[1].height=32
    elif s.title!='몬스터도감':
        for rr in range(2,s.max_row+1):s.row_dimensions[rr].height=52 if s.title!='데이터_전투' else 22
    s.sheet_properties.outlinePr.summaryRight=False
wb.save(DEST)
check=load_workbook(DEST)
assert len(stage_titles)==19 and len(enc)==285 and len(mons)==49
assert all(check[t].max_row==20 for t in stage_titles)
assert sum(len(check[t]._images) for t in stage_titles)==sum(int(r['count']) for r in enc)
assert len(check['몬스터도감']._images)==98
report={'workbook':str(DEST),'sheets':len(check.sheetnames),'stages':19,'encounters':285,'monsters':49,'embedded_images':sum(len(s._images) for s in check),'bytes':DEST.stat().st_size}
(OUT/'workbook-validation.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(report,ensure_ascii=False))
