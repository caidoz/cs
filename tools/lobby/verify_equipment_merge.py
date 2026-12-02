"""Native recipe scrolling, close X, stale quotes and exact atomic merge costs."""
import argparse, os, subprocess, time
from pathlib import Path

parser=argparse.ArgumentParser()
parser.add_argument('--exe',default='cs.merge-review.exe')
args=parser.parse_args()
root=Path(__file__).resolve().parents[2]
for height in (850,1408):
    out=root/'output/equipment-merge'/str(height)
    out.mkdir(parents=True,exist_ok=True)
    trace=out/'phases.log';trace.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_EQUIPMENT_MERGE_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (out/'stdout.log').open('w') as log:
        process=subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],cwd=root/'Resources',
                                 env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+60
            while time.monotonic()<deadline:
                result=trace.read_text()
                if 'FAIL' in result:raise RuntimeError(result)
                if 'DONE equipment merge review' in result:
                    assert result.count('PASS merge popup capture')==6,result
                    for text in ('preview lists every operation and all three material totals without spending',
                                 'recipe drag scrolls only the popup',
                                 'red X closes without consuming cards or resources',
                                 'changed inventory requotes before confirmation',
                                 'execution matches every preview card, total cost and retained enhancement',
                                 'confirmation cannot spend twice',
                                 'insufficient materials show the real recipe with disabled confirmation and active X',
                                 'empty inventory has no fabricated merge'):
                        assert 'PASS '+text in result,result
                    print(height,result,flush=True);break
                if process.poll() is not None:raise RuntimeError('Review exited '+str(process.returncode))
                time.sleep(.1)
            else:raise RuntimeError('Timeout '+trace.read_text())
        finally:
            if process.poll() is None:process.terminate()
            process.wait(timeout=5)
