"""Image-only ranged study: author pixels first, infer sparse cells afterwards.

Uniform physical source resampling preserves aspect. No runtime assets are written.
"""
from pathlib import Path
import csv,hashlib,json,math,shutil
import numpy as np
from PIL import Image,ImageDraw,ImageFont
from review_natural_source_growth import extract
from build_dual_growth_swords import measure,resized
from build_original_natural_swords import suggest_grid,CELL

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/dual-growth-v3-20261220'
OUT=ROOT/'output/ranged-dual-growth-20261220'
OLD=ROOT/'content/weapons/ranged-refine-v2-20261219'
SWORD=ROOT/'content/swords/guided-dual-growth-v8-20261220'
FONT=ROOT/'Resources/fonts/Pretendard-Medium.otf'

def load_sources(family):
    tiles=[]
    if family=='guns':
        for n in range(1,8):
            im=Image.open(OLD/f'guns/extracted/w1_{n}.png').convert('RGBA')
            tiles.append(im.crop(im.getchannel('A').getbbox()))
    for row in range(2 if family=='guns' else 1,6):
        source=WORK/family/f'source-row-{row}.png'
        refined=WORK/family/'refined'/f'source-row-{row}.png'
        if refined.exists():source=refined
        tiles+=extract(source,7,7)[0]
    assert len(tiles)==35
    for n in range(1,36):
        override=WORK/family/'corrections'/f'{n}.png'
        if override.exists():tiles[n-1]=Image.open(override).convert('RGBA')
        tiles[n-1].save(WORK/family/'extracted'/f'{n}.png')
    return tiles

def gun_path(tiles,swords,lower=.35,upper=.84):
    """Find natural-aspect sizes satisfying height/area growth and sword ceilings.

    The path is chosen before cells exist. Lookahead prevents a slim gun from
    forcing a later, naturally broader receiver above the sword's painted area.
    """
    history=[];last=None
    for n,(source,sword) in enumerate(zip(tiles,swords),1):
        source_area=measure(source)[0];candidates=[]
        for h in range(24,1250):
            estimate=source_area*(h/source.height)**2
            if not sword['opaque_pixels']*(lower-.08)<=estimate<=sword['opaque_pixels']*(upper+.08):continue
            art=resized(source,h);a,c=measure(art);ratio=a/sword['opaque_pixels']
            if lower<=ratio<=upper:candidates.append((art.height,a,c,ratio))
        costs=np.full(len(candidates),np.inf);parents=np.full(len(candidates),-1)
        if not candidates:raise ValueError(f'No gun {n} candidates')
        for j,v in enumerate(candidates):
            own=(v[3]-.68)**2
            if last is None:costs[j]=own;continue
            valid=(last[0][:,0]<v[0])&(last[0][:,1]*1.002<v[1])&(last[0][:,2]*1.002<v[2])
            trial=np.where(valid,last[1],np.inf);idx=int(np.argmin(trial))
            costs[j]=trial[idx]+own;parents[j]=idx
        if not np.any(np.isfinite(costs)):raise ValueError(f'No monotonic gun path at ID{n} for area range {lower}..{upper}')
        last=(np.array(candidates),costs);history.append((candidates,costs,parents))
    k=int(np.argmin(history[-1][1]));path=[]
    for candidates,costs,parents in history[::-1]:path.append(candidates[k]);k=parents[k]
    return [resized(im,int(v[0])) for im,v in zip(tiles,path[::-1])]

def boom_path(tiles,targets):
    result=[];previous_h=previous_a=previous_c=0
    for n,(source,t) in enumerate(zip(tiles,targets),1):
        h=max(90+5*(n-1)+5*((n-1)//7),previous_h+1)
        # Artwork size increases without a card or grid entering this pass.
        while True:
            art=resized(source,h);a,c=measure(art)
            if a>previous_a*1.012 and c>previous_c*1.012:break
            h+=1
        result.append(art);previous_h,previous_a,previous_c=art.height,a,c
    return result

def record_and_grid(family,arts,targets,swords):
    rows=[];folder=WORK/family;t=1 if family=='guns' else 2
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:
        stars={int(r['id']):int(r['star'])//100 for r in csv.DictReader((ln for ln in f if not ln.startswith('#')),delimiter='\t')}
    for n,(art,target) in enumerate(zip(arts,targets),1):
        art.save(folder/'art'/f'w{t}_{n}.png');area,coverage=measure(art)
        row=dict(family=family,id=n,native_star=stars[t*35+n-1],width=art.width,height=art.height,
                 opaque_pixels=area,alpha_coverage_area=coverage,bounding_rectangle_area=art.width*art.height,
                 art_sha256=hashlib.sha256(art.tobytes()).hexdigest(),shape=target.get('shape','gun'),
                 sword_area_ratio=area/swords[n-1]['opaque_pixels'] if t==1 else None)
        if family=='boomerangs' and n in (15,16,17):row['shape']='open-bend'
        # Pass two derives a sparse cell set from all visible pixels; no fitting.
        geometry=suggest_grid(art);row.update(geometry)
        row['empty_cells']=geometry['cols']*geometry['rows']-geometry['occupied_cells']
        grid=Image.new('RGBA',(geometry['cols']*CELL,geometry['rows']*CELL))
        grid.paste(art,(geometry['left'],geometry['top']))
        assert grid.crop((geometry['left'],geometry['top'],geometry['left']+art.width,geometry['top']+art.height)).tobytes()==art.tobytes()
        grid.save(folder/'grid'/f'w{t}_{n}.png');rows.append(row)
    for a,b in zip(rows,rows[1:]):
        assert b['height']>a['height'] and b['opaque_pixels']>a['opaque_pixels'] and b['alpha_coverage_area']>a['alpha_coverage_area']
    (folder/'manifest.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
    return rows

def draw_sheet(family,arts,rows,grid=False):
    font=ImageFont.truetype(str(FONT),17);small=ImageFont.truetype(str(FONT),14);title=ImageFont.truetype(str(FONT),26)
    slot=max(228,max((r['cols']*CELL if grid else r['width'])+28 for r in rows))
    heights=[max((r['rows']*CELL if grid else r['height']) for r in rows[start:start+7])+102 for start in range(0,35,7)]
    sheet=Image.new('RGBA',(slot*7,108+sum(heights)),'#314551');d=ImageDraw.Draw(sheet)
    name='총' if family=='guns' else '부메랑'
    d.text((20,14),f'{name} 35종 · ID 순서 · 동일 배율',font=title,fill='#ffe5a1')
    d.text((20,56),'완성한 그림에서 점유 칸만 산정 · 빗금 칸은 빈칸' if grid else '높이와 불투명 픽셀 면적이 모두 증가 · 투명 여백 제외',font=font,fill='#dae6ed')
    for i,(art,r) in enumerate(zip(arts,rows)):
        ox=i%7*slot;baseline=108+sum(heights[:i//7+1])-77
        if grid:
            x=ox+(slot-r['cols']*CELL)//2;y=baseline-r['rows']*CELL
            active={tuple(p) for p in r['occupied']}
            for cy in range(r['rows']):
                for cx in range(r['cols']):
                    box=(x+cx*CELL,y+cy*CELL,x+(cx+1)*CELL-1,y+(cy+1)*CELL-1)
                    if (cx,cy) in active:d.rectangle(box,fill='#253d48',outline='#9eb9c2')
                    else:
                        d.rectangle(box,fill='#2d434b',outline='#435b64')
                        for shift in range(-CELL,CELL,12):
                            x1=max(0,shift);y1=max(0,-shift);x2=min(CELL,shift+CELL);y2=min(CELL,CELL-shift)
                            d.line((box[0]+x1,box[1]+y1,box[0]+x2,box[1]+y2),fill='#3a525b')
            sheet.alpha_composite(Image.open(WORK/family/'grid'/f'w{1 if family=="guns" else 2}_{r["id"]}.png').convert('RGBA'),(x,y))
        else:sheet.alpha_composite(art,(ox+(slot-art.width)//2,baseline-art.height))
        d=ImageDraw.Draw(sheet)
        d.text((ox+10,baseline+7),f'ID{r["id"]:02} '+('★'*r['native_star']),font=font,fill='#ffe5a1')
        detail=f'{r["occupied_cells"]}칸 / 외곽 {r["cols"]}×{r["rows"]} / 빈 {r["empty_cells"]}' if grid else f'H{r["height"]} / 면적 {r["opaque_pixels"]:,}'
        d.text((ox+10,baseline+32),detail,font=small,fill='#dae6ed')
        if not grid and family=='guns':d.text((ox+10,baseline+52),f'동일 ID 검의 {r["sword_area_ratio"]:.0%}',font=small,fill='#c2dce5')
    sheet.convert('RGB').save(OUT/f'{family}-35-{"grid" if grid else "art"}.png')

def compare_swords(gun_arts,gun_rows,swords):
    selected=[1,7,14,21,28,35];font=ImageFont.truetype(str(FONT),17)
    heights=[max(swords[n-1]['height'],gun_rows[n-1]['height'])+90 for n in selected]
    image=Image.new('RGBA',(620,70+sum(heights)),'#314551');d=ImageDraw.Draw(image)
    d.text((16,15),'검과 총 · 같은 ID · 같은 표시 배율',font=font,fill='#ffe5a1');top=70
    for n,h in zip(selected,heights):
        sword=Image.open(SWORD/'art'/f'w0_{n}.png').convert('RGBA');gun=gun_arts[n-1];r=gun_rows[n-1];baseline=top+h-65
        for col,art in enumerate([sword,gun]):image.alpha_composite(art,(col*310+(310-art.width)//2,baseline-art.height))
        d=ImageDraw.Draw(image);d.text((10,baseline+8),f'검 ID{n:02} / {swords[n-1]["opaque_pixels"]:,}px',font=font,fill='#ffe5a1')
        d.text((320,baseline+8),f'총 ID{n:02} / {r["opaque_pixels"]:,}px',font=font,fill='#ffe5a1')
        d.text((320,baseline+32),f'검 면적의 {r["sword_area_ratio"]:.1%}',font=font,fill='#d7e6ed');top+=h
    image.convert('RGB').save(OUT/'sword-gun-area-comparison.png')

def thickness_proof():
    selected=[10,22,29,34];font=ImageFont.truetype(str(FONT),17);small=ImageFont.truetype(str(FONT),14)
    image=Image.new('RGBA',(600,80+len(selected)*320),'#314551');d=ImageDraw.Draw(image)
    d.text((16,14),'부메랑 날 두께 수정 · 각 쌍은 같은 높이 230px',font=font,fill='#ffe5a1')
    d.text((16,42),'꺾임부 장식 대신 날 자체의 면적을 늘린 원화 비교',font=small,fill='#dae6ed')
    stats=[]
    for i,n in enumerate(selected):
        before=extract(WORK/f'boomerangs/source-row-{(n-1)//7+1}.png',7,7)[0][(n-1)%7]
        after=Image.open(WORK/'boomerangs/extracted'/f'{n}.png').convert('RGBA')
        left,right=resized(before,230),resized(after,230);a,b=measure(left)[0],measure(right)[0]
        stats.append(dict(id=n,height=230,before_opaque=a,after_opaque=b,painted_width_ratio=b/a))
        baseline=80+i*320+240
        for col,art in enumerate([left,right]):image.alpha_composite(art,(col*300+(300-art.width)//2,baseline-art.height))
        d=ImageDraw.Draw(image);d.text((12,baseline+9),f'ID{n:02} 이전 / {a:,}px',font=font,fill='#d9e5ec')
        d.text((312,baseline+9),f'수정 / {b:,}px (+{b/a-1:.0%})',font=font,fill='#ffe5a1')
    image.convert('RGB').save(OUT/'boomerang-blade-thickness-proof.png')
    (OUT/'blade-thickness-measurements.json').write_text(json.dumps(stats,indent=2),encoding='utf-8')

def write_viewer(records,swords):
    data=[]
    for family,rows in [('swords',swords),('guns',[r for r in records if r['family']=='guns']),('boomerangs',[r for r in records if r['family']=='boomerangs'])]:
        t={'swords':0,'guns':1,'boomerangs':2}[family]
        base='../../content/swords/guided-dual-growth-v8-20261220' if t==0 else f'../../content/weapons/dual-growth-v3-20261220/{family}'
        for r in rows:data.append(dict(r,family=family,art=f'{base}/art/w{t}_{r["id"]}.png',grid=f'{base}/grid/w{t}_{r["id"]}.png'))
    template='''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>검·총·부메랑 실제 크기와 그리드 비교</title><style>
@font-face{font-family:P;src:url('../../Resources/fonts/Pretendard-Medium.otf')}*{box-sizing:border-box}body{margin:0;background:#253944;color:#e9e2d1;font:16px P,sans-serif}a{color:#ffe5a1}header{padding:20px}h1{font-size:24px;margin:0 0 12px}p{line-height:1.6;margin:8px 0}.toolbar{position:sticky;top:0;z-index:3;display:flex;align-items:center;gap:14px;flex-wrap:wrap;background:#192b35f5;padding:13px 20px}button,select{background:#344f5c;color:#ffe5a1;border:1px solid #67828d;border-radius:5px;padding:9px 15px;font:inherit}label{display:flex;align-items:center;gap:8px}#viewport{overflow:auto;padding:24px 16px}#catalog{display:grid;gap:32px 12px;width:max-content}article{min-width:0}figure{margin:0;background:#314551;position:relative}.picture{position:relative;margin:auto}.picture img{position:absolute;bottom:0;left:50%;transform:translateX(-50%);image-rendering:pixelated;max-width:none}.cell{position:absolute;border:1px solid #9bb4be;background:#263f4c}.empty{border:1px solid #48616c;background:repeating-linear-gradient(45deg,#314551,#314551 7px,#3b535e 7px,#3b535e 8px)}figcaption{padding:12px 8px;line-height:1.6;height:110px}.star{color:#ffe5a1}.detail{font-size:14px;color:#ccdee6}.proof{margin:24px auto;max-width:650px}.proof img{width:100%;height:auto}footer{padding:20px;border-top:1px solid #5b7480}.links{display:flex;gap:18px;flex-wrap:wrap}.notice{color:#c2d8e1;font-size:14px}
</style><header><h1>검·총·부메랑 · 실제 높이와 그림 면적 비교</h1><p>총과 부메랑은 ID 01→35에서 높이와 불투명 픽셀 면적이 모두 증가합니다. 총은 같은 ID의 검보다 면적이 작습니다.</p><p>부메랑은 세로형과 열린 꺾임형입니다. 꺾임은 직각보다 완만하게, 날은 충분한 폭을 갖도록 수정했습니다. 그리드의 빗금 칸은 점유하지 않는 빈칸입니다.</p><p class="notice">이미지 비교안입니다. 게임 보드·확장·결제와 실행 리소스는 변경하지 않았습니다. 모든 그림에 아래의 공통 표시 배율만 적용합니다.</p></header>
<div class="toolbar"><select id="family"><option value="boomerangs">부메랑 35종</option><option value="guns">총 35종</option><option value="swords">검 35종</option><option value="compare">같은 ID 세 무기 비교</option></select><label><input id="grid" type="checkbox">그리드 표시</label><label>공통 배율 <input id="zoom" type="range" min="0.4" max="1.2" step="0.05" value="0.75"><output id="scale">75%</output></label><a href="measurements.csv">측정값 CSV</a></div>
<div id="viewport"><div id="catalog"></div></div>
<section class="proof"><h2>가늘었던 날의 두께 수정</h2><p>아래는 날 두께만 비교하도록 각 쌍의 높이를 230px로 맞춘 원화 비교입니다.</p><img src="boomerang-blade-thickness-proof.png"></section>
<footer><div class="links"><a href="guns-35-art.png">총 전체 이미지</a><a href="guns-35-grid.png">총 그리드</a><a href="boomerangs-35-art.png">부메랑 전체 이미지</a><a href="boomerangs-35-grid.png">부메랑 그리드</a><a href="sword-gun-area-comparison.png">검·총 면적 비교</a><a href="checks.json">검증 기록</a><a href="../../content/weapons/dual-growth-v3-20261220/README.md">원화·프롬프트 기록</a></div></footer>
<script>const data=__DATA__;const names={swords:'검',guns:'총',boomerangs:'부메랑'};function render(){const mode=document.querySelector('#family').value,z=+document.querySelector('#zoom').value,g=document.querySelector('#grid').checked,compare=mode==='compare';document.querySelector('#scale').value=Math.round(z*100)+'%';const rows=compare?Array.from({length:35},(_,i)=>['swords','guns','boomerangs'].map(f=>data.find(r=>r.family===f&&r.id===i+1))):Array.from({length:5},(_,i)=>data.filter(r=>r.family===mode).slice(i*7,i*7+7));const list=rows.flat(),cols=compare?3:7,slot=Math.max(180,...list.map(r=>(g?r.cols*64:r.width)*z+24));const catalog=document.querySelector('#catalog');catalog.style.gridTemplateColumns=`repeat(${cols},${slot}px)`;catalog.innerHTML=rows.map(group=>{const height=Math.max(...group.map(r=>g?r.rows*64:r.height))*z;return group.map(r=>{const w=(g?r.cols*64:r.width)*z,h=(g?r.rows*64:r.height)*z;let cells='';if(g)for(let y=0;y<r.rows;y++)for(let x=0;x<r.cols;x++){const active=r.occupied.some(p=>p[0]===x&&p[1]===y);cells+=`<div class="cell ${active?'':'empty'}" style="left:${x*64*z}px;top:${height-h+y*64*z}px;width:${64*z}px;height:${64*z}px"></div>`;}return `<article><figure><div class="picture" style="width:${w}px;height:${height}px">${cells}<img src="${g?r.grid:r.art}" alt="${names[r.family]} ID${r.id}" style="width:${w}px;height:${h}px"></div><figcaption><span class="star">${names[r.family]} ID${String(r.id).padStart(2,'0')} ${'★'.repeat(r.native_star)}</span><div class="detail">높이 ${r.height}px · 면적 ${r.opaque_pixels.toLocaleString()}px<br>${r.occupied_cells}칸 / 외곽 ${r.cols}×${r.rows}${r.family==='guns'?' · 검의 '+Math.round(r.sword_area_ratio*100)+'%':r.family==='boomerangs'?' · '+(r.shape==='open-bend'?'꺾임형':'세로형'):''}</div></figcaption></figure></article>`;}).join('');}).join('');}document.querySelectorAll('select,input').forEach(e=>e.addEventListener('input',render));render();</script></html>'''
    (OUT/'index.html').write_text(template.replace('__DATA__',json.dumps(data,ensure_ascii=False)),encoding='utf-8')

def main():
    OUT.mkdir(parents=True,exist_ok=True)
    swords=json.loads((SWORD/'manifest.json').read_text())
    targetlist=json.loads((WORK/'authoring-targets.json').read_text())
    all_rows=[];summary={};all_arts={}
    for family in ['guns','boomerangs']:
        targets=[t for t in targetlist if t['family']==family];tiles=load_sources(family)
        arts=gun_path(tiles,swords) if family=='guns' else boom_path(tiles,targets)
        rows=record_and_grid(family,arts,targets,swords);all_rows+=rows;all_arts[family]=arts
        for grid in [False,True]:draw_sheet(family,arts,rows,grid)
        summary[family]=dict(items=35,height_increases_all_34=True,opaque_area_increases_all_34=True,
            alpha_coverage_increases_all_34=True,first_last_height=[rows[0]['height'],rows[-1]['height']],
            first_last_area=[rows[0]['opaque_pixels'],rows[-1]['opaque_pixels']])
        if family=='guns':
            ratios=[r['sword_area_ratio'] for r in rows];assert all(.35<=r<=.84 for r in ratios)
            summary[family]['sword_area_ratio_range']=[min(ratios),max(ratios)]
            compare_swords(arts,rows,swords)
        else:
            bends=[r for r in rows if r['shape']=='open-bend']
            assert all(r['empty_cells']>0 for r in bends),[(r['id'],r['cols'],r['rows']) for r in bends if not r['empty_cells']]
            summary[family]['bent_types_have_empty_cells']=True
            summary[family]['two_shape_types']=sorted({r['shape'] for r in rows})
    (WORK/'manifest.json').write_text(json.dumps(all_rows,indent=2),encoding='utf-8')
    (OUT/'checks.json').write_text(json.dumps(dict(passed=True,runtime_modified=False,common_display_scale=1,
        per_card_fitting=False,per_window_fitting=False,**summary),indent=2),encoding='utf-8')
    with (OUT/'measurements.csv').open('w',newline='',encoding='utf-8-sig') as f:
        keys=['family','id','native_star','width','height','opaque_pixels','alpha_coverage_area','sword_area_ratio','shape','cols','rows','occupied_cells','empty_cells']
        writer=csv.DictWriter(f,fieldnames=keys,extrasaction='ignore');writer.writeheader();writer.writerows(all_rows)
    thickness_proof();write_viewer(all_rows,swords)
    print(json.dumps(summary,indent=2))

if __name__=='__main__':main()
