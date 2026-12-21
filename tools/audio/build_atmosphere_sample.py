"""Original JRPG-inspired sample score/SFX and unchanged full-resolution swamp layers."""
from pathlib import Path
import importlib.util
import json
import shutil
import subprocess
import wave
import numpy as np

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'asset_library/work/swamp-atmosphere-20261221'
PROD=ROOT/'asset_library/production/swamp-atmosphere-20261221'
RATE=32000


def wav(path, data):
    data=np.asarray(data)
    if data.ndim==1:data=data[:,None]
    with wave.open(str(path),'wb') as f:
        f.setnchannels(data.shape[1]);f.setsampwidth(2);f.setframerate(RATE)
        f.writeframes(np.round(np.clip(data,-.95,.95)*32767).astype('<i2').tobytes())


def effect(kind):
    rng=np.random.default_rng(1221)
    seconds={'birds':8,'snore':.8,'flutter':.6,'creak':1.2,'stomp':.9,'squeak':.35,'relief':.6}[kind]
    t=np.arange(round(seconds*RATE))/RATE
    if kind=='birds':
        # Retained sample filename, revised after the night-world review:
        # sparse, quiet crickets rather than a bright daytime bird chorus.
        out=np.zeros_like(t)
        for start,freq in [(0.6,2100),(1,2100),(3.4,1850),(5.8,2200),(6.2,2200)]:
            local=t-start;env=np.where((local>=0)&(local<.24),np.sin(np.pi*np.clip(local/.24,0,1))**2,0)
            out+=.018*np.sin(2*np.pi*freq*local)*env*(.5+.5*np.sin(2*np.pi*32*local))**2
        return out
    if kind=='snore':out=.13*np.sin(2*np.pi*(92*t+6*t*t))*(.7+.3*np.sin(2*np.pi*18*t))
    elif kind=='flutter':out=.055*rng.normal(size=len(t))*(.5+.5*np.sin(2*np.pi*16*t))**4
    elif kind=='creak':out=.10*np.sin(2*np.pi*(65*t+14*np.sin(t*3)))*(1+.2*rng.normal(size=len(t)))
    elif kind=='stomp':out=.24*np.sin(2*np.pi*(43*t+5*(1-np.exp(-t*20))))*np.exp(-t*5)+.025*rng.normal(size=len(t))*np.exp(-t*10)
    elif kind=='squeak':out=.10*np.sin(2*np.pi*(700*t-750*t*t))*np.exp(-t*7)
    else:out=.10*(np.sin(2*np.pi*660*t)+.5*np.sin(2*np.pi*880*t))*np.exp(-t*7)
    return out*np.minimum(t/.012,1)*np.minimum((seconds-t)/.06,1)


def main():
    WORK.mkdir(parents=True,exist_ok=True);PROD.mkdir(parents=True,exist_ok=True)
    spec=importlib.util.spec_from_file_location('score',ROOT/'tools/audio/compose_retro_bgm.py')
    score=importlib.util.module_from_spec(spec);spec.loader.exec_module(score);score.WORK=WORK
    chords=[[48,55,60,64],[45,52,57,60],[41,48,53,57],[43,50,55,59]]
    melody=[72,76,79,76,74,72,69,67,69,72,76,74,72,71,67,69,
            72,76,81,79,76,74,72,69,71,74,79,77,76,74,71,72]
    masters=[]
    for fast in (False,True):
        name='sample-swamp-rush' if fast else 'sample-swamp-peace'
        song=score.Song(name,144 if fast else 84,64,1221)
        for bar in range(16):
            chord=chords[(bar//2)%4]
            for j in range(8):
                song.note(chord[1+j%3]+(12 if fast else 0),bar*4+j*.5,.42,.045 if fast else .025,'arp',(-.35,.35)[j%2])
            for m in chord[1:]:song.note(m,bar*4,3.7,.021 if fast else .025,'pulse',-.20)
            for j in range(4 if fast else 2):song.note(chord[0]-12,bar*4+j*(1 if fast else 2),.72 if fast else 1.5,.095 if fast else .05,'bass',0)
            song.note(melody[bar*2],bar*4,1.35,.13 if fast else .085,'lead',.08)
            song.note(melody[bar*2+1],bar*4+1.5,2.15,.12 if fast else .075,'lead',.08)
            if fast:
                for j in (0,2):song.drum(bar*4+j,'kick',.14)
                for j in (1,3):song.drum(bar*4+j,'snare',.065)
                for j in range(8):song.drum(bar*4+j*.5,'hat',.018)
        masters.append(song.finish())
    # A low, sparse suspense bed; silence in the melody carries the omen.
    t=np.arange(16*RATE)/RATE
    low=.035*np.sin(2*np.pi*55*t)+.018*np.sin(2*np.pi*58.27*t)+.012*np.sin(2*np.pi*110*t)
    low*=.65+.35*np.sin(np.pi*t/16)**2
    wav(WORK/'sample-swamp-tension.wav',np.stack([low,np.roll(low,101)],axis=1))
    subprocess.run(['ffmpeg','-v','error','-y','-i',str(WORK/'sample-swamp-tension.wav'),'-c:a','libvorbis','-q:a','5',str(WORK/'sample-swamp-tension.ogg')],check=True)
    entries=[]
    for name in ('sample-swamp-peace','sample-swamp-rush','sample-swamp-tension'):
        shutil.copy2(WORK/(name+'.ogg'),PROD/(name+'.ogg'))
        subprocess.run(['ffmpeg','-v','error','-y','-i',str(PROD/(name+'.ogg')),'-c:a','aac','-b:a','128k',str(PROD/('ios-'+name+'.m4a'))],check=True)
        for file in (name+'.ogg','ios-'+name+'.m4a'):entries.append((PROD/file,file))
    for kind in ('birds','snore','flutter','creak','stomp','squeak','relief'):
        name='sample-swamp-'+kind+'.wav';wav(PROD/name,effect(kind));entries.append((PROD/name,name))
    source=Path('C:/Users/polyp/Desktop/layer')/'\ub2aa\uc9c0\ub300'/'assets'
    for src,name in [('02_frog_open.png','frog'),('03_frog_blink.png','frog-blink')]:
        target='sample-swamp-'+name+'.png';shutil.copy2(source/src,PROD/target);entries.append((PROD/target,target))
    catalogPath=ROOT/'content/runtime-assets.json';catalog=json.loads(catalogPath.read_text(encoding='utf-8'))
    targets={a['target'] for a in catalog['assets']}
    for source,name in entries:
        if 'res/'+name not in targets:catalog['assets'].append(dict(source=source.relative_to(ROOT).as_posix(),target='res/'+name))
        shutil.copy2(source,ROOT/'Resources/res'/name)
    catalogPath.write_text(json.dumps(catalog,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    (PROD/'score.json').write_text(json.dumps(masters,indent=2),encoding='utf-8')
    print('PASS original peaceful/rush shared motif, suspense bed, seven SFX and two distant creature poses')


if __name__=='__main__':main()
