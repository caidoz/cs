"""Convert supplied, edited iOS captures to Apple preview upload dimensions."""
from pathlib import Path
import argparse,hashlib,json,shutil,subprocess
p=argparse.ArgumentParser()
p.add_argument('--iphone',type=Path)
p.add_argument('--ipad',type=Path)
a=p.parse_args()
assert a.iphone or a.ipad, 'Supply --iphone and/or --ipad with edited 15-30 second iOS footage'
root=Path(__file__).resolve().parents[2]
out=root/'content/store/ko-KR/service-launch-v2/videos'
ff=shutil.which('ffmpeg');probe=shutil.which('ffprobe')
assert ff and probe, 'Install ffmpeg/ffprobe'
records=[]
for kind,source,w,h in [('iphone',a.iphone,886,1920),('ipad',a.ipad,1200,1600)]:
    if not source:continue
    data=json.loads(subprocess.check_output([probe,'-v','error','-show_format','-show_streams','-of','json',str(source)]))
    seconds=float(data['format']['duration'])
    assert 15<=seconds<=30.1, 'Edit the iOS footage to 15-30 seconds before importing'
    target=out/f'apple/app-preview-{kind}-{w}x{h}-IOS.mp4'
    target.parent.mkdir(parents=True,exist_ok=True)
    audio=any(s['codec_type']=='audio' for s in data['streams'])
    args=[ff,'-hide_banner','-loglevel','error','-y','-threads','2','-i',str(source)]
    if not audio:args+=['-f','lavfi','-i','anullsrc=r=48000:cl=stereo']
    args+=['-map','0:v:0','-map','0:a:0' if audio else '1:a:0','-t',str(min(30,seconds)),
           '-vf',f'scale={w}:{h}:force_original_aspect_ratio=decrease,pad={w}:{h}:(ow-iw)/2:(oh-ih)/2:color=0x0b1428,setsar=1',
           '-r','30','-c:v','libx264','-threads','2','-profile:v','high','-level:v','4.0','-pix_fmt','yuv420p',
           '-b:v','10M','-maxrate','12M','-bufsize','20M','-c:a','aac','-b:a','256k','-ar','48000','-ac','2','-movflags','+faststart',str(target)]
    subprocess.run(args,check=True)
    records.append(dict(kind=kind,file=target.relative_to(out).as_posix(),source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),source_kind='User-supplied iOS footage; device/build certification remains manual',duration=min(30,seconds),original_audio=audio))
manifest=out/'ios-import.json'
prior=json.loads(manifest.read_text()) if manifest.exists() else []
prior=[r for r in prior if r['kind'] not in [n['kind'] for n in records]]+records
manifest.write_text(json.dumps(prior,indent=2))
print('Converted iOS files; review native rendering, safe areas and actual device/build before submission')
