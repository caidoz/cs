"""Apply the reviewed visual identities without changing IDs, stars or hero calls."""
import csv
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
def main():
    path=ROOT/'content/hero_allies_balance.tsv'
    with path.open(encoding='utf-8-sig') as f:
        reader=csv.DictReader(f,delimiter='\t');fields=reader.fieldnames;rows=list(reader)
    changes={
        0:dict(robin='Volley:35:8'),
        8:dict(robin='Expose:1:9',max='Strike:55:10'),
        12:dict(ability='윌의 포승탄',drawback='후열 배치 필요; 포승탄으로 행동 지연'),
        15:dict(ability='카나리아의 맹독 화살',action='Poison',drawback='상태이상이 없는 적에게 독 화살 부여',diana='Poison:1:9'),
        25:dict(drawback='적 체력 절반 이상일 때 물방울로 둔화'),
        54:dict(ability='엘레인의 예리한 검',action='Bleed',drawback='전열 배치 필요; 예리한 검으로 출혈 부여',max='Bleed:2:13'),
    }
    for i,change in changes.items():rows[i].update(change)
    with path.open('w',encoding='utf-8',newline='') as f:
        writer=csv.DictWriter(f,fields,delimiter='\t',lineterminator='\n');writer.writeheader();writer.writerows(rows)
    path=ROOT/'content/merge_tree.tsv';lines=path.read_text(encoding='utf-8-sig').splitlines()
    comments=[s for s in lines if s.startswith('#')]
    reader=csv.DictReader((s for s in lines if s and not s.startswith('#')),delimiter='\t');fields=reader.fieldnames;rows=list(reader)
    traits={8:'고무',11:'고무',13:'고무',14:'고무',15:'지속',18:'고무',19:'강타',21:'고무',23:'고무',25:'빙결',27:'강타',28:'고무',30:'고무',32:'고무',34:'고무',38:'강타',41:'고무',45:'고무',52:'고무',54:'지속',60:'고무'}
    for row in rows:
        i=int(row['crew'])
        if i in traits:row['trait']=traits[i]
        if i==15:row.update(title='독화살 궁수',action='Poison')
        if i==54:row.update(title='예리한 검객',action='Bleed')
    with path.open('w',encoding='utf-8',newline='') as f:
        f.write('\n'.join(comments)+'\n');writer=csv.DictWriter(f,fields,delimiter='\t',lineterminator='\n');writer.writeheader();writer.writerows(rows)
if __name__=='__main__':main()
