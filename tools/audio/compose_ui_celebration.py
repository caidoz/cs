"""Deterministic original retro effects. Author outside Resources, then explicitly promote."""
from pathlib import Path
import json, subprocess, wave
import numpy as np

ROOT = Path(__file__).resolve().parents[2]
RATE = 32000
WORK = ROOT / 'asset_library/work/ui-celebration-20261207'

def render(name, samples):
    samples = np.asarray(samples, dtype=float)
    fade = min(320, len(samples)//10)
    samples[:fade] *= np.linspace(0, 1, fade)
    samples[-fade:] *= np.linspace(1, 0, fade)
    samples *= 22000/max(1e-9, np.max(np.abs(samples)))
    raw = WORK / (name + '.wav')
    with wave.open(str(raw), 'wb') as out:
        out.setparams((1, 2, RATE, 0, 'NONE', 'not compressed'))
        out.writeframes(samples.astype('<i2').tobytes())
    final = WORK / (name + '.ogg')
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', str(raw), '-c:a', 'libvorbis', '-q:a', '5', str(final)], check=True)
    # Preserve the same approved PCM master on Apple, which cannot decode Vorbis.
    apple = WORK / ('ios-' + name + '.wav')
    apple.write_bytes(raw.read_bytes())
    return [dict(source=final.relative_to(ROOT).as_posix(), name=final.name),
            dict(source=apple.relative_to(ROOT).as_posix(), name=apple.name)]

def main():
    WORK.mkdir(parents=True, exist_ok=True)
    rng = np.random.default_rng(20261207)
    t = np.arange(int(.8*RATE))/RATE
    noise = rng.uniform(-1, 1, len(t))
    # A compact launch/pop and falling crackle, distinct from the combat cannon.
    fireworks = .4*np.sin(2*np.pi*(190*t-65*t*t))*np.exp(-t*14)
    fireworks += .7*noise*np.exp(-t*12)
    for start in [.11, .19, .31, .46]:
        u = np.maximum(0, t-start)
        fireworks += (t>=start)*noise*.24*np.exp(-u*38)
    t = np.arange(int(1.45*RATE))/RATE
    cheer = np.zeros(len(t))
    # Small synthetic crowd: independently detuned, rising "woo" vowels and claps.
    for voice in range(14):
        start = rng.uniform(.015, .19)
        u = np.maximum(0, t-start)
        f = rng.uniform(155, 320)
        phase = 2*np.pi*(f*u + 32*(1-np.cos(u*3))/3)
        vowel = np.sin(phase)+.32*np.sin(phase*2)+.16*np.sin(phase*3)
        env = (t>=start)*(1-np.exp(-u*25))*np.exp(-u*2.7)
        cheer += vowel*env/14
    noise = rng.uniform(-1, 1, len(t))
    for start in [.12, .27, .4, .57, .76, .93]:
        u = np.maximum(0, t-start)
        cheer += (t>=start)*noise*.25*np.exp(-u*95)
    t = np.arange(int(.21*RATE))/RATE
    confirm = np.zeros(len(t))
    for start, freq in [(0, 660), (.065, 880), (.125, 1320)]:
        u = np.maximum(0, t-start)
        tone = np.sin(2*np.pi*freq*u)+.18*np.sin(2*np.pi*freq*3*u)
        confirm += (t>=start)*tone*np.exp(-u*35)
    rows=[]
    for name, data in [('sfx-fireworks', fireworks), ('sfx-crowd-cheer', cheer), ('sfx-ui-confirm', confirm)]:
        rows += render(name, data)
    (WORK/'promote.json').write_text(json.dumps(rows, indent=2), encoding='utf-8')
    print('Authored three original effects and matching Apple PCM exports')

if __name__ == '__main__':
    main()
