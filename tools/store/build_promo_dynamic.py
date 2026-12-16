"""Borderless 30-second promotional edit; native footage stays unaltered inside crops."""
from pathlib import Path
import hashlib,json,os,shutil,subprocess
from PIL import Image,ImageDraw,ImageFont,ImageOps
ROOT=Path(__file__).resolve().parents[2]
BASE=ROOT/'content/store/ko-KR/service-launch-v2/videos'
OUT=BASE/'layout-v4';OUT.mkdir(exist_ok=True)
WORK=ROOT/'output/promo-dynamic';WORK.mkdir(exist_ok=True)
FF=shutil.which('ffmpeg');PROBE=shutil.which('ffprobe')
FONT=ROOT/'content/fonts/promotion/Pretendard-Bold.otf'
VERSION=4
VIDEO_SOURCE=BASE/'sources/native-30.mp4'
AUDIO_SOURCE=BASE/'sources/promo-30-audio.flac'
HEADLINE_MODES=('battle','raid','weapon')
# Seconds refer to the validated, compressed native 30-second source.
SHOTS=[
 ('merge',0,3,'whole-right','합칠수록\n강해진다'),
 ('weapon',3,2,'weapon','전설의 무기로'),
 ('battle',5,6,'battle','쏟아지는 적을 돌파하라'),
 ('rooms',11,4,'castle-left','방 하나에서'),
 ('castle',15,4,'castle-right','거대한\n요새까지'),
 ('siege',19,3,'whole-left','진형으로\n맞서라'),
 ('cannon',22,2,'battle','포격으로 돌파하라'),
 ('boss',24,4,'raid','거대한 적에 맞서라'),
 ('end',28,2,'raid','CASTLE SURVIVOR'),
]
def run(args):
 subprocess.run([FF,'-v','error','-y','-threads','2','-filter_threads','1','-filter_complex_threads','1']+args,check=True,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS if os.name=='nt' else 0)
def plate(mode,title):
 im=Image.open(OUT/'battlefield-plate.png').convert('RGBA').resize((1920,1080),Image.Resampling.LANCZOS)
 shade=Image.new('RGBA',im.size);d=ImageDraw.Draw(shade)
 if mode in ('battle','raid','weapon'):return im
 x=55 if mode in ('whole-right','castle-right') else 1350
 # Shading belongs to the promotional art, never the native gameplay.
 for y in range(440):d.line((x-20,y,min(x+555,1920),y),fill=(3,9,25,int(150*(1-y/440))))
 im=Image.alpha_composite(im,shade);d=ImageDraw.Draw(im)
 font=ImageFont.truetype(str(FONT),88 if '\n' in title else 68)
 d.multiline_text((x,95),title,font=font,fill='#ffda69',stroke_width=5,stroke_fill='#111827',spacing=8)
 return im
def headline(title):
 im=Image.new('RGBA',(1920,1080));d=ImageDraw.Draw(im)
 for y in range(175):d.line((0,y,1920,y),fill=(4,9,21,int(215*(1-y/175))))
 f=ImageFont.truetype(str(FONT),72)
 box=d.textbbox((0,0),title,font=f,stroke_width=4);w=box[2]-box[0]
 d.text(((1920-w)//2,26),title,font=f,fill='#ffda69',stroke_width=4,stroke_fill='#111827')
 return im
def filters(mode,n):
 # Reframe by editorial cuts; do not stretch or synthesize game action.
 if mode=='whole-right':return 'scale=-2:1080:flags=neighbor','1080:0'
 if mode=='whole-left':return 'scale=-2:1080:flags=neighbor','170:0'
 if mode=='castle-left':return 'crop=640:920:0:0,scale=-2:1080:flags=neighbor','220:0'
 if mode=='castle-right':return 'crop=640:920:0:0,scale=-2:1080:flags=neighbor','1000:0'
 if mode=='weapon':return "crop=500:450:60:500,scale=1200:1080:flags=neighbor",'360:0'
 # The visible rail and actors stay together in every enlarged battle shot.
 y=170 if mode=='raid' else 105
 return f"crop=640:360:0:{y},scale=2016:1134:flags=neighbor,crop=1920:1080:x='48+24*sin(t*0.8)':y=27",'0:0'
def main():
 parts=[];samples=[]
 for i,(name,start,duration,mode,title) in enumerate(SHOTS):
  bg=WORK/f'{name}-bg.png';plate(mode,title).save(bg)
  text=WORK/f'{name}-title.png';headline(title).save(text)
  transform,pos=filters(mode,duration)
  # A very small camera drift gives the surrounding artwork depth.
  graph=f'[2:v]scale=1960:1102,crop=1920:1080:x=20+10*sin(t/2):y=11[art];[0:v]{transform}[game];[art][game]overlay={pos}:shortest=1[scene]'
  if mode in HEADLINE_MODES:graph+=';[scene][3:v]overlay=0:0:shortest=1[v]'
  else:graph+=';[scene]null[v]'
  part=WORK/f'{i:02d}-{name}.mp4'
  run(['-ss',str(start),'-t',str(duration),'-i',str(VIDEO_SOURCE),'-ss',str(start),'-t',str(duration),'-i',str(AUDIO_SOURCE),'-framerate','30','-loop','1','-i',str(bg),'-framerate','30','-loop','1','-i',str(text),'-filter_complex',graph,'-map','[v]','-map','1:a','-t',str(duration),'-r','30','-c:v','libx264','-threads','2','-preset','fast','-crf','19','-pix_fmt','yuv420p','-c:a','aac','-b:a','256k','-ar','48000','-ac','2',str(part)])
  sample=OUT/f'{i:02d}-{name}.png';run(['-ss',str(duration/2),'-i',str(part),'-frames:v','1',str(sample)])
  samples.append(sample);parts.append(part);print('Encoded '+name,flush=True)
 listing=WORK/'concat.txt';listing.write_text(''.join("file '"+p.as_posix()+"'\n" for p in parts))
 target=BASE/f'google/gameplay-1920x1080-dynamic-v{VERSION}.mp4'
 run(['-f','concat','-safe','0','-i',str(listing),'-c','copy','-movflags','+faststart',str(target)])
 run(['-i',str(target),'-f','null','-'])
 info=json.loads(subprocess.check_output([PROBE,'-v','error','-show_format','-show_streams','-of','json',str(target)]))
 video=next(s for s in info['streams'] if s['codec_type']=='video')
 assert video['width']==1920 and video['height']==1080 and int(video['nb_frames'])==900
 assert abs(float(info['format']['duration'])-30)<.1
 sheet=Image.new('RGB',(1440,810))
 for i,p in enumerate([samples[j] for j in (0,1,2,3,4,7)]):sheet.paste(Image.open(p).resize((480,270)),((i%3)*480,(i//3)*270))
 # Two rows of three; avoid an unused empty row.
 sheet.crop((0,0,1440,540)).save(OUT/'layout-samples.png')
 (OUT/'manifest.json').write_text(json.dumps(dict(version=VERSION,seconds=30,frames=900,file=target.relative_to(BASE).as_posix(),sha256=hashlib.sha256(target.read_bytes()).hexdigest(),shots=SHOTS,art='Generated promotional background; actual original native gameplay composited separately',audio='Game BGM at original tempo, SFX aligned to native actions',native_source=VIDEO_SOURCE.relative_to(BASE).as_posix(),apple_submission_ready=False),ensure_ascii=False,indent=2),encoding='utf8')
 print('PASS: 900 frames, 30 seconds, full decode, borderless variable framing',flush=True)
if __name__=='__main__':main()
