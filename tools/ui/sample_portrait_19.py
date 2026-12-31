"""Isolated native captures and a review-only 1:1.9 capped viewport gallery."""
from pathlib import Path
import concurrent.futures, json, os, shutil, subprocess, time

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'output/portrait-19-sample-20261227'
EXE = ROOT/'proj.win32/Debug.win32/cs.exe'
PURE_CONTENT = False

def capture(height, home=False):
    dest = OUT / f'{"home" if home else "native"}-{height}'
    (dest / 'account').mkdir(parents=True, exist_ok=True)
    env = {k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1', CS_MERGE_REVIEW_HEIGHT=str(height),
        CS_HIDE_DEBUG='1', CS_DEBUG_LOCAL_SAVE='1',
        CS_QA_ACCOUNT_PATH=(dest/'account').as_posix()+'/',
        CS_PHONE_CAPTURE_PATH=dest.as_posix()+'/', CS_QA_SINGLE_VIEW='1',
        CS_ADAPTIVE_WIDTH='640', CS_ADAPTIVE_HEIGHT=str(height), CS_SOCIAL_REVIEW_URL='')
    if home: env['CS_HOME_MOTION_REVIEW']='1'
    if PURE_CONTENT and height<=1216: env['CS_QA_CONTENT_FRAME']='1'
    (dest/'capture.log').write_text('',encoding='utf-8')
    with (dest/'native.log').open('w', encoding='utf-8') as log:
        proc = subprocess.Popen([str(EXE)],
            cwd=ROOT/'Resources', env=env, stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+150
            while time.monotonic()<deadline:
                trace = dest/'capture.log'
                status = trace.read_text(encoding='utf-8',errors='replace') if trace.exists() else ''
                if 'FAIL ' in status: raise RuntimeError(status)
                if ('DONE native home motion recording' if home else 'DONE phone viewport captures') in status: break
                if proc.poll() is not None: raise RuntimeError(f'native exit {proc.returncode}: {dest}')
                time.sleep(.25)
            else: raise TimeoutError(str(dest))
        finally:
            if proc.poll() is None: proc.terminate()
            proc.wait(timeout=15)
    print(f'Captured native 640 x {height}', flush=True)
    if home:
        shutil.copyfile(dest/'motion-039.png', OUT/f'native-{height}'/'lobby.png')

def gallery():
    scenes = [('lobby','로비'),('battle','전투'),('title','타이틀')]
    profiles = [('1:1.67 구성',1069,1069,0),('1:1.9 구성',1216,1216,0),('1:2.2 기존',1408,1408,0),('1:2.2 수정안',1408,1216,112)]
    sections = []
    for scene,title in scenes:
        cards=[]
        for label,height,content,top in profiles:
            bottom=height-content-top
            cards.append(f'''<article><h3>{label}</h3><div class="phone" style="height:{height/2}px">
              <div class="safe" style="height:{top/2}px"></div>
              <img src="native-{content}/{scene}.png" width="320" height="{content/2}">
              <div class="safe" style="height:{bottom/2}px"></div>
              </div><p>화면 640×{height}<br>구성 640×{content}<br>추가 여백 위 {top} / 아래 {bottom}</p></article>''')
        sections.append(f'<section id="{scene}"><h2>{title}</h2><div class="row">'+''.join(cards)+'</div></section>')
    page='''<!doctype html><html lang="ko"><meta charset="utf-8"><title>1:1.9 화면 구성 샘플</title>
    <style>*{box-sizing:border-box}body{margin:0;padding:32px;background:#111821;color:#f3f5f7;font-family:system-ui,sans-serif}h1{font-size:26px}header p{max-width:1050px;line-height:1.7;color:#bdc9d5}nav a{color:#ffdb86;margin-right:24px}.row{display:flex;gap:24px;align-items:flex-start;overflow-x:auto;padding:0 0 20px}article{flex:0 0 320px}h3{font-size:17px}.phone{width:320px;background:#080b10;outline:1px solid #536273;overflow:hidden}img{display:block;width:320px;object-fit:contain}.safe{background:#080b10}article p{font-size:13px;line-height:1.65;color:#b9c8d6}section{margin-top:38px}h2{font-size:22px}</style>
    <header><h1>1:1.9 화면 구성 샘플</h1><p>지원 화면 기준 1:1.67 이상 · 실제 구성은 최대 1:1.9.<br>
    현재 실행 파일의 네이티브 타이틀·로비·전투를 각 높이로 다시 렌더링했습니다. 수정안은 640×1216 구성을 잘라내거나 세로로 늘리지 않고 640×1408 화면에 배치합니다.<br>
    검은 위·아래 영역은 추가 비대화형 여백입니다. 112/80 배분은 시안값이며 기기 안전 영역 실측값이 아닙니다. 실제 적용에서는 OS 안전 영역을 우선해야 합니다. 원본 렌더러의 기존 내부 여백은 그대로 포함되어 있습니다.<br>
    비교용 시안이며 서비스 코드·진행 중 QA 계정에는 적용하지 않았습니다.</p><nav><a href="#lobby">로비</a><a href="#battle">전투</a><a href="#title">타이틀</a></nav></header>'''+''.join(sections)+'</html>'
    if PURE_CONTENT:
        page=page.replace('원본 렌더러의 기존 내부 여백은 그대로 포함되어 있습니다.',
            '수정: 640×1216 내부의 비율별 안전 여백 위 42 / 아래 31px을 제거했습니다. 1:1.67 구성도 내부 안전 여백을 제거했습니다. OS 영역은 외부에서 한 번만 제외하며 콘텐츠 캔버스 자체가 1:1.9입니다.')
    (OUT/'index.html').write_text(page,encoding='utf-8')
    (OUT/'manifest.json').write_text(json.dumps(dict(scope='review-only native captures and HTML viewport composition',executable=str(EXE),pureContent=PURE_CONTENT,width=640,minRatio=1.67,maxContentRatio=1.9,profiles=profiles),ensure_ascii=False,indent=2),encoding='utf-8')

if __name__=='__main__':
    OUT.mkdir(parents=True,exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        list(pool.map(capture,[1069,1216,1408]))
        list(pool.map(lambda h:capture(h,True),[1069,1216,1408]))
    gallery()
