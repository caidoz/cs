"""Render and check the local JRPG frame studies; does not run the game."""
from pathlib import Path
import json
from playwright.sync_api import sync_playwright

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/ui-frame-review-20261220'

def main():
    with sync_playwright() as p:
        browser=p.chromium.launch(headless=True)
        page=browser.new_page(viewport={'width':1600,'height':1300},device_scale_factor=1)
        errors=[]
        page.on('pageerror',lambda error:errors.append(str(error)))
        page.goto((OUT/'index.html').as_uri())
        page.wait_for_timeout(200)
        count=0
        for control in page.locator('aside button').all():
            name=control.get_attribute('data-menu')
            control.click()
            page.wait_for_timeout(70)
            page.locator('#proposal').screenshot(path=str(OUT/(name+'-v3.png')))
            assert page.locator('#proposal .ornament').count()>0,name
            assert page.locator('#proposal .btn').evaluate_all('''els=>!els.some(el=>
                parseFloat(el.style.width)>=160 && parseFloat(el.style.height)<68)'''),name
            for label in page.locator('#proposal .btn').all_text_contents():
                assert '??' not in label,(name,label)
            count+=1
        page.locator('aside button[data-menu="reward"]').click()
        assert page.locator('#proposal .btn').inner_text().strip()=='확인'
        page.set_viewport_size({'width':1310,'height':850})
        page.goto((OUT/'overview-v3.html').as_uri())
        page.wait_for_timeout(100)
        page.screenshot(path=str(OUT/'overview-v3.png'),full_page=True)
        page.goto((OUT/'index.html').as_uri())
        page.wait_for_timeout(100)
        page.evaluate('''()=>{
            document.body.innerHTML=`<main style="padding:28px;background:#e9e7df;color:#314651;width:1120px;font-family:'Malgun Gothic',system-ui">
            <h2 style="margin:0 0 8px">버튼 확대 시안</h2>
            <p style="margin:0 0 24px;color:#6b7c7c">도톰한 비율 · 굵은 흰 글자 · 어두운 외곽선 · 아래 방향 그림자</p>
            <div class="phone" style="position:relative;width:1064px;height:228px;transform:none;background:none;overflow:visible">
            ${royalButton('전투 시작',16,12,304,128,'yellow')}
            ${royalButton('확인',376,32,208,88)}
            ${royalButton('돌아가기',640,42,176,68,'secondary')}
            <span style="position:absolute;left:16px;top:166px;color:#566660;font:17px system-ui">304 × 128 / 2.38:1</span>
            <span style="position:absolute;left:376px;top:166px;color:#566660;font:17px system-ui">208 × 88 / 2.36:1</span>
            <span style="position:absolute;left:640px;top:166px;color:#566660;font:17px system-ui">176 × 68 / 2.59:1</span>
            </div></main>`
        }''')
        assert page.locator('.btn').all_text_contents()==['전투 시작','확인','돌아가기']
        page.locator('main').screenshot(path=str(OUT/'buttons-v3.png'))
        assert not errors,errors
        (OUT/'browser-v3.json').write_text(json.dumps(dict(
            passed=True,menus=count,ornaments=True,minimumButtonHeight=68,
            confirmLabelPreserved=True,buttonKoreanPreserved=True,errors=errors
        ),indent=2),encoding='utf-8')
        browser.close()
    print(f'PASS {count} JRPG previews, button geometry and Korean labels')

if __name__=='__main__':main()
