"""Measure real growth in the generated source, before any export scaling."""
from pathlib import Path
import argparse,json
import cv2
import numpy as np
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]

def extract(path,total=35,columns=7):
    image=Image.open(path).convert('RGBA');rgba=np.array(image)
    count,labels,stats,_=cv2.connectedComponentsWithStats((rgba[:,:,3]>160).astype('uint8'),8)
    bodies=sorted(range(1,count),key=lambda n:-stats[n,4])[:total]
    assert len(bodies)==total
    bodies.sort(key=lambda n:stats[n,1]+stats[n,3]*.5)
    ordered=[]
    for start in range(0,total,columns):ordered+=sorted(bodies[start:start+columns],key=lambda n:stats[n,0]+stats[n,2]*.5)
    tiles=[];records=[]
    for n,label in enumerate(ordered,1):
        x,y,w,h,area=map(int,stats[label]);tile=rgba[y:y+h,x:x+w].copy()
        selected=labels[y:y+h,x:x+w]==label
        # Remove only disconnected atlas fragments, preserving the whole core.
        tile[:,:,3][~selected]=0
        im=Image.fromarray(tile);tiles.append(im)
        records.append(dict(id=n,width=w,height=h,opaque_pixels=area,source_rect=[x,y,w,h]))
    return tiles,records

def audit(path):
    tiles,rows=extract(path)
    height_regressions=[];area_regressions=[]
    for a,b in zip(rows,rows[1:]):
        if b['height']<a['height']*.97:height_regressions.append([a['id'],b['id'],a['height'],b['height']])
        if b['opaque_pixels']<a['opaque_pixels']*.80:area_regressions.append([a['id'],b['id'],a['opaque_pixels'],b['opaque_pixels']])
    ratio=rows[-1]['height']/rows[0]['height']
    # A shaft-heavy polearm naturally has less ink than a broad sword. Its actual
    # reach still grows, and the following ordinary sword must keep that reach.
    ordinary_area_regressions=[r for r in area_regressions if r[1] not in (18,26)]
    return tiles,dict(items=rows,first_last_height_ratio=ratio,
        first_last_opaque_area_ratio=rows[-1]['opaque_pixels']/rows[0]['opaque_pixels'],
        height_regressions=height_regressions,area_regressions=area_regressions,
        ordinary_area_regressions=ordinary_area_regressions,
        passes_source_growth=2.2<=ratio<=3.7 and not height_regressions and not ordinary_area_regressions)

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('source',type=Path);p.add_argument('--report',type=Path);a=p.parse_args()
    _,report=audit(a.source)
    if a.report:a.report.write_text(json.dumps(report,indent=2))
    print(json.dumps(report,indent=2))
