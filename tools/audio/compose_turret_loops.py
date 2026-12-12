"""Original seamless turret beds; reuse the game's existing release one-shots."""
from pathlib import Path
import json, subprocess, wave
import numpy as np

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT/'asset_library/work/turret-audio-20261212'
SR = 32000

def noise(rng, low, high):
    spectrum = np.fft.rfft(rng.normal(0, 1, SR))
    hz = np.fft.rfftfreq(SR, 1/SR)
    spectrum *= np.exp(-(hz/high)**6)*(1-np.exp(-(hz/max(1, low))**6))
    out = np.fft.irfft(spectrum, SR)
    return out/max(1e-9, np.std(out))

def render(name, data):
    data -= data.mean()
    data *= .65/max(1e-9, np.max(np.abs(data)))
    pcm = (data*32767).astype('<i2')
    raw = WORK/(name+'.wav')
    with wave.open(str(raw), 'wb') as out:
        out.setparams((1, 2, SR, 0, 'NONE', 'not compressed'))
        out.writeframes(pcm.tobytes())
    ogg = WORK/(name+'.ogg')
    subprocess.run(['ffmpeg','-v','error','-y','-i',str(raw),'-c:a','libvorbis','-q:a','5',str(ogg)],check=True)
    apple = WORK/('ios-'+name+'.wav')
    apple.write_bytes(raw.read_bytes())
    return [{'source':str(ogg),'name':ogg.name},{'source':str(apple),'name':apple.name}]

def main():
    WORK.mkdir(parents=True,exist_ok=True)
    rng = np.random.default_rng(20261212)
    t = np.arange(SR)/SR
    # Periodic spectra and integer frequencies keep the wrap continuous. There
    # are no silent edges, so a long raid charge does not pump once per loop.
    ratchet = np.maximum(0,np.cos(2*np.pi*8*t))**14
    winch = .32*noise(rng,140,1800)*(.25+.75*ratchet)
    winch += .24*np.sin(2*np.pi*73*t+.7)*(.75+.25*np.cos(2*np.pi*2*t))
    winch += .10*np.sin(2*np.pi*219*t+.3)*ratchet
    charge = .30*np.sin(2*np.pi*192*t+.4)+.12*np.sin(2*np.pi*384*t+.8)
    charge += .07*np.sin(2*np.pi*768*t+1.3)*(.65+.35*np.cos(2*np.pi*4*t))
    charge += .035*noise(rng,300,1800)
    beam = .30*np.sin(2*np.pi*96*t+.2)+.19*np.sin(2*np.pi*288*t+.6)
    beam += .10*np.sin(2*np.pi*672*t+1.1)+.11*noise(rng,450,3600)
    beam *= .88+.12*np.cos(2*np.pi*12*t)
    entries=[]
    for name,data in [('sfx-turret-winch-loop',winch),('sfx-turret-charge-loop',charge),('sfx-turret-beam-loop',beam)]:
        entries += render(name,data)
    (WORK/'promote.json').write_text(json.dumps(entries,indent=2),encoding='utf-8')
    print('Authored three original 1-second continuous turret loops and Apple PCM exports')

if __name__=='__main__':main()
