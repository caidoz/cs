from pathlib import Path
import json,hashlib,statistics,sys,time,argparse
from PIL import Image
ROOT=Path(__file__).resolve().parents[2];WORK=ROOT/'content/weapons/ranged-growth-20261219';OUT=ROOT/'output/ranged-growth-20261219'
def verify():
 rows=json.loads((WORK/'manifest.json').read_text());stages={}
 for t,family in [(1,'guns'),(2,'boomerangs')]:
  items=sorted([r for r in rows if r['type']==t],key=lambda r:r['growth_rank']);counts=[r['occupied_cells'] for r in items];assert counts==sorted(counts)
  for r in items:
   image=Image.open(WORK/family/'grid'/f'grid{r["grid_id"]}.png').convert('RGBA');native=Image.open(WORK/family/'native'/f'w{t}_{r["id"]}.png').convert('RGBA')
   assert image.tobytes()==native.resize(image.size,Image.Resampling.NEAREST).tobytes()
   assert image.tobytes()==Image.open(ROOT/f'Resources/res/grid_items-grid{r["grid_id"]}.png').convert('RGBA').tobytes()
   assert abs(r['source_aspect']-r['authored_aspect'])<.06
   x0,y0,x1,y1=image.getchannel('A').getbbox();w,h=image.size;c=r['cols']*64;d=r['rows']*64;z=.433333333
   assert c/2+(x0-w/2)*z>=0 and c/2+(x1-w/2)*z<=c
   assert d/2+(y0-h/2)*z>=0 and d/2+(y1-h/2)*z<=d
   if t==2:assert r['cols']<=3 and r['rows']<=3
   area=sum(a>96 for a in native.getchannel('A').get_flattened_data());stages.setdefault((t,r['occupied_cells']),[]).append(area)
  means=[statistics.mean(stages[(t,k)]) for k in sorted({r['occupied_cells'] for r in items})];assert means==sorted(means),means
 baseline=json.loads((OUT/'before/preservation.json').read_text())
 keep=['Classes/Data/SwordSprites.h','Classes/Data/SwordCells.inc','Classes/Data/NativeArtworkScaleReference.h','Classes/BoomerangCostume.h','Classes/Func_Graphics.cpp']
 keep += [p for p in baseline if p.startswith('asset_library/')]
 for path in keep:assert hashlib.sha256((ROOT/path).read_bytes()).hexdigest()==baseline[path],path
 before=json.loads((OUT/'before/content/runtime-assets.json').read_text());after=json.loads((ROOT/'content/runtime-assets.json').read_text());old={a['target']:a for a in before['assets']}
 changed=[a['target'] for a in after['assets'] if old[a['target']]!=a];assert set(changed)=={f'res/grid_items-grid{i}.png' for i in range(35,105)}
 (OUT/'acceptance.json').write_text(json.dumps(dict(passed=True,items=70,changed_runtime_assets=len(changed),mean_opaque_area={str(k):statistics.mean(v) for k,v in stages.items()},frozen_files_checked=len(keep)),indent=2))
 print('PASS70: bounded uniform art, progressive stage bulk, exact runtime pixels, approved sword/scale/costume preservation',flush=True)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--native',action='store_true');a=p.parse_args();verify()
 if a.native:
  sys.path.insert(0,str(ROOT/'tools/items'));import verify_runtime as runtime
  runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe';folder='ranged-growth-'+str(time.time_ns());account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
  flags={'CS_RANGED_GROWTH_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'}
  runtime.run(850,flags,folder,'DONE ranged growth native review',36)
  (OUT/'native-review.json').write_text(json.dumps(dict(passed=True,folder=folder,captures=36,scope='isolated native grid idle attack; not natural campaign'),indent=2))
