"""Author full-band physical-style ambience (procedural, not field recordings)."""
from pathlib import Path
import json
import subprocess
import wave
import numpy as np

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'asset_library/work/natural-ambience-20261208'
SR = 44100

def smooth(x, n):
    return sum(np.roll(x, i) for i in range(n))/n

def render(name, x, level):
    x -= x.mean()
    x *= .65/max(abs(x).max(), .001)
    # Quiet edges for seamless looping, including steam and bird silence.
    edge = int(SR*.12)
    x[:edge] *= np.linspace(0, 1, edge)
    x[-edge:] *= np.linspace(1, 0, edge)
    raw = WORK/(name+'.wav')
    with wave.open(str(raw), 'wb') as f:
        f.setnchannels(1); f.setsampwidth(2); f.setframerate(SR)
        f.writeframes((x*32767).astype('<i2').tobytes())
    final = WORK/(name+'.ogg')
    subprocess.run(['ffmpeg','-v','error','-y','-i',str(raw),'-af',
                    f'loudnorm=I={level}:TP=-9:LRA=9','-ar',str(SR),
                    '-c:a','libvorbis','-q:a','5',str(final)], check=True)
    return final

def main():
    WORK.mkdir(parents=True, exist_ok=True)
    rng = np.random.default_rng(20261208)
    seconds = 24
    t = np.arange(SR*seconds)/SR
    noise = rng.normal(0, 1, len(t))
    # Low air/fuel bed with irregular, small wooden cracks; no chip noise clock.
    fire = smooth(noise, 48)*.18*(.8+.2*np.sin(t*1.7))
    for start in rng.uniform(.2, seconds-.3, 175):
        n = int(rng.uniform(.008, .10)*SR); u=np.arange(n)/SR
        crack = rng.normal(0, 1, n)*np.exp(-u/rng.uniform(.002,.018))
        crack = smooth(crack, 5)*rng.uniform(.025,.19)
        ix=int(start*SR); fire[ix:ix+n] += crack
    paths=[render('sfx-ambient-wood-fire', fire, -32)]
    # Steam exhaust: broad air pressure, low engine resonance, uneven pistons.
    air = smooth(noise, 7)-smooth(noise, 120)
    pulse = np.maximum(0, np.sin(2*np.pi*2.1*t))**3
    steam = air*(.10+.35*pulse)+.025*np.sin(2*np.pi*48*t)*(1+pulse)
    paths.append(render('sfx-ambient-castle-steam', steam, -28))
    # Sparse distant bird phrases, continuous pitch/glottal modulation, no square waves.
    birds=np.zeros(len(t))
    for start in [2.1, 2.45, 8.4, 8.7, 9.05, 18.2, 18.65]:
        n=int(SR*.23); u=np.arange(n)/SR
        freq=2300+750*np.sin(u*17)+110*np.sin(u*110)
        phase=2*np.pi*np.cumsum(freq)/SR
        chirp=(np.sin(phase)+.13*np.sin(2*phase))*np.sin(np.pi*u/.23)**2
        ix=int(start*SR); birds[ix:ix+n] += chirp*.16
    paths.append(render('sfx-ambient-distant-birds', birds, -34))
    (WORK/'import.json').write_text(json.dumps([{'source':str(p),'name':p.name} for p in paths],indent=2))

if __name__ == '__main__':main()
