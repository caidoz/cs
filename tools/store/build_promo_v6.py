"""Full inhabited raid at exactly 2x, followed by a complete native shell impact."""
import csv,hashlib,json,re,shutil,subprocess,sys,wave
import numpy as np
from PIL import Image,ImageDraw,ImageFont
import build_promo_dynamic as edit
import build_promo_v5 as previous
from remix_store_audio import decode
ROOT=edit.ROOT;BASE=edit.BASE;OUT=BASE/'layout-v6';SOURCES=BASE/'sources/v6'
CAPTURE=ROOT/'output/promo-v6-capture/sources'
OUT.mkdir(exist_ok=True);SOURCES.mkdir(exist_ok=True)
def prepare():
 if (SOURCES/'native-30.mp4').exists() and '--refresh' not in sys.argv:return
 trace=(CAPTURE/'native-phone-actions.log').read_text()
 assert 'FAIL' not in trace and trace.count('PASS promotional raid filled actual castle seats')>=2
 overviews=re.findall(r'STORE_RAID_OVERVIEW members=(\d+) seats=(\d+) castle=(\d+)',trace)
 assert [tuple(map(int,row)) for row in overviews[-2:]]==[(24,24,18),(24,24,17)]
 events=[]
 for line in trace.splitlines():
  if line.startswith('STORE_RAID_EVENT '):events.append({k:float(v) if '.' in v else int(v) for k,v in re.findall(r'(\w+)=(-?[\d.]+)',line)})
 fires=[e for e in events if e['frame']>=2460 and e['type']==11 and e['source']==-3]
 assert fires,'No actual shell launch'
 fire=fires[0]
 impacts=[e for e in events if e['frame']>=fire['frame'] and e['type']==1 and e['source']==-3 and e['target']==fire['target'] and e['damage']>0]
 assert impacts,'No actual shell impact'
 hit=impacts[0]
 assert hit['bossHp']<fire['bossHp'],'Shell must actually reduce boss HP'
 assert fire['bossHp']-hit['bossHp']==hit['damage'],'The visible HP loss must belong to this impact'
 assert hit['damage']>=50000,'Use the actual upgraded weapon quote for the artillery highlight'
 shooters={e['source'] for e in events if 2040<=e['frame']<2400 and e['type']==0 and e['source']>=0}
 assert len(shooters)>=20,'Missing populated-castle barrage'
 start=max(82,fire['frame']/30-.25)
 assert hit['frame']/30<start+2 and start+3<=90
 overview=SOURCES/'raid-overview-native-12.mp4';shell=SOURCES/'shell-impact-native-3.mp4'
 for target,a,d in [(overview,68,12),(shell,start,3)]:
  edit.run(['-ss',str(a),'-t',str(d),'-i',str(CAPTURE/'native-phone.mp4'),'-an','-c:v','libx264','-threads','2','-preset','fast','-crf','16','-pix_fmt','yuv420p',str(target)])
 images=[];red=[]
 for name,frame in [('before',fire['frame']-3),('after',hit['frame']+28)]:
  path=OUT/f'shell-hp-{name}.png'
  edit.run(['-ss',str(frame/30),'-i',str(CAPTURE/'native-phone.mp4'),'-frames:v','1',str(path)])
  im=Image.open(path).convert('RGB');images.append(im)
  pixels=np.array(im)[94:108,30:616]
  red.append(int(((pixels[:,:,0]>170)&(pixels[:,:,1]>60)&(pixels[:,:,1]<160)&(pixels[:,:,2]>90)&(pixels[:,:,2]<180)).sum()))
 assert red[1]<red[0],'The rendered HP bar must visibly deplete, not only the model HP'
 comparison=Image.new('RGB',(1280,1068));comparison.paste(images[0],(0,0));comparison.paste(images[1],(640,0));comparison.save(OUT/'shell-hp-comparison.png')
 graph='[0:v]trim=0:9,setpts=PTS-STARTPTS[a];[0:v]trim=11:23,setpts=PTS-STARTPTS[b];[1:v]setpts=.5*(PTS-STARTPTS),fps=30,trim=duration=6[c];[2:v]setpts=PTS-STARTPTS[d];[a][b][c][d]concat=n=4:v=1:a=0[v]'
 edit.run(['-i',str(BASE/'sources/v5/native-30.mp4'),'-i',str(overview),'-i',str(shell),'-filter_complex',graph,'-map','[v]','-an','-t','30','-r','30','-c:v','libx264','-threads','2','-preset','fast','-crf','16','-pix_fmt','yuv420p',str(SOURCES/'native-30.mp4')])
 raw=subprocess.check_output([edit.FF,'-v','error','-i',str(BASE/'sources/v5/promo-30-audio.flac'),'-f','f32le','-ar','48000','-ac','2','-'])
 old=np.frombuffer(raw,dtype='<f4').reshape(-1,2)
 mix=np.zeros((30*48000,2),np.float32)
 mix[:9*48000]=old[:9*48000];mix[9*48000:21*48000]=old[11*48000:23*48000]
 mix[int(20.25*48000):21*48000]*=np.linspace(1,0,36000)[:,None]
 music=decode('res/bgm-raid-heart-of-the-abyss.ogg');bed=np.tile(music,(int(np.ceil(9.75*48000/len(music))),1))[:int(9.75*48000)].copy()*.22
 bed[:36000]*=np.linspace(0,1,36000)[:,None];mix[int(20.25*48000):]+=bed
 cues=[]
 for e in csv.DictReader((CAPTURE/'audio-phone.tsv').open(),delimiter='\t'):
  if 'bgm-' in e['path'] or 'lobby-base-' in e['path']:continue
  t=int(e['frame'])/30
  for a,b,out,rate in [(68,80,21,2),(start,start+3,27,1)]:
   if a<=t<b:
    at=round((out+(t-a)/rate)*48000);clip=decode(e['path']);n=min(len(clip),len(mix)-at)
    if n>0:mix[at:at+n]+=clip[:n]*float(e['gain'])*.8;cues.append(dict(e,output_seconds=out+(t-a)/rate))
 mix*=min(1,.9/max(.0001,float(np.max(np.abs(mix)))));mix[-12000:]*=np.linspace(1,0,12000)[:,None]
 wav=edit.WORK/'audio-v6.wav'
 with wave.open(str(wav),'wb') as f:
  f.setnchannels(2);f.setsampwidth(2);f.setframerate(48000);f.writeframes((np.clip(mix,-1,1)*32767).astype('<i2').tobytes())
 edit.run(['-i',str(wav),'-c:a','flac',str(SOURCES/'promo-30-audio.flac')])
 (SOURCES/'native-events.log').write_text('\n'.join(line for line in trace.splitlines() if line.startswith(('STORE_RAID_','FIXTURE','PASS promotional raid','PASS promotional dragon')))+'\n')
 (SOURCES/'proof.json').write_text(json.dumps(dict(raid_source_seconds=12,raid_output_seconds=6,raid_speed=2,distinct_native_crew_firing=len(shooters),shell_source_start=start,shell_source_seconds=3,shell_speed=1,launch=fire,impact=hit,actual_boss_hp_lost=fire['bossHp']-hit['bossHp'],rendered_hp_red_pixels_before_after=red,full_sequence=True,fixture='Isolated funded raid purchases, overview camera, pre-positioned boss-only encounter; shell scene uses an actual maximum six-star sword and maximum native hammer enhancement quote. Cooldown has two seconds remaining; other attackers held for HP attribution. Not normal acquisition or balance evidence.',cues=cues),ensure_ascii=False,indent=2),encoding='utf8')

def filters(mode,n):
 if mode=='raid-overview':return 'crop=640:550:0:0,scale=1256:1080:flags=neighbor','332:0'
 if mode=='shell-impact':return 'crop=640:540:0:0,scale=1280:1080:flags=neighbor','320:0'
 return previous.filters(mode,n)
def plate(mode,title):
 if mode not in ('raid-overview','shell-impact'):return previous.plate(mode,title)
 im=Image.new('RGBA',(1920,1080),'#091126');d=ImageDraw.Draw(im)
 # Native gameplay fills the main view. Quiet typography sits outside its HP bar.
 d.multiline_text((34,135),title,font=ImageFont.truetype(str(edit.FONT),54),fill='#ffda69',spacing=12)
 if mode=='raid-overview':d.text((1625,90),'2배속',font=ImageFont.truetype(str(edit.FONT),48),fill='#fff2d3')
 else:d.multiline_text((1620,90),'CASTLE\nSURVIVOR',font=ImageFont.truetype(str(edit.FONT),42),fill='#fff2d3',spacing=8)
 return im
def main():
 edit.VERSION=6;edit.OUT=OUT;edit.WORK=ROOT/'output/promo-v6-edit';edit.WORK.mkdir(exist_ok=True)
 prepare();edit.VIDEO_SOURCE=SOURCES/'native-30.mp4';edit.AUDIO_SOURCE=SOURCES/'promo-30-audio.flac'
 edit.HEADLINE_MODES=('battle','weapon','siege')
 edit.SHOTS=[('merge',0,3,'whole-right','합쳐서\n강해져라'),('weapon',3,2,'weapon','더 강한 무기로'),('battle',5,4,'battle','강해진 전력으로 전진하라'),('rooms',9,4,'castle-left','방을 짓고'),('castle',13,4,'castle-right','성을\n키워라'),('siege',17,2,'whole-left','동료들과\n함께'),('army',19,2,'siege','성이 맞붙는 공성전'),('boss',21,6,'raid-overview','성 전체가\n쏟아내는\n총공격'),('cannon',27,3,'shell-impact','포탄이\n꽂히는\n순간')]
 edit.plate=plate;edit.filters=filters;edit.main()
 sheet=Image.new('RGB',(1440,810))
 for i,(name,*_) in enumerate(edit.SHOTS):sheet.paste(Image.open(OUT/f'{i:02d}-{name}.png').resize((480,270)),((i%3)*480,(i//3)*270))
 sheet.save(OUT/'layout-samples.png')
 print((SOURCES/'proof.json').read_text(encoding='utf8')[:950])
if __name__=='__main__':main()
