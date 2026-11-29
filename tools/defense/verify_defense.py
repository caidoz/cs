"""Real input/render regression for the realtime defense branch."""
import importlib.util
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location("native_review",ROOT/"tools/items/verify_runtime.py")
review=importlib.util.module_from_spec(spec);spec.loader.exec_module(review)
review.EXE=ROOT/"proj.win32/Debug.win32/cs_game_modes.exe"
if __name__=="__main__":
 review.run(1408,{"CS_DEFENSE_REVIEW":"1"},"realtime-defense","DONE realtime defense review",9)
