"""Exercise existing motion events, native objects, healing, cannon and reels."""
import argparse
import os
from pathlib import Path
import subprocess
import time
import re
from PIL import Image
ROOT = Path(__file__).resolve().parents[2]
EXE = ROOT / "proj.win32/Debug.win32/cs_battle_feel.exe"
def main():
    parser=argparse.ArgumentParser();parser.add_argument("--exe",default=str(EXE));args=parser.parse_args()
    dest = ROOT / "output/crew-native-objects"
    dest.mkdir(parents=True, exist_ok=True)
    trace = dest / "checks.log"
    trace.unlink(missing_ok=True)
    env = {k: v for k, v in os.environ.items() if not (k.startswith("CS_") and ("REVIEW" in k or "SKILL" in k or k.endswith("_TRACE")))}
    env.update(CS_MERGE_REVIEW="1", CS_MERGE_REVIEW_HEIGHT="1408",
               CS_MERGE_REVIEW_PATH=dest.as_posix()+"/", CS_CREW_SKILL_SAMPLE="hero", CS_COMBAT_FX_REVIEW="1", CS_CONTACT_SHARE_REVIEW="1",
               CS_DEBUG_LOCAL_SAVE="1", CS_QA_ACCOUNT_PATH=(dest/'account').as_posix()+'/', CS_SOCIAL_REVIEW_URL='')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest / "stdout.log").open("w") as log:
        process = subprocess.Popen([str(Path(args.exe).resolve())], cwd=ROOT / "Resources", env=env, startupinfo=startup, stdout=log, stderr=log)
        try:
            deadline = time.monotonic() + 240
            while time.monotonic() < deadline:
                result = trace.read_text(encoding="utf-8") if trace.exists() else ""
                if "FAIL" in result:
                    raise RuntimeError(result)
                if "DONE block combat feel review" in result:
                    captures = [line.removeprefix("PASS capture ") for line in result.splitlines() if line.startswith("PASS capture ")]
                    assert len(captures) >= 40, len(captures)
                    assert result.count("FX_CASE ") == 18
                    group=[]
                    for row in re.findall(r"CONTACT_SHARE skill=(-?\d+) hit=(\d+) count=(\d+) frame=(\d+) total=(\d+) damage=(\d+) guard_total=(\d+) guard=(\d+)", result):
                        skill,hit,count,frame,total,damage,guard_total,guard=map(int,row)
                        if hit==1:group=[]
                        assert hit==len(group)+1
                        assert damage==total//count+(hit<=total%count)
                        assert guard==guard_total//count+(hit<=guard_total%count)
                        if group:assert frame>=group[-1][0]
                        group.append((frame,damage,guard))
                        if hit==count:
                            assert sum(x[1] for x in group)==total
                            assert sum(x[2] for x in group)==guard_total
                    for name in ("boomerang-short", "boomerang-camping"):
                        assert f"FX_CASE name={name}" in result
                    for file in captures:
                        with Image.open(file) as image:
                            assert image.size == (640, 1408)
                            image.verify()
                        if file.endswith("-camera.png"):
                            def ui_pixels(path):
                                with Image.open(path) as shot:
                                    return sum(1 for r,g,b in shot.convert("RGB").crop((0,900,640,1165)).getdata() if r<160 and g>120 and b>120)
                            assert ui_pixels(file)>=max(100,min(1000,ui_pixels(file.replace("-camera.png","-ready.png"))*.65)), f"UI disappears during camera: {file}"
                    print(f"PASS 19 native combat/reel cases, exact per-contact damage/guard shares, {len(captures)} rendered captures")
                    return
                if process.poll() is not None:
                    raise RuntimeError(f"Preview exited: {dest}")
                time.sleep(.2)
            raise RuntimeError(f"Preview timed out: {dest}")
        finally:
            if process.poll() is None:
                process.terminate()
            process.wait(timeout=5)
if __name__ == "__main__":
    main()
