"""Native turn/raid rigs for all 357 monsters, focused playback of 35 special palettes."""
import argparse,csv,html,json,os,subprocess,time
from pathlib import Path
from PIL import Image
root=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs_complex_monsters.exe');parser.add_argument('--height',type=int,default=850);args=parser.parse_args()
out=root/'output/complex-monster-audit'/str(args.height);out.mkdir(parents=True,exist_ok=True)
trace=out/'checks.log';trace.write_text('')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(args.height),CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_COMPLEX_MONSTER_REVIEW='1')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'stdout.log').open('w') as log:
 p=subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+180
  while time.monotonic()<deadline:
   text=trace.read_text(encoding='utf-8')
   assert 'FAIL' not in text,text[-3000:]
   if 'DONE complex monster audit' in text:break
   assert p.poll() is None,f'Native exit {p.returncode}: {text}'
   time.sleep(.2)
  else:raise TimeoutError(text)
 finally:
  if p.poll() is None:p.terminate()
  p.wait(timeout=10)
rows=list(csv.DictReader((out/'motion-checks.csv').open(encoding='utf-8')))
assert len(rows)==714 and all(r['result']=='PASS' for r in rows)
shots=sorted(out.glob('rig-*.png'));assert len(shots)==70,len(shots)
assert len(list(out.glob('arena-*.png')))==15
for shot in shots:
 with Image.open(shot) as im:assert im.size==(640,args.height);im.verify()
cards=[]
for row in rows:
 if row['mode']!='turn' or row['parts']=='1' and row['repair']=='native phased motion':continue
 npc=int(row['npc']);cards.append(f'<article><h2>NPC {npc}, CMF {row["cmf"]}</h2><p>{html.escape(row["repair"])}</p><img src="rig-{npc:03}-0.png"><img src="rig-{npc:03}-1.png"></article>')
arenas=[]
for npc in (26,41,46,48,50):arenas.append(f'<article><h2>Actual arenas: NPC {npc}</h2>'+''.join(f'<a href="arena-{npc:03}-{mode}.png">{label}<img src="arena-{npc:03}-{mode}.png"></a>' for mode,label in enumerate(('Turn','Field turn','Raid')) )+'</article>')
(out/'index.html').write_text('<meta charset="utf-8"><title>Complex monster audit</title><style>body{background:#101a25;color:#eee;font:16px system-ui}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(400px,1fr));gap:20px}img{width:49%;image-rendering:pixelated}article{border:1px solid #789;padding:12px}</style><h1>357 monsters / turn and raid / 35 special palettes</h1><main>'+''.join(arenas+cards)+'</main>',encoding='utf-8')
(out/'summary.json').write_text(json.dumps(dict(monsters=357,motion_checks=714,special_palettes=35,native_captures=85,height=args.height,pass_all=True),indent=2),encoding='utf-8')
print(f'PASS 640x{args.height}: 714 motion checks, 35 special palette variants, 85 native captures and CSV/gallery',flush=True)
