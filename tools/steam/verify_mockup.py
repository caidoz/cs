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
        app.screenshot(path=str(dest/'pc-lobby.png'))
        app.locator('[data-command="start"]').click()
        assert app.locator('[data-mode="일반 전투"]').first.get_attribute('aria-pressed')=='true'
        app.locator('[data-command="attack"]').click()
        assert '486' in app.locator('.pc-status').inner_text()
        app.locator('[data-command="spin"]').click()
        assert '4/5' in app.locator('.pc-energy').inner_text()
        assert app.locator('.pc-side .pc-card[data-occupied="true"]').count()==5
        app.screenshot(path=str(dest/'pc-stage.png'))
        app.locator('[data-mode="보스레이드"]').first.click();app.screenshot(path=str(dest/'pc-raid.png'))
        app.locator('[data-mode="공성전"]').first.click();app.screenshot(path=str(dest/'pc-siege.png'))
        frame.locator('[data-variant]').first.evaluate("e=>e.hidden=true")
        frame.locator('[data-variant]').nth(1).evaluate("e=>e.hidden=false")
        second=frame.locator('.cs-pc-app').nth(1)
        second.locator('[data-mode="일반 전투"]').first.click()
        assert second.locator('.pc-under-grid').is_visible()
        second.screenshot(path=str(dest/'pc-stage-bottom-grid.png'))
        # Compact conversation width must reflow instead of shrinking a 1280px screenshot.
        page.locator('iframe').evaluate("e=>e.style.width='360px'")
        assert second.evaluate('e=>e.scrollWidth<=e.clientWidth+2')
        second.screenshot(path=str(dest/'pc-layout-compact.png'))
        assert not errors,errors
        browser.close()
        print('PASS PC mockups: existing images/font, four modes, two layouts, attack, roulette and compact reflow')

if __name__=='__main__':main()
