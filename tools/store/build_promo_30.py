"""Thirty-second ads: centre gameplay, situational native art, editorial copy."""
from pathlib import Path
import csv,hashlib,json,os,shutil,subprocess,sys,wave
import numpy as np
from PIL import Image,ImageDraw,ImageFont
import sample_promo_layout as layout
from remix_store_audio import decode
ROOT=layout.ROOT;BASE=layout.BASE;OUT=BASE/'videos';FF=shutil.which('ffmpeg');PROBE=shutil.which('ffprobe')
src=OUT/'sources/native-phone.mp4';meta=json.loads((OUT/'sources/native-phone.json').read_text())
assert meta['duration_seconds']==90
trace=(OUT/'sources/native-phone-actions.log').read_text()
assert 'PASS promotional dragon uses original base NPC and CMF palette' in trace
subprocess.run([sys.executable,str(ROOT/'tools/store/export_promo_dragon.py')],check=True)
def run(args):
    subprocess.run([FF,'-v','error','-y','-threads','2','-filter_threads','1','-filter_complex_threads','1']+args,check=True,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS if os.name=='nt' else 0)
phases=[('merge',0,8,5,'합쳐라.','한계를\n넘어.','작은 검 하나가, 전설의 무기가 된다.'),('battle',8,28,6,'더 강하게,','더 거대한\n전장으로.','합성과 동료로, 전력을 키워라.'),('growth',28,58,8,'방 하나부터,','거대한\n요새까지.','짓고, 키우고, 끝까지 살아남아라.'),('siege',58,68,5,'성을 움직여,','전장을\n뒤집어라.','진형과 포격으로, 상대 요새를 돌파하라.'),('raid',68,90,6,'끝까지 가라.','거대한 적에\n맞서라.','영웅을 모아, 거대한 적에 맞서라.')]
# Retain the original render's progression order, dropping output frames only.
graph=[]
for i,(_,a,b,d,*_) in enumerate(phases):graph.append(f'[0:v]trim=start={a}:end={b},setpts={(d/(b-a))}*(PTS-STARTPTS),fps=30,trim=duration={d},setpts=PTS-STARTPTS[v{i}]')
graph.append(''.join(f'[v{i}]' for i in range(5))+'concat=n=5:v=1:a=0[v]')
compact=OUT/'sources/native-30.mp4'
run(['-i',str(src),'-filter_complex',';'.join(graph),'-map','[v]','-an','-t','30','-r','30','-c:v','libx264','-threads','2','-preset','fast','-crf','16','-pix_fmt','yuv420p',str(compact)])
# Keep music at its original musical tempo; retime individual SFX cue starts.
audio=np.zeros((30*48000,2),np.float32)
music=[(0,11,'res/bgm-battle-rails-of-courage.ogg'),(11,19,'res/lobby-base-morning-patrol.ogg'),(19,24,'res/bgm-siege-iron-standard.ogg'),(24,30,'res/bgm-raid-heart-of-the-abyss.ogg')]
for index,(a,b,path) in enumerate(music):
    start=round(max(0,a-(.75 if index else 0))*48000);end=round(b*48000);clip=decode(path)
    bed=np.tile(clip,(int(np.ceil((end-start)/len(clip))),1))[:end-start].copy()*.22
    fade=36000
    if index:bed[:fade]*=np.linspace(0,1,fade)[:,None]
    bed[-fade:]*=np.linspace(1,0,fade)[:,None];audio[start:end]+=bed
events=list(csv.DictReader((OUT/'sources/audio-phone.tsv').open(),delimiter='\t'))
for event in events:
    if event['path'] in [m[2] for m in music]:continue
    t=int(event['frame'])/30;elapsed=0
    for _,a,b,d,*_ in phases:
        if a<=t<b:
            at=round((elapsed+(t-a)*d/(b-a))*48000);clip=decode(event['path']);n=min(len(clip),len(audio)-at)
            if n>0:audio[at:at+n]+=clip[:n]*float(event['gain'])*.8
            break
        elapsed+=d
peak=float(np.max(np.abs(audio)));audio*=min(1,.90/max(.0001,peak));audio[-12000:]*=np.linspace(1,0,12000)[:,None]
temp=ROOT/'output/promo-30-audio.wav'
with wave.open(str(temp),'wb') as f:
    f.setnchannels(2);f.setsampwidth(2);f.setframerate(48000);f.writeframes((np.clip(audio,-1,1)*32767).astype('<i2').tobytes())
audio_path=OUT/'sources/promo-30-audio.flac';run(['-i',str(temp),'-c:a','flac',str(audio_path)])
segments={False:[],True:[]};elapsed=0
for i,(kind,_,_,d,top,title,sub) in enumerate(phases):
    for landscape in (False,True):
        label='wide' if landscape else 'tall';bg=OUT/f'layout-v3/{kind}-{label}.png'
        if landscape:
            im=layout.panel(kind,top,title,sub);im.save(bg);transform='scale=580:-2:flags=neighbor';position='(W-w)/2:57+(970-h)/2'
        else:
            im=Image.new('RGBA',(1080,1920),'#090f21');draw=ImageDraw.Draw(im)
            draw.text((60,28),'CASTLE SURVIVOR',font=ImageFont.truetype(str(layout.NEO),25),fill='#f9cb6b')
            words=(top+' '+title.replace('\n',' ')).split();lines=[''];font=layout.font(63)
            for word in words:
                trial=(lines[-1]+' '+word).strip()
                if draw.textlength(trial,font=font)>960:lines.append(word)
                else:lines[-1]=trial
            draw.multiline_text((60,85),'\n'.join(lines),font=font,fill='#fff2d3',spacing=7)
            draw.text((60,257),'굴리고, 합치고, 살아남아라.',font=layout.font(28),fill='#b8c9de');im.save(bg)
            transform='scale=960:-2:flags=neighbor';position='(W-w)/2:304'
        part=OUT/f'review/v3-{label}-{i}.mp4'
        run(['-ss',str(elapsed),'-t',str(d),'-i',str(compact),'-ss',str(elapsed),'-t',str(d),'-i',str(audio_path),'-framerate','30','-loop','1','-i',str(bg),'-filter_complex',f'[0:v]{transform}[game];[2:v][game]overlay={position}:shortest=1[v]','-map','[v]','-map','1:a','-t',str(d),'-r','30','-c:v','libx264','-threads','2','-preset','fast','-crf','19','-profile:v','high','-level:v','4.0','-pix_fmt','yuv420p','-c:a','aac','-b:a','256k','-ar','48000','-ac','2',str(part)])
        segments[landscape].append(part)
    elapsed+=d;print('Encoded 30-second chapter '+kind,flush=True)
exports=[]
for landscape,parts in segments.items():
    size='1920x1080' if landscape else '1080x1920';listing=OUT/f'review/v3-{size}-concat.txt'
    listing.write_text(''.join("file '"+p.resolve().as_posix()+"'\n" for p in parts));target=OUT/f'google/gameplay-{size}.mp4'
    run(['-f','concat','-safe','0','-i',str(listing),'-c','copy','-movflags','+faststart',str(target)]);exports.append(target)
for kind,w,h in [('iphone',886,1920),('ipad',1200,1600)]:
    target=OUT/f'apple/app-preview-{kind}-{w}x{h}-DRAFT.mp4'
    run(['-i',str(compact),'-i',str(audio_path),'-vf',f'scale={w}:{h}:force_original_aspect_ratio=decrease:flags=neighbor,pad={w}:{h}:(ow-iw)/2:(oh-ih)/2:color=0x0b1428,setsar=1','-map','0:v','-map','1:a','-t','30','-r','30','-c:v','libx264','-threads','2','-preset','fast','-profile:v','high','-level:v','4.0','-pix_fmt','yuv420p','-b:v','10M','-maxrate','12M','-bufsize','20M','-c:a','aac','-b:a','256k','-ar','48000','-ac','2','-movflags','+faststart',str(target)]);exports.append(target)
records=[]
for video in exports:
    info=json.loads(subprocess.check_output([PROBE,'-v','error','-show_format','-show_streams','-of','json',str(video)]));v=next(s for s in info['streams'] if s['codec_type']=='video');a=next(s for s in info['streams'] if s['codec_type']=='audio')
    assert abs(float(info['format']['duration'])-30)<.1 and v['r_frame_rate']=='30/1' and v['pix_fmt']=='yuv420p' and a['sample_rate']=='48000' and a['channels']==2
    run(['-i',str(video),'-f','null','-']);run(['-ss','4','-i',str(video),'-frames:v','1',str(OUT/f'review/{video.stem}-poster.png')])
    records.append(dict(file=video.relative_to(OUT).as_posix(),width=v['width'],height=v['height'],duration=info['format']['duration'],bytes=video.stat().st_size,sha256=hashlib.sha256(video.read_bytes()).hexdigest()))
(OUT/'manifest.json').write_text(json.dumps(dict(version=3,duration_seconds=30,layout='Central intact gameplay with staged native-art side illustrations and promotional Pretendard copy',exports=records,source=meta,edit=[dict(source=[a,b],output_seconds=d) for _,a,b,d,*_ in phases],audio='Original-tempo game BGM with retimed native SFX starts, no desktop audio',dragon='Original base NPC/CMF, exactly three neck joints plus head',apple_submission_ready=False,external_uploads=False),indent=2))
layout.main()
sheet=Image.new('RGB',(960,1120),'#090f21');draw=ImageDraw.Draw(sheet)
for i,t in enumerate([2,7,13,18.5,21,27]):
    shot=OUT/f'review/v3-native-{i}.png';run(['-ss',str(t),'-i',str(compact),'-frames:v','1',str(shot)])
    im=Image.open(shot);im.thumbnail((310,520));x=(i%3)*320;y=(i//3)*560
    sheet.paste(im,(x,y+25));draw.text((x+8,y+5),f'{t}s',fill='white')
sheet.save(OUT/'review/native-contact.png')
print('PASS four 30-second exports, native palette gate, full decode and audio/video format checks')
