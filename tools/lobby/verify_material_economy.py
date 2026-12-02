"""Native material costs, atomic grants, production clocks and reward presentation."""
import argparse, os, subprocess, time
from pathlib import Path
from PIL import Image
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs.material-economy.exe');args=parser.parse_args()
root=Path(__file__).resolve().parents[2]
for height in (850,1408):
    out=root/'output/material-economy'/str(height);out.mkdir(parents=True,exist_ok=True)
    trace=out/'phases.log';trace.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MATERIAL_ECONOMY_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (out/'stdout.log').open('w') as log:
        process=subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+60
            while time.monotonic()<deadline:
                result=trace.read_text()
                if 'FAIL' in result:raise RuntimeError(result)
                if 'DONE material economy review' in result:
                    assert result.count('PASS material capture')==5,result
                    for name in ('gear-materials.png','room-materials.png','turret-materials.png','production-materials.png','expedition-materials.png'):
                        im=Image.open(out/name);assert im.width>500 and im.height>700,(height,name)
                    print(height,result,flush=True);break
                if process.poll() is not None:raise RuntimeError('Review exited '+str(process.returncode))
                time.sleep(.1)
            else:raise RuntimeError('Timeout '+trace.read_text())
        finally:
            if process.poll() is None:process.terminate()
            process.wait(timeout=5)
