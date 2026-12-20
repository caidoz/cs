"""Author physical sword sizes by visible area, then derive cells from finished art.

The size unit is painted pixels, not height or a card rectangle. All exported
artwork is subsequently displayed 1:1, with no per-window or per-card fitting.
"""
from pathlib import Path
import json,hashlib,shutil
import numpy as np
from PIL import Image
import build_original_natural_swords as presentation
from review_natural_source_growth import extract

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/swords/area-growth-v6-20261220'
OUT=ROOT/'output/sword-area-growth-20261220'
FINAL_AREA_RATIO=6.25

def measure(image):
    alpha=np.array(image.getchannel('A'))
    return int(np.count_nonzero(alpha>160)),float(alpha.sum(dtype=np.uint64)/255)

def resize_height(source,height):
    width=max(1,round(source.width*height/source.height))
    result=source.resize((width,height),Image.Resampling.NEAREST)
    return result.crop(result.getchannel('A').getbbox())

def main():
    WORK.mkdir(parents=True,exist_ok=True);OUT.mkdir(parents=True,exist_ok=True)
    # The first redraw best retained the original lean, uninflated silhouettes.
    source=ROOT/'content/swords/natural-source-growth-v5-20261220/attempt-01.png'
    shutil.copy2(source,WORK/'source-atlas.png')
    tiles,source_info=extract(source)
    starter=resize_height(tiles[0],96)
    start_opaque,start_coverage=measure(starter)
    arts=[];audit=[];previous_opaque=previous_coverage=0
    for i,tile in enumerate(tiles):
        ratio=FINAL_AREA_RATIO**(i/34)
        target_opaque=start_opaque*ratio;target_coverage=start_coverage*ratio
        source_opaque,source_coverage=measure(tile)
        estimate=tile.height*max((target_opaque/source_opaque)**.5,(target_coverage/source_coverage)**.5)
        # Uniform authoring resampling only. Shape is never distorted to a height
        # or footprint; choose the smallest size satisfying both real-area targets.
        height=max(1,int(estimate)-8)
        while True:
            image=resize_height(tile,height);opaque,coverage=measure(image)
            if opaque>=target_opaque and coverage>=target_coverage and opaque>previous_opaque and coverage>previous_coverage:break
            height+=1
        if i==0:image=starter;opaque,coverage=measure(image)
        assert abs((image.width/image.height)/(tile.width/tile.height)-1)<.04
        assert not i or opaque>previous_opaque and coverage>previous_coverage
        arts.append(image)
        audit.append(dict(id=i+1,target_area_ratio=ratio,opaque_pixels=opaque,
            alpha_coverage_area=coverage,actual_area_ratio=coverage/start_coverage,
            height=image.height,width=image.width,source_width=tile.width,source_height=tile.height,
            step_area_ratio=coverage/previous_coverage if i else 1,
            source_sha256=hashlib.sha256(tile.tobytes()).hexdigest()))
        previous_opaque=opaque;previous_coverage=coverage
    (WORK/'draft-area-measurements.json').write_text(json.dumps(audit,indent=2))
    # A few pixels of nearest-neighbor raster rounding matter most on early art.
    assert max(v['step_area_ratio'] for v in audit[1:])<1.12,[(v['id'],v['step_area_ratio']) for v in audit if v['step_area_ratio']>=1.12]
    presentation.WORK=WORK;presentation.OUT=OUT
    presentation.main(arts,keep_relative_sizes=True)
    records=json.loads((WORK/'manifest.json').read_text())
    for r,measurements in zip(records,audit):
        published=Image.open(WORK/'art'/f'w0_{r["id"]}.png').convert('RGBA')
        assert published.tobytes()==arts[r['id']-1].tobytes()
        r.update(measurements)
    (WORK/'manifest.json').write_text(json.dumps(records,indent=2))
    checks=json.loads((OUT/'checks.json').read_text())
    checks.update(passed=True,criterion='Actual painted area; transparent space excluded',
        uniform_native_aspect_preserved=True,area_increases_at_all_34_transitions=True,
        opaque_pixel_counts=[r['opaque_pixels'] for r in audit],
        alpha_coverage_areas=[r['alpha_coverage_area'] for r in audit],
        actual_first_last_area_ratio=audit[-1]['actual_area_ratio'],
        physical_heights=[r['height'] for r in audit],
        art_authoring='Per-identity physical size authored by area; no height normalization or grid fitting',
        individual_size_normalization=True,normalization_criterion='Visible area at asset authoring',
        per_card_fitting=False,per_window_fitting=False,common_display_scale=1.0)
    (OUT/'checks.json').write_text(json.dumps(checks,indent=2))
    (WORK/'area-measurements.json').write_text(json.dumps(audit,indent=2))
    # Correct the inherited height-only explanation: height may differ by shape.
    html=(OUT/'index.html').read_text(encoding='utf-8')
    html=html.replace('실제 높이가 계속 증가합니다.','실제 그림 면적이 ID 순서대로 커집니다. 투명 여백은 면적에서 제외합니다.')
    (OUT/'index.html').write_text(html,encoding='utf-8')
    print(json.dumps(dict(opaque_first=audit[0]['opaque_pixels'],opaque_last=audit[-1]['opaque_pixels'],
        painted_area_ratio=audit[-1]['actual_area_ratio'],all_34_transitions_increase=True,
        heights=[r['height'] for r in audit]),indent=2))
    print(OUT/'index.html')

if __name__=='__main__':main()
