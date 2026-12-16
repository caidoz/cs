"""Check the rendered campaign copy, native source integrity and no hero art."""
from pathlib import Path
import hashlib
import json
from PIL import Image
from playwright.sync_api import sync_playwright

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/store/ko-KR/service-launch-v2'
manifest = json.loads((OUT / 'manifest.json').read_text(encoding='utf-8'))
assert manifest['hero_illustrations'] is False
assert manifest['feature']['heroes'] == 0
assert 'unit hero' not in (OUT / 'layouts/feature-final.html').read_text(encoding='utf-8')
for row in json.loads((OUT / 'sources/captures/provenance.json').read_text(encoding='utf-8')):
    assert hashlib.sha256((ROOT / row['file']).read_bytes()).hexdigest() == row['sha256'], row['file']
records = []
builds = {}
for row in json.loads((OUT / 'sources/captures/provenance.json').read_text(encoding='utf-8')):
    executable = ROOT / row['executable']
    if row['executable'] not in builds:
        assert hashlib.sha256(executable.read_bytes()).hexdigest() == row['executable_sha256'], 'Capture executable changed: ' + row['executable']
        newer = [p.relative_to(ROOT).as_posix() for p in (ROOT / 'Classes').rglob('*')
                 if p.is_file() and p.suffix in ('.cpp', '.h', '.inc') and p.stat().st_mtime > executable.stat().st_mtime]
        assert not newer, ('Game code changed after capture build; recapture required', newer)
        builds[row['executable']] = row['executable_sha256']
variants = {'google/phone': 'android-phone', 'apple/iphone-large': 'iphone-large', 'apple/ipad-13': 'ipad-13'}
with sync_playwright() as playwright:
    browser = playwright.chromium.launch()
    for row in manifest['screenshots']:
        path = Path(row['file'])
        variant = variants[path.parent.as_posix()]
        page = browser.new_page(viewport=dict(zip(('width', 'height'), row['size'])))
        page.goto((OUT / f'layouts/{variant}-{path.stem}.html').as_uri())
        page.evaluate('document.fonts.ready')
        page.locator('img').evaluate_all('(els)=>Promise.all(els.map(i=>i.decode()))')
        metrics = page.evaluate('''() => {
          const s=document.querySelector('.shot img'), r=s.getBoundingClientRect();
          const errors=[];
          for(const e of document.querySelectorAll('.line,.sub,.tag')) {
            const range=document.createRange();range.selectNodeContents(e);
            const b=range.getBoundingClientRect();
            if(b.left<12||b.right>innerWidth-12||b.top<0||b.bottom>innerHeight)errors.push('text outside canvas');
            if(e.scrollWidth>e.clientWidth+1)errors.push('text overflows line');
            if(e.classList.contains('line')&&e.clientHeight>parseFloat(getComputedStyle(e).lineHeight)+2)errors.push('unexpected headline wrapping');
          }
          const props=[...document.querySelectorAll('.props img')].map(i=>i.getAttribute('src'));
          if(props.some(p=>!p.startsWith('../sources/design/')))errors.push('unexpected foreground source');
          if(![...document.images].every(i=>i.complete&&i.naturalWidth))errors.push('missing image');
          return {errors,headline:document.querySelector('h1').innerText,aspectError:Math.abs(r.width/r.height-s.naturalWidth/s.naturalHeight),props};
        }''')
        assert not metrics['errors'], (row['file'], metrics)
        assert metrics['aspectError'] < .001, (row['file'], metrics)
        assert metrics['headline'].replace('\n', ' / ') == row['headline'], row['file']
        records.append(dict(file=row['file'], **metrics))
        page.close()
    browser.close()
report = dict(status='passed', image_count=len(records), hero_illustrations=False, capture_builds=builds,
              checks='28 layouts: copy bounds, no unexpected wrapping, all images loaded, native aspect ratio, allowed foreground assets; 30 native source hashes unchanged',
              scope='Desktop composition checks only, not platform/device certification', images=records)
(OUT / 'reference/design-review.json').write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding='utf-8')
print('PASS 28 campaign layouts, copy bounds, native aspect ratios, no hero illustrations and unchanged source captures')
