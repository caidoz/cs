"""Download attributed visual references for a local design review, never runtime."""
from pathlib import Path
from html.parser import HTMLParser
from concurrent.futures import ThreadPoolExecutor
import json,urllib.request

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/unified-game-mockup-20261227/references'
OUT.mkdir(parents=True,exist_ok=True)
class Images(HTMLParser):
    def __init__(self):super().__init__();self.images=[]
    def handle_starttag(self,tag,attrs):
        if tag=='img':self.images.append(dict(attrs))
def fetch(url):
    return urllib.request.urlopen(urllib.request.Request(url,headers={'User-Agent':'Mozilla/5.0'}),timeout=35).read()
def collect(entry):
    key,title,url=entry
    doc=Images();doc.feed(fetch(url).decode('utf-8'))
    seen=set();rows=[]
    for img in doc.images:
        src=img.get('src','')
        if not src.startswith('http'):continue
        if key!='guardian-development' and 'creenshot' not in img.get('alt',''):continue
        if key=='guardian-development' and 'googleusercontent' not in src:continue
        src=src.split('=w')[0]+'=w960' if 'play-lh.googleusercontent' in src else src
        if src in seen:continue
        seen.add(src)
        if len(rows)>= (13 if key=='guardian-development' else 8):break
        path=OUT/f'{key}-{len(rows)+1:02}.png'
        try:path.write_bytes(fetch(src))
        except Exception as error:print(f'SKIP {key}: {error}',flush=True);continue
        rows.append(dict(game=title,source=url,imageSource=src,file=path.name,caption=img.get('alt','official development slide')))
    print(f'{key}: {len(rows)} reference images',flush=True)
    return rows
if __name__=='__main__':
    jobs=[('king-god-castle','킹갓캐슬','https://play.google.com/store/apps/details?id=com.awesomepiece.castle&hl=en'),
          ('guardian-tales','가디언 테일즈','https://play.google.com/store/apps/details?id=com.kakaogames.gdts&hl=en'),
          ('crusaders-quest','크루세이더 퀘스트','https://play.google.com/store/apps/details?id=com.nhnent.SKQUEST&hl=en'),
          ('guardian-development','가디언 테일즈 공식 개발 자료','https://www.guardiantales.com/news/4328')]
    with ThreadPoolExecutor(max_workers=4) as pool:rows=[r for batch in pool.map(collect,jobs) for r in batch]
    (OUT/'manifest.json').write_text(json.dumps(rows,ensure_ascii=False,indent=2),encoding='utf-8')
