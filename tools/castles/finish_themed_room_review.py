"""Publish only fresh native captures of the installed themed room atlases."""
from pathlib import Path
import hashlib
import json
import re
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'output/castle-room-facilities-20261227'


def finish():
    # The first room was revised after a real lobby capture exposed foreground
    # gun occlusion. Its five comparisons and three lobby states are rechecked
    # in new native processes; other eighteen atlas byte hashes stay unchanged.
    initial = json.loads((OUT / 'initial-native-resource-hashes.json').read_text())
    first = json.loads((OUT / 'first-room-final-comparisons/resource-hashes.json').read_text())
    first_lobby = json.loads((OUT / 'first-room-final-lobby/resource-hashes.json').read_text())
    catalog_now = json.loads((ROOT / 'content/runtime-assets.json').read_text(encoding='utf8'))
    current = {a['target']: hashlib.sha256((ROOT / 'Resources' / a['target']).read_bytes()).hexdigest()
               for a in catalog_now['assets'] if a['target'].startswith('res/castle-room-levels-')}
    assert current == first['atlases'] == first_lobby['atlases']
    assert {name for name in current if current[name] != initial['atlases'][name]} == {'res/castle-room-levels-01.png'}
    assert initial['exe_sha256'] == first['exe_sha256'] == first_lobby['exe_sha256']
    assert 'DONE targeted native room comparisons' in (OUT / 'first-room-final-comparisons/phases.log').read_text(encoding='utf8')
    assert 'PASS actual ordinary lobby castle=1 state=2 saved-first-room=5' in (OUT / 'first-room-final-lobby/phases.log').read_text(encoding='utf8')
    comparisons = sorted((OUT / 'comparisons').glob('c*-r*-l*-to*.png'))
    lobby = sorted((OUT / 'lobby').glob('lobby-c*-state*.png'))
    assert len(comparisons) == 960 and len(lobby) == 57, (len(comparisons), len(lobby))
    assert 'DONE all 960 native room comparisons' in (OUT / 'comparisons/phases.log').read_text(encoding='utf8')
    assert 'DONE 57 native lobby level scenes' in (OUT / 'lobby/phases.log').read_text(encoding='utf8')
    for path in comparisons + lobby:
        with Image.open(path) as im:
            assert im.size == (640, 1408), (path.name, im.size)
            im.verify()
    # The established audit measures pixels in the actually drawn before/after
    # cards and extracts contact sheets from those native captures.
    audit = (ROOT / 'output/castle-room-levels-20261224/audit-native.py').read_text(encoding='utf8')
    audit = audit.replace("o=r/'output/castle-room-levels-20261224'", "o=r/'output/castle-room-facilities-20261227'")
    assert "o=r/'output/castle-room-facilities-20261227'" in audit
    (OUT / 'audit-native.py').write_text(audit, encoding='utf8')
    exec(compile(audit, str(OUT / 'audit-native.py'), 'exec'), {'__name__': '__main__'})
    contract = json.loads((ROOT / 'content/castles/room-upgrade-interiors-20261224/contract.json').read_text(encoding='utf8'))
    names = {f'{c["castle"]:02}': {str(r['room']): r['name'] for r in c['rooms']} for c in contract['castles']}
    data = {'files': [p.name for p in comparisons], 'names': names}
    template = '''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>성 방 업그레이드 · 실제 적용 화면</title>
<style>body{margin:0;background:#111b24;color:#f4f5f6;font:16px/1.6 system-ui,sans-serif}main{max-width:1280px;margin:auto;padding:24px}h1{font-size:26px;margin:0 0 8px}h2{font-size:20px;margin:32px 0 10px}p{color:#cbd5dc;margin:8px 0 20px}select{font:inherit;background:#253746;color:white;padding:10px;border:1px solid #607788;border-radius:8px;margin:0 8px 12px 0;max-width:100%}img{display:block;max-width:100%;height:auto;border-radius:8px}.phones{display:flex;gap:20px;flex-wrap:wrap}.phones figure{margin:0;max-width:420px}.phones img{width:100%}figcaption{padding:8px 0;color:#cbd5dc}a{color:#8dd9ff}.labels{display:grid;grid-template-columns:repeat(6,1fr);text-align:center;font-size:13px;color:#cbd5dc;margin-top:8px}</style>
<main><h1>성 방 업그레이드 · 실제 적용 화면</h1><p>방마다 핵심 주제가 발전하도록 교체했습니다. 생산실은 작물·양식·가축으로 확장됩니다. 성 외벽·기둥·계단은 원래 구조를 유지합니다.</p>
<select id="castle" aria-label="성 선택"></select><select id="pair" aria-label="방과 단계 선택"></select>
<h2>실제 게임의 방별 6단계</h2><img id="nativeSheet" alt="네이티브 게임에서 추출한 방별 업그레이드 단계"><div class="labels"><span>Lv.1</span><span>Lv.2</span><span>Lv.3</span><span>Lv.4</span><span>Lv.5</span><span>Lv.6</span></div>
<h2>작은 크기에서 보는 성 전체</h2><img id="distance" alt="원래 성 구조에 방의 단계별 이미지를 합성한 축소 비교"><p>위 축소 비교는 원본 구조와 최종 방 리소스를 합성한 것입니다. 아래는 실제 640×1408 게임 화면입니다.</p>
<h2>실제 640×1408 적용 화면</h2><div class="phones"><figure><img id="comparison" alt="실제 업그레이드 전후 비교 화면"><figcaption>선택한 방의 업그레이드 전후</figcaption></figure><figure><img id="baseLobby" alt="기본 단계 일반 로비"><figcaption>기본 단계 · 일반 로비</figcaption></figure><figure><img id="maxLobby" alt="최고 단계 일반 로비"><figcaption>최고 단계 · 일반 로비</figcaption></figure></div>
<p><a href="result.json">검증 결과</a> · <a href="themed-art-plan.json">방별 주제와 제작 지침</a></p></main>
<script>const data=DATA;const castle=document.querySelector('#castle'),pair=document.querySelector('#pair');for(let i=1;i<=19;i++)castle.add(new Option(i+'번 성',String(i).padStart(2,'0')));function show(){comparison.src='comparisons/'+pair.value;nativeSheet.src='native-rooms-c'+castle.value+'.jpg';distance.src='distance-c'+castle.value+'.jpg';baseLobby.src='lobby/lobby-c'+castle.value+'-state0.png';maxLobby.src='lobby/lobby-c'+castle.value+'-state2.png'}function change(){pair.replaceChildren();for(const f of data.files.filter(f=>f.startsWith('c'+castle.value+'-'))){const m=f.match(/r(\\d+)-l(\\d+)-to(\\d+)/);pair.add(new Option(data.names[castle.value][String(Number(m[1]))]+' · Lv.'+m[2]+' → '+m[3],f))}show()}castle.onchange=change;pair.onchange=show;change();</script></html>'''
    (OUT / 'index.html').write_text(template.replace('DATA', json.dumps(data, ensure_ascii=False)), encoding='utf8')
    catalog = json.loads((ROOT / 'content/runtime-assets.json').read_text(encoding='utf8'))
    assets = [a for a in catalog['assets'] if a['target'].startswith('res/castle-room-levels-')]
    assert len(assets) == 19
    hashes = {a['target']: hashlib.sha256((ROOT / a['source']).read_bytes()).hexdigest() for a in assets}
    result = {'status': 'native_passed', 'castles': 19, 'rooms': 192, 'native_comparisons': 960, 'native_lobby_scenes': 57,
              'viewport': [640, 1408], 'existing_runtime_image_ids_replaced': 19,
              'original_castle_structures_preserved': True, 'turret_art_changed': False,
              'live_qa_account_reset': False, 'cleanup_status': 'blocked_by_automatic_approval_review',
              'atlas_sha256': hashes}
    result['first_room_foreground_occlusion_recheck'] = {'comparisons': 5, 'lobby_scenes': 3, 'same_executable': True, 'other_18_atlases_unchanged': True}
    (OUT / 'result.json').write_text(json.dumps(result, indent=2))
    print('PASS fresh native gallery: 19 castles, 192 rooms, 960 comparisons, 57 lobby scenes.')


if __name__ == '__main__':
    finish()
