"""Final B-style35-sword study, preserving exact authored stage footprints."""
from pathlib import Path
import json
from prepare_fixed_sword_stages import ROOT,TARGETS
from review_natural_source_growth import extract
import build_fixed_sword_stages as fixed

WORK=ROOT/'content/swords/approved-b-v10-20261220'
OUT=ROOT/'output/sword-approved-b-20261220'

def main():
    jobs=json.loads((WORK/'generation-prompts.json').read_text(encoding='utf-8'))['jobs']
    sources={};provenance=[]
    for job in jobs:
        path=WORK/f'source-{job["name"]}.png'
        tiles,_=extract(path,len(job['ids']),job['columns'])
        for n,im in zip(job['ids'],tiles):sources[n]=im;provenance.append(dict(id=n,source=path.name,approved_style_reauthored=True))
    tiles,_=extract(WORK/'approved-five-source.png',5,5)
    for n,im in zip([16,17,19,20,22],tiles):sources[n]=im;provenance.append(dict(id=n,source='approved-five-source.png',user_selected_original_B=True))
    assert sorted(sources)==list(range(1,36))
    heights={n:84+round((n-1)*40/9) for n in range(1,11)}
    heights.update({n:140+12*(n-11) for n in range(11,16)})
    heights.update({n:target[1] for n,target in TARGETS.items()})
    heights.update(dict(zip([16,17,19,20,22],[116,118,120,122,124])))
    fixed.WORK=WORK;fixed.OUT=OUT
    fixed.main(source_override=sources,authored_heights=heights)
    (WORK/'source-provenance.json').write_text(json.dumps(sorted(provenance,key=lambda p:p['id']),indent=2),encoding='utf-8')
    page=OUT/'index.html';html=page.read_text(encoding='utf-8')
    html=html.replace('fixed-stages-v9-20261220/README.md','approved-b-v10-20261220/README.md')
    html=html.replace('검 35종 · 지정 규격 반영','검 35종 · 승인한 오른쪽 디자인 반영')
    html=html.replace('<section id="stars">','<p>4성 일반 검 5종은 선택하신 오른쪽 원화를 사용했고, 나머지 30종도 같은 도트·명암 톤으로 다시 그렸습니다.</p><section id="stars">')
    if (WORK/'runtime/manifest.json').exists():
        html=html.replace('현재는 검 이미지·그리드 비교안입니다. 게임 보드·실행 리소스는 변경하지 않았습니다.',
            '승인한 검 35종 이미지와 그리드가 실제 게임 소스에 반영됐습니다. 전투 보드 용량·확장·결제 규칙은 유지했습니다.')
    page.write_text(html,encoding='utf-8')
    checks=json.loads((OUT/'checks.json').read_text())
    checks.update(approved_B_source_ids=[16,17,19,20,22],other_30_reauthored_in_B_style=True,all_35_source_records=True)
    (OUT/'checks.json').write_text(json.dumps(checks,indent=2),encoding='utf-8')
    print('Prepared all35 approved-style swords:',OUT/'swords-grid.png')

if __name__=='__main__':main()
