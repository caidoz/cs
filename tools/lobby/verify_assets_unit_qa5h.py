from pathlib import Path
import json,subprocess,sys
root=Path(__file__).resolve().parents[2]
r=subprocess.run([sys.executable,'tools/assets/test_runtime_assets.py'],cwd=root,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,encoding='utf8')
(root/'reports/qa5h-runtime-asset-tests-native.log').write_text(r.stdout,encoding='utf8')
(root/'output/qa-autonomous-5h-20261207/runtime-asset-unit.json').write_text(json.dumps(dict(exit_code=r.returncode,passed=r.returncode==0,scope='13 temporary-directory unit tests; previous PowerShell wrapper surfaced unittest stderr as NativeCommandError despite its OK result.'),indent=2))
assert r.returncode==0
print('PASS 13 runtime-asset unit tests, native exit code 0')
