"""Build an offline, explicitly staged PC resolution/layout review. No game writes."""
from pathlib import Path
import base64
import hashlib
import io
import json
from PIL import Image
from fontTools import subset
from fontTools.ttLib import TTFont

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'output/steam/resolution-preview-20261219'


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    art, evidence = {}, []
    def add(key, source, crop=None):
        path = ROOT / source
        im = Image.open(path).convert('RGBA')
        if crop:
            im = im.crop(crop)
        buf = io.BytesIO()
        im.save(buf, 'PNG')
        art[key] = 'data:image/png;base64,' + base64.b64encode(buf.getvalue()).decode()
        evidence.append(dict(key=key, source=source, crop=crop, size=im.size,
                             sha256=hashlib.sha256(path.read_bytes()).hexdigest()))

    battle = 'output/item-series/runtime/castle-center-battle90-850/motif-battle-02.png'
    equipment = 'output/equipment-stats/850/equipment-main.png'
    lobby = 'output/upgrade-stars-1797587368301495600/upgrade-6-filling.png'
    add('battle', battle, (0, 66, 640, 275))
    add('board', battle, (152, 334, 490, 606))
    add('reels', battle, (139, 611, 501, 733))
    add('lobby', lobby, (144, 138, 552, 506))
    add('room', equipment, (12, 212, 628, 448))
    add('item0', equipment, (18, 578, 108, 693))
    add('item1', equipment, (122, 578, 212, 693))
    add('item2', equipment, (224, 578, 314, 693))
    add('gold', equipment, (146, 16, 182, 55))
    add('gem', equipment, (304, 18, 341, 51))
    add('energy', equipment, (410, 16, 442, 54))
    add('star', lobby, (14, 16, 58, 60))
    template = (ROOT / 'content/steam/resolution-preview/index.html').read_text(encoding='utf-8')
    sources = {x['target']: ROOT/x['source'] for x in json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf-8'))['assets']}
    font = TTFont(sources['fonts/neodgm.ttf'])
    sub = subset.Subsetter()
    sub.populate(text=template + '0123456789,./%→★')
    sub.subset(font)
    font.flavor = 'woff'
    buf = io.BytesIO()
    font.save(buf)
    html = template.replace('__ART__', json.dumps(art)).replace('__FONT__', base64.b64encode(buf.getvalue()).decode())
    (OUT/'index.html').write_text(html, encoding='utf-8')
    (OUT/'provenance.json').write_text(json.dumps(dict(
        scope='Interactive layout composition from isolated native QA screenshots; NOT a native widescreen build or live combat.',
        account_access=False, network_access=False, source_art_edited=False,
        common_logical_canvas=[1280, 720], source_subject_scale='Fixed source pixels; uniform whole-canvas scale for resolution comparison.',
        assets=evidence), ensure_ascii=False, indent=2), encoding='utf-8')
    print(OUT/'index.html')


if __name__ == '__main__':
    main()
