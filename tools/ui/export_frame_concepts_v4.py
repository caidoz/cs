"""Export independent Odin Sphere / Legend of Mana reference studies."""
from pathlib import Path
import json
from playwright.sync_api import sync_playwright

OUT=Path(__file__).resolve().parents[2]/'output/ui-frame-review-20261220'

def main():
    with sync_playwright() as p:
        browser=p.chromium.launch(headless=True)
        page=browser.new_page(viewport={'width':1600,'height':1300},device_scale_factor=1)
        errors=[]
        page.on('pageerror',lambda error:errors.append(str(error)))
        page.goto((OUT/'index.html').as_uri())
        page.wait_for_timeout(200)
        count=0
        for flavor in ('odin','mana'):
            page.locator(f'[data-reference="{flavor}"]').click()
            for control in page.locator('aside button').all():
                name=control.get_attribute('data-menu')
                control.click()
                page.wait_for_timeout(50)
                assert page.locator(f'#proposal .phone.{flavor}').count()==1
                assert '유니콘' not in page.locator('#notes').inner_text()
                page.locator('#proposal').screenshot(path=str(OUT/f'{name}-{flavor}-v4.png'))
                count+=1
        cards=''.join(f'<article><h3>{title}</h3><img src="{name}-{flavor}-v4.png"></article>' for name,flavor,title in (
            ('equipment','odin','오딘 스피어 계열 · 편성창'),
            ('reward','odin','오딘 스피어 계열 · 팝업'),
            ('equipment','mana','성검전설 계열 · 편성창'),
            ('reward','mana','성검전설 계열 · 팝업'),
        ))
        overview='''<!doctype html><html lang="ko"><meta charset="utf-8"><style>
        @font-face{font-family:P;src:url('../../Resources/fonts/Pretendard-Medium.otf')}
        body{margin:30px;background:#eae7df;color:#3b5157;font-family:P,system-ui}h1{font-size:27px;margin:8px 0}
        p{color:#76827b}.row{display:flex;gap:24px}article{width:288px}h3{font-size:15px;margin:16px 0}
        img{width:288px;border-radius:12px;box-shadow:0 10px 25px #1e342a22}
        </style><h1>오딘 스피어 / 성검전설 · 프레임 수정 시안</h1>
        <p>두 작품을 각각 참고한 창 구성 · 버튼은 공통 클래시 로얄식 기준 유지</p><div class="row">'''+cards+'</div></html>'
        (OUT/'overview-v4.html').write_text(overview,encoding='utf-8')
        page.set_viewport_size({'width':1310,'height':850})
        page.goto((OUT/'overview-v4.html').as_uri())
        page.wait_for_timeout(100)
        page.screenshot(path=str(OUT/'overview-v4.png'),full_page=True)
        assert not errors,errors
        (OUT/'browser-v4.json').write_text(json.dumps(dict(passed=True,previews=count,referenceFlavors=['odin','mana'],errors=errors)),encoding='utf-8')
        browser.close()
    print(f'PASS {count} reference-specific previews')

if __name__=='__main__':main()
