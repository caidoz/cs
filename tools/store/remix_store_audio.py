"""Scene-matched game music and logged native SFX; no desktop audio capture."""
from pathlib import Path
import csv,json,shutil,subprocess,wave
import numpy as np
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/store/ko-KR/service-launch-v2/videos'
ff=shutil.which('ffmpeg')
cache={}
def decode(relative):
    if relative not in cache:
        data=subprocess.check_output([ff,'-v','error','-threads','2','-i',str(ROOT/'Resources'/relative),'-f','f32le','-ac','2','-ar','48000','-'])
        cache[relative]=np.frombuffer(data,dtype='<f4').reshape(-1,2)
    return cache[relative]

def remix(profile='phone'):
    meta_path=OUT/f'sources/native-{profile}.json'
    meta=json.loads(meta_path.read_text())
    duration=meta['duration_seconds']
    assert duration==90
    mix=np.zeros((duration*48000,2),dtype=np.float32)
    music=[(0,28,'res/bgm-battle-rails-of-courage.ogg'),(28,58,'res/lobby-base-morning-patrol.ogg'),(58,68,'res/bgm-siege-iron-standard.ogg'),(68,90,'res/bgm-raid-heart-of-the-abyss.ogg')]
    for index,(start,end,path) in enumerate(music):
        first=round(max(0,start-(.75 if index else 0))*48000)
        last=round(end*48000)
        src=decode(path)
        bed=np.tile(src,(int(np.ceil((last-first)/len(src))),1))[:last-first].copy()*.20
        fade=36000
        if index:bed[:fade]*=np.linspace(0,1,fade,dtype=np.float32)[:,None]
        bed[-fade:]*=np.linspace(1,0,fade,dtype=np.float32)[:,None]
        mix[first:last]+=bed
    events=list(csv.DictReader((OUT/f'sources/audio-{profile}.tsv').open(encoding='utf-8'),delimiter='\t'))
    for e in events:
        if e['path'] in [m[2] for m in music]:continue
        clip=decode(e['path']);start=round(int(e['frame'])/30*48000)
        count=min(len(clip),len(mix)-start)
        if count>0:mix[start:start+count]+=clip[:count]*float(e['gain'])
    peak=float(np.max(np.abs(mix)));gain=min(1,.94/max(.0001,peak));mix*=gain
    work=ROOT/meta['work'];wav=work/'scene-audio.wav'
    with wave.open(str(wav),'wb') as f:
        f.setnchannels(2);f.setsampwidth(2);f.setframerate(48000)
        f.writeframes((np.clip(mix,-1,1)*32767).astype('<i2').tobytes())
    subprocess.run([ff,'-v','error','-y','-threads','2','-i',str(wav),'-c:a','flac',str(OUT/f'sources/audio-{profile}.flac')],check=True)
    meta.update(audio='Edited scene-matched existing game BGM, 0.75-second crossfades, plus native requested SFX at logged frames; not device PCM',audio_music=music,peak_normalization=gain,audio_nonzero_seconds=int(np.count_nonzero(np.max(np.abs(mix),axis=1)>.0001)/48000))
    meta_path.write_text(json.dumps(meta,indent=2))
    print('PASS scene music and native SFX mix, peak',peak*gain)
if __name__=='__main__':remix()
