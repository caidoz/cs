"""Original PC-8801-inspired FM/SSG score, with a gentle modern chip lobby."""
from pathlib import Path
import argparse
import hashlib
import json
import subprocess
import wave
import numpy as np

ROOT = Path(__file__).resolve().parents[2]
SR = 32000
WORK = ROOT / 'asset_library/work/fm-score-20261208'

class Song:
    def __init__(self, name, bpm, beats, seed):
        self.name, self.bpm, self.beat = name, bpm, 60 / bpm
        self.data = np.zeros((round(beats * self.beat * SR), 2), np.float64)
        self.rng = np.random.default_rng(seed)
        self.events = []

    def note(self, midi, beat, duration, gain, voice='lead', pan=0):
        if midi is None:
            return
        length = max(.035, duration * self.beat)
        t = np.arange(round(length * SR)) / SR
        f = 440 * 2 ** ((midi - 69) / 12)
        # FM/SSG-inspired timbres, not a hardware emulator or a borrowed game score.
        phase = f * t + (.0025 * np.sin(2*np.pi*5*t) if voice == 'lead' else 0)
        table_t = np.arange(32) / 32
        if voice == 'bass':
            table = 1 - 4 * np.abs(table_t - .5)
        elif voice == 'lead':
            table = np.sin(2*np.pi*table_t) + .28*np.sin(6*np.pi*table_t) + .10*np.sin(10*np.pi*table_t)
        elif voice == 'pulse':
            # Band-limited 25% duty pulse: recognisable chip tone without piercing upper partials.
            table = sum(np.sin(2*np.pi*k*(table_t-.125))*np.sin(np.pi*k*.25)/k for k in range(1, 7))
        else:
            table = np.sin(2*np.pi*table_t) + .38*np.sin(4*np.pi*table_t) + .12*np.sin(8*np.pi*table_t)
        table = np.round(table / max(abs(table)) * 15) / 15
        if self.name == 'lobby-base-morning-patrol':
            # Rounded chip keys, no abrasive pulse lead or clocked snare in camp.
            v = table[(np.floor(phase*32).astype(np.int64) % 32)]
            if voice == 'lead':
                v = np.sin(2*np.pi*phase) + .12*np.sin(4*np.pi*phase)*np.exp(-t*8)
        else:
            index = {'bass': 2.8, 'lead': 1.65, 'pulse': 2.1, 'arp': .9}[voice]
            ratio = 1 if voice == 'bass' else 2
            mod = np.sin(2*np.pi*phase*ratio) * index * (.3+.7*np.exp(-t*9))
            v = np.sin(2*np.pi*phase + mod)
            if voice in ('lead', 'pulse'):
                v = .78*v + .22*np.sin(2*np.pi*(phase*1.0015)+mod*.7)
        attack = .008 if voice == 'pulse' else .014
        release = min(.075, length*.25)
        env = np.minimum(t/attack, 1)*np.minimum((length-t)/release, 1)
        env *= .58 + .42*np.exp(-t/(.14 if voice == 'arp' else .35))
        if voice == 'arp':
            env *= np.exp(-t/.28)
        v *= env * gain
        ix = (np.arange(len(t)) + round(beat*self.beat*SR)) % len(self.data)
        self.data[ix, 0] += v*np.sqrt((1-pan)/2)
        self.data[ix, 1] += v*np.sqrt((1+pan)/2)
        self.events.append([midi, round(beat, 4), duration, voice])

    def drum(self, beat, kind, gain):
        dur = .16 if kind == 'kick' else .11 if kind == 'snare' else .035
        t = np.arange(round(dur*SR))/SR
        if kind == 'kick':
            freq = 52 + 100*np.exp(-t*45)
            v = np.sin(2*np.pi*np.cumsum(freq)/SR)*np.exp(-t*28)
        else:
            noise = self.rng.choice([-1., 1.], len(t))
            # Clocked noise channel rather than a sampled acoustic kit.
            noise = np.repeat(noise[::3], 3)[:len(t)]
            v = (noise - np.roll(noise, 1))*.4*np.exp(-t*(36 if kind=='snare' else 110))
            if kind == 'snare':
                v += .25*np.sin(2*np.pi*185*t)*np.exp(-t*40)
        v *= np.minimum(t/.002, 1)*np.minimum((dur-t)/.005, 1)*gain
        ix = (np.arange(len(t))+round(beat*self.beat*SR)) % len(self.data)
        self.data[ix] += v[:, None]*.707

    def finish(self):
        dry = self.data.copy()
        # Circular musical echo preserves release tails across the exact loop boundary.
        for beats, gain in [(.5, .105), (1., .045)]:
            self.data += np.roll(dry[:, ::-1], round(beats*self.beat*SR), axis=0)*gain
        self.data -= np.mean(self.data, axis=0)
        self.data *= .68/max(.001, np.max(abs(self.data)))
        raw = WORK / (self.name+'.wav')
        with wave.open(str(raw), 'wb') as out:
            out.setnchannels(2); out.setsampwidth(2); out.setframerate(SR)
            out.writeframes((self.data*32767).astype('<i2').tobytes())
        final = WORK / (self.name+'.ogg')
        # Matched playback levels across every scene; retain a little headroom for SFX.
        subprocess.run(['ffmpeg','-hide_banner','-loglevel','error','-y','-i',str(raw),
                        '-af','loudnorm=I=-18:TP=-2:LRA=7','-ar',str(SR),
                        '-c:a','libvorbis','-q:a','5',str(final)], check=True)
        return dict(name=self.name, bpm=self.bpm, seconds=len(self.data)/SR,
                    sha256=hashlib.sha256(final.read_bytes()).hexdigest(),
                    notes=self.events, source=('Original modern peaceful chip arrangement' if self.name == 'lobby-base-morning-patrol' else 'Original PC-8801-inspired FM/SSG arrangement; no Ys melodies or samples'))

def title():
    s=Song('lobby-embers-at-rest',60,48,1202)
    chords=[[50,57,61,64,69],[47,54,57,62,66],[43,50,54,57,62],[45,52,57,62,64]]
    melody=[(0,74),(3,78),(7,81),(10,76),(12,74),(16,73),(19,69),(22,74),(24,71),(28,74),(31,78),(34,76),(36,74),(40,73),(43,69),(46,73)]
    for start,m in melody:s.note(m,start,2.25,.13,'lead',.08)
    for bar,ch in enumerate(chords):
        for beat in range(12):
            s.note(ch[0]-12,bar*12+beat,.85,.07,'bass',-.05)
            s.note(ch[1+beat%4]+12,bar*12+beat+.5,.65,.055,'arp',(-.35,.35)[beat%2])
        for m in ch[1:3]:s.note(m,bar*12,10.5,.025,'pulse',-.15)
    return s

def lobby():
    s=Song('lobby-base-morning-patrol',96,64,1203)
    chords=[[43,50,59,62],[40,47,55,59],[36,43,52,59],[38,45,55,57],[43,50,57,59],[40,47,54,59],[36,43,52,55],[38,45,54,57]]
    melody=[(1,74,1.5),(4,71,1.3),(6,69,.8),(9,67,1.3),(12,71,1.5),(15,74,.7),(17,76,1.5),(20,74,1),(22,71,1.1),(25,69,1.3),(28,66,1.5),(31,69,.7),(33,71,1.5),(36,74,1.3),(39,76,.7),(41,74,1.5),(44,71,1.5),(47,67,.7),(49,64,1.3),(52,67,1.5),(55,71,.7),(57,69,1.3),(60,66,1.5),(63,67,.7)]
    for b,m,d in melody:s.note(m,b,d,.14,'lead',.1)
    for bar,ch in enumerate(chords):
        for beat in range(8):
            s.note(ch[0]+(12 if beat%2 else 0),bar*8+beat,.75,.075,'bass')
            s.note(ch[1+beat%3]+12,bar*8+beat+.5,.65,.06,'arp',(-.3,.3)[beat%2])
            if beat%2 == 0:s.drum(bar*8+beat,'kick',.018)
    return s

# Scale-degree phrases, with deliberate rests and different rhythmic signatures.
CONFIGS=[
 ('bgm-shop-clockwork-bazaar',108,60,[0,2,4,5,7,9,11],[0,5,3,4],
  [0,2,4,None,6,4,2,1,0,None,2,3,4,2,1,None],False),
 ('bgm-equipment-pixel-forge',112,50,[0,2,3,5,7,9,10],[0,3,5,4],
  [0,None,4,4,3,2,None,0,2,3,4,None,6,4,3,1],False),
 ('bgm-companions-caravan-tales',92,55,[0,2,4,5,7,9,11],[0,5,1,4],
  [4,None,2,1,0,None,1,2,5,4,None,2,1,2,0,None],False),
 ('bgm-castle-railway-keep',84,50,[0,2,4,5,7,9,11],[0,3,5,4],
  [0,None,4,None,5,4,2,None,1,None,3,4,2,1,0,None],False),
 ('bgm-event-star-ticket',116,57,[0,2,4,6,7,9,11],[0,1,5,4],
  [0,4,6,4,1,None,5,4,2,4,6,8,6,4,2,None],False),
 ('bgm-battle-rails-of-courage',140,50,[0,2,3,5,7,8,10],[0,5,3,4],
  [0,0,4,None,3,2,1,2,0,4,7,6,5,None,4,2],True),
 ('bgm-siege-iron-standard',132,52,[0,2,3,5,7,8,11],[0,3,5,4],
  [0,None,0,1,4,4,None,3,2,None,5,4,3,2,1,None],True),
 ('bgm-raid-heart-of-the-abyss',152,54,[0,2,3,5,7,8,11],[0,5,1,4],
  [0,4,0,5,4,2,1,None,6,4,3,2,1,4,2,None],True),
]

def arrange(config):
    name,bpm,key,scale,progression,phrase,battle=config
    bars=32 if battle else 16
    s=Song(name,bpm,bars*4,1204+CONFIGS.index(config))
    def degree(n):return key+scale[n%7]+12*(n//7)
    for bar in range(bars):
        root=progression[(bar//2)%4]
        chord=[degree(root),degree(root+2),degree(root+4)]
        for b in range(4):
            s.note(chord[0]-12+(12 if b==2 else 0),bar*4+b,.77,.095,'bass',-.08)
            subdivisions=4 if battle else 2
            for sub in range(subdivisions):
                note=chord[(b*subdivisions+sub)%3]+12
                s.note(note,bar*4+b+sub/subdivisions,.8/subdivisions,.042 if battle else .045,'arp',(-.30,.30)[sub%2])
            if battle or name.startswith('bgm-equipment'):
                if b in (0,2):s.drum(bar*4+b,'kick',.105 if battle else .04)
                if b in (1,3):s.drum(bar*4+b,'snare',.075 if battle else .035)
            s.drum(bar*4+b+.5,'hat',.016 if battle else .009)
        for k in range(8):
            d=phrase[(bar%2)*8+k]
            if d is None:continue
            # Answer phrase rises in the B section, then resolves before the loop.
            offset=2 if (bar//8)%2 else 0
            melody=degree(d+offset)+12
            if bar==bars-1 and k>=6:melody=degree(0)+12
            s.note(melody,bar*4+k*.5,.38 if battle else .67,.125,'pulse' if battle else 'lead',.12)
        if bar%4==3:
            for k in range(4):s.note(chord[2]+12,bar*4+2+k*.5,.33,.035,'lead',-.32)
    return s

def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--render',action='store_true');args=parser.parse_args()
    if not args.render:parser.error('Use --render to write selected audio masters outside Resources')
    WORK.mkdir(parents=True,exist_ok=True)
    tracks=[]
    for s in [title(),lobby()]+[arrange(c) for c in CONFIGS]:
        tracks.append(s.finish());print(f'{s.name}: {tracks[-1]["seconds"]:.2f}s',flush=True)
    (WORK/'score.json').write_text(json.dumps(tracks,indent=2),encoding='utf8')
    (WORK/'import.json').write_text(json.dumps([{'source':str(WORK/(t['name']+'.ogg')),'name':t['name']+'.ogg'} for t in tracks[2:]],indent=2),encoding='utf8')

if __name__=='__main__':main()
