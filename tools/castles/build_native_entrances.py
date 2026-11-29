"""Extract authored door leaves; no generated replacement-door artwork."""
import json,math,hashlib
from pathlib import Path
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'asset_library/work/castle-native-entrances'
data=json.loads((WORK/'entrances.json').read_text())
# Coordinates reviewed on the exterior contact sheet; select the leaf, not its stone frame.
boxes=[(106,135,146,208),(440,205,479,282),(766,254,794,310),(1021,195,1057,238),(1338,286,1371,329),(170,720,202,781),(354,725,381,788),(656,759,680,806),(1014,695,1045,776),(1268,759,1295,805),(82,1136,108,1186),(481,1115,518,1175),(789,1139,821,1194),(1087,1113,1116,1189),(1394,1174,1425,1229),(170,1676,202,1725),(460,1676,489,1724),(782,1594,818,1650),(1098,1601,1128,1660)]
atlas=Image.new('RGBA',(1600,896));rows=[]
for i,(entry,bb) in enumerate(zip(data,boxes)):
 source=ROOT/entry['source'];im=Image.open(source).convert('RGBA');thumb=im.copy();thumb.thumbnail((280,410),Image.Resampling.NEAREST)
 ox=i%5*300+(300-thumb.width)//2;oy=i//5*450+30
 box=[round((bb[0]-ox)*im.width/thumb.width),round((bb[1]-oy)*im.height/thumb.height),round((bb[2]-ox)*im.width/thumb.width),round((bb[3]-oy)*im.height/thumb.height)]
 # Refine to the moving leaf, leaving original stone jambs and steps on the hull.
 adjustments={2:(2,20,-2,-8),3:(4,0,-4,-7),5:(25,10,0,-3),6:(9,18,0,-3),10:(0,0,0,-60),11:(8,16,-7,-8),12:(5,14,-5,-5),14:(-8,6,-12,-5),15:(0,0,-12,-5),16:(0,0,-12,-4),18:(8,0,14,-16)}
 if i in adjustments:box=[v+d for v,d in zip(box,adjustments[i])]
 entry['passage']=i==5
 crop=im.crop(box);w,h=crop.size;assert w<=160 and h<=224,(i,w,h)
 # The first cottage has a rectangular lintel; the remaining door leaves are arched.
 radius=0 if i in (0,2,6,8,10) else w/2
 for y in range(min(h,math.ceil(radius))):
  cut=round(radius-math.sqrt(max(0,radius*radius-(radius-y-.5)**2)))
  for x in range(cut):
   crop.putpixel((x,y),(0,0,0,0));crop.putpixel((w-1-x,y),(0,0,0,0))
 ax=i%5*160;ay=i//5*224;atlas.paste(crop,(ax,ay))
 mask=Image.new('RGBA',crop.size,(255,255,255,0));mask.putalpha(crop.getchannel('A'));atlas.paste(mask,(ax+800,ay))
 for y in range(h):
  for x in range(w):
   if crop.getpixel((x,y))[3]:assert crop.getpixel((x,y))==im.getpixel((box[0]+x,box[1]+y))
 entry.update(box=box,source_size=list(im.size),atlas=[ax,ay,w,h],rectangular=i==0,source_sha256=hashlib.sha256(source.read_bytes()).hexdigest())
 rows.append(' {%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%s},'%(*box[:2],w,h,im.width,im.height,ax,ay,w,h,'true' if entry['passage'] else 'false'))
atlas.save(WORK/'castle-native-entrances.png')
(WORK/'entrances.json').write_text(json.dumps(data,indent=2)+'\n')
(ROOT/'Classes/Data/CastleNativeEntrances.h').write_text('#pragma once\n// Extracted from approved castle exteriors; source coordinates are full artwork pixels.\nnamespace CastleEntrance {\nconstexpr int HoleOffset=800;\nstruct Door {int x,y,w,h,sourceW,sourceH,atlasX,atlasY,atlasW,atlasH;bool passage;};\nstatic const Door Doors[19]={\n'+'\n'.join(rows)+'\n};\n}\n')
print('PASS 19 door extracts preserve every visible source RGBA pixel')
