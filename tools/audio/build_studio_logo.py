"""Original short chip chime for the BIG PIXEL reveal (no borrowed samples)."""
from pathlib import Path
import json
import wave
import numpy as np

ROOT = Path(__file__).resolve().parents[2]
RATE = 32000


def main():
    data = np.zeros(int(RATE * 1.65), dtype=np.float64)
    # Three soft ascending pixel notes; the final chord lands with the wordmark.
    for start, midi, seconds, gain in ((0, 72, .24, .19), (.18, 76, .24, .18),
                                       (.36, 79, .30, .17), (.57, 84, .85, .15),
                                       (.57, 76, .75, .075), (.57, 79, .80, .065)):
        t = np.arange(round(RATE * seconds)) / RATE
        hz = 440 * 2 ** ((midi - 69) / 12)
        tone = (np.sin(2*np.pi*hz*t) + .20*np.sin(6*np.pi*hz*t)
                + .08*np.sin(10*np.pi*hz*t)) / 1.28
        env = np.minimum(t/.008, 1) * np.minimum((seconds-t)/.09, 1)
        env *= np.exp(-t*3.4)
        offset = round(start * RATE)
        data[offset:offset+len(t)] += gain * env * tone
    assert np.max(np.abs(data)) < .5
    pcm = np.round(data * 32767).astype('<i2').tobytes()
    for target in ('asset_library/production/sfx-studio-logo.wav',
                   'Resources/res/sfx-studio-logo.wav'):
        path = ROOT / target
        path.parent.mkdir(parents=True, exist_ok=True)
        with wave.open(str(path), 'wb') as output:
            output.setparams((1, 2, RATE, 0, 'NONE', 'not compressed'))
            output.writeframes(pcm)
    path = ROOT / 'content/runtime-assets.json'
    catalog = json.loads(path.read_text(encoding='utf-8'))
    entry = dict(source='asset_library/production/sfx-studio-logo.wav',
                 target='res/sfx-studio-logo.wav')
    if entry not in catalog['assets']:
        catalog['assets'].append(entry)
        path.write_text(json.dumps(catalog, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    print('PASS original 1.65-second mono PCM logo chime generated and registered')


if __name__ == '__main__':
    main()
