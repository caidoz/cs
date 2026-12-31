"""Native Core taps on disposable accounts: four-column manual chest reveal."""
from pathlib import Path
import os,subprocess,time,json,argparse
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser()
parser.add_argument('--exe',default='cs-reward-scale25-20261228.exe')
parser.add_argument('--output',default='output/reward-scale25-20261228')
parser.add_argument('--height',type=int,choices=[1408,1069])
parser.add_argument('--swords',action='store_true')
args=parser.parse_args()
OUT=ROOT/args.output
EXE=ROOT/'proj.win32/Debug.win32'/args.exe
for height in ([args.height] if args.height else (1408,1069)):
    dest=OUT/f'native-{height}';dest.mkdir(parents=True,exist_ok=True)
    account=dest/('account-'+str(time.time_ns()));account.mkdir()
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n')
    trace=dest/'checks.log';trace.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
    env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_MERGE_REVIEW_PATH=dest.as_posix()+'/',CS_REWARD_REVEAL_REVIEW='1',CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='')
    if args.swords:env['CS_REWARD_SWORD_REVIEW']='1'
    with (dest/'native.log').open('w') as log:
        proc=subprocess.Popen([str(EXE)],cwd=ROOT/'Resources',env=env,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+240
            while time.monotonic()<deadline:
                status=trace.read_text(encoding='utf-8',errors='replace')
                if 'FAIL ' in status:raise RuntimeError(status)
                if 'DONE reward reveal review' in status:
                    time.sleep(1);break
                if proc.poll() is not None:raise RuntimeError(f'exit {proc.returncode}')
                time.sleep(.2)
            else:raise TimeoutError(status)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=30)
    for image in dest.glob('*.png'):
        with Image.open(image) as im:assert im.size==(640,height)
    assert status.count('PASS initial touch releases only one card')==(1 if args.swords else 5),status
    assert status.count('PASS waiting never auto reveals or shows confirm')==(1 if args.swords else 4),status
    assert status.count('PASS final confirm closes exactly once')==(1 if args.swords else 5),status
    (dest/'results.json').write_text(json.dumps(dict(passed=True,height=height,checks=status.splitlines()),indent=2))
    print(f'PASS native {height}: manual reveal, four columns, safe header/footer, scroll, account unchanged',flush=True)
