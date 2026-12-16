"""Native authored death-pose review; synthetic isolated visual fixture."""
from pathlib import Path
import importlib.util

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location('native_review', ROOT/'tools/items/verify_runtime.py')
native = importlib.util.module_from_spec(spec)
spec.loader.exec_module(native)
native.EXE = ROOT/'proj.win32/Debug.win32/cs.fallen-preview.exe'
account = ROOT/'output/item-series/runtime/fallen-hero/debug-fallen-account'
account.mkdir(parents=True, exist_ok=True)
native.run(850, {'CS_FALLEN_HERO_REVIEW':'1',
    'CS_QA_ACCOUNT_PATH':account.as_posix()+'/', 'CS_DEBUG_LOCAL_SAVE':'1'},
    'fallen-hero', 'DONE fallen hero visual review', 6)
