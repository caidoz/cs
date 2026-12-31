"""Register generated level sheets in the unchanged authored room rectangles.

Only room pixels are imported. Castle shells, room positions and level-zero
textures stay byte-identical. Frames use explicit grid metadata; no filename
or palette fallback can silently stand in for a missing upgrade.
"""
from pathlib import Path
import argparse, hashlib, json, sys
from PIL import Image, ImageChops, ImageDraw
import cv2
import numpy as np

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'asset_library/work/castle-room-levels-20261224'
sys.path.insert(0,str(Path(__file__).parent))
import export_interior_parts as rooms

def digest(im):return hashlib.sha256(im.tobytes()).hexdigest()

def bodies(im):
    pixels=np.asarray(im.convert('RGBA'))
    mask=((pixels[:,:,:3].max(axis=2)>35)&(pixels[:,:,3]>0)).astype('uint8')
    _,_,stats,_=cv2.connectedComponentsWithStats(mask,8)
    stats=[s for s in stats[1:] if s[4]>0]
    biggest=max(s[4] for s in stats)
    return [(int(x),int(y),int(x+w),int(y+h)) for x,y,w,h,area in stats if area>biggest*.20]

def frame_boxes(im,cols,rows):
    # Detect actual complete silhouettes. Equal canvas cells are unsafe: the
    # generator can put surplus black padding below the last row.
    a=np.asarray(im.convert('RGBA'));mask=(a[:,:,:3].max(axis=2)>35)&(a[:,:,3]>0)
    def bounds(m):
        yy,xx=np.where(m);assert len(xx)>0
        return int(xx.min()),int(yy.min()),int(xx.max()+1),int(yy.max()+1)
    def cuts(profile,start,end,count):
        result=[start];step=(end-start)/count
        for n in range(1,count):
            expected=start+n*step;lo=round(expected-step*.20);hi=round(expected+step*.20)
            candidates=np.arange(lo,hi+1);values=profile[candidates]
            candidates=candidates[values==values.min()]
            result.append(int(min(candidates,key=lambda x:abs(x-expected))))
        return result+[end]
    x0,y0,x1,y1=bounds(mask);ycuts=cuts(mask.sum(axis=1),y0,y1,rows);out=[]
    for row in range(rows):
        band=mask[ycuts[row]:ycuts[row+1],:]
        bx0,_,bx1,_=bounds(band);xcuts=cuts(band.sum(axis=0),bx0,bx1,cols);line=[]
        for col in range(cols):
            xx0,yy0,xx1,yy1=bounds(band[:,xcuts[col]:xcuts[col+1]])
            line.append((xx0+xcuts[col],yy0+ycuts[row],xx1+xcuts[col],yy1+ycuts[row]))
        out.append(line)
    return out

def register_room(sheet,original,binary,cx,cy,scale,frame):
    """Fit only against the original protected room rim, never its furniture."""
    w,h=original.size;rgb=np.asarray(sheet.convert('RGB'));best=None
    for factor in [.96,1.0,1.04]:
        sw=max(3,round(w*scale*factor));sh=max(3,round(sw*h/w))
        border=ImageChops.invert(binary).resize((sw,sh),Image.Resampling.NEAREST)
        template=original.convert('RGB').resize((sw,sh),Image.Resampling.LANCZOS)
        radius=max(3,round(min(sw,sh)*.08))
        x0=max(frame[0],round(cx-sw/2)-radius);y0=max(frame[1],round(cy-sh/2)-radius)
        x1=min(frame[2],round(cx+sw/2)+radius);y1=min(frame[3],round(cy+sh/2)+radius)
        if x1-x0<sw or y1-y0<sh:continue
        result=cv2.matchTemplate(rgb[y0:y1,x0:x1],np.asarray(template),cv2.TM_SQDIFF_NORMED,mask=np.asarray(border))
        score,_,location,_=cv2.minMaxLoc(result)
        if best is None or score<best[0]:best=(score,(x0+location[0],y0+location[1],x0+location[0]+sw,y0+location[1]+sh))
    assert best is not None,(original.size,cx,cy,frame)
    return best[1],float(best[0])

def build(allow_partial=False,generation_manifest=None):
    entries=json.loads((WORK/'sheets.json').read_text(encoding='utf8'))
    contours=json.loads((WORK/'interior-contours.json').read_text(encoding='utf8'))
    by_castle={e['castle']:e for e in entries}
    if not allow_partial:assert set(by_castle)==set(range(1,20))
    if generation_manifest:
        latest=json.loads(Path(generation_manifest).read_text(encoding='utf8'))
        generated={e['castle']:e for e in latest['records']}
        assert set(generated)==set(range(1,20))
        for c,spec in by_castle.items():
            assert spec['file']==f'castle-{c:02}-grid.png',(c,'stale authoring source')
            assert hashlib.sha256((WORK/spec['file']).read_bytes()).digest()==hashlib.sha256(Path(generated[c]['path']).read_bytes()).digest(),(c,'not the selected final generation')
    mapping=[];report=[];selected=[];offsets=[0];strides=[]
    for castle,room_list in enumerate(rooms.ROOMS,1):
        source=Image.open(ROOT/'asset_library/production'/rooms.source_name(castle)).convert('RGBA')
        scale=source.width/400
        boxes=[tuple(round(n*scale) for n in row[1:]) for row in room_list]
        stride=max(b[2]-b[0] for b in boxes);strides.append(stride)
        if castle not in by_castle:
            mapping.extend([0]*len(boxes));offsets.append(len(mapping));continue
        spec=by_castle[castle];sheet=Image.open(WORK/spec['file']).convert('RGB')
        if 'crop' in spec:
            crop=tuple(spec['crop'])
            assert 0<=crop[0]<crop[2]<=sheet.width and 0<=crop[1]<crop[3]<=sheet.height
            sheet=sheet.crop(crop)
        detected=frame_boxes(sheet,spec['cols'],spec['rows'])
        frames=[detected[row][col] for col,row in spec['levels']]
        reference=frame_boxes(source,1,1)[0][0]
        assert len(frames)==5
        atlas=Image.new('RGBA',(stride*5,sum(b[3]-b[1] for b in boxes)),(0,0,0,0))
        y=0
        for room,(label,*_) in enumerate(room_list):
            x0,y0,x1,y1=boxes[room];w,h=x1-x0,y1-y0;mapping.append(y)
            original=source.crop(boxes[room]);hashes=[digest(original)]
            boundary=contours[str(castle)][room]
            mask=Image.new('L',(w,h));paint=ImageDraw.Draw(mask)
            points=[(round(px*scale)-x0,round(py*scale)-y0) for px,py in boundary['points']]
            paint.polygon(points,fill=255)
            for hole in boundary.get('holes',[]):
                paint.polygon([(round(px*scale)-x0,round(py*scale)-y0) for px,py in hole],fill=0)
            mask=ImageChops.multiply(mask,original.getchannel('A').point(lambda v:255 if v else 0))
            assert 0<sum(mask.histogram()[1:])<w*h,(castle,room,'missing protected boundary')
            boundary_mask=mask.copy()
            distance=cv2.distanceTransform((np.asarray(mask)>0).astype('uint8'),cv2.DIST_L2,5)
            # Feather is strictly inward. The original rim remains untouched.
            mask=Image.fromarray(np.round(np.clip(distance/max(2,round(3*scale)),0,1)*255).astype('uint8'))
            for level,fb in enumerate(frames,1):
                # Uniform artwork scale: use the registered castle width, then
                # crop to this room's exact native aspect about its authored centre.
                k=(fb[2]-fb[0])/(reference[2]-reference[0])
                cx=fb[0]+((x0+x1)*.5-reference[0])*k
                cy=fb[1]+((y0+y1)*.5-reference[1])*(fb[3]-fb[1])/(reference[3]-reference[1])
                crop,registration_score=register_room(sheet,original,boundary_mask,cx,cy,k,fb)
                offset=spec.get('content_offsets',{}).get(str(room),{}).get(str(level),[0,0])
                dx=round((crop[2]-crop[0])*offset[0]);dy=round((crop[3]-crop[1])*offset[1])
                dx=max(fb[0]-crop[0],min(fb[2]-crop[2],dx));dy=max(fb[1]-crop[1],min(fb[3]-crop[3],dy))
                crop=(crop[0]+dx,crop[1]+dy,crop[2]+dx,crop[3]+dy)
                assert 0<=crop[0]<crop[2]<=sheet.width and 0<=crop[1]<crop[3]<=sheet.height,(castle,room,level,crop)
                tile=sheet.crop(crop).resize((w,h),Image.Resampling.LANCZOS).convert('RGBA')
                tile.putalpha(mask)
                # Fully transparent RGB contributes nothing to the game. Clear
                # it before lossless encoding rather than store hidden remnants
                # of the generated castle shell in every room tile.
                rgba=np.asarray(tile).copy();rgba[rgba[:,:,3]==0,:3]=0
                tile=Image.fromarray(rgba)
                final=original.copy();final.alpha_composite(tile)
                changed=ImageChops.difference(final,original).convert('RGB')
                assert not ImageChops.multiply(changed.convert('L'),ImageChops.invert(boundary_mask)).getbbox(),(castle,room,level,'outside contour changed')
                hashes.append(digest(final))
                atlas.paste(tile,((level-1)*stride,y))
            assert len(set(hashes))==6,(castle,room,'duplicate level pixels')
            report.append({'castle':castle,'room':room,'name':label,'size':[w,h],'y':y,'rgba_sha256':hashes,'contour':boundary,'outside_contour_rgba_unchanged':True})
            y+=h
        name=f'castle-room-levels-{castle:02}.png';atlas.save(WORK/name)
        selected.append({'source':str(WORK/name),'name':name})
        offsets.append(len(mapping))
    header=['#pragma once','// Generated by tools/castles/build_room_level_atlases.py. Presentation only.','namespace CastleRoomLevelArt {',
            'constexpr int Stride[19]={'+','.join(map(str,strides))+'};',
            'constexpr int Offset[20]={'+','.join(map(str,offsets))+'};',
            'constexpr int Top[192]={'+','.join(map(str,mapping))+'};',
            'inline int Level(int level){return level<0?0:level>5?5:level;}',
            'inline int Y(int castle,int room){return Top[Offset[castle]+room];}',
            '}']
    (ROOT/'Classes/Data/CastleRoomLevelArt.h').write_text('\n'.join(header)+'\n',encoding='utf8')
    (WORK/'selected-finals.json').write_text(json.dumps(selected,indent=2),encoding='utf8')
    (WORK/'registered-rooms.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf8')
    print(f'PASS {len(selected)} castle atlases / {len(report)} rooms / {len(report)*5} distinct upgrade frames')

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--allow-partial',action='store_true');p.add_argument('--generation-manifest',type=Path);a=p.parse_args();build(a.allow_partial,a.generation_manifest)
