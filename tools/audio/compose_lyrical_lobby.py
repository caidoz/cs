"""Render the original lyrical lobby revision; optionally promote its two platform masters."""
import argparse
import hashlib
import json
import shutil
import subprocess

import numpy as np
import compose_retro_bgm as score

WORK = score.ROOT / 'asset_library/work/lyrical-lobby-20261212'
NAME = 'lobby-base-morning-patrol'


class LyricalSong(score.Song):
    def note(self, midi, beat, duration, gain, voice='lead', pan=0):
        if voice != 'lead':
            return super().note(midi, beat, duration, gain, voice, pan)
        t = np.arange(round(duration * self.beat * score.SR)) / score.SR
        phase = 440 * 2 ** ((midi - 69) / 12) * t
        phase += .025 * (1 - np.exp(-t * 4)) * np.sin(2 * np.pi * 4.5 * t)
        # Soft chip keys with a sustained singing body and a small bell attack.
        v = (np.sin(2*np.pi*phase) + .10*np.sin(6*np.pi*phase)
             + .035*np.sin(10*np.pi*phase)
             + .10*np.sin(4*np.pi*phase)*np.exp(-t*7))
        release = min(.14, duration*self.beat*.25)
        env = np.minimum(t/.025, 1) * np.minimum((duration*self.beat-t)/release, 1)
        v *= env * (.78 + .22*np.exp(-t/.45)) * gain
        ix = (np.arange(len(t)) + round(beat*self.beat*score.SR)) % len(self.data)
        self.data[ix, 0] += v*np.sqrt((1-pan)/2)
        self.data[ix, 1] += v*np.sqrt((1+pan)/2)
        self.events.append([midi, beat, duration, voice])


def compose():
    s = LyricalSong(NAME, 96, 64, 1212)
    # Eight breathing phrases: a returning motif, a gentle peak, then home to G.
    phrases = [
        [(0,67,1.4),(1.5,71,1.4),(3,74,2.3),(5.5,72,.65),(6.25,71,1.3)],
        [(0,69,1.4),(1.5,67,2.1),(4,71,1.4),(5.5,74,1.9)],
        [(0,76,2.2),(2.5,74,1.4),(4,71,1.4),(5.5,67,1.9)],
        [(0,69,2.2),(2.5,71,.65),(3.25,69,.65),(4,66,2.9)],
        [(0,67,1.4),(1.5,71,1.4),(3,74,1.4),(4.5,76,1.4),(6,79,1.5)],
        [(0,78,1.4),(1.5,76,2.1),(4,74,1.4),(5.5,71,1.9)],
        [(0,72,2.2),(2.5,71,1.4),(4,67,1.4),(5.5,64,1.9)],
        [(0,66,1.4),(1.5,69,1.4),(3,74,1.4),(4.5,69,.65),(5.25,67,2.4)],
    ]
    chords = [[43,50,59,62],[40,47,55,59],[36,43,52,59],[38,45,54,57],
              [43,50,59,62],[40,47,55,59],[36,43,52,55],[38,45,54,57]]
    for bar, phrase in enumerate(phrases):
        for b, midi, duration in phrase:
            s.note(midi, bar*8+b, duration, .185, pan=.06)
        ch = chords[bar]
        for b in (0,2,4,6):
            s.note(ch[0], bar*8+b, 1.65, .052, 'bass', -.06)
        for j, b in enumerate((.5,2.5,4.5,6.5)):
            s.note(ch[1+j%3]+12, bar*8+b, .85, .034, 'arp', (-.3,.3)[j%2])
        for b in (0,4):
            s.drum(bar*8+b, 'kick', .012)
    return s


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--promote', action='store_true')
    args = parser.parse_args()
    WORK.mkdir(parents=True, exist_ok=True)
    score.WORK = WORK
    row = compose().finish()
    row['source'] = 'Original lyrical peaceful chip arrangement; singing motif and restrained accompaniment'
    (WORK/'score.json').write_text(json.dumps(row, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    ios = 'ios-'+NAME+'.m4a'
    subprocess.run(['ffmpeg','-hide_banner','-loglevel','error','-y','-i',str(WORK/(NAME+'.ogg')),
                    '-c:a','aac','-b:a','160k',str(WORK/ios)], check=True)
    if args.promote:
        production = score.ROOT/'asset_library/production'
        prior = WORK/'prior'
        prior.mkdir(exist_ok=True)
        metadata = score.ROOT/'content/retro-bgm-score.json'
        if not (prior/metadata.name).exists():
            shutil.copy2(metadata, prior/metadata.name)
        for name in (NAME+'.ogg', ios):
            if not (prior/name).exists():
                shutil.copy2(production/name, prior/name)
            shutil.copy2(WORK/name, production/name)
        rows = json.loads(metadata.read_text(encoding='utf-8'))
        for item in rows:
            if item['name'] == NAME:
                item.update({k:v for k,v in row.items() if k != 'notes'})
        metadata.write_text(json.dumps(rows, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    print(json.dumps({k:v for k,v in row.items() if k != 'notes'}, indent=2))


if __name__ == '__main__':
    main()
