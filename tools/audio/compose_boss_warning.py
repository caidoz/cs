"""Original two-pulse boss warning; same PCM/OGG workflow as the existing SFX bank."""
from pathlib import Path
import importlib.util,json
import numpy as np

ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('effects',ROOT/'tools/audio/compose_ui_celebration.py')
effects=importlib.util.module_from_spec(spec);spec.loader.exec_module(effects)
effects.WORK=ROOT/'asset_library/work/boss-arrival-20261224'
effects.WORK.mkdir(parents=True,exist_ok=False)
rate=effects.RATE
t=np.arange(int(1.45*rate))/rate
audio=np.zeros(len(t))
# Two urgent minor-second horn pulses, separated clearly; no speech or fanfare.
for start,pitch in ((.015,146.83),(.43,155.56)):
 u=np.maximum(0,t-start)
 phase=2*np.pi*(pitch*u+6*u*u)
 horn=np.sin(phase)+.34*np.sin(2*phase)+.18*np.sin(3*phase)+.08*np.sin(5*phase)
 env=(t>=start)*np.minimum(1,u/.018)*np.exp(-u*5.5)
 audio+=.55*horn*env
# Tight low impact under the second pulse, with a short, non-clipping tail.
u=np.maximum(0,t-.46)
audio+=(t>=.46)*.40*np.sin(2*np.pi*(62*u+4*(1-np.exp(-u*18))))*np.exp(-u*8)
audio+=.10*np.sin(2*np.pi*(420*t+120*t*t))*np.minimum(1,t/.035)*np.exp(-t*4)
rows=effects.render('sfx-boss-warning',audio)
(effects.WORK/'promote.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
print('Authored boss-warning OGG and identical Apple PCM master')
