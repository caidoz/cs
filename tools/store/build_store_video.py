"""Export portrait/landscape trailers and a 30-second Apple preview draft.

Uses intact native 1:1.67 footage. Landscape is an editorial canvas, never
a claim that the mobile game supports landscape gameplay.
"""
from pathlib import Path
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/store/ko-KR/service-launch-v2/videos'
FF = shutil.which('ffmpeg')
PROBE = shutil.which('ffprobe')
assert FF and PROBE
parser=argparse.ArgumentParser()
parser.add_argument('--landscape-only',action='store_true')
parser.add_argument('--legacy-90',action='store_true',help='Explicitly rebuild the retired v2 90-second edit')
options=parser.parse_args()
if not options.legacy_90:
    subprocess.run([sys.executable,str(ROOT/'tools/store/build_promo_30.py')],check=True)
    raise SystemExit(0)
font_path = ROOT / 'Resources/fonts/neodgm.ttf'
chapters = [
    (0, 8, '합쳐라. 더 강해져라.', '작은 검에서 최고 단계의 무기까지'),
    (8, 28, '전투는 점점 거대해진다.', '장비와 성의 성장, 달라지는 화력'),
    (28, 58, '방을 키우고, 성을 증축하라.', '시간을 압축한 1단계부터 최종 요새까지의 성장'),
    (58, 68, '성을 걸고 맞서는 공성전.', '진형과 포격으로 맞서는 성 대 성 전투'),
    (68, 90, '끝내, 거대한 보스 앞에.', '영웅과 함께 끝까지 살아남아라.'),
]

def run(args):
    if options.landscape_only and Path(args[-1]).parent.name=='apple' and str(args[-1]).endswith('.mp4'):
        assert Path(args[-1]).is_file();return
    subprocess.run([FF, '-hide_banner', '-loglevel', 'error', '-filter_threads','1','-filter_complex_threads','1','-threads','2','-y'] + args,
                   check=True,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS if os.name=='nt' else 0)
    if args[-1]!='-':print('Encoded '+Path(args[-1]).name,flush=True)

def panel(path, size, title, sub, landscape):
    im = Image.new('RGBA', size, (11, 20, 40, 255))
    d = ImageDraw.Draw(im)
    x = 75 if landscape else 60
    y = 32 if landscape else 60
    d.rectangle((x, y, x+72, y+6), fill='#ffd277')
    d.text((x, y+32), 'CASTLE SURVIVOR', font=ImageFont.truetype(str(font_path), 26), fill='#ffd277')
    # Two clear lines on the side canvas; screenshot itself is never stretched.
    lines = title.replace('. ', '.\n') if landscape else title
    if landscape:
        lines = title.replace(' ', '\n', 1)
    d.multiline_text((x, y+96), lines, font=ImageFont.truetype(str(font_path), 53 if landscape else 48), fill='white', spacing=22)
    d.text((x, y+(285 if landscape else 165)), sub, font=ImageFont.truetype(str(font_path), 21 if landscape else 25), fill='#b5c6d3')
    if landscape:d.text((x,375),'플레이 장면 확대',font=ImageFont.truetype(str(font_path),22),fill='#73879e')
    im.save(path)

src = OUT / 'sources/native-phone.mp4'
audio = OUT / 'sources/audio-phone.flac'
metadata = json.loads((OUT / 'sources/native-phone.json').read_text())
assert metadata['duration_seconds'] == 90 and metadata['raw_size'] == [640,1068]
for folder in ('google','apple','review'):
    (OUT/folder).mkdir(exist_ok=True)

for landscape, size, label in [(False,(1080,1920),'portrait'),(True,(1920,1080),'landscape')]:
    if options.landscape_only and not landscape:continue
    segments = []
    for i,(start,end,title,sub) in enumerate(chapters):
        bg = OUT/f'review/{label}-panel-{i}.png'
        panel(bg,size,title,sub,landscape)
        segment = OUT/f'review/{label}-{i}.mp4'
        if landscape:
            transform = 'scale=-2:1080:flags=neighbor'
            position = '1250:0'
        else:
            transform = 'scale=960:-2:flags=neighbor'
            position = '(W-w)/2:300'
        graph=f'[0:v]{transform}[game];[2:v][game]overlay={position}:shortest=1[v]'
        if landscape:
            x,y,w,h=[(120,520,430,340),(0,0,640,470),(0,80,640,750),(0,0,640,520),(0,0,640,600)][i]
            graph=f'[0:v]split[whole][focus];[whole]{transform}[game];[focus]crop={w}:{h}:{x}:{y},scale=1100:640:force_original_aspect_ratio=decrease:flags=neighbor[detail];[2:v][detail]overlay=(1250-w)/2:420:shortest=1[bg];[bg][game]overlay={position}:shortest=1[v]'
        run(['-ss',str(start),'-t',str(end-start),'-i',str(src),'-ss',str(start),'-t',str(end-start),'-i',str(audio),'-loop','1','-i',str(bg),
             '-filter_complex',graph,
             '-map','[v]','-map','1:a','-t',str(end-start),'-r','30','-c:v','libx264','-threads','2','-preset','fast','-crf','19','-profile:v','high','-level:v','4.0','-pix_fmt','yuv420p','-c:a','aac','-b:a','256k','-ar','48000','-ac','2',str(segment)])
        segments.append(segment)
    listing=OUT/f'review/{label}-concat.txt'
    listing.write_text(''.join("file '"+p.resolve().as_posix()+"'\n" for p in segments))
    run(['-f','concat','-safe','0','-i',str(listing),'-c','copy','-movflags','+faststart',str(OUT/f'google/gameplay-{size[0]}x{size[1]}.mp4')])

# Precisely 30 seconds: all six story beats survive the condensed cut.
ranges=[(0,8),(8,28),(28,58),(58,68),(68,90)]
durations=[5,6,8,5,6]
filters=[]
for i,((a,b),seconds) in enumerate(zip(ranges,durations)):
    ratio=seconds/(b-a)
    filters.append(f'[0:v]trim=start={a}:end={b},setpts={ratio}*(PTS-STARTPTS)[v{i}]')
    tempo=(b-a)/seconds
    speeds=[]
    while tempo>2:
        speeds.append('atempo=2');tempo/=2
    speeds.append(f'atempo={tempo}')
    filters.append(f'[1:a]atrim=start={a}:end={b},asetpts=PTS-STARTPTS,'+','.join(speeds)+f',apad,atrim=duration={seconds}[a{i}]')
filters.append(''.join(f'[v{i}][a{i}]' for i in range(5))+'concat=n=5:v=1:a=1[vcat][acat]')
filters.append('[vcat]scale=886:1920:force_original_aspect_ratio=decrease:flags=neighbor,pad=886:1920:(ow-iw)/2:(oh-ih)/2:color=0x0b1428,setsar=1[v]')
apple=OUT/'apple/app-preview-iphone-886x1920-DRAFT.mp4'
run(['-filter_complex_threads','1','-i',str(src),'-i',str(audio),'-filter_complex',';'.join(filters),'-map','[v]','-map','[acat]','-t','30','-r','30','-c:v','libx264','-threads','2','-preset','fast','-profile:v','high','-level:v','4.0','-pix_fmt','yuv420p','-b:v','10M','-maxrate','12M','-bufsize','20M','-c:a','aac','-b:a','256k','-ar','48000','-ac','2','-movflags','+faststart',str(apple)])
ipad=OUT/'apple/app-preview-ipad-1200x1600-DRAFT.mp4'
run(['-i',str(apple),'-vf','crop=886:1480:0:220,scale=-2:1600:flags=neighbor,pad=1200:1600:(ow-iw)/2:0:color=0x0b1428,setsar=1','-c:v','libx264','-threads','2','-profile:v','high','-level:v','4.0','-pix_fmt','yuv420p','-b:v','10M','-maxrate','12M','-bufsize','20M','-c:a','copy','-movflags','+faststart',str(ipad)])
records=[]
for video in [OUT/'google/gameplay-1080x1920.mp4',OUT/'google/gameplay-1920x1080.mp4',apple,ipad]:
    data=json.loads(subprocess.check_output([PROBE,'-v','error','-show_streams','-show_format','-of','json',str(video)]))
    v=next(s for s in data['streams'] if s['codec_type']=='video')
    a=next(s for s in data['streams'] if s['codec_type']=='audio')
    assert v['codec_name']=='h264' and v['pix_fmt']=='yuv420p' and v['r_frame_rate']=='30/1'
    assert a['codec_name']=='aac' and a['sample_rate']=='48000' and a['channels']==2
    assert abs(float(data['format']['duration'])-(30 if video in (apple,ipad) else 90))<.12
    run(['-i',str(video),'-f','null','-'])
    records.append(dict(file=video.relative_to(OUT).as_posix(),width=v['width'],height=v['height'],duration=data['format']['duration'],bytes=video.stat().st_size,sha256=hashlib.sha256(video.read_bytes()).hexdigest()))
    run(['-ss','3','-i',str(video),'-frames:v','1',str(OUT/f'review/{video.stem}-poster.png')])
(OUT/'manifest.json').write_text(json.dumps(dict(exports=records,source=metadata,apple_submission_ready=False,apple_reason='Windows native phone-layout editorial drafts; replace with actual iPhone and iPad footage on Mac',google_upload='One YouTube URL; choose landscape or portrait. Public/unlisted, no monetization.',external_uploads=False),indent=2))
times=[1,5,9,19,26,28.2,29.5,40.2,57.8,59,63,72,85]
sheet=Image.new('RGB',(1600,1680),'#0b1428');draw=ImageDraw.Draw(sheet)
for i,t in enumerate(times):
    shot=OUT/f'review/shot-{i:02d}.png'
    run(['-ss',str(t),'-i',str(src),'-frames:v','1',str(shot)])
    im=Image.open(shot);im.thumbnail((310,520));x=(i%5)*320;y=(i//5)*560
    sheet.paste(im,(x,y+25));draw.text((x+8,y+5),f'{t}s',fill='white')
sheet.save(OUT/'review/native-contact.png')
print('PASS exports, complete decode, formats, audio, durations')
