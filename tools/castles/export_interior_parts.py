"""Lossless room-layer export of the 19 approved cutaway castle masters.

Boxes use the 400-pixel-wide authoring review coordinates (uniform scale).
The structure layer retains everything outside the room boxes: stairs, doors,
roofs, walls, plumbing and ornaments. Pasting the room tiles back at their
recorded offsets reconstructs the original RGBA bytes exactly. No AI redraw,
stretching, inferred/hidden furniture or invented upgrade stages are involved.
"""
from pathlib import Path
import argparse
import hashlib
import json
import subprocess
import sys
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'asset_library/work/castle-interior-parts'
# Each room includes its furniture, lighting and backing, rather than pretending
# that the flattened artwork contains separate furniture sprites.
ROOMS = [
 [('주방',35,130,348,275)],
 [('침실',108,150,338,250),('주방',24,305,175,400),('성문',182,262,275,400),('계단실',278,250,348,400)],
 [('연회실',88,155,355,285),('주방',28,305,153,410),('대장간',173,305,291,410),('무기고',295,305,360,410)],
 [('제련 작업실',125,160,252,280),('침실',265,190,355,250),('주방',35,300,160,395),('계단실',165,280,240,395),('무기고',250,285,355,395)],
 [('용광로',153,185,345,285),('침실',40,215,125,280),('주방',30,345,185,430),('창고',190,345,260,430),('연금 작업실',270,345,355,430)],
 [('훈련실',185,120,340,190),('침실',195,195,310,250),('무기고',205,265,318,322),('대장간',94,278,192,355),('주방',40,363,175,433),('창고',240,365,335,433)],
 [('연금 실험실',180,263,270,310),('훈련실',275,263,355,310),('대장간',55,322,166,377),('무기고',192,322,268,377),('침실',277,322,356,377),('증기 동력실',47,395,194,465),('승강기',210,398,260,465),('창고',267,398,355,465)],
 [('보일러실',139,155,231,233),('침실',245,163,335,210),('창고',132,240,231,290),('무기고',242,225,336,290),('연금 실험실',80,317,201,369),('훈련실',218,300,323,369),('증기 동력실',62,395,201,457),('대장간',226,395,335,457)],
 [('대서고',117,130,311,208),('침실',105,222,229,260),('훈련실',250,220,325,260),('주방',110,278,230,319),('무기고',260,278,334,319),('증기 기관실',123,331,251,406),('연금 실험실',278,352,347,406),('현관',63,418,195,472),('대장간',244,419,351,472)],
 [('서고',105,118,232,195),('훈련실',280,118,339,195),('용광로',82,223,213,286),('연금 실험실',249,220,333,274),('대장간',69,314,188,380),('무기고',218,315,281,380),('침실',286,315,345,380),('증기 동력실',49,402,200,474),('승강기',223,402,263,474),('창고',276,402,347,474)],
 [('서고',67,164,173,212),('연금 실험실',214,154,288,198),('훈련실',47,243,161,284),('증기 제어실',187,244,314,300),('대장간',49,314,154,369),('무기고',174,314,245,369),('침실',260,314,344,369),('동력실',60,405,163,490),('승강기',246,416,282,490),('창고',289,416,344,490)],
 [('연회실',180,122,347,193),('서고',171,210,338,258),('연금 실험실',116,285,180,323),('훈련실',234,279,343,323),('대장간',64,341,180,389),('침실',247,341,333,389),('증기 기관실',49,428,120,490),('동력실',155,428,239,490),('승강기',283,428,316,490),('창고',320,428,349,490)],
 [('수정 동력부',192,170,272,255),('천문 실험실',290,176,356,229),('서고',80,216,162,253),('연금 실험실',65,274,217,311),('식당',260,256,351,327),('훈련실',56,330,214,363),('무기고',56,373,214,409),('침실',268,345,350,409),('대장간',49,430,173,492),('동력실',192,430,269,492),('승강기',289,430,317,492),('창고',321,430,351,492)],
 [('서고',93,244,215,280),('지휘실',240,221,347,280),('연금 실험실',88,296,210,332),('훈련실',266,294,348,332),('식당',80,352,210,388),('무기고',263,346,349,388),('대장간',60,407,201,449),('침실',277,406,351,449),('동력실',60,464,208,505),('증기 기관실',225,457,273,505),('승강기',294,460,321,505),('창고',326,460,353,505)],
 [('극장',77,105,291,218),('서고',77,235,189,272),('수정 동력실',200,235,251,312),('지휘실',290,235,356,272),('연금 실험실',69,284,188,325),('식당',271,284,353,325),('주방',66,340,185,372),('훈련실',264,340,350,372),('침실',65,389,188,419),('무기고',222,389,349,419),('대장간',57,435,175,494),('재배실',184,444,286,494),('승강기',295,436,321,494),('창고',326,436,353,494)],
 [('수족관',223,181,321,242),('극장',69,230,214,305),('지휘실',287,265,351,305),('서고',63,314,193,350),('수정 동력실',205,312,250,368),('연금 실험실',284,320,355,350),('마법 실험실',61,365,170,393),('식당',293,360,355,393),('주방',52,407,158,441),('훈련실',234,407,356,441),('침실',49,451,158,483),('무기고',209,451,355,483),('대장간',49,493,147,523),('재배실',168,493,267,523),('승강기',283,493,312,523),('창고',318,493,356,523)],
 [('천문대',248,64,310,126),('천문 연구실',236,132,310,172),('서고',234,182,312,223),('극장',63,220,201,278),('미술관',235,235,320,274),('수족관',49,292,167,324),('수정 동력실',189,283,231,351),('지휘실',271,291,345,324),('마법 실험실',45,339,167,367),('식당',258,338,346,367),('주방',44,380,160,410),('훈련실',217,381,347,410),('침실',44,425,167,451),('무기고',214,425,348,451),('대장간',42,465,141,500),('재배실',153,466,257,500),('승강기',271,465,298,500),('창고',304,465,350,500)],
 [('천문대',63,124,135,174),('마법 실험실',69,185,135,220),('왕실',169,96,330,145),('극장',171,155,334,229),('미술관',71,276,123,310),('현관',128,277,146,310),('수정 동력실',184,243,231,307),('지휘실',278,245,344,281),('수족관',251,289,345,318),('서고',63,322,146,350),('식당',198,322,346,350),('연금 실험실',63,364,150,390),('훈련실',223,364,347,390),('침실',63,402,155,433),('무기고',217,402,347,433),('대장간',61,445,151,500),('재배실',165,453,264,500),('승강기',278,449,304,500),('창고',311,449,351,500)],
 [('천문대',185,77,306,133),('극장',60,155,246,229),('미술관',263,171,350,229),('서고',40,242,150,280),('지도실',161,242,235,280),('수족관',282,239,366,280),('증기 제어실',39,294,118,336),('수정 동력실',119,294,202,336),('마법 실험실',244,294,314,336),('연금 실험실',318,294,367,336),('침실',38,353,114,391),('훈련실',128,353,234,391),('식당',246,353,316,391),('주방',319,353,367,391),('대장간',38,402,141,445),('무기고',170,402,257,445),('회계실',270,402,366,445),('재배실',40,459,151,507),('동력실',157,459,235,507),('승강기',250,459,275,507),('창고',279,459,366,507)]
]


def source_name(stage):
    return 'portrait-starter-interior.png' if stage == 1 else f'portrait-castle-interior-{stage:02}.png'


def effect_for(name):
    # Numeric IDs are stable CastleRoomGrowth::Effect values.
    if name in ('주방','재배실','회계실'): return 0,6
    if name == '창고': return 1,12
    if name == '무기고': return 2,3
    if name in ('성문','현관','미술관'): return 3,3
    if name in ('침실','연회실','수족관','식당'): return 4,4
    if any(s in name for s in ('동력','기관','보일러','용광로','대장간','제련','제어')): return 5,4
    if name in ('서고','대서고','지도실'): return 6,4
    if name in ('천문대','천문 연구실'): return 7,4
    if name in ('연금 실험실','연금 작업실','마법 실험실','천문 실험실'): return 8,4
    if name == '훈련실': return 9,4
    if name in ('왕실','지휘실','극장'): return 10,2
    if name in ('계단실','승강기'): return 11,3
    raise ValueError('Room needs an explicit gameplay design: '+name)


def export(promote=False):
    assert len(ROOMS)==19 and all(0<len(rooms)<=24 for rooms in ROOMS), 'Update the saved room capacity before adding more rooms'
    WORK.mkdir(parents=True, exist_ok=True)
    catalog = json.loads((ROOT / 'content/runtime-assets.json').read_text(encoding='utf-8'))
    approved = {a['target']: a for a in catalog['assets']}
    report, rows, offsets = [], [], [0]
    for stage, rooms in enumerate(ROOMS, 1):
        entry = approved['res/' + source_name(stage)]
        source = ROOT / entry.get('original_source', entry['source'])
        original = Image.open(source).convert('RGBA')
        structure = original.copy()
        scale = original.width / 400
        exported = []
        occupied = Image.new('1', original.size)
        for index, (label, x0, y0, x1, y1) in enumerate(rooms):
            box = tuple(round(n * scale) for n in (x0, y0, x1, y1))
            assert 0 <= box[0] < box[2] <= original.width and 0 <= box[1] < box[3] <= original.height, (stage, label, box, original.size)
            assert not occupied.crop(box).getbbox(), (stage, label, 'overlapping room layers')
            occupied.paste(1, box)
            tile = original.crop(box)
            name = f'castle-interior-part-{stage:02}-{index:02}.png'
            tile.save(WORK / name)
            structure.paste((0, 0, 0, 0), box)
            exported.append((tile, box))
            effect,step = effect_for(label)
            row = {'castle': stage, 'name': label, 'kind': 'room', 'box': box, 'runtime': name,'effect':effect,'step':step}
            rows.append(row)
        name = f'castle-interior-part-{stage:02}-{len(rooms):02}.png'
        structure.save(WORK / name)
        rows.append({'castle': stage, 'name': '성 구조 · 지붕 · 계단 · 배관', 'kind': 'structure', 'box': (0, 0, *original.size), 'runtime': name})
        restored = structure.copy()
        for tile, box in exported:
            restored.paste(tile, box)
        assert restored.tobytes() == original.tobytes(), f'stage {stage}: not lossless'
        report.append({'castle': stage, 'source': str(source.relative_to(ROOT)),
                       'source_sha256': hashlib.sha256(source.read_bytes()).hexdigest(),
                       'size': original.size, 'rooms': len(rooms), 'rgba_reassembly_exact': True})
        offsets.append(len(rows))
    # This generated metadata is compiled into the menu. No authoring JSON is bundled.
    def literal(value):
        return 'u8' + json.dumps(value, ensure_ascii=True)
    header = ['#pragma once', '// Generated by tools/castles/export_interior_parts.py; do not hand edit.',
              'namespace CastleInteriorParts {', f'constexpr int Count={len(rows)};',
              'static const int Offsets[20]={' + ','.join(map(str, offsets)) + '};',
              'struct Part {const char* name; int castle,local,x,y,w,h; bool structure; int effect,step;};',
              'static const Part Parts[Count]={']
    for c in range(19):
        for local, row in enumerate(rows[offsets[c]:offsets[c+1]]):
            x0,y0,x1,y1 = row['box']
            header.append(' {' + f'{literal(row["name"])},{c},{local},{x0},{y0},{x1-x0},{y1-y0},' + str(row['kind']=='structure').lower() + f',{row.get("effect",-1)},{row.get("step",0)}' + '},')
    header += ['};', f'constexpr int ImageCount={len(rows)-19};',
               'inline int ImageIndex(int part){return part>=0&&part<Count&&!Parts[part].structure?part-Parts[part].castle:-1;}',
               'inline int PartIndex(int image){if(image<0||image>=ImageCount)return -1;for(int c=0;c<19;++c)if(image<Offsets[c+1]-c-1)return image+c;return -1;}',
               'inline int Begin(int c){return Offsets[c<0?0:c>18?18:c];}',
               'inline int End(int c){return Offsets[(c<0?0:c>18?18:c)+1];}',
               'inline int Size(int c){return End(c)-Begin(c);}', '}']
    (ROOT / 'Classes/Data/CastleInteriorParts.h').write_text('\n'.join(header)+'\n', encoding='utf-8')
    (ROOT / 'Classes/CastleInteriorPartNames.inc').write_text(
        '// Generated flat image-name slots, in CastleInteriorParts::Parts order.\n' +
        ''.join('    '+json.dumps(row['runtime'][:-4])+',\n' for row in rows if row['kind']!='structure'), encoding='utf-8')
    (WORK / 'manifest.json').write_text(json.dumps({'castles':report,'parts':rows}, ensure_ascii=False, indent=2), encoding='utf-8')
    if promote:
        # A changed room layout can retire an earlier export from this family.
        used = {'res/'+row['runtime'] for row in rows if row['kind']!='structure'}
        catalog['assets'] = [a for a in catalog['assets'] if not a['target'].startswith('res/castle-interior-part-') or a['target'] in used]
        (ROOT / 'content/runtime-assets.json').write_text(json.dumps(catalog,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
        selected = [{'source': str(WORK / row['runtime']), 'name': row['runtime']}
                    for row in rows if row['kind']!='structure' and 'res/' + row['runtime'] not in approved]
        selection = WORK / 'selected-finals.json'
        selection.write_text(json.dumps(selected, indent=2), encoding='utf-8')
        if selected:
            subprocess.run([sys.executable, str(ROOT / 'tools/assets/runtime_assets.py'),
                            'add-batch', str(selection)], cwd=ROOT, check=True)
        # Add while old encoding proofs are still valid. Changed existing
        # originals are then re-encoded by the documented optimize step.
        for row in rows:
            if row['kind']=='structure':continue
            existing = approved.get('res/'+row['runtime'])
            if existing:
                import shutil
                master = ROOT / existing.get('original_source',existing['source'])
                if master.read_bytes() != (WORK / row['runtime']).read_bytes():
                    shutil.copy2(WORK / row['runtime'], master)
    print(f'PASS {len(rows)-19} rooms + 19 structure layers; all 19 castles reconstruct exactly; promoted={promote}', flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--promote', action='store_true')
    export(parser.parse_args().promote)
