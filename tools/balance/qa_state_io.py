"""Atomic agent status writes with bounded Windows reader-lock retries.

Only QA metadata uses this helper; no player save, wallet or receipt is written.
"""
import json,os,time
from pathlib import Path
def write_json(path,value,attempts=60):
 path=Path(path);temporary=path.with_name(path.name+f'.{os.getpid()}.tmp')
 temporary.write_text(json.dumps(value,indent=2),encoding='utf8')
 for attempt in range(attempts):
  try:os.replace(temporary,path);return
  except PermissionError:
   if attempt+1==attempts:raise
   time.sleep(.05)
