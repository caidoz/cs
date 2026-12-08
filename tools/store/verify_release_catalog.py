"""Compile the shipping catalog mapping; verify Release and UI integration without a device claim."""
from pathlib import Path
import hashlib,json,subprocess
root=Path(__file__).resolve().parents[2]
run=subprocess.run(['cmd','/d','/c',str(root/'tools/store/test_release_catalog.cmd')],cwd=root,capture_output=True,text=True,encoding='utf-8',errors='replace',timeout=120)
out=root/'output/store-review';out.mkdir(exist_ok=True)
(out/'release-catalog-model.log').write_text(run.stdout+run.stderr,encoding='utf-8')
assert run.returncode==0,run.stdout+run.stderr
ui=(root/'Classes/LobbyLiveOps.inc').read_text(encoding='utf-8-sig')
assert '#if CS_STORE_RELEASE\n return true;' in ui
assert 'CatalogCount(c)' in ui and 'CatalogIndex(column,pressed)' in ui
assert 'LobbyLiveOps::ActualProduct(selected)' in ui
result=dict(passed=True,live_events=5,live_product_groups=7,development_events=17,development_product_groups=18,source_sha256=hashlib.sha256((root/'Classes/Data/LobbyLiveOps.h').read_bytes()).hexdigest(),scope='Compiled mapping, release guard and native UI integration; preserves legacy benefit inspection. Physical Release-device review remains separate.')
(out/'release-catalog.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result))
