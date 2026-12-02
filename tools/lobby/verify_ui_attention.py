"""Isolated native attention-state and rendered-menu checks at two resolutions."""
import os, subprocess, time, argparse
from pathlib import Path
from PIL import Image

parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs.attention.exe')
args = parser.parse_args()
root = Path(__file__).resolve().parents[2]
for height in (850, 1408):
    out = root / 'output/ui-attention' / str(height)
    out.mkdir(parents=True, exist_ok=True)
    trace = out / 'phases.log'
    trace.write_text('')
    env = dict(os.environ, CS_UI_ATTENTION_REVIEW='1', CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(height))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out/'stdout.log').open('w') as log:
        process = subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)], cwd=root/'Resources',
                                   env=env, startupinfo=startup, stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+55
            while time.monotonic() < deadline:
                result = trace.read_text()
                if 'FAIL' in result:
                    raise RuntimeError(result)
                if 'DONE ui attention review' in result:
                    assert result.count('PASS attention capture') == 3, result
                    for name in ('new-equipment.png', 'upgrade-equipment.png', 'lobby-attention.png'):
                        image = Image.open(out/name).convert('RGB')
                        # The shared dot has an exact solid center distinct from the art.
                        assert sum(pixel == (240,68,77) for pixel in image.get_flattened_data()) > 15, (height,name)
                    print(height, result, flush=True)
                    break
                if process.poll() is not None:
                    raise RuntimeError('Review process exited '+str(process.returncode))
                time.sleep(.1)
            else:
                raise RuntimeError('Timeout '+trace.read_text())
        finally:
            if process.poll() is None:
                process.terminate()
            process.wait(timeout=5)
