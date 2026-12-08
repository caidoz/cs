"""Check quiet environment masters, exact staged copies and Apple PCM exports."""
from pathlib import Path
import json
import subprocess
import wave
import numpy as np
ROOT=Path(__file__).resolve().parents[2]
assets={a['target']:a for a in json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf8'))['assets']}
for name,ceiling in [('wood-fire',-30),('castle-steam',-26),('distant-birds',-32)]:
    target='res/sfx-ambient-'+name+'.ogg'
    source=ROOT/assets[target]['source']
    assert source.read_bytes()==(ROOT/'Resources'/target).read_bytes()
    pcm=subprocess.run(['ffmpeg','-v','error','-i',str(source),'-ar','44100','-ac','1','-f','f32le','-'],stdout=subprocess.PIPE,check=True).stdout
    x=np.frombuffer(pcm,dtype='<f4')
    assert abs(len(x)/44100-24)<.05 and np.isfinite(x).all()
    assert np.max(abs(x))<.37 and abs(x[-1]-x[0])<.01
    loud=subprocess.run(['ffmpeg','-hide_banner','-i',str(source),'-af','loudnorm=print_format=json','-f','null','-'],stdout=subprocess.DEVNULL,stderr=subprocess.PIPE,text=True,check=True).stderr
    measured=json.JSONDecoder().raw_decode(loud[loud.rfind('{'):])[0]
    level=float(measured['input_i']);assert level<=ceiling,(name,level)
    apple='res/ios-sfx-ambient-'+name+'.wav'
    assert (ROOT/assets[apple]['source']).read_bytes()==(ROOT/'Resources'/apple).read_bytes()
    with wave.open(str(ROOT/'Resources'/apple),'rb') as f:
        assert f.getframerate()==44100 and f.getsampwidth()==2
        assert abs(f.getnframes()/44100-24)<.05
    print(f'PASS {name}: {level:.1f} LUFS, 24s loop, quiet peak/seam, staged OGG and Apple PCM',flush=True)
