"""Resolve two stale retirement records for explicitly authored, live lobby art."""
from pathlib import Path
import hashlib,json
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
path=root/'content/archived-runtime-assets.json';raw=path.read_bytes();archive=json.loads(raw)
active=json.loads((root/'content/runtime-assets.json').read_text())['assets'];by={a['target']:a for a in active}
targets={'res/lobby_nav_adventure.png','res/lobby_nav_castle.png'}
removed=[a for a in archive['assets'] if a['target'] in targets]
if removed:
 assert len(removed)==2
 for a in removed:assert by[a['target']]['encoded_sha256']==a['encoded_sha256']
 (out/'retirement-catalog-stale-records.json').write_text(json.dumps(dict(before_sha256=hashlib.sha256(raw).hexdigest(),removed_stale_records=removed,reason='Authored lobby dock/siege art is explicitly active in PortraitGameUi.inc and MergeCastleLobbyRebuild.inc. Preserve original art; remove contradictory retirement metadata only.'),ensure_ascii=False,indent=2),encoding='utf8')
 archive['assets']=[a for a in archive['assets'] if a['target'] not in targets]
 path.write_text(json.dumps(archive,ensure_ascii=False,indent=2)+'\n',encoding='utf8')
assert not ({a['target'] for a in archive['assets']} & set(by))
print('PASS active/retired catalogs disjoint; live authored art unchanged')
