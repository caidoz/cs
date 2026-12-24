"""Freeze body footprints from approved native painted height; never change artwork."""
from pathlib import Path
import hashlib,json,re
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
text=(ROOT/'Classes/Data/NativeArtworkScaleReference.h').read_text(encoding='utf-8-sig')
density=[float(x.replace('f','')) for x in re.search(r'GearDensity\[225\]=\{(.*?)\}',text,re.S)[1].split(',')]
zoom=float(re.search(r'GearZoom=([\d.]+)',text)[1])*float(re.search(r'NonWeaponZoom=([\d.]+)',text)[1])
records=[]
for grid in range(105,225):
    p=ROOT/f'Resources/res/grid_items-grid{grid}.png'
    box=Image.open(p).convert('RGBA').getchannel('A').getbbox()
    width=(box[2]-box[0])*density[grid]*zoom;height=(box[3]-box[1])*density[grid]*zoom
    body_type=3+(grid-105)//8
    records.append(dict(grid=grid,type=body_type,detail=(grid-105)%8,
                        native_width=width,native_height=height,rows=2 if 6<=body_type<=8 and height>60 else 1,
                        sha256=hashlib.sha256(p.read_bytes()).hexdigest()))
rows=[r['rows'] for r in records]
code='#pragma once\n// Approved source heights at the unchanged native body calibration.\nnamespace BodyEquipmentLayout {\nconstexpr unsigned char Rows[120]={\n'
for i in range(0,120,8):code+=' '+','.join(map(str,rows[i:i+8]))+',\n'
code+='};\ninline int rows(int type,int detail){return type>=3&&type<=17&&detail>=0&&detail<8?Rows[(type-3)*8+detail]:1;}\ninline bool compact(int type,int detail){return type>=3&&type<=17&&detail>=0&&detail<8&&rows(type,detail)==1;}\n}\n'
(ROOT/'Classes/Data/BodyEquipmentLayout.h').write_text(code,encoding='utf-8')
out=ROOT/'output/compact-equipment-20261222';out.mkdir(parents=True,exist_ok=True)
(out/'body-layout.json').write_text(json.dumps(dict(compact=rows.count(1),large=rows.count(2),records=records),indent=2))
print(f'PASS {rows.count(1)} compact bodies and {rows.count(2)} retained 1x2; all source assets read-only')
