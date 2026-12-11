"""Native real-Core opponent presentation at authored and commercial phone ratios."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor, as_completed
import argparse,json,os,re,subprocess,time
from PIL import Image

p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.pvp-white-reels.exe');p.add_argument('--height',type=int,nargs='+');p.add_argument('--cells',type=int,nargs='+',choices=(16,20,24,28,32),default=[16,32]);p.add_argument('--workers',type=int,default=2);p.add_argument('--keep-own-reel',action='store_true');p.add_argument('--opponent-actions',action='store_true');a=p.parse_args()
root=Path(__file__).resolve().parents[2];catalog=json.loads((root/'content/pvp-phone-viewports.json').read_text(encoding='utf-8'))
cases=catalog['baseline']+catalog['stress']+[dict(name=d['name'],height=round(640*d['height']/d['width']),source=d['source']) for d in catalog['phones']]
if a.height:cases=[dict(name='selected-'+str(h),height=h) for h in a.height]
out=root/'output/pvp-red-reel'/('run-'+str(time.time_ns()));out.mkdir(parents=True);results=[]
(out/'scope.json').write_text(json.dumps(catalog,indent=2),encoding='utf-8')
def run(case,cells):
    height=case['height'];dest=out/f'{height}-{cells}';dest.mkdir();account=dest/'debug-siege-account';account.mkdir()
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1',CS_MERGE_SIEGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_MERGE_REVIEW_PATH=dest.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_PVP_RED_REEL_REVIEW='1',CS_PVP_RED_REEL_CELLS=str(cells))
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    start=time.time()
    with (dest/'native.log').open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            end=time.monotonic()+240
            while time.monotonic()<end:
                f=dest/'checks.log';text=f.read_text(encoding='utf-8') if f.exists() else ''
                if 'FAIL' in text:raise RuntimeError(text[-5000:])
                if 'DONE red reel review' in text:
                    assert 'PASS opponent red reel sequence preserves owned assets' in text
                    assert 'PASS quit cancel freezes opponent panel and combat clocks without cost' in text
                    measurement=re.search(r'OBS red reel height=(\d+) cells=(\d+) coverage=([\d.]+) compact=(\d)',text);assert measurement,text
                    measured_height,measured_cells,coverage,compact=measurement.groups();assert int(measured_height)==height and int(measured_cells)==cells
                    names={f.stem for f in dest.glob('*.png')};required={'red-reel-00-player','red-reel-02-planning','red-reel-03-spin','red-reel-04-flight','red-reel-06-attack','red-reel-08-return'}
                    if compact=='1':required|={'red-reel-01-enter','red-reel-05-launch','red-reel-07-exit'}
                    if a.opponent_actions:
                        required|={'red-reel-09-reaching','red-reel-10-press-spin','red-reel-12-landing-spring'}
                        assert 'PASS opponent hand reaches and presses its own upper action row' in text,text
                        assert 'PASS opponent reel cards use shared launch and landing spring' in text,text
                        assert any(name in names for name in ('red-reel-11-press-cannon','red-reel-11-press-attack')),names
                        reached=re.findall(r'OBS opponent button reached action=(\d+) target=(-?\d+),(-?\d+),(\d+),(\d+) hand=([\d.-]+),([\d.-]+)',text)
                        assert len(reached)>=2,text
                        for _,x,y,w,h,hx,hy in reached:
                            x,y,w,h=map(int,(x,y,w,h));hx,hy=map(float,(hx,hy))
                            assert x<=hx<=x+w and y-h<=hy<=y and y<=height-48,(x,y,w,h,hx,hy)
                    # captureScreen writes asynchronously; DONE can precede the
                    # final PNG callback. Never read or terminate a partial PNG.
                    completed={Path(line.removeprefix('PASS capture ')).stem for line in text.splitlines() if line.startswith('PASS capture ')}
                    if not required<=completed:
                        time.sleep(.1)
                        continue
                    assert required<=names,(required-names,dest)
                    for f in dest.glob('*.png'):
                        with Image.open(f) as im:assert im.size==(640,height);im.verify()
                    if a.opponent_actions:
                        presses=re.findall(r'OBS opponent press name=([\w-]+) box=(\d+),(\d+),(\d+),(\d+)',text)
                        assert len(presses)>=2,text
                        for name,x,y,w,h in presses:
                            x,y,w,h=map(int,(x,y,w,h))
                            with Image.open(dest/(name+'.png')) as im:
                                pixels=list(im.convert('RGB').crop((x+5,height-y+6,x+w-5,height-y+h-4)).get_flattened_data())
                                chromatic=sum(max(rgb)-min(rgb)>24 for rgb in pixels)
                                assert chromatic/len(pixels)>.20,('enemy pressed button still looks disabled',name,chromatic,len(pixels))
                    # During opponent planning/movement these are disabled
                    # player controls, including the inter-action exit frames.
                    for name in ('red-reel-02-planning','red-reel-05-lower','red-reel-06-attack','red-reel-07-exit'):
                        f=dest/(name+'.png')
                        if not f.exists():continue
                        with Image.open(f) as im:
                            im=im.convert('RGB')
                            for x in (30,232,434):
                                pixels=list(im.crop((x,height-65,x+168,height-25)).get_flattened_data())
                                chromatic=sum(max(rgb)-min(rgb)>24 for rgb in pixels)
                                assert chromatic/len(pixels)<.01,(name,x,chromatic,len(pixels))
                    for name in ('red-reel-02-planning','red-reel-03-spin','red-reel-04-flight'):
                        pose=re.search(r'OBS red pose name='+name+r' stage=\d+ slot=(\d+),(\d+),(\d+),(\d+)',text);assert pose,text
                        sx,sy,sw,sh=map(int,pose.groups())
                        with Image.open(dest/(name+'.png')) as im:
                            im=im.convert('RGB')
                            for rx,rw in ((500,330),(925,330),(1355,325)):
                                x=sx+(rx-54)*sw//2064;y=sy-158*sh//691;w=rw*sw//2064;h=380*sh//691
                                pixels=list(im.crop((x,height-y,x+w,height-y+h)).get_flattened_data())
                                white=sum(min(rgb)>205 and max(rgb)-min(rgb)<10 for rgb in pixels)
                                assert white/len(pixels)>.12,('reel bed is not white',name,rx,white,len(pixels))
                    if a.keep_own_reel:
                        from PIL import ImageChops,ImageStat
                        own_pose=re.search(r'OBS friendly reel name=red-reel-00-player slot=(\d+),(\d+),(\d+),(\d+)',text);assert own_pose,text
                        own_bounds=tuple(map(int,own_pose.groups()));sx,sy,sw,sh=own_bounds
                        with Image.open(dest/'red-reel-00-player.png') as baseline:
                            baseline=baseline.convert('RGB')
                            for name in sorted(required-{'red-reel-00-player','red-reel-08-return'}):
                                pose=re.search(r'OBS friendly reel name='+name+r' slot=(\d+),(\d+),(\d+),(\d+)',text);assert pose,(name,text)
                                assert tuple(map(int,pose.groups()))==own_bounds,('friendly reel moved',name)
                                with Image.open(dest/(name+'.png')) as current:
                                    current=current.convert('RGB')
                                    for rx,rw in ((500,330),(925,330),(1355,325)):
                                        x=sx+(rx-54)*sw//2064;y=sy-158*sh//691;w=rw*sw//2064;h=380*sh//691
                                        box=(x,height-y,x+w,height-y+h)
                                        difference=ImageStat.Stat(ImageChops.difference(baseline.crop(box),current.crop(box)))
                                        assert sum(difference.mean)/(3*255)<.035,('friendly reel artwork changed or disappeared',name,rx,difference.mean)
                        assert 'PASS friendly stopped reel preserves original results during opponent turn' in text
                    return dict(**case,cells=cells,coverage=float(coverage),compact=compact=='1',captures=len(names),white_reel_beds=True,friendly_reel_checked=a.keep_own_reel,seconds=round(time.time()-start,2),path=str(dest.relative_to(root)),status='passed')
                if proc.poll() is not None:raise RuntimeError(f'native exit {proc.returncode}')
                time.sleep(.15)
            raise TimeoutError(text[-5000:])
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=20)

with ThreadPoolExecutor(max_workers=a.workers) as pool:
    futures={pool.submit(run,c,n):(c,n) for c in cases for n in a.cells}
    for future in as_completed(futures):
        case,cells=futures[future]
        try:record=future.result()
        except Exception as exc:record=dict(**case,cells=cells,status='failed',error=str(exc))
        results.append(record);(out/'results.json').write_text(json.dumps(results,indent=2),encoding='utf-8');print(json.dumps(record),flush=True)
print('OUTPUT',out,flush=True)
assert all(r['status']=='passed' for r in results),out
