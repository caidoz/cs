"""Scene-specific quiet art, literal action captions and recaptured populated siege."""
import csv,json,shutil,wave
import numpy as np
from PIL import Image,ImageDraw
import build_promo_dynamic as edit
from remix_store_audio import decode
ROOT=edit.ROOT;BASE=edit.BASE
OUT=BASE/'layout-v5';SOURCES=BASE/'sources/v5'
SOURCES.mkdir(exist_ok=True)
CAPTURE=ROOT/'output/promo-v5-capture/sources'
PHASES=[(0,8,5),(8,28,6),(28,58,8),(58,68,5),(68,90,6)]
def prepare():
 if (SOURCES/'native-30.mp4').exists() or not (CAPTURE/'native-phone.mp4').exists():
  for name in ('native-30.mp4','siege-native-10.mp4','promo-30-audio.flac','native-phone-actions.log'):
   assert (SOURCES/name).exists(), 'Missing native source: '+name
  return # Committed compact inputs make the edit portable to Mac.
 trace=(CAPTURE/'native-phone-actions.log').read_text()
 assert 'PASS promotional siege populated native formation after entry' in trace
 assert 'PASS VIDEO_ACTION practice siege attack' in trace and 'FAIL' not in trace
 siege=SOURCES/'siege-native-10.mp4'
 edit.run(['-ss','58','-t','10','-i',str(CAPTURE/'native-phone.mp4'),'-an','-c:v','libx264','-threads','2','-preset','fast','-crf','16','-pix_fmt','yuv420p',str(siege)])
 target=SOURCES/'native-30.mp4'
 graph='[0:v]trim=0:19,setpts=PTS-STARTPTS[a];[1:v]setpts=.5*(PTS-STARTPTS),fps=30,trim=duration=5[b];[0:v]trim=24:30,setpts=PTS-STARTPTS[c];[a][b][c]concat=n=3:v=1:a=0[v]'
 edit.run(['-i',str(BASE/'sources/native-30.mp4'),'-i',str(siege),'-filter_complex',graph,'-map','[v]','-an','-r','30','-t','30','-c:v','libx264','-threads','2','-preset','fast','-crf','16','-pix_fmt','yuv420p',str(target)])
 shutil.copy2(CAPTURE/'audio-phone.tsv',SOURCES/'audio-phone.tsv')
 shutil.copy2(CAPTURE/'native-phone-actions.log',SOURCES/'native-phone-actions.log')
 mix=np.zeros((30*48000,2),np.float32)
 music=[(0,11,'res/bgm-battle-rails-of-courage.ogg'),(11,19,'res/lobby-base-morning-patrol.ogg'),(19,24,'res/bgm-siege-iron-standard.ogg'),(24,30,'res/bgm-raid-heart-of-the-abyss.ogg')]
 for i,(a,b,path) in enumerate(music):
  start=round(max(0,a-(.75 if i else 0))*48000);end=round(b*48000);clip=decode(path)
  bed=np.tile(clip,(int(np.ceil((end-start)/len(clip))),1))[:end-start].copy()*.22
  if i:bed[:36000]*=np.linspace(0,1,36000)[:,None]
  bed[-36000:]*=np.linspace(1,0,36000)[:,None];mix[start:end]+=bed
 for e in csv.DictReader((SOURCES/'audio-phone.tsv').open(),delimiter='\t'):
  if e['path'] in [m[2] for m in music]:continue
  t=int(e['frame'])/30;elapsed=0
  for a,b,d in PHASES:
   if a<=t<b:
    at=round((elapsed+(t-a)*d/(b-a))*48000);clip=decode(e['path']);n=min(len(clip),len(mix)-at)
    if n>0:mix[at:at+n]+=clip[:n]*float(e['gain'])*.8
    break
   elapsed+=d
 mix*=min(1,.9/max(.0001,float(np.max(np.abs(mix)))));mix[-12000:]*=np.linspace(1,0,12000)[:,None]
 wav=edit.WORK/'audio-v5.wav'
 with wave.open(str(wav),'wb') as f:
  f.setnchannels(2);f.setsampwidth(2);f.setframerate(48000);f.writeframes((np.clip(mix,-1,1)*32767).astype('<i2').tobytes())
 edit.run(['-i',str(wav),'-c:a','flac',str(SOURCES/'promo-30-audio.flac')])

original_filters=edit.filters
def filters(mode,n):
 if mode=='siege':return 'crop=640:480:0:0,scale=1440:1080:flags=neighbor','240:0'
 return original_filters(mode,n)
def plate(mode,title):
 kind='growth' if mode.startswith('castle') else 'siege' if mode in ('siege','whole-left') else 'merge'
 im=Image.open(OUT/f'{kind}-plate.png').convert('RGBA').resize((1920,1080),Image.Resampling.LANCZOS)
 if mode in ('battle','raid','weapon','siege'):return im
 # Quiet background remains intact; copy occupies the open sky opposite gameplay.
 x=535 if mode in ('whole-right','castle-right') else 970
 d=ImageDraw.Draw(im);f=edit.ImageFont.truetype(str(edit.FONT),76)
 d.multiline_text((x,92),title,font=f,fill='#ffda69',stroke_width=5,stroke_fill='#10192c',spacing=10)
 return im
def main():
 edit.VERSION=5;edit.OUT=OUT;edit.WORK=ROOT/'output/promo-v5-edit';edit.WORK.mkdir(exist_ok=True)
 edit.HEADLINE_MODES=('battle','raid','weapon','siege')
 prepare()
 edit.VIDEO_SOURCE=SOURCES/'native-30.mp4';edit.AUDIO_SOURCE=SOURCES/'promo-30-audio.flac'
 edit.SHOTS=[
  ('merge',0,3,'whole-right','합쳐서\n강해져라'),
  ('weapon',3,2,'weapon','더 강한 무기로'),
  ('battle',5,6,'battle','강해진 전력으로 전진하라'),
  ('rooms',11,4,'castle-left','방을 짓고'),
  ('castle',15,4,'castle-right','성을\n키워라'),
  ('siege',19,2,'whole-left','동료들과\n함께'),
  ('army',21,3,'siege','성이 맞붙는 공성전'),
  ('boss',24,4,'raid','거대한 적에 맞서라'),
  ('end',28,2,'raid','CASTLE SURVIVOR'),
 ]
 edit.plate=plate;edit.filters=filters;edit.main()
 # A review sheet with siege included, not only normal battle and the boss.
 sheet=Image.new('RGB',(1440,810))
 for i,(name,*_) in enumerate(edit.SHOTS):
  im=Image.open(OUT/f'{i:02d}-{name}.png').resize((480,270));sheet.paste(im,((i%3)*480,(i//3)*270))
 sheet.save(OUT/'layout-samples.png')
if __name__=='__main__':main()
