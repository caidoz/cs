"""Capture six staged screens and verify resolution, controls and containment."""
from pathlib import Path
import json
from PIL import Image, ImageOps, ImageDraw
from playwright.sync_api import sync_playwright

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT/'output/steam/resolution-preview-20261219'


def main():
    errors, report = [], []
    with sync_playwright() as p:
        browser = p.chromium.launch(headless=True)
        page = browser.new_page(device_scale_factor=1)
        page.on('pageerror', lambda e: errors.append(str(e)))
        external = []
        page.on('request', lambda r: external.append(r.url) if r.url.startswith(('http:', 'https:')) else None)
        for width, height in [(1280, 720), (1920, 1080)]:
            page.set_viewport_size(dict(width=width, height=height))
            for screen in ['lobby', 'battle', 'equipment']:
                page.goto((OUT/'index.html').as_uri()+f'?capture=1&width={width}&screen={screen}')
                page.evaluate('document.fonts.ready')
                page.locator('img').first.wait_for()
                page.evaluate('Promise.all([...document.images].map(i=>i.decode()))')
                assert page.evaluate('[...document.images].every(i=>i.complete&&i.naturalWidth>0)')
                canvas = page.locator('#canvas')
                box = canvas.bounding_box()
                assert box['width'] == width and box['height'] == height, box
                # Final visible control geometry must stay within the game canvas.
                outside = page.locator('#canvas button').evaluate_all('''buttons=>buttons.filter(b=>{
                    const r=b.getBoundingClientRect();return r.left<0||r.top<0||r.right>innerWidth+.1||r.bottom>innerHeight+.1;
                }).map(b=>b.textContent||b.getAttribute('aria-label'))''')
                assert not outside, (screen, width, outside)
                collision = page.locator('.main').evaluate('e=>e.scrollWidth>e.clientWidth+1||e.scrollHeight>e.clientHeight+1')
                assert not collision, (screen, width, 'content overflow')
                filename = f'{screen}-{width}x{height}.png'
                page.screenshot(path=str(OUT/filename))
                report.append(dict(screen=screen, width=width, height=height, image=filename, controls_in_bounds=True))
                if screen == 'battle':
                    page.get_by_role('button', name='동료 카드 2', exact=True).click()
                    assert page.locator('[data-card="1"]').get_attribute('aria-pressed') == 'true'
                    page.keyboard.press('r')
                    assert '룰렛' in page.locator('.toast').inner_text()
                    page.keyboard.press('Space')
                    assert '공격' in page.locator('.toast').inner_text()
                elif screen == 'equipment':
                    page.get_by_role('button', name='방어구', exact=True).click()
                    assert page.locator('.item').count() == 8
                    page.locator('.item').first.click()
                    assert '강철 장갑' in page.locator('.gear-info h2').inner_text()
                    page.keyboard.press('Escape')
                    assert page.locator('html').get_attribute('data-screen') == 'lobby'
        # Normal preview is usable at small browser sizes without horizontal overflow.
        page.set_viewport_size(dict(width=900, height=800))
        page.goto((OUT/'index.html').as_uri())
        page.locator('.review [data-screen="equipment"]').click()
        page.locator('#resolution').select_option('1920')
        assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
        page.get_by_role('button', name='실제 크기', exact=True).click()
        assert page.locator('#viewport').bounding_box()['width'] == 1920
        assert not errors, errors
        assert not external, external
        browser.close()
    # One concise contact sheet; full-size PNGs remain the comparison authority.
    sheet = Image.new('RGB', (1280, 1164), '#0c1720')
    draw = ImageDraw.Draw(sheet)
    for row, screen in enumerate(['lobby', 'battle', 'equipment']):
        for col, (w, h) in enumerate([(1280, 720), (1920, 1080)]):
            im = Image.open(OUT/f'{screen}-{w}x{h}.png').convert('RGB')
            im = im.resize((640, 360), Image.Resampling.NEAREST)
            draw.text((col*640+12, row*388+8), f'LAYOUT MOCKUP / {screen.upper()} / {w} x {h}', fill='#e5d4a5')
            sheet.paste(im, (col*640, row*388+28))
    sheet.save(OUT/'comparison.png')
    (OUT/'verification.json').write_text(json.dumps(dict(passed=True, javascript_errors=errors,
        external_requests=external, screens=report, scope='Browser layout review only; no native widescreen build or game-account changes.'), indent=2), encoding='utf-8')
    print('PASS six resolution captures, navigation, card selection, keyboard, inventory filters and offline assets:', OUT)


if __name__ == '__main__':
    main()
