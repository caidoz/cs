from pathlib import Path
import os,json,subprocess,time,argparse
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/crew-art-rollback-20261223'
def main():
    p=argparse.ArgumentParser();p.add_argument('--height',type=int,default=850);a=p.parse_args();folder=OUT/f'native-{a.height}';folder.mkdir(exist_ok=True);account=folder/'account';account.mkdir(exist_ok=True);trace=folder/'phases.log';trace.unlink(missing_ok=True)
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env.update(CS_CREW_ROLLBACK_REVIEW='1',CS_CREW_MENU_PREVIEW='1',CS_CREW_LEGEND_PREVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=folder.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1')
    si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
    with (folder/'native.log').open('w') as log:
        proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs-crew-restored-review-20261223.frozen.exe')],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
        try:
            end=time.monotonic()+240
            while time.monotonic()<end:
                s=trace.read_text(encoding='utf-8') if trace.exists() else '';assert 'FAIL' not in s,s
                if 'DONE restored original crew review' in s:
                    assert s.count('PASS original existing companion mapping')==9 and s.count('PASS original native atlas loaded')==9 and s.count('PASS inspection preserves owned cards and progression')==9
                    shots=list(folder.glob('restored-*.png'));assert len(shots)==10,len(shots)
                    (folder/'summary.json').write_text(json.dumps({'passed':True,'height':a.height,'captures':10,'original_crews':9,'checks':s.splitlines()},indent=2));print('PASS restored original nine companions, original lock and single menu, preserved owned state',a.height,flush=True);return
                assert proc.poll() is None,'Unexpected native exit';time.sleep(.2)
            raise TimeoutError(folder)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=30)
if __name__=='__main__':main()
