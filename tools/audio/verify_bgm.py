"""Verify selected masters, encoded loop boundaries, loudness and native scene routing."""
from pathlib import Path
import argparse
import hashlib
import json
import os
import re
import subprocess
import time
import numpy as np

ROOT=Path(__file__).resolve().parents[2]

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--native',action='store_true')
    parser.add_argument('--exe',default='cs.retro-bgm.exe')
    args=parser.parse_args()
    catalog=json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf8'))
    approved={a['target']:a for a in catalog['assets']}
    score=json.loads((ROOT/'content/retro-bgm-score.json').read_text())
    header=(ROOT/'Classes/GameBgm.h').read_text()
    # Optional sample moods reuse the same router but are validated separately.
    bank=re.search(r'static const char\* const files\[\]=\{([\s\S]*?)\};',header).group(1)
    paths=re.findall(r'"(res/[^"\n]+\.ogg)"',bank)
    assert len(paths)==len(set(paths))==len(score)==10
    assert 'sounds/0.mp3' not in approved
    assert not (ROOT/'Resources/sounds/0.mp3').exists()
    hashes=set();report=[]
    for item in score:
        target='res/'+item['name']+'.ogg';assert target in paths and target in approved
        source=ROOT/approved[target]['source'];runtime=ROOT/'Resources'/target
        data=source.read_bytes();digest=hashlib.sha256(data).hexdigest()
        assert digest==item['sha256'] and digest not in hashes and runtime.read_bytes()==data
        hashes.add(digest)
        decode=subprocess.run(['ffmpeg','-hide_banner','-loglevel','error','-i',str(source),
                               '-ar','32000','-ac','2','-f','f32le','-'],check=True,stdout=subprocess.PIPE).stdout
        samples=np.frombuffer(decode,dtype='<f4').reshape(-1,2)
        seconds=len(samples)/32000
        assert abs(seconds-item['seconds'])<.08,(target,seconds)
        peak=float(np.max(abs(samples)));assert .10<peak<.96,(target,peak)
        seam=float(np.max(abs(samples[-1]-samples[0])))
        assert seam<.12,(target,'loop boundary click',seam)
        assert abs(float(np.mean(samples)))<.005
        loud=subprocess.run(['ffmpeg','-hide_banner','-i',str(source),'-af',
                             'loudnorm=I=-18:TP=-2:LRA=7:print_format=json','-f','null','-'],
                             stdout=subprocess.DEVNULL,stderr=subprocess.PIPE,check=True,text=True).stderr
        measure=json.JSONDecoder().raw_decode(loud[loud.rfind('{'):])[0]
        level=float(measure['input_i']);assert -19.2<level<-16.8,(target,level)
        report.append(dict(track=target,seconds=seconds,peak=peak,seam=seam,lufs=level))
        print(f'PASS {target}: {seconds:.2f}s, {level:.1f} LUFS, seam {seam:.4f}',flush=True)
    output=ROOT/'output/retro-bgm';output.mkdir(parents=True,exist_ok=True)
    (output/'audio-check.json').write_text(json.dumps(report,indent=2))
    if not args.native:return
    trace=output/'phases.log';trace.write_text('')
    env=dict(os.environ,CS_BGM_REVIEW='1',CS_SFX_REVIEW='1',CS_CASTLE_REVIEW_PATH=output.as_posix()+'/',
             CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850')
    account=output/('account-'+str(time.time_ns()));account.mkdir()
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (output/'native.log').open('w') as log:
        process=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],cwd=ROOT/'Resources',
                                 env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+100
            while time.monotonic()<deadline:
                text=trace.read_text()
                assert 'FAIL' not in text,text
                if 'DONE retro BGM review' in text:
                    assert text.count('PASS native decoded looping BGM')==10,text
                    assert text.count('PASS legacy music callers')==10,text
                    assert 'PASS live title, four bottom menus, pass, calendar and three battle modes' in text,text
                    assert 'PASS BGM mute' in text and 'PASS SFX mute' in text,text
                    assert 'PASS rapid navigation' in text,text
                    print('PASS native ten-track decode, live scene routing, crossfades, no restarts and independent mute',flush=True)
                    return
                if process.poll() is not None:raise RuntimeError(f'Native review exited {process.returncode}')
                time.sleep(.2)
            raise TimeoutError(trace.read_text())
        finally:
            if process.poll() is None:process.terminate()
            process.wait(timeout=10)

if __name__=='__main__':main()
