"""Inspect both PC layout variants and exercise navigation, combat and roulette locally."""
from pathlib import Path
from playwright.sync_api import sync_playwright

ROOT=Path(__file__).resolve().parents[2]

def main():
    with sync_playwright() as p:
        browser=p.chromium.launch(headless=True)
        page=browser.new_page(viewport=dict(width=1440,height=1100),device_scale_factor=1)
        errors=[];page.on('pageerror',lambda error:errors.append(str(error)))
        page.goto((ROOT/'output/steam/pc-layout-standalone.html').as_uri())
        frame=page.frame_locator('iframe')
        app=frame.locator('.cs-pc-app').first;app.wait_for()
        page.locator('iframe').evaluate("e=>{e.style.width='1280px';e.style.maxWidth='none';e.style.minHeight='850px'}")
        app.locator('img').first.wait_for()
        frame.locator('#cs-steam-mock').evaluate("async r=>{await document.fonts.ready;await Promise.all([...r.querySelectorAll('img')].map(i=>i.decode().catch(()=>{})))}")
        assert app.evaluate("r=>[...r.querySelectorAll('img')].every(i=>i.complete&&i.naturalWidth>0)")
        dest=ROOT/'output/steam';dest.mkdir(parents=True,exist_ok=True)
        app.locator('[data-mode="로비"]').first.click()
        app.screenshot(path=str(dest/'pc-lobby.png'))
        app.locator('[data-command="start"]').click()
        assert app.locator('[data-mode="일반 전투"]').first.get_attribute('aria-pressed')=='true'
        app.locator('[data-command="attack"]').click()
        assert '486' in app.locator('.pc-status').inner_text()
        app.locator('[data-command="spin"]').click()
        assert '4/5' in app.locator('.pc-energy').inner_text()
        assert app.locator('.pc-under-grid .pc-card[data-occupied="true"]').count()==5
        scene=app.locator('.pc-scene').bounding_box();body=app.locator('.pc-body').bounding_box()
        controls=app.locator('.pc-under-grid').bounding_box();side=app.locator('.pc-side').bounding_box()
        assert abs(scene['width']-body['width'])<2
        assert controls['y']>=scene['y']+scene['height']-1 and side['y']>=controls['y']-1
        assert not app.locator('.pc-nav').is_visible()
        assert app.locator('.pc-tray .pc-machine').is_visible()
        assert app.locator('.pc-tray span').count()==3
        machine=app.locator('.pc-tray').bounding_box()
        assert machine['width']>=300 and machine['height']>=100
        assert app.locator('.pc-tray').evaluate("e=>e.classList.contains('rolling')")
        app.screenshot(path=str(dest/'pc-stage.png'))
        app.locator('[data-mode="보스레이드"]').first.click();app.screenshot(path=str(dest/'pc-raid.png'))
        app.locator('[data-mode="공성전"]').first.click();app.screenshot(path=str(dest/'pc-siege.png'))
        frame.locator('[data-variant]').first.evaluate("e=>e.hidden=true")
        frame.locator('[data-variant]').nth(1).evaluate("e=>e.hidden=false")
        second=frame.locator('.cs-pc-app').nth(1)
        second.locator('[data-mode="일반 전투"]').first.click()
        assert not second.locator('.pc-under-grid').is_visible()
        assert second.locator('.pc-side .pc-card').count()==16
        assert second.locator('.pc-tray .pc-machine').is_visible()
        assert second.locator('.pc-tray span').count()==3
        assert second.locator('[data-command="attack"]').bounding_box()['y']<second.bounding_box()['y']+second.bounding_box()['height']
        second.screenshot(path=str(dest/'pc-stage-right-grid.png'))
        # Compact conversation width must reflow instead of shrinking a 1280px screenshot.
        page.locator('iframe').evaluate("e=>e.style.width='360px'")
        assert second.evaluate('e=>e.scrollWidth<=e.clientWidth+2')
        second.screenshot(path=str(dest/'pc-layout-compact.png'))
        assert not errors,errors
        browser.close()
        print('PASS PC mockups: existing images/font, four modes, two layouts, attack, roulette and compact reflow')

if __name__=='__main__':main()
